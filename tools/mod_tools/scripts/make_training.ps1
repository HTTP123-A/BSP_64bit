param([string]$Src, [string]$New, [string]$Title, [string]$TrnId, [int[]]$KeepStock, [object[]]$Stock, [switch]$DryRun)
# Clones a sea training ground ($Src e.g. IJN_SeaTraining3) into a lean new one ($New) whose shipyard sells only $Stock (array of @(id,'Label')).
. "$PSScriptRoot\common.ps1"
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'; $manifest = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\added_files.txt'; $nl = "`r`n"
function Log($m) { if (-not $DryRun) { Add-Content $log -Encoding utf8 $m }; Write-Host $m }
function ReadT($p) { [IO.File]::ReadAllText($p, $enc) }
function Put($rel, $text, [byte[]]$bytes) {
    $dst = Join-Path $KK $rel; if (Test-Path $dst) { throw "$rel already exists" }
    if (-not $DryRun) { New-Item -ItemType Directory -Force (Split-Path $dst) | Out-Null; if ($bytes) { [IO.File]::WriteAllBytes($dst, $bytes) } else { [IO.File]::WriteAllText($dst, $text, $enc) }; Add-Content $manifest -Encoding utf8 ('\' + $rel) }
    Log "  + new file \$rel"
}
$srcL = $Src.ToLower(); $newL = $New.ToLower()
# 1. scene (+ StageScript), nav, radarshot, lut
$scn = ReadT "$KK\universe\Scenes\TrainingGrounds\$srcL.scn"
$scn2 = $scn.Replace("TrainingGrounds\\$Src", "TrainingGrounds\\$New"); if ($scn2 -eq $scn) { throw "StageScript $Src not found in scene" }
Put "universe\Scenes\TrainingGrounds\$newL.scn" $scn2
Put "universe\Scenes\TrainingGrounds\$newL.nav" $null ([IO.File]::ReadAllBytes("$KK\universe\Scenes\TrainingGrounds\$srcL.nav"))
foreach ($p in @(@("interface\textures\gui\radarshots\$Src.dds", "interface\textures\gui\radarshots\$New.dds"), @("effects\lut_$srcL.tga", "effects\lut_$newL.tga"))) { if (Test-Path "$KK\$($p[0])") { Put $p[1] $null ([IO.File]::ReadAllBytes("$KK\$($p[0])")) } }

# 2. mission script
$lua = ReadT "$KK\scripts\missions\traininggrounds\$srcL.lua"
$stockIds = [regex]::Matches($lua, '(?m)^\s*AddShipyardStock\(Mission\.SY,\s*(\d+)') | % { [int]$_.Groups[1].Value }
$targetIds = [regex]::Matches($lua, 'table\.insert\(Mission\.\w+Target,\s*(\d+)\)') | % { [int]$_.Groups[1].Value }
$drop = $stockIds | ? { $KeepStock -notcontains $_ -and $targetIds -notcontains $_ }
$lines = $lua -split "`r?`n"; $out = New-Object System.Collections.Generic.List[string]
$lastKeptPre = -1; $lastKeptStock = -1
foreach ($l in $lines) {
    if ($l -match '^\s*PrepareClass\((\d+)\)' -and $drop -contains [int]$matches[1]) { continue }
    if ($l -match '^\s*AddShipyardStock\(Mission\.SY,\s*(\d+)' -and $KeepStock -notcontains [int]$matches[1]) { continue }
    $out.Add($l)
    if ($l -match '^\s*PrepareClass\((\d+)\)' -and $KeepStock -contains [int]$matches[1]) { $lastKeptPre = $out.Count - 1 }
    if ($l -match '^\s*AddShipyardStock\(Mission\.SY,\s*(\d+)' -and $KeepStock -contains [int]$matches[1]) { $lastKeptStock = $out.Count - 1 }
}
if ($lastKeptPre -lt 0 -or $lastKeptStock -lt 0) { throw "kept-stock anchors not found" }
$stockLines = $Stock | % { "`tAddShipyardStock(Mission.SY, $($_[0]), 20, ""$($_[1])"")`t-- ship mods" }
$preLines = $Stock | % { "`tPrepareClass($($_[0]))`t`t-- $($_[1]) (ship mods)" }
$out.InsertRange($lastKeptStock + 1, [string[]]$stockLines)
$out.InsertRange($lastKeptPre + 1, [string[]]$preLines)
$newLua = ($out -join $nl).Replace("--SceneFile=""universe\Scenes\TrainingGrounds\$Src.scn""--", "--SceneFile=""universe\Scenes\TrainingGrounds\$New.scn""-- (cloned from $Src for ship mods)")
Put "scripts\missions\traininggrounds\$newL.lua" $newLua
Log "  $New`: dropped stock/precache [$($drop -join ',')], kept [$($KeepStock -join ',')], added [$((($Stock | % { $_[0] }) -join ','))]"

# 3. missiontree entry cloned from the source block
$mtPath = "$KK\scripts\datatables\missiontree.lua"; $mt = ReadT $mtPath
if ($mt -match "\[""id""\]\s*=\s*""$TrnId""") { throw "$TrnId already in missiontree" }
$si = $mt.IndexOf("TrainingGrounds/$Src.scn"); if ($si -lt 0) { throw "source training $Src not in missiontree" }
$bs = $mt.LastIndexOf('{ --', $si); $d = 0; $be = $bs; for ($j = $bs; $j -lt $mt.Length; $j++) { if ($mt[$j] -eq '{') { $d++ } elseif ($mt[$j] -eq '}') { $d--; if ($d -eq 0) { $be = $j; break } } }
$block = $mt.Substring($bs, $be - $bs + 1)
$block = [regex]::Replace($block, '^\{ --[^\r\n]*', "{ -- $Title (ship mods)")
$block = [regex]::Replace($block, '(\["id"\]\s*=\s*")[^"]+(")', "`${1}$TrnId`$2")
$block = [regex]::Replace($block, '(\["name"\]\s*=\s*")[^"]+(")', "`${1}$Title`$2")
$block = $block.Replace("TrainingGrounds/$Src.scn", "TrainingGrounds/$New.scn")
$anchor = $mt.IndexOf('TrainingGrounds/USN_SeaTraining2.scn'); $as = $mt.LastIndexOf('{ --', $anchor); $d = 0; $ae = $as
for ($j = $as; $j -lt $mt.Length; $j++) { if ($mt[$j] -eq '{') { $d++ } elseif ($mt[$j] -eq '}') { $d--; if ($d -eq 0) { $ae = $j; break } } }
$ins = $ae + 1; if ($mt[$ins] -eq ',') { $ins++ }
# place after any ship-mods entries already inserted there
while ($true) { $m = [regex]::Match($mt.Substring($ins), '^\s*\{ -- [^\r\n]*\(ship mods\)'); if (-not $m.Success) { break }; $o = $ins + $m.Index + $m.Value.IndexOf('{'); $d = 0; for ($j = $o; $j -lt $mt.Length; $j++) { if ($mt[$j] -eq '{') { $d++ } elseif ($mt[$j] -eq '}') { $d--; if ($d -eq 0) { $ins = $j + 1; break } } }; if ($mt[$ins] -eq ',') { $ins++ } }
if (-not $DryRun) { [IO.File]::WriteAllText($mtPath, $mt.Insert($ins, "$nl$nl`t`t`t$block,"), $enc) }
Log "  + missiontree.lua: $TrnId '$Title' -> $New.scn"
