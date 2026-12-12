param(
    [ValidateSet("windows-msvc-debug", "windows-msvc-release")]
    [string]$Preset = "windows-msvc-debug",
    [switch]$ConfigureOnly,
    [switch]$Reconfigure,
    [switch]$Run
)

$ErrorActionPreference = "Stop"

$RootDir = Split-Path -Parent $PSScriptRoot
$VcvarsCandidates = @(
    "O:\VS\VC\Auxiliary\Build\vcvars64.bat",
    "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat",
    "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat",
    "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat",
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
)

$Vcvars = $VcvarsCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $Vcvars) {
    throw "Could not locate Visual Studio vcvars64.bat. Please update tools/build.ps1 with your VS path."
}

$BuildPreset = if ($Preset -eq "windows-msvc-debug") { "debug" } else { "release" }
$NinjaFile = Join-Path $RootDir "build\$Preset\build.ninja"
$NeedConfigure = $ConfigureOnly -or $Reconfigure -or (-not (Test-Path $NinjaFile))

$Steps = @("call `"$Vcvars`" >nul")
if ($NeedConfigure) {
    $Steps += "cmake --preset $Preset"
}
if (-not $ConfigureOnly) {
    $Steps += "cmake --build --preset $BuildPreset"
}
$CmdLine = $Steps -join " && "

Write-Host "[LightEngine] Preset: $Preset" -ForegroundColor Cyan
Push-Location $RootDir
try {
    & cmd.exe /c $CmdLine
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }

    if ($Run -and -not $ConfigureOnly) {
        $ExePath = Join-Path $RootDir "build\$Preset\bin\Sandbox.exe"
        Write-Host "[LightEngine] Running $ExePath" -ForegroundColor Green
        & $ExePath
        exit $LASTEXITCODE
    }
}
finally {
    Pop-Location
}
