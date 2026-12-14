param(
    [Parameter(Mandatory=$true)][string]$JucePath,
    [switch]$Install
)
$ErrorActionPreference = "Stop"
function Fail($m) { Write-Host "ERROR: $m" -ForegroundColor Red; exit 1 }

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { Fail "Install CMake 3.22+." }
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) { Fail "Install Visual Studio 2022 with Desktop development with C++." }
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { Fail "Visual Studio x64 C++ tools not found." }

$juceRoot = (Resolve-Path $JucePath).Path
$config = Get-ChildItem $juceRoot -Filter JUCEConfig.cmake -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
$sourceCmake = Join-Path $juceRoot "CMakeLists.txt"
$args = @("-S", $PSScriptRoot, "-B", "$PSScriptRoot\build-windows", "-G", "Visual Studio 17 2022", "-A", "x64")
if ($config) { $args += "-DJUCE_DIR=$($config.Directory.FullName)" }
elseif (Test-Path $sourceCmake) { $args += "-DJUCE_SOURCE_DIR=$juceRoot" }
else { Fail "No JUCEConfig.cmake or JUCE source CMakeLists.txt found under $juceRoot." }

Write-Host "Configuring Windows x64 VST3..." -ForegroundColor Cyan
& cmake @args
if ($LASTEXITCODE -ne 0) { Fail "CMake configure failed." }
& cmake --build "$PSScriptRoot\build-windows" --config Release --target flhelper_VST3 --parallel
if ($LASTEXITCODE -ne 0) { Fail "Compilation failed." }

$bundle = Get-ChildItem "$PSScriptRoot\build-windows" -Directory -Filter "*.vst3" -Recurse | Select-Object -First 1
if (-not $bundle) { Fail "Build completed but VST3 bundle was not found." }
Write-Host "BUILD SUCCESSFUL: $($bundle.FullName)" -ForegroundColor Green
if ($Install) {
    $dest = Join-Path $env:ProgramFiles "Common Files\VST3\flhelper.vst3"
    New-Item -ItemType Directory -Force (Split-Path $dest -Parent) | Out-Null
    if (Test-Path $dest) { Remove-Item -Recurse -Force $dest }
    Copy-Item -Recurse -Force $bundle.FullName $dest
    Write-Host "Installed to $dest"
}
