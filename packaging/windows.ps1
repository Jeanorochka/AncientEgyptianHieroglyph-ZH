$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$stage = (New-Item -ItemType Directory -Force build/portable/Translator).FullName
Copy-Item build/Release/Translator.exe $stage
Copy-Item -Recurse notices $stage
& "$env:SDK/bin/windeployqt.exe" --release --qmldir "$PWD/ui" --no-compiler-runtime --include-plugins qoffscreen "$stage/Translator.exe"
# Copy the redistributable DLLs next to the executable. No installer is needed.
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$crt = Get-ChildItem "$vs/VC/Redist/MSVC" -Directory |
    Where-Object { $_.Name -match '^\d+(\.\d+)+$' -and (Test-Path "$($_.FullName)/x64/Microsoft.VC143.CRT") } |
    Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1
if (!$crt) { throw 'Visual C++ runtime missing' }
Copy-Item "$($crt.FullName)/x64/Microsoft.VC143.CRT/*.dll" $stage
foreach ($file in 'platforms/qwindows.dll','platforms/qoffscreen.dll','vcruntime140.dll','msvcp140.dll','Qt6Quick.dll') {
    if (!(Test-Path "$stage/$file")) { throw "Missing $file" }
}

$zip = "$PWD/dist/Translator-$env:VERSION-Windows-x64.zip"
Compress-Archive -Path $stage -DestinationPath $zip
Expand-Archive -Path $zip -DestinationPath build/check
$env:PATH = "$env:SystemRoot;$env:SystemRoot\System32"
Remove-Item Env:QT_PLUGIN_PATH,Env:QML_IMPORT_PATH,Env:QML2_IMPORT_PATH -ErrorAction SilentlyContinue
$process = Start-Process -FilePath "$PWD/build/check/Translator/Translator.exe" -WorkingDirectory "$PWD/build/check/Translator" -ArgumentList '--smoke-test' -PassThru
if (!$process.WaitForExit(90000)) { $process.Kill(); throw 'Translator timed out' }
if ($process.ExitCode -ne 0) { throw "Translator exited with $($process.ExitCode)" }
