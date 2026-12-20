# 2026-12-04 UNITS_FIX. Rule found from the BSM03 crash (0x4FB090 -> NULL -> AV 0x501A7A) and checked on the stock data:
# every class of allunitsid / changeables must either have a unit in the mission's .scn or an entry in unitlib.lua
# (all 55 stock ids that are not in their scene are in the stock unitlib; 985 was in neither).
#  1. unitlib.lua: entries for mod classes without missile-vehicle chains (cargo 975/976/992, subs 986/987, AIM-9 fighters
#     1009, 1016-1021), each cloned from its base entry. Missile ships (969 977 978 979 982 984 985 1012) are NOT added:
#     loading 969 in the unit library overflowed the engine's 50 open Lua values (2026-11-25).
#  2. missiontree.lua: missile ships removed from allunitsid (+ allunitsnum at the same position) / changeables where the
#     scene has no unit of that class. CHG08 / CHG09: "92" (Junk) -> "93" (TypeB_Jake, the sub in those scenes).
# Usage: units_fix.ps1 [-Install]. Output MOD\units_build. Backup _ultra_tools\backup\pre_UNITS_FIX_20261204.
param([switch]$Install)
$ErrorActionPreference = 'Stop'
if (-not ('LuaCheck' -as [type])) { Add-Type -Path 'C:\BSP\Battlestation Pacifics\MOD\tools\scripts\LuaCheck.cs' }
$G = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $Enc = [Text.Encoding]::GetEncoding(28591)
$MtPath = "$G\scripts\datatables\missiontree.lua"; $UL = "$G\scripts\datatables\unitlib.lua"
$Out = 'C:\BSP\Battlestation Pacifics\MOD\units_build'; [void][IO.Directory]::CreateDirectory($Out)
$Missile = @(969, 977, 978, 979, 982, 984, 985, 1012)
# ---------------- unitlib
$t = [IO.File]::ReadAllText($UL, $Enc)
$add = @(@(975, 968, 'USA - Liberty troop transport'), @(976, 35, 'USA - Liberty tanker (T2 era)'), @(992, 35, 'UK - Kilmuir class tanker'),
    @(987, 974, 'USSR - Kilo class'), @(986, 974, 'USSR - Akula class'),
    @(1009, 5, ''), @(1016, 133, ''), @(1017, 135, ''), @(1018, 102, ''), @(1019, 392, ''), @(1020, 269, ''), @(1021, 905, ''))
