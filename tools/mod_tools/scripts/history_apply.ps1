param([switch]$Apply)
. 'C:\BSP\Battlestation Pacifics\MOD\tools\scripts\common.ps1'
if(Get-Process battlestationspacific -ErrorAction SilentlyContinue){ throw 'game dang chay' }
$Gm='C:\BSP\BSP_Source\out\game'; $rel='universe\scenes\missions'; $bk='C:\BSP\Battlestation Pacifics\_backup_KK_original\pre_HISTORY'
$txt=@{}   # game-relative path -> new text
function Get-T($p){ if(!$txt.ContainsKey($p)){ $txt[$p]=[IO.File]::ReadAllText("$Gm\$p",$enc) }; $txt[$p] }
$log=New-Object System.Collections.ArrayList; $script:err=0
# --- ships
$c=Import-Csv 'C:\BSP\Battlestation Pacifics\MOD\tools\history_changes.csv' | ?{ $_.g -notmatch 'Kusen' }
foreach($r in $c){ $p="$rel\$($r.f)"; $x=Get-T $p; $mm=[regex]::Match($x,'(?s)\nentity "'+[regex]::Escape($r.n)+'" \(\w+\) \{.*?\n ?\}'); if(!$mm.Success){ "NOENT $p $($r.n)"; $script:err++; continue }
  $e=$mm.Value; $rx=[regex]('(Type = E\s+ShipClasses : )'+$r.old+'(?=\s)'); if($rx.Matches($e).Count -ne 1){ "COUNT $p $($r.n) $($rx.Matches($e).Count)"; $script:err++; continue }
  $e2=$rx.Replace($e,('${1}'+$r.new)); $txt[$p]=$x.Substring(0,$mm.Index)+$e2+$x.Substring($mm.Index+$mm.Length) }
"ships $(@($c).Count)"
# --- planes in scenes: entity filter, map
function Set-Pl($f,$nameRx,$map2,$minCount){ $p="$rel\$f"; $x=Get-T $p; $n=0
  $x2=[regex]::Replace($x,'(?s)\nentity "([^"]*)" \((MotherShipGen|PlaneSquadronGen)\) \{.*?\n ?\}',[Text.RegularExpressions.MatchEvaluator]{ param($mz) if($mz.Groups[1].Value -notmatch $nameRx){ return $mz.Value }; $v=$mz.Value
    foreach($k in $map2.Keys){ $has=$v -match ('PlaneClasses : '+$map2[$k]+'\b')
      $v=[regex]::Replace($v,('(?s)("(?:PlaneStock|Slot) \d+" \{)([^}]*?)(Type = E\s+PlaneClasses : )'+$k+'(?=\s)'),[Text.RegularExpressions.MatchEvaluator]{ param($q) if($k -eq 'Jill' -and $q.Groups[1].Value -match 'PlaneStock' -and $q.Groups[2].Value -match 'PlaneCount :\s*"?\s*0\b'){ return $q.Value }; $script:pn++; $q.Groups[1].Value+$q.Groups[2].Value+$q.Groups[3].Value+$map2[$k] })
      if($mz.Groups[2].Value -eq 'PlaneSquadronGen'){ $v=[regex]::Replace($v,('(Type = E\s+PlaneClasses : )'+$k+'(?=\s)'),{ param($q) $script:pn++; $q.Groups[1].Value+$map2[$k] }) } }
    return $v })
  $txt[$p]=$x2 }
