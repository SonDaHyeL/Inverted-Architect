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


# 비치거나 빛나는 재질과 물은 나나이트로 그리지 못해 예비 모델이 그대로 보인다.
SEE_THROUGH = ('SM_Ball', '_CaseBubble', '_JellyBell', '_CaseBowl', '_CaseRim', '_CaseGlass', '_CaseGlobe', '_Halo', '_CometTrail', 'Beam', 'SM_Water', 'Stream', '_CaseFall', '_SeaDome', '_SkyStars', '_SkyLines')

for name in import_all('Meshes/*.obj', '/Game/Meshes'):
    mesh = U.load_asset('/Game/Meshes/' + name)
    box = mesh.get_bounding_box()
    U.log('mesh %s %s %s' % (name, box.min, box.max))
    if name.startswith(('SM_Whale_Mother', 'SM_Whale_Sea', 'SM_Seasons_LandGround', 'SM_Seasons_LandStream', 'SM_House_LandGround', 'SM_House_LandRiver')):
        # 정점을 굽이치게 하거나 방보다 커서 나나이트를 쓰지 않는다.
        nanite = mesh.get_editor_property('nanite_settings')
        nanite.set_editor_property('enabled', False)
        mesh.set_editor_property('nanite_settings', nanite)
    elif not name.endswith(SEE_THROUGH):
        # 예비 모델은 빛 계산에만 쓰이므로 더 단순하게 해서 용량을 줄인다.
        nanite = mesh.get_editor_property('nanite_settings')
        nanite.set_editor_property('fallback_target', U.NaniteFallbackTarget.RELATIVE_ERROR)
        nanite.set_editor_property('fallback_relative_error', 3.0)
        mesh.set_editor_property('nanite_settings', nanite)
    U.EditorAssetLibrary.save_loaded_asset(mesh)

for name in import_all('Audio/*.wav', '/Game/Audio'):
    wave = U.load_asset('/Game/Audio/' + name)
    # 음악의 겹만 되풀이한다. 효과음까지 되풀이하면 한 번 난 소리가 그치지 않는다.
    once = name.startswith('S_UI_') or name.endswith(('_Chime', '_Bubble', '_Turn', '_Bias', '_Land', '_Lock', '_Note', '_Warp', '_Tunnel', '_Hatch', '_Caramel', '_Jelly'))
    wave.set_editor_property('looping', not once)
    if not once:
        # 아직 안 들리는 겹도 같은 자리에서 계속 돌아야 박자가 맞는다.
        wave.set_editor_property('virtualization_mode', U.VirtualizationMode.PLAY_WHEN_SILENT)
        wave.set_editor_property('loading_behavior', U.SoundWaveLoadingBehavior.FORCE_INLINE)
    U.EditorAssetLibrary.save_loaded_asset(wave)
    U.log('sound %s %.4f' % (name, wave.get_editor_property('duration')))