foreach ($q in $add) {
    if ([regex]::IsMatch($t, '(?m)^[^-\r\n]*\["VehicleClass"\]\s*=\s*' + $q[0] + '\s*,')) { "unitlib $($q[0]) already there"; continue }
    $m = [regex]::Match($t, '(?m)^[^-\r\n]*\["VehicleClass"\]\s*=\s*' + $q[1] + '\s*,'); if (-not $m.Success) { throw "base $($q[1]) not in unitlib" }
    $s = $t.LastIndexOf("`n", $t.LastIndexOf('{', $m.Index)) + 1
    $em = [regex]::Match($t.Substring($m.Index), '(?m)^\t\t\},[^\r\n]*\r?\n'); if (-not $em.Success) { throw "end of $($q[1]) not found" }
    $e = $m.Index + $em.Index + $em.Length; $blk = $t.Substring($s, $e - $s)
    $nm = $q[2]; if (-not $nm) { $old = [regex]::Match($blk, '\["Name"\]\s*=\s*"([^"]*)"').Groups[1].Value; $nm = "$old (AIM-9)" }
    $blk = [regex]::Replace($blk, '\["VehicleClass"\]\s*=\s*\d+', '["VehicleClass"] = ' + $q[0])
    $blk = [regex]::Replace($blk, '\["Name"\]\s*=\s*"[^"]*"', '["Name"] = "' + $nm + '"')
    $desc = @{ 986 = 'Project 971 Shchuka-B (NATO: Akula), Soviet nuclear attack submarine of the 1980s. Model: perceval-66, CC BY 4.0.'; 987 = 'Project 877 Paltus (NATO: Kilo), Soviet diesel-electric attack submarine of the 1980s. Model: Art Blender, CC BY 4.0.' }
    if ($desc.ContainsKey([int]$q[0])) { $blk = [regex]::Replace($blk, '(?s)(\["Description"\]\s*=\s*\{).*?(\r?\n\t\t\t\},)', ('$1' + "`r`n`t`t`t`t`"`",`r`n`t`t`t`t`"`",`r`n`t`t`t`t`"" + $desc[[int]$q[0]] + '",' + '$2')) }
    $blk = [regex]::Replace($blk, '^(\t\t\{)[^\r\n]*','$1 -- ' + $nm + ' (2026-12-04 UNITS_FIX: needed so missions can offer class ' + $q[0] + ')')
    $t = $t.Substring(0, $e) + $blk + $t.Substring($e); "unitlib + $($q[0]) '$nm' (after $($q[1]))" }
# ---------------- missiontree
$en = [IO.File]::ReadAllText("$G\universe\library\global.enums", $Enc); $byName = @{}
foreach ($b in [regex]::Matches($en, 'enum (\w+)\s*\{([^}]*)\}')) { foreach ($m in [regex]::Matches($b.Groups[2].Value, '(\w+)\s*=\s*(\d+)')) { $k = $m.Groups[1].Value.ToLower(); if (-not $byName.ContainsKey($k)) { $byName[$k] = [int]$m.Groups[2].Value } } }
$mt = [IO.File]::ReadAllText($MtPath, $Enc)
$heads = [regex]::Matches($mt, '\["sceneFile"\]\s*=\s*(sceneFilePath\.\.)?"([^"]+)"')
$edits = New-Object 'Collections.Generic.List[object]'   # (index, length, newText)
function Get-Ids($s) { ,@([regex]::Matches($s, '"([^"]*)"') | % { $_.Groups[1].Value }) }
function Set-List($ids) { '{' + (($ids | % { '"' + $_ + '"' }) -join ',') + '}' }
for ($i = 0; $i -lt $heads.Count; $i++) {
    $s = $heads[$i].Index; $e = if ($i + 1 -lt $heads.Count) { $heads[$i + 1].Index } else { $mt.Length }; $blk = $mt.Substring($s, $e - $s)
    $idm = [regex]::Matches($mt.Substring([Math]::Max(0, $s - 3000), [Math]::Min(3000, $s)), '\["id"\]\s*=\s*"([^"]+)"'); $mid = if ($idm.Count) { $idm[$idm.Count - 1].Groups[1].Value } else { '?' }
    $rel = $heads[$i].Groups[2].Value; $scn = if ($heads[$i].Groups[1].Success) { "$G\universe\Scenes\missions\$rel" } else { "$G\$rel" }; $scn = $scn -replace '/', '\'
    if (-not (Test-Path $scn)) { continue }
    $have = @{}; foreach ($m in [regex]::Matches([IO.File]::ReadAllText($scn, $Enc), 'E\s+\w+Classes\s*:\s*(\w+)')) { $k = $m.Groups[1].Value.ToLower(); if ($byName.ContainsKey($k)) { $have[$byName[$k]] = 1 } }
    $drop = { param($x) ($Missile -contains [int]$x) -and -not $have.ContainsKey([int]$x) }
    $fix92 = ($mid -eq 'CHG08' -or $mid -eq 'CHG09')
    foreach ($am in [regex]::Matches($blk, '(\["allunitsid"\]\s*=\s*)(\{[^}]*\})')) {
        $nm = [regex]::Match($blk.Substring($am.Index), '(\["allunitsnum"\]\s*=\s*)(\{[^}]*\})'); if (-not $nm.Success) { throw "$mid allunitsnum missing" }
        $ids = Get-Ids $am.Groups[2].Value; $num = Get-Ids $nm.Groups[2].Value; if ($ids.Count -ne $num.Count) { "WARN $mid allunitsid $($ids.Count) vs allunitsnum $($num.Count): left as is"; continue }
        $ni = @(); $nn = @(); $gone = @()
        for ($k = 0; $k -lt $ids.Count; $k++) { $x = $ids[$k]; if ($fix92 -and $x -eq '92') { $x = '93' }; if (& $drop $x) { $gone += $x; continue }; $ni += $x; $nn += $num[$k] }
        if ($gone.Count -or ($fix92 -and $ids -contains '92')) {
            $edits.Add(@(($s + $am.Groups[2].Index), $am.Groups[2].Length, (Set-List $ni)))
            $edits.Add(@(($s + $am.Index + $nm.Groups[2].Index), $nm.Groups[2].Length, (Set-List $nn)))
            "$mid allunitsid: drop [$($gone -join ' ')]$(if ($fix92) { ' 92->93' })" } }
    foreach ($cm in [regex]::Matches($blk, '(\["changeables"\]\s*=\s*)(\{[^}]*\})')) {
        $ids = Get-Ids $cm.Groups[2].Value; $ni = @(); $gone = @()
        foreach ($x0 in $ids) { $x = $x0; if ($fix92 -and $x -eq '92') { $x = '93' }; if (& $drop $x) { $gone += $x; continue }; $ni += $x }
        if ($gone.Count -or ($fix92 -and $ids -contains '92')) { $edits.Add(@(($s + $cm.Groups[2].Index), $cm.Groups[2].Length, (Set-List $ni))); "$mid changeables: drop [$($gone -join ' ')]$(if ($fix92) { ' 92->93' })" } }
}
$sorted = $edits | Sort-Object { [int]$_[0] } -Descending
$prev = [int]::MaxValue; foreach ($x in $sorted) { if ($x[0] + $x[1] -gt $prev) { throw 'overlapping edits' }; $prev = $x[0]; $mt = $mt.Substring(0, $x[0]) + $x[2] + $mt.Substring($x[0] + $x[1]) }
"missiontree edits: $($edits.Count)"
foreach ($x in @(@($t, 'unitlib'), @($mt, 'missiontree'))) { $err = [LuaCheck]::Check($x[0]); if ($err) { throw "$($x[1]) Lua syntax: $err" }; "$($x[1]) syntax OK" }
[IO.File]::WriteAllText("$Out\unitlib.lua", $t, $Enc); [IO.File]::WriteAllText("$Out\missiontree.lua", $mt, $Enc)
if ($Install) {
    if (Get-Process | Where-Object { $_.ProcessName -match 'Battlestation' }) { throw 'game is running' }
    $Bk = "$G\_ultra_tools\backup\pre_UNITS_FIX_20261204"; [void][IO.Directory]::CreateDirectory($Bk)
    foreach ($q in $MtPath, $UL) { $b = "$Bk\$([IO.Path]::GetFileName($q))"; if (-not (Test-Path $b)) { Copy-Item $q $b } }
    Copy-Item "$Out\missiontree.lua" $MtPath -Force; Copy-Item "$Out\unitlib.lua" $UL -Force
    foreach ($q in $MtPath, $UL) { "$q MD5 $((Get-FileHash $q -Algorithm MD5).Hash)" } }
