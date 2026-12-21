# Links the objects of a fully decompiled module into build/link/<module>.dll.
# Run tools/build.ps1 <module> first. The import library for logs.dll is
# generated from the export table of your own orig/logs.dll.
#
# Usage: powershell -ExecutionPolicy Bypass -File tools\link.ps1 pdcs
param([string]$Module = "pdcs")
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$vc6 = if ($env:VC6_DIR) { $env:VC6_DIR } else { "G:\tools\vc6\VC98" }
$bin = if ($env:VC6_BIN) { $env:VC6_BIN } else { "G:\tools\vc6sp5-bin" }
$env:PATH = "$bin;$env:PATH"
$env:LIB = "$vc6\LIB"
$out = "$root\build\link"

# Objects in the order the original was linked.
$modules = @{
    "pdcs" = @{ Objs = @("pdcs", "driver", "i3dobj", "texdb", "vector", "folded"); Libs = @("kernel32.lib", "user32.lib") }
}
if (-not $modules.ContainsKey($Module)) { throw "$Module cannot be linked yet: it still has missing functions" }

New-Item -ItemType Directory -Force $out | Out-Null
& "$root\.venv\Scripts\python.exe" -I "$root\tools\make_def.py" "$root\orig\logs.dll" "$out\logs.def"
if ($LASTEXITCODE -ne 0) { exit 1 }
& link.exe /lib /nologo /machine:ix86 "/def:$out\logs.def" "/out:$out\logs.lib"
if ($LASTEXITCODE -ne 0) { exit 1 }

$objs = $modules[$Module].Objs | ForEach-Object { "$root\build\$Module\$_.obj" }
& link.exe /nologo /dll /incremental:no "/map:$out\$Module.map" /export:I3D_CreateDriver /export:I3D_DeleteDriver "/out:$out\$Module.dll" @objs "$out\logs.lib" @($modules[$Module].Libs)
if ($LASTEXITCODE -ne 0) { exit 1 }
Write-Host "OK: build\link\$Module.dll" -ForegroundColor Green