# 화면에 그대로 그리는 그림. 색이 뭉개지지 않게 압축하지 않는다.
for name in import_all('Textures/*.png', '/Game/Textures'):
    texture = U.load_asset('/Game/Textures/' + name)
    texture.set_editor_property('compression_settings', U.TextureCompressionSettings.TC_EDITOR_ICON)
    texture.set_editor_property('mip_gen_settings', U.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    texture.set_editor_property('lod_group', U.TextureGroup.TEXTUREGROUP_UI)
    texture.set_editor_property('never_stream', True)
    U.EditorAssetLibrary.save_loaded_asset(texture)
    U.log('texture %s %d x %d' % (name, texture.blueprint_get_size_x(), texture.blueprint_get_size_y()))

for name in import_all('Fonts/*.ttf', '/Game/Fonts'):
    font = U.load_asset('/Game/Fonts/' + name)
    font.set_editor_property('loading_policy', U.FontLoadingPolicy.INLINE)
    U.EditorAssetLibrary.save_loaded_asset(font)
    U.log('font ' + name)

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

# 천구의의 빛. 모두 빛을 더하기만 하고 Color로 밝기를 정한다. M_Glow는 공을 가운데가 밝은 빛 덩어리로, M_Halo는 납작한 원을 번지는 빛으로,
# M_Trail은 원점을 도는 관(SM_Globe_CometTrail, 84도)을 끝으로 갈수록 옅어지는 꼬리로 보이게 한다. M_Sky는 별하늘에 쓰고, 카메라 가까이 오면 사라진다.
LIGHTS = {
    'M_Sky': 'return saturate((Depth - 260.0) / 160.0);',
    'M_Glow': 'float F = saturate(dot(Normal, View)); return F * F * F;',
    'M_Halo': 'float F = saturate(1.0 - length(Position.xy) / 50.0); return F * F;',
    'M_Trail': 'float T = saturate(atan2(Position.y, Position.x) / 1.466); return pow(1.0 - T, 1.5) * pow(saturate(dot(Normal, View)), 1.5);',
}
for name, code in LIGHTS.items():
    if U.EditorAssetLibrary.does_asset_exist('/Game/Materials/' + name):
        continue
    m = tools.create_asset(name, '/Game/Materials', U.Material, U.MaterialFactoryNew())
    m.set_editor_property('blend_mode', U.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    sources = dict(Position='LocalPosition', Normal='PixelNormalWS', View='CameraVectorWS', Depth='PixelDepth')
    pins = []
    for pin_name in sources:
        pin = U.CustomInput()
        pin.set_editor_property('input_name', pin_name)
        pins.append(pin)
    shape = lib.create_material_expression(m, U.MaterialExpressionCustom, -400, 0)
    for key, value in dict(code=code, description=name, output_type=U.CustomMaterialOutputType.CMOT_FLOAT1, inputs=pins).items():
        shape.set_editor_property(key, value)
    color = lib.create_material_expression(m, U.MaterialExpressionVectorParameter, -400, 300)
    color.set_editor_property('parameter_name', 'Color')
    light = lib.create_material_expression(m, U.MaterialExpressionMultiply, -150, 0)
    links = [(lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -800, 0), shape, pin_name) for pin_name, kind in sources.items()]
    for a, b, pin_name in links + [(shape, light, 'A'), (color, light, 'B')]:
        if not lib.connect_material_expressions(a, '', b, pin_name):
            U.log_error('link failed %s -> %s.%s' % (a.get_name(), b.get_name(), pin_name))
    lib.connect_material_property(light, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made ' + name)

# 여러 핀을 받는 코드 하나로 이루어진 재질을 만든다. sources는 핀 이름별 (노드 종류, 속성)이고, 만든 코드 노드와 재질을 돌려준다.
NOISE = METAL[:METAL.index('float3 Grain')]


def make_coded(name, code, output, sources):
    m = tools.create_asset(name, '/Game/Materials', U.Material, U.MaterialFactoryNew())
    pins = []
    for pin_name in sources:
        pin = U.CustomInput()
        pin.set_editor_property('input_name', pin_name)
        pins.append(pin)
    shape = lib.create_material_expression(m, U.MaterialExpressionCustom, -500, 0)
    for key, value in dict(code=code, description=name, output_type=output, inputs=pins).items():
        shape.set_editor_property(key, value)
    for pin_name, (kind, values) in sources.items():
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -900, 0)
        for key, value in values.items():
            n.set_editor_property(key, value)
        if kind == 'VectorParameter':
            rgb = lib.create_material_expression(m, U.MaterialExpressionComponentMask, -700, 0)
            for key, value in dict(r=True, g=True, b=True, a=False).items():
                rgb.set_editor_property(key, value)
            lib.connect_material_expressions(n, '', rgb, '')
            n = rgb
        if not lib.connect_material_expressions(n, '', shape, pin_name):
            U.log_error('link failed %s.%s' % (name, pin_name))
    return m, shape


def mask(m, source, **channels):
    n = lib.create_material_expression(m, U.MaterialExpressionComponentMask, -250, 0)
    for key in 'rgba':
        n.set_editor_property(key, channels.get(key, False))
    lib.connect_material_expressions(source, '', n, '')
    return n


# 흐르는 물(SM_Water). U가 흐르는 방향, V가 폭이다. Along은 토막이 시작하는 거리, Span은 토막의 길이(칸)라서 무늬가 다음 토막으로 이어진다. Fill까지만 보인다.
WATER = NOISE + '''
float X = Along + UV.x * Span;
float A = Noise.At(float3(X * 1.6 - Time * 3.6, UV.y * 9.0, Time * 0.6));
float B = Noise.At(float3(X * 3.2 - Time * 6.5, UV.y * 26.0, 3.0 + Time));
float Side = abs(UV.y * 2.0 - 1.0);
float Edge = smoothstep(0.78, 1.0, Side + (A - 0.5) * 0.16);
float Streak = smoothstep(0.54, 0.8, A * 0.5 + B * 0.5);
float Seen = 1.0 - smoothstep(Fill - 0.14, Fill, UV.x + (B - 0.5) * 0.24 * step(Fill, 1.0));
float Front = step(Fill, 1.0) * smoothstep(Fill - 0.4, Fill, UV.x);
float Foam = saturate(Streak * 0.75 + Edge * 0.55 + Front * 0.6);
float3 Light = Color * (0.35 + 0.55 * A) + Foam * float3(0.5, 0.64, 0.66);
return float4(Light, saturate(0.26 + 0.12 * A + 0.42 * Foam) * Seen * Fade);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Water'):
    m, shape = make_coded('M_Water', WATER, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(
        UV=('TextureCoordinate', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.12, .62, .7, 1))),
        Along=('ScalarParameter', dict(parameter_name='Along', default_value=0)),
        Span=('ScalarParameter', dict(parameter_name='Span', default_value=1)),
        Fill=('ScalarParameter', dict(parameter_name='Fill', default_value=2)),
        Fade=('ScalarParameter', dict(parameter_name='Fade', default_value=1))))
    m.set_editor_property('blend_mode', U.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('used_with_spline_meshes', True)
    lib.connect_material_property(mask(m, shape, r=True, g=True, b=True), '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.connect_material_property(mask(m, shape, a=True), '', U.MaterialProperty.MP_OPACITY)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Water')

# 자연을 담은 큐브의 몸통. M_Metal과 똑같이 쓰는 돌이고, Moss를 0에서 1로 올리면 이끼가 번진다.
STONE = NOISE + '''
float3 P = (Position + 50.0 + Offset * 100.0) * 0.01;
float Spread = Noise.At(P * 1.7 + 3.0) * 0.55 + Noise.At(P * 5.0) * 0.28 + Noise.At(P * 15.0) * 0.17;
float Green = smoothstep(0.0, 0.1, Spread - lerp(0.78, 0.36, Moss)) * step(0.001, Moss);
float Tone = 1.0 + 0.55 * (Noise.At(P * 4.0) - 0.5) + 0.4 * (Noise.At(P * 24.0) - 0.5) + 0.3 * (Noise.At(P * 70.0) - 0.5);
float3 Leaf = MossColor * (0.45 + 1.1 * Noise.At(P * 60.0)) * (0.75 + 0.5 * Noise.At(P * 9.0));
return float4(lerp(Color * Tone, Leaf, Green), Green);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Stone'):
    m, shape = make_coded('M_Stone', STONE, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(
        Position=('LocalPosition', {}),
        Offset=('VectorParameter', dict(parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.3, .27, .22, 1))),
        MossColor=('VectorParameter', dict(parameter_name='MossColor', default_value=U.LinearColor(.07, .16, .03, 1))),
        Moss=('ScalarParameter', dict(parameter_name='Moss', default_value=0))))
    P = U.MaterialProperty
    base = mask(m, shape, r=True, g=True, b=True)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    for name, value, prop in (('Metallic', 0, P.MP_METALLIC), ('Roughness', .85, P.MP_ROUGHNESS), ('Glow', 0, None)):
        n = lib.create_material_expression(m, U.MaterialExpressionScalarParameter, -400, 400)
        n.set_editor_property('parameter_name', name)
        n.set_editor_property('default_value', value)
        if prop:
            lib.connect_material_property(n, '', prop)
        else:
            glow = lib.create_material_expression(m, U.MaterialExpressionMultiply, -150, 400)
            lib.connect_material_expressions(base, '', glow, 'A')
            lib.connect_material_expressions(n, '', glow, 'B')
            lib.connect_material_property(glow, '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Stone')

