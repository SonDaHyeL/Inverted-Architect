# 만든 모델과 소리를 프로젝트로 가져온다. README의 '큐브의 소리와 모델 고치기'를 본다.
import glob, os, sys
import unreal as U

SOURCE = sys.argv[1]
tools = U.AssetToolsHelpers.get_asset_tools()
lib = U.MaterialEditingLibrary


def import_all(pattern, destination):
    tasks = []
    for path in glob.glob(os.path.join(SOURCE, pattern)):
        task = U.AssetImportTask()
        for key, value in dict(filename=path, destination_path=destination, automated=True, replace_existing=True, save=False).items():
            task.set_editor_property(key, value)
        tasks.append(task)
    tools.import_asset_tasks(tasks)
    return [os.path.splitext(os.path.basename(t.get_editor_property('filename')))[0] for t in tasks]


for name in import_all('Meshes/*.obj', '/Game/Meshes'):
    mesh = U.load_asset('/Game/Meshes/' + name)
    if name in ('SM_Globe_CaseNorth', 'SM_Globe_CaseSouth'):
        # 크고 매끈한 공은 나나이트가 법선을 줄이면 비친 빛이 격자처럼 깨진다.
        nanite = mesh.get_editor_property('nanite_settings')
        nanite.set_editor_property('enabled', False)
        mesh.set_editor_property('nanite_settings', nanite)
        editor = U.get_default_object(U.StaticMeshEditorSubsystem)  # 커맨들릿에는 서브시스템이 없다.
        build = editor.get_lod_build_settings(mesh, 0)
        build.set_editor_property('use_high_precision_tangent_basis', True)
        editor.set_lod_build_settings(mesh, 0, build)
    box = mesh.get_bounding_box()
    U.log('mesh %s %s %s' % (name, box.min, box.max))
    U.EditorAssetLibrary.save_loaded_asset(mesh)

for name in import_all('Audio/*.wav', '/Game/Audio'):
    wave = U.load_asset('/Game/Audio/' + name)
    if not name.endswith('_Chime'):
        # 아직 안 들리는 겹도 같은 자리에서 계속 돌아야 박자가 맞는다.
        wave.set_editor_property('looping', True)
        wave.set_editor_property('virtualization_mode', U.VirtualizationMode.PLAY_WHEN_SILENT)
        wave.set_editor_property('loading_behavior', U.SoundWaveLoadingBehavior.FORCE_INLINE)
    U.EditorAssetLibrary.save_loaded_asset(wave)
    U.log('sound %s %.4f' % (name, wave.get_editor_property('duration')))

# 돌아가는 물건에 쓰는 나무. M_Wood는 월드 좌표를 써서 물건이 돌면 무늬가 흐른다.
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Case'):
    m = tools.create_asset('M_Case', '/Game/Materials', U.Material, U.MaterialFactoryNew())

    def node(kind, x, y, **values):
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), x, y)
        for key, value in values.items():
            n.set_editor_property(key, value)
        return n

    def link(a, b, pin):
        if not lib.connect_material_expressions(a, '', b, pin):
            U.log_error('link failed %s -> %s.%s' % (a.get_name(), b.get_name(), pin))

    def pair(kind, a, b, x, y):
        n = node(kind, x, y)
        link(a, n, 'A')
        link(b, n, 'B')
        return n

    color = node('VectorParameter', -600, 0, parameter_name='Color', default_value=U.LinearColor(.1, .045, .02, 1))
    local = pair('Multiply', node('LocalPosition', -1500, 200), node('Constant3Vector', -1500, 350, constant=U.LinearColor(.006, .085, .085, 1)), -1250, 250)
    place = pair('Add', local, node('VectorParameter', -1500, 500, parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0)), -1050, 300)
    noise = node('Noise', -850, 300, levels=4, output_min=0.0, output_max=1.0, scale=1.0)
    link(place, noise, str(lib.get_material_expression_input_names(noise)[0]))
    tone = node('LinearInterpolate', -600, 250)
    link(node('Constant', -850, 150, r=.65), tone, 'A')
    link(node('Constant', -850, 220, r=1.35), tone, 'B')
    link(noise, tone, 'Alpha')
    P = U.MaterialProperty
    base = pair('Multiply', color, tone, -300, 0)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    lib.connect_material_property(node('ScalarParameter', -600, 450, parameter_name='Metallic', default_value=0), '', P.MP_METALLIC)
    lib.connect_material_property(node('ScalarParameter', -600, 550, parameter_name='Roughness', default_value=.5), '', P.MP_ROUGHNESS)
    lib.connect_material_property(pair('Multiply', base, node('ScalarParameter', -600, 650, parameter_name='Glow', default_value=0), -300, 500), '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Case')

