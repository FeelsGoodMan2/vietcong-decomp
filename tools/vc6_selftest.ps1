# Compiles a tiny test file with the local VC6 toolchain and prints the
# compiler banner. Afterwards run `python tools/objinfo.py build/selftest/test.obj`
# to see which @comp.id (compiler build) the object file carries.
# The original game objects carry C++ build 8966 and linker 8447.
#
# Usage: powershell -ExecutionPolicy Bypass -File tools\vc6_selftest.ps1
param([string]$Vc6 = $(if ($env:VC6_DIR) { $env:VC6_DIR } else { "G:\tools\vc6\VC98" }))
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root "build\selftest"
New-Item -ItemType Directory -Force $out | Out-Null

$env:PATH = "$Vc6\BIN;$env:PATH"
$env:INCLUDE = "$Vc6\INCLUDE"
$env:LIB = "$Vc6\LIB"

Set-Content -Encoding ascii (Join-Path $out "test.cpp") @"
struct Foo { virtual int Get(); int m_val; };
int Foo::Get() { return m_val; }
extern "C" int __cdecl add(int a, int b) { return a + b; }
"@

Push-Location $out
try {
    & cl.exe /nologo /c /O2 /Fotest.obj test.cpp
    & cl.exe 2>&1 | Select-Object -First 1
} finally { Pop-Location }