# 공기방울과 어항의 유리. 가장자리로 갈수록 짙고 무지갯빛이 흐르며, 가운데는 거의 비친다. Film은 무지갯빛의 세기이다.
BUBBLE = '''
float F = 1.0 - saturate(dot(Normal, View));
float Rim = F * F * F;
float3 Hue = 0.5 + 0.5 * cos(6.283 * (F * 1.5 + float3(0.0, 0.33, 0.67)) + Time * 0.7 + Normal.z * 2.5 + Normal.x * 1.5);
float Shine = pow(saturate(dot(Normal, normalize(float3(-0.35, -0.45, 0.8)))), 60.0) + 0.4 * pow(saturate(dot(Normal, normalize(float3(0.5, 0.4, -0.7)))), 30.0);
float3 Light = Color * lerp(float3(1, 1, 1), Hue * 1.7, Film) * (0.25 + 1.1 * Rim) + Shine;
return float4(Light, saturate(0.05 + 0.8 * Rim + 0.7 * Shine) * Fade);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Bubble'):
    m, shape = make_coded('M_Bubble', BUBBLE, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(
        Normal=('PixelNormalWS', {}), View=('CameraVectorWS', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.6, .95, 1, 1))),
        Film=('ScalarParameter', dict(parameter_name='Film', default_value=.5)),
        Fade=('ScalarParameter', dict(parameter_name='Fade', default_value=1))))
    m.set_editor_property('blend_mode', U.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    lib.connect_material_property(mask(m, shape, r=True, g=True, b=True), '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.connect_material_property(mask(m, shape, a=True), '', U.MaterialProperty.MP_OPACITY)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Bubble')

# 바닷속 큐브의 몸통. M_Stone과 똑같이 쓰는 젖은 바위이고, Moss를 올리면 초록 해조가 번진다. Nacre가 1이면 해조 대신 무지갯빛 자개가 드러나고, Vein이 1이면 밝은 결이 흐르는 대리석이 된다. 물결을 지난 햇빛이 월드 위쪽에서 어른거린다.
SEASTONE = NOISE + '''
float3 L = abs(Position) * 0.02;
float Edge = max(min(L.x, L.y), max(min(max(L.x, L.y), L.z), 0.0));
float3 P = (Position + 50.0 + Offset * 100.0) * 0.01;
float Ridge = 1.0 - abs(2.0 * Noise.At(P * 1.15 + 9.0) - 1.0);
float Crack = smoothstep(0.955, 0.985, Ridge) * smoothstep(0.38, 0.5, Noise.At(P * 0.9 + 21.0));
float Joint = smoothstep(0.93, 0.985, Edge);
float Worn = smoothstep(0.74, 0.88, Edge + 0.1 * (Noise.At(P * 7.0) - 0.5)) * (1.0 - Joint);
float Tone = 1.0 + 0.7 * (Noise.At(P * 2.2) - 0.5) + 0.22 * (Noise.At(P * 9.0) - 0.5) + 0.12 * (Noise.At(P * 40.0) - 0.5);
float3 Rock = Color * Tone * (1.0 + 0.28 * Worn) * (1.0 - 0.6 * Crack) * (1.0 - 0.55 * Joint);
float Spread = Noise.At(P * 1.9 + 3.0) * 0.66 + Noise.At(P * 6.0) * 0.26 + Noise.At(P * 18.0) * 0.08 + 0.1 * smoothstep(0.6, 1.0, Edge);
float Green = smoothstep(0.0, 0.05, Spread - lerp(0.7, 0.56, Moss)) * step(0.001, Moss);
float3 Leaf = MossColor * (0.6 + 0.8 * Noise.At(P * 26.0));
float Layer = Noise.At(P * 0.9 + 5.0) * 1.3 + 0.7 * dot(Normal, View);
// 대리석은 갈라지는 대신 밝은 결이 흐른다.
float3 Bent = P * 1.6 + 1.1 * Noise.At(P * 1.6 + 31.0);
float Flow = smoothstep(0.93, 1.0, 1.0 - abs(2.0 * Noise.At(Bent) - 1.0)) * Noise.At(P * 1.4 + 17.0);
float3 Marble = Color * (0.7 + 0.75 * Noise.At(P * 1.5 + 13.0)) + float3(0.12, 0.3, 0.27) * Flow;
Rock = lerp(Rock, Marble, Vein);
Leaf = lerp(Leaf, MossColor * (0.82 + 0.26 * cos(6.283 * (Layer + float3(0.0, 0.33, 0.67)))), Nacre);
Green = lerp(Green, 0.75 * smoothstep(0.0, 0.16, Spread - lerp(0.7, 0.56, Moss)) * step(0.001, Moss), Nacre);
float3 W = World * 0.055;
float2 Flat = W.xy + W.z * float2(0.55, -0.4);
float A = 1.0 - abs(2.0 * Noise.At(float3(Flat, Time * 0.3)) - 1.0);
float B = 1.0 - abs(2.0 * Noise.At(float3(Flat * 1.7 + 11.0, Time * 0.38 + 5.0)) - 1.0);
float Ripple = pow(saturate(A * 0.6 + B * 0.42), 6.0) * (0.25 + 0.75 * saturate(Normal.z * 0.7 + 0.45));
return float4(lerp(Rock, Leaf, Green), Ripple);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_SeaStone'):
    m, shape = make_coded('M_SeaStone', SEASTONE, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(
        Position=('LocalPosition', {}), World=('WorldPosition', {}), Normal=('PixelNormalWS', {}), View=('CameraVectorWS', {}), Time=('Time', {}),
        Nacre=('ScalarParameter', dict(parameter_name='Nacre', default_value=0)),
        Vein=('ScalarParameter', dict(parameter_name='Vein', default_value=0)),
        Offset=('VectorParameter', dict(parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.1, .14, .16, 1))),
        MossColor=('VectorParameter', dict(parameter_name='MossColor', default_value=U.LinearColor(.1, .2, .035, 1))),
        Moss=('ScalarParameter', dict(parameter_name='Moss', default_value=0))))
    P = U.MaterialProperty

    def sea(kind, **values):
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -250, 500)
        for key, value in values.items():
            n.set_editor_property(key, value)
        return n

    def pair_up(kind, a, b):
        n = sea(kind)
        lib.connect_material_expressions(a, '', n, 'A')
        lib.connect_material_expressions(b, '', n, 'B')
        return n

    base = mask(m, shape, r=True, g=True, b=True)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    lib.connect_material_property(sea('ScalarParameter', parameter_name='Metallic', default_value=0), '', P.MP_METALLIC)
    lib.connect_material_property(sea('ScalarParameter', parameter_name='Roughness', default_value=.6), '', P.MP_ROUGHNESS)
    glow = pair_up('Multiply', base, sea('ScalarParameter', parameter_name='Glow', default_value=0))
    light = pair_up('Multiply', mask(m, shape, a=True), sea('Constant3Vector', constant=U.LinearColor(.035, .13, .14, 1)))
    lib.connect_material_property(pair_up('Add', glow, light), '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_SeaStone')

