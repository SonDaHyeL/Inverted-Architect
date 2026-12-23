# 배포판을 만들어 Packaged/에 zip으로 묶는다. 실행하기 전에 언리얼 에디터를 닫는다.
param([string]$Engine = "C:\Program Files\Epic Games\UE_5.9\Engine")
$ErrorActionPreference = "Stop"
$Root = Split-Path $PSScriptRoot
$Out = Join-Path $Root "Packaged"
$Version = (Select-String (Join-Path $Root "Config\DefaultGame.ini") -Pattern "^ProjectVersion=(.+)$").Matches[0].Groups[1].Value.Trim()

& "$Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$Root\InvertedArchitect.uproject" -noP4 -utf8output -unattended `
	-platform=Win64 -clientconfig=Shipping -build -cook -stage -pak -iostore -compressed -prereqs -nodebuginfo -package -archive "-archivedirectory=$Out"
if ($LASTEXITCODE -ne 0) { throw "배포판 빌드에 실패했습니다 ($LASTEXITCODE)" }

$Zip = Join-Path $Out "InvertedArchitect-$Version-Windows.zip"
$Files = Get-ChildItem (Join-Path $Out "Windows") -Exclude "Manifest_*.txt"
Compress-Archive -Path $Files.FullName -DestinationPath $Zip -Force
Write-Output "완료: $Zip"