$script:pn=0
$jobs=@(
 @('bsm\bsm_04_vengance_at_luzon.scn','.',@{Avenger='Devastator'}),
 @('bsm\bsm_08_strike_on_tulagi.scn','.',@{Avenger='Devastator'}),
 @('bsm\bsm_09_battle_of_the_coral_sea.scn','.',@{Avenger='Devastator'}),
 @('bsm\bsm_10_turning_point_at_midway.scn','^Yorktown',@{Avenger='Devastator'}),
 @('bsm\bsm_11_endgame_at_midway.scn','.',@{Avenger='Devastator'}),
 @('COTP-IJN\ijn_04_coral_sea.scn','.',@{Judy='Kate'}),
 @('ijn\JM\ijn_04_coral_sea.scn','.',@{Judy='Kate'}),
 @('COTP-IJN\PRCPIJN\ijn_04_coral_sea.scn','.',@{Judy='Kate';Avenger='Devastator'}),
 @('COTP-IJN\PRCPIJN\prcpijn_04_coral_sea.scn','.',@{Judy='Kate';Avenger='Devastator'}),
 @('COTP-IJN\ijn_06_prelude_to_midway.scn','.',@{Avenger='Devastator'}),
 @('ijn\JM\ijn_06_prelude_to_midway.scn','.',@{Avenger='Devastator'}),
 @('COTP-IJN\PRCPIJN\ijn_06_prelude_to_midway.scn','.',@{Avenger='Devastator'}),
 @('COTP-IJN\ijn_07_invasion_of_midway.scn','^(Yorktown|Enterprise|Hornet|Wasp|Saratoga|Lexington)',@{Avenger='Devastator'}),
 @('ijn\JM\ijn_07_invasion_of_midway.scn','^(Yorktown|Enterprise|Hornet|Wasp|Saratoga|Lexington)',@{Avenger='Devastator'}),
 @('COTP-IJN\PRCPIJN\ijn_07_invasion_of_midway.scn','^(Yorktown|Enterprise|Hornet|Wasp|Saratoga|Lexington)',@{Avenger='Devastator'}),
 @('COTP-IJN\PRCPIJN\prcpijn_07_invasion_of_midway.scn','^(Yorktown|Enterprise|Hornet|Wasp|Saratoga|Lexington)',@{Avenger='Devastator'}),
 @('COTP-IJN\PRCPIJN\prcpijn_midway.scn','^(Yorktown|Enterprise|Hornet|Wasp|Saratoga|Lexington)',@{Avenger='Devastator'}),
 @('ijn\ijn_1_pearl.scn','^Enterprise',@{Avenger='Devastator'}),
 @('usn\LOMP\01_saving_force_z.scn','^Hermes',@{Avenger='Swordfish'}),
 @('COTP-USN\PRCPUS\prcp_01_eastern.scn','^(Ryujo|Shokaku|Zuikaku)',@{Raiden='Zero';Jill='Kate';Judy='Val'}),
 @('COTP-USN\PRCPUS\usn_01_battle_of_eastern_solomons.scn','^(Ryujo|Shokaku|Zuikaku)',@{Raiden='Zero';Jill='Kate';Judy='Val'}),
 @('ijn\ESMP\01_coral_sea.scn','^Shoho',@{Raiden='Zero';Jill='Kate';Judy='Val'}))
foreach($j in $jobs){ $b0=$script:pn; Set-Pl $j[0] $j[1] $j[2]; $k=$script:pn-$b0; "planes $($j[0]) +$k"; if($k -eq 0){ $script:err++ } }
# --- scripts
function Rep-T($p,$from,$to,$n){ $x=Get-T $p; $k=([regex]::Matches($x,[regex]::Escape($from))).Count; if($n -and $k -ne $n){ "LUA $p '$from' x$k (cho $n)"; $script:err++ } else { "LUA $p '$from' x$k" }; $txt[$p]=$x.Replace($from,$to) }
Rep-T 'scripts\missions\bsm\bsm_04_vengance_at_luzon.lua' 'PrepareClass(113) -- Avenger' 'PrepareClass(112) -- Devastator' 1
Rep-T 'scripts\missions\bsm\bsm_11_endgame_at_midway.lua' 'PrepareClass(113) -- Avenger' 'PrepareClass(112) -- Devastator' 1
Rep-T 'scripts\missions\bsm\bsm_11_endgame_at_midway.lua' 'AddAirBasePlanes(unit, 113,' 'AddAirBasePlanes(unit, 112,' 3
foreach($p in 'scripts\missions\COTP-IJN\jm07.lua','scripts\missions\ijn\JM\jm07.lua','scripts\missions\COTP-IJN\PRCPIJN\jm07.lua','scripts\missions\COTP-IJN\PRCPIJN\prcpjm07.lua'){ Rep-T $p 'otherClassIDs = {108,113}' 'otherClassIDs = {108,112}' 3 }
# --- enums
$ep='universe\library\global.enums'; $en=Get-T $ep; if($en -notmatch 'SmallFisher'){ $k=[regex]::Matches($en,'(?m)^(\s*)LibertyTanker(\s*)=976').Count; if($k -ne 2){ "ENUM x$k"; $script:err++ }; $txt[$ep]=[regex]::Replace($en,'(?m)^(\t*)LibertyTanker(\s*)=976',('${1}Trawler${2}=988'+"`r`n"+'${1}SmallFisher${2}=989'+"`r`n"+'${1}LibertyTanker${2}=976')) }
foreach($nm in ($c|%{$_.new}|select -Unique)){ $k=[regex]::Matches($txt[$ep],"(?m)^\s*$nm\s*=").Count; if($k -lt 2){ "ENUMNAME $nm x$k"; if($k -eq 0){$script:err++} } }
foreach($nm in 'Devastator','Swordfish','Kate','Val','Zero'){ if($txt[$ep] -notmatch "(?m)^\s*$nm\s*="){ "PLANE ENUM $nm"; $script:err++ } }
"errors $($script:err); files $($txt.Count)"
if($Apply -and !$script:err){ $w=0; foreach($p in $txt.Keys){ $o=[IO.File]::ReadAllText("$Gm\$p",$enc); if($o -eq $txt[$p]){continue}; $b1="$bk\$p"; New-Item -ItemType Directory -Force (Split-Path $b1)|Out-Null; if(!(Test-Path $b1)){ Copy-Item "$Gm\$p" $b1 }; [IO.File]::WriteAllText("$Gm\$p",$txt[$p],$enc); $w++ }; "written $w" }

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
