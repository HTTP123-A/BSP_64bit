param([string]$Label = 'prof', [int]$WaitMinutes = 180, [int]$Hz = 250)
# Waits for the game, then samples its busiest thread until it exits.
Add-Type -TypeDefinition (Get-Content "$PSScriptRoot\SampleProf.cs" -Raw) -Language CSharp
$outDir = 'C:\BSP\Battlestation Pacifics\MOD\perf_logs'; New-Item -ItemType Directory -Force $outDir | Out-Null
$stem = Join-Path $outDir ("{0:yyyyMMdd_HHmm}_{1}" -f (Get-Date), $Label)
$deadline = (Get-Date).AddMinutes($WaitMinutes)
while (-not ($p = Get-Process battlestationspacific -ErrorAction SilentlyContinue | select -First 1)) { if ((Get-Date) -gt $deadline) { 'game not started'; exit 1 }; Start-Sleep 2 }
Start-Sleep 20   # let the exe load its DLLs (d3d9/DXVK, fmod, ...) before listing modules
[void][SampleProf]::DumpModules($p.Id, "$stem.modules.csv")
"profiling PID $($p.Id) -> $stem.samples.csv"
$n = [SampleProf]::Run($p.Id, "$stem.samples.csv", $Hz)
"game exited; samples: $n"
