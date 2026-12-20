# 2026-12-04 UNITS_AUDIT: for every mission of missiontree.lua, the class ids of allunitsid / changeables / allunitslockid
# against the classes that really are in the mission's .scn (any "E <X>Classes : Name" token, names resolved by global.enums).
# BSM03 crashed on load (0x501A7A) because allunitsid held 985 and no unit of that class was in the scene.
# Usage: units_audit.ps1 [-MissionTree path] [-Csv out.csv]
param([string]$MissionTree = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\scripts\datatables\missiontree.lua', [string]$Csv = '')
$ErrorActionPreference = 'Stop'
$G = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $enc = [Text.Encoding]::GetEncoding(28591)
$en = [IO.File]::ReadAllText("$G\universe\library\global.enums", $enc); $byName = @{}
foreach ($blk in [regex]::Matches($en, 'enum (\w+)\s*\{([^}]*)\}')) { foreach ($m in [regex]::Matches($blk.Groups[2].Value, '(\w+)\s*=\s*(\d+)')) { $k = $m.Groups[1].Value.ToLower(); if (-not $byName.ContainsKey($k)) { $byName[$k] = [int]$m.Groups[2].Value } } }
$mt = [IO.File]::ReadAllText($MissionTree, $enc)
$heads = [regex]::Matches($mt, '\["sceneFile"\]\s*=\s*(sceneFilePath\.\.)?"([^"]+)"')
$rows = @()
for ($i = 0; $i -lt $heads.Count; $i++) {
    $s = $heads[$i].Index; $e = if ($i + 1 -lt $heads.Count) { $heads[$i + 1].Index } else { $mt.Length }; $blk = $mt.Substring($s, $e - $s)
    $idm = [regex]::Matches($mt.Substring([Math]::Max(0, $s - 3000), [Math]::Min(3000, $s)), '\["id"\]\s*=\s*"([^"]+)"'); $mid = if ($idm.Count) { $idm[$idm.Count - 1].Groups[1].Value } else { '?' }
    $rel = $heads[$i].Groups[2].Value; $scn = if ($heads[$i].Groups[1].Success) { "$G\universe\Scenes\missions\$rel" } else { "$G\$rel" }; $scn = $scn -replace '/', '\'
    if (-not (Test-Path $scn)) { continue }
    $st = [IO.File]::ReadAllText($scn, $enc); $have = @{}
    foreach ($m in [regex]::Matches($st, 'E\s+\w+Classes\s*:\s*(\w+)')) { $k = $m.Groups[1].Value.ToLower(); if ($byName.ContainsKey($k)) { $have[$byName[$k]] = 1 } }
    foreach ($key in 'allunitsid', 'changeables', 'allunitslockid') {
        foreach ($lm in [regex]::Matches($blk, '\["' + $key + '"\]\s*=\s*\{([^}]*)\}')) {
            $ids = @([regex]::Matches($lm.Groups[1].Value, '"(\d+)"') | % { [int]$_.Groups[1].Value })
            $miss = @($ids | ? { -not $have.ContainsKey($_) })
            if ($ids.Count) { $rows += [pscustomobject]@{ Mission = $mid; Key = $key; Ids = ($ids -join ' '); Missing = ($miss -join ' '); Scn = $rel } } } }
}
if ($Csv) { $rows | Export-Csv $Csv -NoType -Encoding utf8 }
$rows
