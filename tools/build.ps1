# Compiles the decompiled sources of one or more modules with the original
# toolchain (VC6 SP5, see docs/SETUP.md). Output: build/<module>/*.obj
# Afterwards compare against the original with:  python tools/compare.py <module>
#
# Usage: powershell -ExecutionPolicy Bypass -File tools\build.ps1 [pdcs] [pd3d8 ...]
param([Parameter(ValueFromRemainingArguments = $true)][string[]]$Modules = @("pdcs"))
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$vc6 = if ($env:VC6_DIR) { $env:VC6_DIR } else { "G:\tools\vc6\VC98" }
# Executables: only files extracted from the Microsoft-signed vs6sp5.exe plus the
# fail-fast MSPDB60.DLL stand-in (tools/mspdb_stub). Headers/libs come from $vc6.
$bin = if ($env:VC6_BIN) { $env:VC6_BIN } else { "G:\tools\vc6sp5-bin" }

$env:PATH = "$bin;$env:PATH"
$env:INCLUDE = "$root\include;$vc6\INCLUDE"
$env:LIB = "$vc6\LIB"

# Per-module compiler flags. /O2 implies /Gy (one COMDAT per function),
# which tools/compare.py relies on.
$common = @("/nologo", "/c", "/MT", "/W3", "/O2", "/D", "WIN32", "/D", "NDEBUG", "/D", "_WINDOWS")
$flags = @{
    "pdcs"     = @()
    "pd3d8"    = @()
    "logs"     = @("/GX")
    "game"     = @("/GX", "/Ob2")
    "launcher" = @()
}

$failed = 0
foreach ($m in $Modules) {
    $src = Join-Path $root "src\$m"
    $out = Join-Path $root "build\$m"
    New-Item -ItemType Directory -Force $out | Out-Null
    Get-ChildItem $out -Filter *.obj -ErrorAction SilentlyContinue | Remove-Item
    foreach ($f in Get-ChildItem $src -Include *.cpp, *.c -Recurse) {
        $obj = Join-Path $out ($f.BaseName + ".obj")
        # GameSpy SDK (files named *_gb_*) and Speex (src/logs/speex) inside logs.dll were built
        # without /G6, Speex also with /Ob2; PGP mpilib (src/logs/mpilib) with both
        $cpu = @(if ($f.BaseName -like "*_gb_*") { } elseif ($f.Directory.Name -eq "speex") { "/Ob2" } elseif ($f.Directory.Name -eq "mpilib") { "/G6"; "/Ob2" } else { "/G6" })
        & cl.exe @common @cpu @($flags[$m]) "/Fo$obj" $f.FullName
        if ($LASTEXITCODE -ne 0) { $failed++ }
    }
}
if ($failed) { Write-Host "$failed file(s) failed to compile" -ForegroundColor Red; exit 1 }
Write-Host "OK. Now run: python tools/compare.py $($Modules -join ' ')" -ForegroundColor Green
