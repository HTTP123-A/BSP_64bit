# 2026-12-05 SMOKE_TUNE: (1) burning / sinking ship smoke column (Effects 143 GiantSmoke = particles\smoke_giant.pes, DamageSmoke of
# 206 ship classes): particles x0.9, fewer (2 -> 1.7 per s), lighter grey (colour 0.195 -> 0.30), a little thinner (alpha x0.85).
# (2) naval gun muzzle effects (particles\arcade\gunshot_*.pes; GameMode 0 = arcade): real naval gunfire is a very short orange flash
# and a light grey / pale brown cordite cloud that drifts away, not a dark ball. Smoke sprites (p_animsmoke): colour lighter
# (c -> 0.35 + 0.65 c), alpha x0.7, lifetime x0.8; fireball sprites drawn with the Alpha shader (they read as dark balls) live
# x0.35, additive flash sprites x0.5.
# Usage: smoke_tune.ps1 [-Restore]  (game closed). Backup _ultra_tools\backup\pre_SMOKE_TUNE_20261205\particles
param([switch]$Restore)
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestation' }) { throw 'close the game first' }
$G = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $BK = "$G\_ultra_tools\backup\pre_SMOKE_TUNE_20261205"
$files = @('particles\smoke_giant.pes') + @(Get-ChildItem "$G\particles\arcade" -Filter 'gunshot_*.pes' | ForEach-Object { 'particles\arcade\' + $_.Name })
if ($Restore) { foreach ($f in $files) { Copy-Item "$BK\$f" "$G\$f" -Force }; "restored $($files.Count) files"; return }
foreach ($f in $files) { $d = Split-Path "$BK\$f"; [void][IO.Directory]::CreateDirectory($d); if (-not (Test-Path "$BK\$f")) { Copy-Item "$G\$f" "$BK\$f" } }
$inv = [Globalization.CultureInfo]::InvariantCulture
function Fmt([double]$v) { $v.ToString('F4', $inv) }
# rewrite the values of a curve: "Param Name <rand> Const v" | "Linear n (t v)*n" | "Hermite n (t v a b c d)*n"
function Set-Curve([string]$line, [scriptblock]$fn) {
    $m = [regex]::Match($line, '^(\s*Param \S+ )(\S+) (Const|Linear|Hermite)(.*)$'); if (-not $m.Success) { return $line }
    $tok = $m.Groups[4].Value.Trim() -split '\s+'
    if ($m.Groups[3].Value -eq 'Const') { $tok[0] = Fmt (& $fn ([double]::Parse($tok[0], $inv))) }
    else { $n = [int]$tok[0]; $w = if ($m.Groups[3].Value -eq 'Linear') { 2 } else { 6 }; for ($i = 0; $i -lt $n; $i++) { $k = 1 + $i * $w + 1; $tok[$k] = Fmt (& $fn ([double]::Parse($tok[$k], $inv))) } }
    $tail = if ($line.EndsWith(' ')) { ' ' } else { '' }
    $m.Groups[1].Value + $m.Groups[2].Value + ' ' + $m.Groups[3].Value + ' ' + ($tok -join ' ') + $tail }
$report = @()
foreach ($f in $files) {
    $src = [IO.File]::ReadAllText("$BK\$f", [Text.Encoding]::ASCII); $nl = if ($src.Contains("`r`n")) { "`r`n" } else { "`n" }
    $Lines = $src -split "`r?`n"; $out = New-Object Collections.Generic.List[string]; $n = 0
    if ($f -like '*smoke_giant*') {
        foreach ($l in $Lines) { $o = $l
            if ($l -match '^\s*Param MaxParticleSize ') { $o = [regex]::Replace($l, '[\d.]+$', { param($x) Fmt ([double]::Parse($x.Value, $inv) * 0.9) }) }
            elseif ($l -match '^\s*Param Size ') { $o = Set-Curve $l { param($v) $v * 0.9 } }
            elseif ($l -match '^\s*Param ParticleEmission ') { $o = Set-Curve $l { param($v) $v * 0.85 } }
            elseif ($l -match '^\s*Param Alpha ') { $o = Set-Curve $l { param($v) $v * 0.85 } }
            elseif ($l -match '^\s*Param Color_[RGB] ') { $o = Set-Curve $l { param($v) 0.10 + $v * 1.0 } }
            if ($o -ne $l) { $n++ }; $out.Add($o) } }
    else {
        # split into particle blocks: the "Particle <name> SpriteParticle" header up to the next Emitter / Particle header
        $blk = @(); $cur = $null
        for ($i = 0; $i -lt $Lines.Count; $i++) { if ($Lines[$i] -match '^\s*(Particle \S+ \S+|Emitter \S+ \S+)\s*$') { $cur = @{ Start = $i; Kind = $matches[1] }; $blk += $cur } }
        $kind = @{}; for ($b = 0; $b -lt $blk.Count; $b++) { $s = $blk[$b].Start; $e = if ($b + 1 -lt $blk.Count) { $blk[$b + 1].Start } else { $Lines.Count }
            if ($blk[$b].Kind -notmatch 'SpriteParticle') { continue }
            $txt = ($Lines[$s..($e - 1)] -join "`n"); $k = $null
            if ($txt -match 'Texture p_animsmoke') { $k = 'smoke' } elseif ($txt -match 'Texture p_fireball' -and $txt -match 'Shader Alpha') { $k = 'darkfire' } elseif ($txt -match 'Texture p_fireball' -and $txt -match 'Shader Additive') { $k = 'flash' }
            if ($k) { for ($i = $s; $i -lt $e; $i++) { $kind[$i] = $k } } }
        for ($i = 0; $i -lt $Lines.Count; $i++) { $l = $Lines[$i]; $o = $l; $k = $kind[$i]
            if ($k -eq 'smoke') {
                if ($l -match '^\s*Param Color_[RGB] ') { $o = Set-Curve $l { param($v) 0.35 + 0.65 * $v } }
                elseif ($l -match '^\s*Param Alpha ') { $o = Set-Curve $l { param($v) $v * 0.7 } }
                elseif ($l -match '^\s*Param Lifetime ') { $o = Set-Curve $l { param($v) $v * 0.8 } } }
            elseif ($k -eq 'darkfire' -and $l -match '^\s*Param Lifetime ') { $o = Set-Curve $l { param($v) $v * 0.35 } }
            elseif ($k -eq 'flash' -and $l -match '^\s*Param Lifetime ') { $o = Set-Curve $l { param($v) $v * 0.5 } }
            if ($o -ne $l) { $n++ }; $out.Add($o) } }
    [IO.File]::WriteAllText("$G\$f", ($out -join $nl), [Text.Encoding]::ASCII)
    $report += "{0}: {1} lines changed, MD5 {2}" -f $f, $n, (Get-FileHash "$G\$f" -Algorithm MD5).Hash }
$report
