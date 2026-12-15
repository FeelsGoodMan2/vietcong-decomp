# Imports the original binaries into a local Ghidra project (ghidra/vietcong.gpr)
# and runs auto-analysis. Exported C++ names are demangled automatically.
#
# Usage: powershell -File tools\ghidra_import.ps1 [-Ghidra G:\tools\ghidra_12.2_PUBLIC] [modules...]
param(
    [string]$Ghidra = $(if ($env:GHIDRA_DIR) { $env:GHIDRA_DIR } else { "G:\tools\ghidra_12.2_PUBLIC" }),
    [string[]]$Files = @("pdcs.dll", "pd3d8.dll", "logs.dll", "game.dll", "vietcong_old.exe")
)
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$proj = Join-Path $root "ghidra"
New-Item -ItemType Directory -Force $proj | Out-Null
$headless = Join-Path $Ghidra "support\analyzeHeadless.bat"

foreach ($f in $Files) {
    $path = Join-Path $root "orig\$f"
    Write-Host "=== $f"
    & $headless $proj vietcong -import $path -overwrite -max-cpu 8 -analysisTimeoutPerFile 7200
}
