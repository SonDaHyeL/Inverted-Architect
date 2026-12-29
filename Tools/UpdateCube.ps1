# 큐브 하나의 음악과 모델을 다시 만들어 가져온다: Tools\UpdateCube.ps1 Box
# Common은 여러 큐브가 함께 쓰는 모델과 소리이다.
# 실행하기 전에 언리얼 에디터를 닫는다.
param(
	[Parameter(Mandatory)][ValidateSet("Clock", "Box", "Bird", "Train", "Lighthouse", "Globe", "Garden", "Watermill", "Pond", "Tree", "Island", "Seasons", "Reef", "Pearl", "Wreck", "Sub", "Temple", "Whale", "Rocket", "Saucer", "Rover", "Robot", "Station", "Wormhole", "Cupcake", "Gumball", "Chocolate", "Icecream", "Fountain", "House", "Common")][string]$Cube,
	[string]$Engine = "C:\Program Files\Epic Games\UE_5.9\Engine"
)
$ErrorActionPreference = "Stop"
$Root = (Split-Path $PSScriptRoot).Replace("\", "/")
$Out = "$Root/Saved/$Cube"
$Name = $Cube.ToLower()

if (Test-Path "$PSScriptRoot/make_${Name}_music.js") {
	node "$PSScriptRoot/make_${Name}_music.js" "$Out/Audio"
	if ($LASTEXITCODE -ne 0) { throw "음악을 만들지 못했습니다" }
}
node "$PSScriptRoot/make_${Name}_meshes.js" "$Out/Meshes"
if ($LASTEXITCODE -ne 0) { throw "모델을 만들지 못했습니다" }

& "$Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$Root/InvertedArchitect.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript `
	"-script=$Root/Tools/import_cube_assets.py $Out" -unattended -AllowCommandletRendering "-log=ImportCube.log" | Out-Null
if ($LASTEXITCODE -ne 0) { throw "가져오지 못했습니다. Saved/Logs/ImportCube.log를 확인하세요" }
Write-Output "완료"
