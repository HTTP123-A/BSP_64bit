# 2026-12-03 WAKE_FIX: stern wakes (WaterTracer effects) break into pieces.
# Engine (0x872790): a tracer stops when its speed stays below StopSpeed longer than StopTime. Restarting
# (speed > StartSpeed for StartTime) creates a NEW strip, so every short dip leaves a gap. Every WaterTracer
# in the game had StopTime 0.15 s. This raises it to -StopTime (default 1.5 s) in WaterTracer blocks only.
# Usage: wake_fix.ps1 [-StopTime 1.5] [-Install]   (without -Install: count only)
param([double]$StopTime = 1.5, [switch]$Install)
$ErrorActionPreference = 'Stop'
$G = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'
$F = "$G\scripts\datatables\autoload\effects.lua"; $Enc = [Text.Encoding]::GetEncoding(28591)
$Src = [IO.File]::ReadAllLines($F, $Enc)
# block = from "Effects[n] =" to the next one; change StopTime only in blocks whose Type is WaterTracer
$Starts = @(); for ($i = 0; $i -lt $Src.Count; $i++) { if ($Src[$i] -match '^Effects\[\d+\]') { $Starts += $i } }; $Starts += $Src.Count
$Out = [string[]]$Src.Clone(); $N = 0; $Ids = @()
for ($b = 0; $b -lt $Starts.Count - 1; $b++) {
    $a = $Starts[$b]; $e = $Starts[$b + 1]; $isWT = $false
    for ($i = $a; $i -lt $e; $i++) { if ($Src[$i] -match '\["Type"\] = "WaterTracer"') { $isWT = $true; break } }
    if (-not $isWT) { continue }
    for ($i = $a; $i -lt $e; $i++) {
        if ($Src[$i] -match '^(\s*)\["StopTime"\] = ([\d.]+),\s*$' -and [double]$Matches[2] -lt $StopTime) {
            $Out[$i] = "$($Matches[1])[""StopTime""] = $($StopTime.ToString([Globalization.CultureInfo]::InvariantCulture)),"; $N++
            $Ids += ($Src[$a] -replace '^Effects\[(\d+)\].*', '$1') } } }
"$N StopTime values changed in $(@($Ids | Select-Object -Unique).Count) WaterTracer effects"
if ($Install) {
    if (Get-Process | Where-Object { $_.Name -match 'battlestation' }) { throw 'game running' }
    Add-Type -TypeDefinition ([IO.File]::ReadAllText("$G\_ultra_tools\scripts\LuaCheck.cs")) -Language CSharp -ErrorAction SilentlyContinue
    $tmp = "$env:TEMP\effects_wakefix.lua"; [IO.File]::WriteAllLines($tmp, $Out, $Enc)
    $er = [LuaCheck]::Check([IO.File]::ReadAllText($tmp, $Enc)); if ($er) { throw "LuaCheck: $er" }
    $bk = "$G\_ultra_tools\backup\pre_WAKE_FIX_20261203"; [void](New-Item -ItemType Directory -Force $bk)
    if (-not (Test-Path "$bk\effects.lua")) { Copy-Item $F "$bk\effects.lua" }
    Copy-Item $tmp $F -Force; Remove-Item $tmp
    "installed, MD5 $((Get-FileHash $F -Algorithm MD5).Hash)"
}