# 등대의 빛줄기. 빛을 더하기만 하고, 모델의 +X 끝(100)으로 갈수록, 그리고 옆 가장자리로 갈수록 옅어진다.
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Beam'):
    m = tools.create_asset('M_Beam', '/Game/Materials', U.Material, U.MaterialFactoryNew())
    m.set_editor_property('blend_mode', U.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('two_sided', True)

    def make(kind, **values):
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -600, 0)
        for key, value in values.items():
            n.set_editor_property(key, value)
        return n

    def wire(a, b, pin):
        if not lib.connect_material_expressions(a, '', b, pin):
            U.log_error('link failed %s -> %s.%s' % (a.get_name(), b.get_name(), pin))
        return b

    along = make('ComponentMask', r=True, g=False, b=False, a=False)
    wire(make('LocalPosition'), along, '')
    share = make('Multiply', const_b=0.01)
    wire(along, share, 'A')
    left = make('OneMinus')
    wire(share, left, '')
    fade = make('Power', const_exponent=1.6)
    wire(left, fade, 'Base')
    # 보는 쪽을 향한 가운데가 밝다.
    facing = make('DotProduct')
    wire(make('PixelNormalWS'), facing, 'A')
    wire(make('CameraVectorWS'), facing, 'B')
    size = make('Abs')
    wire(facing, size, '')
    soft = make('Power', const_exponent=2.5)
    wire(size, soft, 'Base')
    both = make('Multiply')
    wire(fade, both, 'A')
    wire(soft, both, 'B')
    light = make('Multiply')
    wire(both, light, 'A')
    wire(make('VectorParameter', parameter_name='Color', default_value=U.LinearColor(1, .8, .45, 1)), light, 'B')
    lib.connect_material_property(light, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Beam')

# 큐브의 몸통과 돌기에 쓰는 매끈한 금속. 옅은 솔질 결이 있고, Offset에 칸의 좌표를 넣으면 결이 옆 칸으로 이어진다. 모델은 가운데가 원점이고 한 변이 100이어야 한다.
METAL = '''
struct FNoise
{
	float Hash(float3 P) { P = frac(P * 0.3183099 + 0.1) * 17.0; return frac(P.x * P.y * P.z * (P.x + P.y + P.z)); }
	float At(float3 P)
	{
		float3 I = floor(P), F = frac(P);
		F = F * F * (3.0 - 2.0 * F);
		float4 Low = float4(Hash(I), Hash(I + float3(1, 0, 0)), Hash(I + float3(0, 1, 0)), Hash(I + float3(1, 1, 0)));
		float4 High = float4(Hash(I + float3(0, 0, 1)), Hash(I + float3(1, 0, 1)), Hash(I + float3(0, 1, 1)), Hash(I + float3(1, 1, 1)));
		float4 Mid = lerp(Low, High, F.z);
		return lerp(lerp(Mid.x, Mid.y, F.x), lerp(Mid.z, Mid.w, F.x), F.y);
	}
} Noise;
float3 Grain = (Position + 50.0 + Offset * 100.0) * (abs(Position.x) > 47.0 ? float3(1, 0.012, 1) : float3(0.012, 1, 1));
return Noise.At(Grain * 0.4) * 0.6 + Noise.At(Grain * 0.9 + 7.0) * 0.4 - 0.5;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Metal'):
    m = tools.create_asset('M_Metal', '/Game/Materials', U.Material, U.MaterialFactoryNew())

    def add(kind, **values):
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -600, 0)
        for key, value in values.items():
            n.set_editor_property(key, value)
        return n

    def join(a, b, pin):
        if not lib.connect_material_expressions(a, '', b, pin):
            U.log_error('link failed %s -> %s.%s' % (a.get_name(), b.get_name(), pin))
        return b

    def both(kind, a, b):
        n = add(kind)
        join(a, n, 'A')
        return join(b, n, 'B')

    pins = []
    for name in ('Position', 'Offset'):
        pin = U.CustomInput()
        pin.set_editor_property('input_name', name)
        pins.append(pin)
    brush = add('Custom', code=METAL, description='Metal', output_type=U.CustomMaterialOutputType.CMOT_FLOAT1, inputs=pins)
    join(add('LocalPosition'), brush, 'Position')
    offset = add('VectorParameter', parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))
    join(join(offset, add('ComponentMask', r=True, g=True, b=True, a=False), ''), brush, 'Offset')
    P = U.MaterialProperty
    tone = both('Add', both('Multiply', brush, add('Constant', r=.05)), add('Constant', r=1))
    base = both('Multiply', add('VectorParameter', parameter_name='Color', default_value=U.LinearColor(.3, .3, .32, 1)), tone)
    rough = both('Add', both('Multiply', brush, add('Constant', r=.1)), add('ScalarParameter', parameter_name='Roughness', default_value=.4))
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    lib.connect_material_property(add('ScalarParameter', parameter_name='Metallic', default_value=.85), '', P.MP_METALLIC)
    lib.connect_material_property(rough, '', P.MP_ROUGHNESS)
    lib.connect_material_property(both('Multiply', base, add('ScalarParameter', parameter_name='Glow', default_value=0)), '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Metal')
