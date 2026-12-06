param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Release",
    [string]$BuildDirectory = "build-vs-check"
)

$ErrorActionPreference = "Stop"
$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$buildOutput = Join-Path $projectRoot "$BuildDirectory\$Configuration"
$editorExecutable = Join-Path $buildOutput "SSBEditor.exe"
if (-not (Test-Path -LiteralPath $editorExecutable -PathType Leaf)) {
    throw "Build SSBEditor first; executable not found at $editorExecutable"
}

$distributionPath = [IO.Path]::GetFullPath((Join-Path $projectRoot "out\SSBEngine-Windows-x64"))
$zipPath = [IO.Path]::GetFullPath((Join-Path $projectRoot "out\SSBEngine-Windows-x64.zip"))
$rootPrefix = $projectRoot.TrimEnd([IO.Path]::DirectorySeparatorChar) + [IO.Path]::DirectorySeparatorChar
if (-not $distributionPath.StartsWith($rootPrefix, [StringComparison]::OrdinalIgnoreCase) -or
    -not $zipPath.StartsWith($rootPrefix, [StringComparison]::OrdinalIgnoreCase)) {
    throw "Package output escaped the project directory."
}

if (Test-Path -LiteralPath $distributionPath) {
    Remove-Item -LiteralPath $distributionPath -Recurse -Force
}
New-Item -ItemType Directory -Path $distributionPath -Force | Out-Null
New-Item -ItemType Directory -Path (Split-Path $zipPath -Parent) -Force | Out-Null

Copy-Item -LiteralPath $editorExecutable -Destination $distributionPath
$runtimeDlls = Get-ChildItem -LiteralPath $buildOutput -Filter "*.dll" -File
if (-not $runtimeDlls) { throw "No runtime DLLs were deployed beside SSBEditor.exe." }
foreach ($runtimeDll in $runtimeDlls) {
    Copy-Item -LiteralPath $runtimeDll.FullName -Destination $distributionPath
}
$assetsPath = Join-Path $buildOutput "Assets"
if (-not (Test-Path -LiteralPath $assetsPath -PathType Container)) {
    throw "Starter Assets folder was not deployed beside the editor."
}
Copy-Item -LiteralPath $assetsPath -Destination $distributionPath -Recurse
Copy-Item -LiteralPath (Join-Path $projectRoot "Docs") -Destination $distributionPath -Recurse
Copy-Item -LiteralPath (Join-Path $projectRoot "README.md") -Destination $distributionPath

@"
SSB Engine Windows x64 ($Configuration)

Launch SSBEditor.exe. Keep the Assets folder and all DLL files beside the executable.
Create or open a project from the Home screen. C++ native script requirements are in Docs/CPP_SCRIPTS.md.

This build uses the Microsoft C++ runtime. Install the current Microsoft Visual C++ 2015-2022 Redistributable (x64) on a clean Windows PC if the engine reports a missing VCRUNTIME or MSVCP DLL.
"@ | Set-Content -LiteralPath (Join-Path $distributionPath "RUN.txt") -Encoding UTF8

if (Test-Path -LiteralPath $zipPath) { Remove-Item -LiteralPath $zipPath -Force }
Compress-Archive -Path (Join-Path $distributionPath "*") -DestinationPath $zipPath -CompressionLevel Optimal
Write-Output "Created package: $zipPath"
