# 시계 큐브의 음악과 모델을 다시 만들어 가져온다. 실행하기 전에 언리얼 에디터를 닫는다.
param([string]$Engine = "C:\Program Files\Epic Games\UE_5.9\Engine")
$ErrorActionPreference = "Stop"
$Root = (Split-Path $PSScriptRoot).Replace("\", "/")
$Out = "$Root/Saved/Clock"

node "$PSScriptRoot/make_clock_music.js" "$Out/Audio"
if ($LASTEXITCODE -ne 0) { throw "음악을 만들지 못했습니다" }
node "$PSScriptRoot/make_clock_meshes.js" "$Out/Meshes"
if ($LASTEXITCODE -ne 0) { throw "모델을 만들지 못했습니다" }

& "$Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$Root/InvertedArchitect.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript `
	"-script=$Root/Tools/import_clock_assets.py $Out" -unattended -AllowCommandletRendering "-log=ImportClock.log" | Out-Null
if ($LASTEXITCODE -ne 0) { throw "가져오지 못했습니다. Saved/Logs/ImportClock.log를 확인하세요" }
Write-Output "완료"