# 자개와 진주. M_Surface처럼 쓰고, 보는 각도와 자리에 따라 분홍, 초록, 보랏빛이 옅게 어른거린다.
NACRE = NOISE + '''
float Face = saturate(dot(Normal, View));
float Layer = Noise.At(Position * 0.018 + 4.0) * 1.5 + Noise.At(Position * 0.05) * 0.35 + 1.1 * Face;
float3 Hue = 0.5 + 0.5 * cos(6.283 * (Layer + float3(0.0, 0.33, 0.67)));
float Rim = pow(1.0 - Face, 3.0);
return lerp(Color, Color * (0.5 + 0.9 * Hue), 0.4) + Hue * Rim * 0.12;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Nacre'):
    m, shape = make_coded('M_Nacre', NACRE, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Normal=('PixelNormalWS', {}), View=('CameraVectorWS', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.9, .84, .82, 1)))))
    P = U.MaterialProperty
    lib.connect_material_property(shape, '', P.MP_BASE_COLOR)
    for name, value, prop in (('Metallic', 0, P.MP_METALLIC), ('Roughness', .18, P.MP_ROUGHNESS), ('Glow', .05, None)):
        n = lib.create_material_expression(m, U.MaterialExpressionScalarParameter, -400, 400)
        n.set_editor_property('parameter_name', name)
        n.set_editor_property('default_value', value)
        if prop:
            lib.connect_material_property(n, '', prop)
        else:
            glow = lib.create_material_expression(m, U.MaterialExpressionMultiply, -150, 400)
            lib.connect_material_expressions(shape, '', glow, 'A')
            lib.connect_material_expressions(n, '', glow, 'B')
            lib.connect_material_property(glow, '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Nacre')

# 점점이 박힌 둥근 별. Sky.Star(자리, 별이 나오는 비율, 반지름)은 한 변이 1인 칸마다 많아야 하나를 찍는다.
STARS = '''
struct FSky
{
    float3 Hash(float3 C) { C = frac(C * float3(0.1031, 0.1030, 0.0973)); C += dot(C, C.yxz + 33.33); return frac((C.xxy + C.yxx) * C.zyx); }
    float Star(float3 P, float Share, float Size, float Time)
    {
        float3 C = floor(P), H = Hash(C), J = Hash(C + 57.0);
        float R = Size * (0.45 + 0.55 * J.z);
        float D = length(frac(P) - lerp(float3(R, R, R), 1.0 - float3(R, R, R), H));
        return step(J.x, Share) * (smoothstep(R, 0.0, D) + smoothstep(R * 0.45, R * 0.3, D)) * (0.75 + 0.25 * sin(Time * (0.8 + J.y) + J.y * 40.0));
    }
} Sky;
'''

# 웜홀 큐브의 몸통. M_Metal처럼 쓰는 검은 돌이고, 속에 성운과 별이 비친다.
COSMOS = NOISE + STARS + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 P = (Position + 50.0 + Offset * 100.0) * 0.01 + 7.0;
float A = FBM(P * 1.3), B = FBM(P * 1.9 + 21.0);
float3 Cloud = lerp(float3(0.05, 0.02, 0.2), float3(0.34, 0.05, 0.3), smoothstep(0.42, 0.64, B)) * smoothstep(0.44, 0.7, A);
float Star = Sky.Star(P * 3.1, 0.55, 0.17, Time) + 0.6 * Sky.Star(P * 6.3 + 40.0, 0.4, 0.17, Time);
return Color * (0.7 + 0.6 * A) * 0.25 + Cloud * 0.32 + Star * float3(0.6, 0.62, 0.8);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Cosmos'):
    m, shape = make_coded('M_Cosmos', COSMOS, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Time=('Time', {}),
        Offset=('VectorParameter', dict(parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.05, .04, .16, 1)))))
    P = U.MaterialProperty
    lib.connect_material_property(shape, '', P.MP_BASE_COLOR)
    lib.connect_material_property(shape, '', P.MP_EMISSIVE_COLOR)
    for name, value, prop in (('Metallic', .2, P.MP_METALLIC), ('Roughness', .25, P.MP_ROUGHNESS)):
        n = lib.create_material_expression(m, U.MaterialExpressionScalarParameter, -400, 400)
        n.set_editor_property('parameter_name', name)
        n.set_editor_property('default_value', value)
        lib.connect_material_property(n, '', prop)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Cosmos')

# 컵케이크 큐브의 스펀지. 잔구멍이 숭숭하고 칸의 모서리는 더 노릇하다. 마시멜로는 흰빛과 색이 번갈아 휘감긴다.
SPONGE = NOISE + '''
float3 P = Position + 50.0 + Offset * 100.0;
float3 A = abs(Position);
float Edge = max(max(min(A.x, A.y), min(A.y, A.z)), min(A.x, A.z));
float Pore = smoothstep(0.66, 0.84, Noise.At(P * 0.3)) * 0.55 + smoothstep(0.66, 0.84, Noise.At(P * 0.62 + 9.0)) * 0.45;
float Tone = 0.84 + 0.32 * Noise.At(P * 0.045);
return Color * Tone * lerp(float3(1, 1, 1), float3(0.74, 0.58, 0.44), Pore) * lerp(float3(1, 1, 1), float3(0.8, 0.62, 0.45), smoothstep(39.0, 49.0, Edge));
'''
MARSHMALLOW = NOISE + '''
float Wave = Noise.At(Position * float3(0.017, 0.022, 0.026) + 3.3 + 0.35 * Noise.At(Position * 0.05));
return lerp(Color, float3(0.88, 0.8, 0.76), smoothstep(0.4, 0.47, Wave));
'''
# 딸기 쇼트케이크: 스펀지 사이에 생크림과 딸기 조각이 보이고, 윗면은 크림이다. 딸기는 무섭지 않게 옅은 분홍으로 칠한다.
SHORTCAKE = NOISE + '''
float3 P = Position + 50.0 + Offset * 100.0;
float Pore = smoothstep(0.66, 0.84, Noise.At(P * 0.3)) * 0.55 + smoothstep(0.66, 0.84, Noise.At(P * 0.62 + 9.0)) * 0.45;
float3 Cake = Color * (0.86 + 0.28 * Noise.At(P * 0.045)) * lerp(float3(1, 1, 1), float3(0.78, 0.62, 0.46), Pore);
float Along = abs(Position.x) > abs(Position.y) ? Position.y : Position.x;
float Middle = abs(Position.z + 2.0 * sin(Along * 0.12 + Offset.x * 5.0));
float3 Cream = float3(0.9, 0.83, 0.72) * (0.94 + 0.1 * Noise.At(P * 0.09));
float Slice = pow(abs(Along) / 15.0, 1.6) + pow(Middle / 7.5, 1.6);
Cream = lerp(Cream, lerp(float3(0.95, 0.5, 0.5), float3(0.88, 0.2, 0.25), smoothstep(0.1, 0.75, Slice)), smoothstep(1.08, 0.96, Slice));
float Side = step(max(abs(Position.x), abs(Position.y)), 49.2) * step(49.2, abs(Position.z));
return lerp(lerp(Cream, Cake, smoothstep(11.0, 12.4, Middle)), float3(0.9, 0.83, 0.72), max(Side, smoothstep(41.0, 42.5, Position.z + 2.0 * sin(Along * 0.2))) * step(0.0, Position.z));
'''
# 아이스크림 샌드위치: 두 장의 과자 사이에 바닐라 크림이 있다.
SANDWICH = NOISE + '''
float Cookie = smoothstep(19.0, 20.0, abs(Position.z));
float Grain = Noise.At(Position * 0.16) * 0.6 + Noise.At(Position * 0.4) * 0.4;
return lerp(float3(0.92, 0.85, 0.74) * (0.94 + 0.1 * Grain), Color * (0.78 + 0.45 * Grain), Cookie);
'''
# 브라우니: 위에서 캐러멜이 흘러내린다.
BROWNIE = NOISE + '''
float Along = abs(Position.x) > abs(Position.y) ? Position.y : Position.x;
float Grain = Noise.At(Position * 0.13) * 0.6 + Noise.At(Position * 0.34) * 0.4;
float Drip = Position.z - 24.0 + 11.0 * sin(Along * 0.13 + 1.0) + 5.0 * sin(Along * 0.27);
return lerp(Color * (0.55 + 0.95 * Grain), float3(0.42, 0.13, 0.018), smoothstep(-1.0, 1.0, Drip));
'''
# 설탕을 묻힌 것: 하얀 알갱이가 촘촘히 반짝인다.
SUGAR = NOISE + '''
float Grain = smoothstep(0.6, 0.78, Noise.At(Position * 0.85)) * 0.6 + smoothstep(0.66, 0.8, Noise.At(Position * 1.7 + 7.0)) * 0.5;
return lerp(Color * (0.85 + 0.3 * Noise.At(Position * 0.06)), float3(0.95, 0.93, 0.92), saturate(Grain) * 0.62);
'''
for title, code, sources in (
    ('M_Shortcake', SHORTCAKE, dict(Position=('LocalPosition', {}), Offset=('VectorParameter', dict(parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))))),
    ('M_Sandwich', SANDWICH, dict(Position=('LocalPosition', {}))),
    ('M_Brownie', BROWNIE, dict(Position=('LocalPosition', {}))),
    ('M_Sugar', SUGAR, dict(Position=('LocalPosition', {}))),
    ('M_Sponge', SPONGE, dict(Position=('LocalPosition', {}), Offset=('VectorParameter', dict(parameter_name='Offset', default_value=U.LinearColor(0, 0, 0, 0))))),
    ('M_Marshmallow', MARSHMALLOW, dict(Position=('LocalPosition', {})))):
    if U.EditorAssetLibrary.does_asset_exist('/Game/Materials/' + title):
        continue
    sources['Color'] = ('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(.7, .4, .15, 1)))
    m, shape = make_coded(title, code, U.CustomMaterialOutputType.CMOT_FLOAT3, sources)
    P = U.MaterialProperty
    lib.connect_material_property(shape, '', P.MP_BASE_COLOR)
    for name, value, prop in (('Metallic', 0, P.MP_METALLIC), ('Roughness', .8, P.MP_ROUGHNESS), ('Glow', .03, None)):
        n = lib.create_material_expression(m, U.MaterialExpressionScalarParameter, -400, 400)
        n.set_editor_property('parameter_name', name)
        n.set_editor_property('default_value', value)
        if prop:
            lib.connect_material_property(n, '', prop)
        else:
            glow = lib.create_material_expression(m, U.MaterialExpressionMultiply, -150, 400)
            lib.connect_material_expressions(shape, '', glow, 'A')
            lib.connect_material_expressions(n, '', glow, 'B')
            lib.connect_material_property(glow, '', P.MP_EMISSIVE_COLOR)
    m.set_editor_property('used_with_nanite', True)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made ' + title)

# 웜홀 큐브의 마지막에 방을 채우는 다른 은하. 안쪽을 보는 공(SM_Whale_SeaDome)에 쓰고 스스로 빛난다. 모델의 뒤쪽(-X)이 화면의 가운데이고, 나선 은하는 왼쪽에 뜬다.
GALAXY = NOISE + STARS + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 D = normalize(Position);
float3 Q = float3(dot(D, float3(0.72, 0.51, -0.47)), dot(D, float3(-0.64, 0.75, -0.17)), dot(D, float3(0.27, 0.42, 0.87))) * 2.4 + float3(31.3, 17.7, 23.1);
float Bend = FBM(Q * 0.8 + 11.0);
float Cloud = FBM(Q + Bend * 1.8), Fine = FBM(Q * 2.6 + Bend * 2.5 + 5.0);
float3 C = lerp(float3(0.006, 0.005, 0.03), float3(0.025, 0.012, 0.085), smoothstep(-0.8, 0.8, D.z));
C += lerp(float3(0.16, 0.03, 0.3), float3(0.5, 0.09, 0.26), smoothstep(0.42, 0.62, Bend)) * pow(smoothstep(0.42, 0.74, Cloud), 1.4) * (0.35 + 1.1 * Fine);
C += float3(0.02, 0.17, 0.26) * pow(smoothstep(0.44, 0.74, FBM(Q * 1.2 + 60.0)), 1.5) * (0.4 + Fine);
C *= 1.0 - 0.6 * smoothstep(0.52, 0.68, FBM(Q * 1.7 + 90.0));
C += float3(0.9, 0.92, 1.0) * (1.6 * Sky.Star(D * 17.0 + 100.0, 0.35, 0.13, Time) + 0.9 * Sky.Star(D * 37.0 + 200.0, 0.4, 0.14, Time) + 0.5 * Sky.Star(D * 70.0 + 300.0, 0.4, 0.16, Time));
float3 G = normalize(float3(-1.0, 0.62, 0.1));
float3 S = normalize(cross(G, float3(0.0, 0.0, 1.0))), T = cross(S, G);
float2 E = float2(dot(D, S), dot(D, T)) / max(dot(D, G), 0.02);
E = float2(E.x * 0.88 + E.y * 0.47, E.y * 0.88 - E.x * 0.47) / float2(0.4, 0.21);
float R = length(E) + 0.0001, A = atan2(E.y, E.x);
float Arm = pow(0.5 + 0.5 * cos(2.0 * A + 5.2 * log(R + 0.08) - Time * 0.12), 1.6);
float Dust = 0.55 + 0.9 * Noise.At(float3(E * 7.0, 2.0));
float3 Tint = lerp(float3(1.0, 0.5, 0.62), float3(0.34, 0.34, 1.0), smoothstep(0.15, 0.85, R));
float Front = step(0.0, dot(D, G));
C += Front * Tint * Arm * Dust * exp(-R * R * 2.6) * smoothstep(0.02, 0.2, R) * 0.7;
C += Front * float3(1.0, 0.8, 0.62) * (1.0 * exp(-R * R * 42.0) + 0.16 * exp(-R * 4.6));
return C * Color;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Galaxy'):
    m, shape = make_coded('M_Galaxy', GALAXY, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(1, 1, 1, 1)))))
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    lib.connect_material_property(shape, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Galaxy')

# 고래 큐브의 마지막에 방을 채우는 바다. 안쪽을 보는 공(SM_Whale_SeaDome)에 쓰고 스스로 빛난다. 위는 물결이 어른거리는 수면이고 아래로 갈수록 깊다.
SEA = NOISE + '''
float3 D = normalize(Position);
float H = D.z;
float3 C = lerp(float3(0.002, 0.018, 0.06), float3(0.006, 0.1, 0.2), smoothstep(-0.9, 0.05, H));
C = lerp(C, float3(0.025, 0.3, 0.42), smoothstep(0.0, 0.62, H));
C = lerp(C, float3(0.3, 0.75, 0.8), smoothstep(0.5, 1.0, H) * 0.75);
float2 Q = D.xy / max(H, 0.12) * 1.6;
float A = 1.0 - abs(2.0 * Noise.At(float3(Q * 1.6, Time * 0.35)) - 1.0);
float B = 1.0 - abs(2.0 * Noise.At(float3(Q * 2.7 + 11.0, Time * 0.45 + 5.0)) - 1.0);
C += pow(saturate(A * 0.6 + B * 0.42), 6.0) * float3(0.35, 0.7, 0.7) * smoothstep(0.25, 0.75, H);
C += float3(0.6, 0.85, 0.8) * pow(saturate(dot(D, normalize(float3(-0.5, 0.28, 0.82)))), 22.0) * 0.5;
return C * Color;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Sea'):
    m, shape = make_coded('M_Sea', SEA, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(1, 1, 1, 1)))))
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    lib.connect_material_property(shape, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Sea')

# 고래의 살갗. Side는 0 몸통, 1 지느러미의 윗면, 2 아랫면, 3 눈과 입선이고, 4는 바닥의 모래이다. Swim(라디안)과 Flap으로 몸과 가슴지느러미를 굽이치게 하고, Turn은 도는 쪽으로 휜 정도이다.
WHALE = NOISE + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 P = Position + 300.0;
float A = FBM(P * 0.13), B = FBM(P * float3(0.35, 0.5, 0.5) + 9.0);
float3 Back = lerp(float3(0.02, 0.042, 0.066), float3(0.062, 0.115, 0.17), A);
Back = lerp(Back, float3(0.15, 0.21, 0.26), smoothstep(0.56, 0.86, B) * 0.42 * smoothstep(0.42, 0.62, FBM(P * 0.05 + 40.0)));
Back += float3(0.028, 0.04, 0.05) * smoothstep(0.012, 0.0, abs(FBM(P * float3(0.05, 0.21, 0.17) + 3.0) - 0.47)) * smoothstep(0.5, 0.6, FBM(P * 0.06 + 20.0));
float3 Pale = lerp(float3(0.36, 0.41, 0.43), float3(0.66, 0.68, 0.66), A);
Pale = lerp(Pale, Back, smoothstep(0.5, 0.78, B) * 0.45);
float Up = Position.z + FBM(P * float3(0.07, 0.1, 0.1)) * 9.0 - 4.5 - Position.x * 0.03;
float Belly = (1.0 - smoothstep(-9.5, -3.0, Up)) * smoothstep(-34.0, 2.0, Position.x) * (1.0 - smoothstep(13.5, 17.0, abs(Position.y)));
float3 Under = lerp(float3(0.5, 0.55, 0.56), float3(0.03, 0.055, 0.08), smoothstep(0.5, 0.62, FBM(P * 0.3 + 5.0)) * 0.75 + 0.1 * FBM(P * 0.16));
float3 Skin = Side < 0.5 ? lerp(Back, Pale, Belly) : Side < 1.5 ? Back : Side < 2.5 ? Under : float3(0.004, 0.005, 0.007);
float Far = 0.0;
if (Side > 3.5)
{
    Skin = float3(0.2, 0.2, 0.15) * (0.75 + 0.5 * FBM(P * 0.03));
    Far = smoothstep(230.0, 610.0, length(Position.xy));
    Skin = lerp(Skin, float3(0.004, 0.085, 0.17), Far);
}
float2 Flat = World.xy * 0.034 + World.z * float2(0.02, -0.014);
float R1 = 1.0 - abs(2.0 * Noise.At(float3(Flat, Time * 0.3)) - 1.0);
float R2 = 1.0 - abs(2.0 * Noise.At(float3(Flat * 1.7 + 11.0, Time * 0.38 + 5.0)) - 1.0);
return float4(Skin, lerp(pow(saturate(R1 * 0.6 + R2 * 0.42), 6.0) * smoothstep(-0.25, 0.75, Normal.z), 1.0, Far));
'''
WHALE_SWIM = '''
float Back = saturate((24.0 - Position.x) / 104.0);
float Fin = smoothstep(13.4, 17.0, abs(Position.y)) * step(-12.0, Position.x);
float Z = (1.4 + 13.0 * Back * Back) * sin(Swim + Position.x * 0.03) - 1.4 * sin(Swim) + Fin * (abs(Position.y) - 13.4) * 0.5 * Flap;
return float3(0, Turn * Position.x * Position.x * 0.0021, Z * saturate(Turn));
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_Whale'):
    # 헤엄은 정점에서만 셈하므로 무늬가 몸에 붙어 있도록 굽이치기 전의 자리를 쓴다.
    still = dict(included_offsets=U.PositionIncludedOffsets.EXCLUDE_OFFSETS)
    m, shape = make_coded('M_Whale', WHALE, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(
        Position=('LocalPosition', still), World=('WorldPosition', {}), Normal=('PixelNormalWS', {}), Time=('Time', {}),
        Side=('ScalarParameter', dict(parameter_name='Side', default_value=0))))

    def whale(kind, **values):
        n = lib.create_material_expression(m, getattr(U, 'MaterialExpression' + kind), -250, 700)
        for key, value in values.items():
            n.set_editor_property(key, value)
        return n

    pins = []
    sources = dict(Position=whale('LocalPosition', **still), Swim=whale('ScalarParameter', parameter_name='Swim'), Flap=whale('ScalarParameter', parameter_name='Flap'), Turn=whale('ScalarParameter', parameter_name='Turn'))
    for pin_name in sources:
        pin = U.CustomInput()
        pin.set_editor_property('input_name', pin_name)
        pins.append(pin)
    bend = whale('Custom', code=WHALE_SWIM, description='Swim', output_type=U.CustomMaterialOutputType.CMOT_FLOAT3, inputs=pins)
    for pin_name, source in sources.items():
        if not lib.connect_material_expressions(source, '', bend, pin_name):
            U.log_error('link failed M_Whale.' + pin_name)
    turned = whale('Transform', transform_source_type=U.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL, transform_type=U.MaterialVectorCoordTransform.TRANSFORM_WORLD)
    lib.connect_material_expressions(bend, '', turned, '')
    P = U.MaterialProperty
    lib.connect_material_property(turned, '', P.MP_WORLD_POSITION_OFFSET)
    base = mask(m, shape, r=True, g=True, b=True)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    lib.connect_material_property(whale('Constant', r=.42), '', P.MP_ROUGHNESS)
    lit = whale('Multiply')
    lib.connect_material_expressions(mask(m, shape, a=True), '', lit, 'A')
    tint = whale('Add')
    lib.connect_material_expressions(base, '', tint, 'A')
    lib.connect_material_expressions(whale('Constant3Vector', constant=U.LinearColor(.02, .035, .04, 1)), '', tint, 'B')
    lib.connect_material_expressions(tint, '', lit, 'B')
    lib.connect_material_property(lit, '', P.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_Whale')

# 사계절 큐브의 마지막에 방을 채우는 하늘과 땅. 화면의 왼쪽부터 봄, 여름, 가을, 겨울이 26도마다 이어지고 카메라 뒤에서 겨울과 봄이 만난다. 모델의 뒤쪽(-X)이 화면의 가운데이다.
SEASON_SKY = NOISE + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 D = normalize(Position);
float H = D.z;
float A = degrees(atan2(-D.y, -D.x)) + (FBM(D * 2.2 + 5.0) - 0.5) * 14.0;
float Summer = smoothstep(-33.0, -19.0, A), Autumn = smoothstep(-8.0, 8.0, A), Winter = smoothstep(19.0, 33.0, A);
float3 Low = lerp(lerp(lerp(float3(0.92, 0.5, 0.58), float3(0.6, 0.84, 0.86), Summer), float3(0.98, 0.52, 0.16), Autumn), float3(0.36, 0.5, 0.78), Winter);
float3 High = lerp(lerp(lerp(float3(0.42, 0.5, 0.86), float3(0.07, 0.32, 0.78), Summer), float3(0.55, 0.24, 0.16), Autumn), float3(0.015, 0.035, 0.14), Winter);
float3 C = lerp(Low, High, pow(saturate(H * 1.5 + 0.04), 0.7));
float3 Q = float3(D.xy / (max(H, 0.0) + 0.32) * 2.1 + float2(Time * 0.006, Time * 0.01), 3.0);
float Cloud = smoothstep(0.5, 0.68, FBM(Q)) * smoothstep(-0.02, 0.14, H) * (1.0 - 0.8 * Winter);
C = lerp(C, lerp(float3(1.0, 0.94, 0.93), float3(1.0, 0.8, 0.6), Autumn), Cloud * 0.78);
C += float3(1.0, 0.72, 0.36) * pow(saturate(dot(D, normalize(float3(-0.96, -0.12, 0.2)))), 26.0) * 0.55;
float Star = smoothstep(0.8, 0.86, Noise.At(D * 95.0)) * smoothstep(0.15, 0.4, H);
C += Star * Winter * 0.9;
for (int I = 0; I < 2; ++I)
{
    float Foot = 0.27 + 0.17 * I + 0.075 * sin(A * 0.085 + Time * 0.16 + I * 2.0) + 0.05 * sin(A * 0.19 - Time * 0.11);
    float V = H - Foot;
    float Ray = 0.45 + 0.8 * Noise.At(float3(A * 0.42 + I * 9.0, Time * 0.22, 1.0)) * Noise.At(float3(A * 1.3, Time * 0.3, 7.0)) * 1.6;
    C += lerp(float3(0.1, 0.95, 0.5), float3(0.5, 0.2, 0.9), saturate(V * 4.2)) * smoothstep(0.0, 0.035, V) * exp(-max(V, 0.0) * 8.0) * Ray * Winter * smoothstep(125.0, 95.0, A) * (0.85 - 0.3 * I);
}
return C * Color;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_SeasonSky'):
    m, shape = make_coded('M_SeasonSky', SEASON_SKY, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(1, 1, 1, 1)))))
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    lib.connect_material_property(shape, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_SeasonSky')

SEASON_LAND = NOISE + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 P = Position + 700.0;
float R = length(Position.xy);
float2 Bent = Position.xy + (float2(FBM(P * 0.016), FBM(P * 0.016 + 31.0)) - 0.5) * (60.0 + R * 0.2);
float A = degrees(atan2(-Bent.y, -Bent.x));
float Summer = smoothstep(-29.0, -23.0, A), Autumn = smoothstep(-3.0, 3.0, A);
float Winter = lerp(smoothstep(23.0, 28.0, A), 0.5, smoothstep(174.0, 180.0, abs(A)));
float Broad = FBM(P * 0.021), Fine = FBM(P * 0.11 + 9.0);
float3 Spring = lerp(float3(0.17, 0.36, 0.06), float3(0.33, 0.5, 0.11), Broad);
Spring = lerp(Spring, float3(0.85, 0.42, 0.5), smoothstep(0.55, 0.63, Fine) * smoothstep(0.42, 0.62, FBM(P * 0.03 + 17.0)) * 0.85);
float3 Green = lerp(float3(0.05, 0.22, 0.02), float3(0.16, 0.4, 0.04), Broad);
float3 Fall = lerp(float3(0.36, 0.15, 0.025), float3(0.62, 0.32, 0.05), Broad);
Fall = lerp(Fall, float3(0.55, 0.07, 0.015), smoothstep(0.54, 0.62, Fine) * 0.8);
float3 Snow = lerp(float3(0.42, 0.55, 0.78), float3(0.72, 0.8, 0.9), Broad);
float3 C = lerp(lerp(lerp(Spring, Green, Summer), Fall, Autumn), Snow, Winter);
float3 Haze = lerp(lerp(lerp(float3(0.75, 0.46, 0.55), float3(0.3, 0.55, 0.5), Summer), float3(0.85, 0.45, 0.17), Autumn), float3(0.45, 0.58, 0.82), Winter);
float Far = smoothstep(300.0, 640.0, R);
return float4(lerp(C, Haze, Far * 0.6), 0.22 + 0.4 * Far);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_SeasonLand'):
    m, shape = make_coded('M_SeasonLand', SEASON_LAND, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(Position=('LocalPosition', {})))
    P = U.MaterialProperty
    base = mask(m, shape, r=True, g=True, b=True)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    rough = lib.create_material_expression(m, U.MaterialExpressionConstant, -250, 300)
    rough.set_editor_property('r', .85)
    lib.connect_material_property(rough, '', P.MP_ROUGHNESS)
    lit = lib.create_material_expression(m, U.MaterialExpressionMultiply, -100, 400)
    lib.connect_material_expressions(base, '', lit, 'A')
    lib.connect_material_expressions(mask(m, shape, a=True), '', lit, 'B')
    lib.connect_material_property(lit, '', P.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_SeasonLand')

# 과자 집 큐브의 마지막에 방을 채우는 과자 나라. 화면의 가운데는 모델의 뒤쪽(-X)이고, 언덕의 자리는 Tools/make_house_meshes.js와 같다. 가져올 때 y가 뒤집힌다.
CANDY_SKY = NOISE + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 D = normalize(Position);
float H = D.z;
float Sun = saturate(dot(D, normalize(float3(-0.85, -0.5, 0.1))));
float3 C = lerp(lerp(float3(1.0, 0.56, 0.36), float3(0.92, 0.36, 0.5), smoothstep(0.02, 0.3, H)), float3(0.34, 0.3, 0.78), smoothstep(0.16, 0.75, H));
C += float3(0.5, 0.32, 0.1) * pow(Sun, 5.0) * 0.7;
float3 Q = float3(D.xy / (max(H, 0.0) + 0.4) * 1.9 + float2(Time * 0.005, Time * 0.008), 3.0);
float Cloud = smoothstep(0.5, 0.66, FBM(Q)) * smoothstep(0.02, 0.2, H);
return lerp(C, float3(1.0, 0.86, 0.88), Cloud * 0.6) * Color;
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_CandySky'):
    m, shape = make_coded('M_CandySky', CANDY_SKY, U.CustomMaterialOutputType.CMOT_FLOAT3, dict(
        Position=('LocalPosition', {}), Time=('Time', {}),
        Color=('VectorParameter', dict(parameter_name='Color', default_value=U.LinearColor(1, 1, 1, 1)))))
    m.set_editor_property('shading_model', U.MaterialShadingModel.MSM_UNLIT)
    lib.connect_material_property(shape, '', U.MaterialProperty.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_CandySky')

CANDY_LAND = NOISE + '''
#define FBM(P) (Noise.At(P) * 0.5 + Noise.At((P) * 2.1) * 0.27 + Noise.At((P) * 4.3) * 0.15 + Noise.At((P) * 8.7) * 0.08)
float3 P = Position + 700.0;
float R = length(Position.xy);
float4 Hills[6] = {float4(-470, 330, 150, 1), float4(-540, -430, 170, 1), float4(-560, 90, 160, 0), float4(-330, -90, 85, 0), float4(-300, 230, 95, 1), float4(-590, -170, 120, 1)};
float Pink = 0.0, Top = 0.0;
for (int I = 0; I < 6; ++I)
{
    float2 Off = Position.xy - Hills[I].xy;
    float E = exp(-dot(Off, Off) / (Hills[I].z * Hills[I].z));
    Pink += E * Hills[I].w;
    Top = max(Top, E);
}
float Wave = FBM(P * 0.012), Fine = FBM(P * 0.09);
float Swirl = smoothstep(0.35, 0.65, 0.5 + 0.5 * sin(Position.z * 0.24 + Wave * 26.0));
float3 Mint = lerp(float3(0.16, 0.56, 0.36), float3(0.32, 0.7, 0.5), Swirl * 0.55 + 0.3 * Fine);
float3 Rose = lerp(float3(0.82, 0.2, 0.32), float3(0.92, 0.45, 0.52), Swirl);
float3 C = lerp(Mint, Rose, smoothstep(0.24, 0.32, Pink + (Wave - 0.5) * 0.2));
C = lerp(C, float3(0.96, 0.9, 0.88), smoothstep(0.79, 0.81, Top + 0.09 * sin(atan2(Position.y, Position.x) * 60.0) * Fine));
C = lerp(C, float3(0.95, 0.92, 0.93), smoothstep(150.0, 132.0, R + (Wave - 0.5) * 60.0));
C = lerp(C, float3(0.3, 0.13, 0.05), smoothstep(-77.0, -79.0, Position.z + Fine * 2.0) * step(R, 520.0));
float Far = smoothstep(280.0, 640.0, R);
return float4(lerp(C, float3(0.95, 0.52, 0.5), Far * 0.4), 0.12 + 0.22 * Far);
'''
if not U.EditorAssetLibrary.does_asset_exist('/Game/Materials/M_CandyLand'):
    m, shape = make_coded('M_CandyLand', CANDY_LAND, U.CustomMaterialOutputType.CMOT_FLOAT4, dict(Position=('LocalPosition', {})))
    P = U.MaterialProperty
    base = mask(m, shape, r=True, g=True, b=True)
    lib.connect_material_property(base, '', P.MP_BASE_COLOR)
    rough = lib.create_material_expression(m, U.MaterialExpressionConstant, -250, 300)
    rough.set_editor_property('r', .7)
    lib.connect_material_property(rough, '', P.MP_ROUGHNESS)
    lit = lib.create_material_expression(m, U.MaterialExpressionMultiply, -100, 400)
    lib.connect_material_expressions(base, '', lit, 'A')
    lib.connect_material_expressions(mask(m, shape, a=True), '', lit, 'B')
    lib.connect_material_property(lit, '', P.MP_EMISSIVE_COLOR)
    lib.recompile_material(m)
    U.EditorAssetLibrary.save_loaded_asset(m)
    U.log('made M_CandyLand')
