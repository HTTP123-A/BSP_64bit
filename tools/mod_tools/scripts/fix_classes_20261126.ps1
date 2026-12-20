# 2026-11-26 fixes after the first test on the new machine (backup pre_CLASSFIX):
#  - SMIcon for boats that had none (shipyard wheel showed the "Error!" texture)
#  - camera further out for long mod ships (the ship did not fit on screen)
#  - Typhoon / Akula / Kilo: Length, Width, Height, Mass and camera back to the stock submarine template
#    (every stock sub uses Length 100 / Width 8-12 whatever its real size; Typhoon had 175 / 23 and steered in circles)
param([switch]$DryRun)
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestation' }) { throw 'close the game first' }
$G = 'C:\BSP\BSP_Source\out\game'; $rel = 'scripts\datatables\autoload\vehicleclasses.lua'
$bk = "C:\BSP\Battlestation Pacifics\_backup_KK_original\pre_CLASSFIX\$rel"
if (-not ('LuaCheck' -as [type])) { Add-Type -Path 'C:\BSP\Battlestation Pacifics\MOD\tools\scripts\LuaCheck.cs' }
$enc = [Text.Encoding]::GetEncoding(28591)
if (-not (Test-Path $bk)) { New-Item -ItemType Directory -Force (Split-Path $bk) | Out-Null; Copy-Item "$G\$rel" $bk }
$t = [IO.File]::ReadAllText($bk, $enc)   # always start from the backup so the script can be re-run

function Get-Block([string]$id) { $m = [regex]::Match($script:t, "(?s)(\r?\nVehicleClass\[\s*$id\s*\]\s*=)(.*?)(?=\r?\nVehicleClass\[|\z)"); if (-not $m.Success) { throw "class $id not found" }; $m }
function Set-Fields([int]$id, [hashtable]$kv) {
    $m = Get-Block $id; $b = $m.Groups[2].Value; $log = @()
    foreach ($k in $kv.Keys) {
        $v = $kv[$k]; $val = if ($v -is [string]) { "`"$v`"" } else { [string]$v }
        $re = "(?m)^(\t\[`"$k`"\]\s*=\s*)([^,\r\n]+)(,)"
        $old = [regex]::Match($b, $re)
        if ($old.Success) { $log += "$k $($old.Groups[2].Value) -> $val"; $b = [regex]::Replace($b, $re, { param($x) $x.Groups[1].Value + $val + $x.Groups[3].Value }, 1) }
        else { $log += "$k (new) $val"; $b = [regex]::Replace($b, '(?m)^(\t\["Comment"\][^\r\n]*\r?\n)', { param($x) $x.Groups[1].Value + "`t[`"$k`"] = $val,`r`n" }, 1) }
    }
    $script:t = $script:t.Substring(0, $m.Groups[2].Index) + $b + $script:t.Substring($m.Groups[2].Index + $m.Groups[2].Length)
    "{0}: {1}" -f $id, ($log -join '; ')
}

# 1. shipyard icons
$icons = @{ 246 = 'fishing_sm'; 628 = 'junk_sm'; 988 = 'fishing_sm'; 989 = 'fishing_sm'; 990 = 'motorboat_sm'; 991 = 'motorboat_sm' }
foreach ($id in $icons.Keys) { Set-Fields $id @{ SMIcon = "gui/units/$($icons[$id]).tga" } }

# 2. camera for long ships: front 1.3 x model length, side 1.1 x, vertical +20 % (never closer than before)
$len = @{ 968 = 144; 975 = 144; 976 = 144; 992 = 115; 969 = 154; 977 = 186; 978 = 173; 979 = 180; 982 = 253; 985 = 138 }   # 984 keeps the stock Iowa camera
foreach ($id in $len.Keys) {
    $b = (Get-Block $id).Groups[2].Value; $cur = @{}; foreach ($k in 'CameraDistanceFront', 'CameraDistanceSide', 'CameraDistanceVertical') { $cur[$k] = [double][regex]::Match($b, "\[`"$k`"\]\s*=\s*([\d.]+)").Groups[1].Value }
    Set-Fields $id @{ CameraDistanceFront = [int][Math]::Max($cur.CameraDistanceFront, [Math]::Round(1.3 * $len[$id])); CameraDistanceSide = [int][Math]::Max($cur.CameraDistanceSide, [Math]::Round(1.1 * $len[$id])); CameraDistanceVertical = [int][Math]::Round(1.2 * $cur.CameraDistanceVertical) }
}

# 3. submarines on the stock template (I-400 = biggest stock sub: 100 / 12 / 7, mass 6560, camera 110 on all three axes)
Set-Fields 974 @{ Length = 100; Width = 12; Height = 7; Mass = 6560; CameraDistanceFront = 150; CameraDistanceSide = 150; CameraDistanceVertical = 150 }
Set-Fields 986 @{ Length = 100; Width = 8; Height = 5; CameraDistanceFront = 110; CameraDistanceSide = 110; CameraDistanceVertical = 110 }
Set-Fields 987 @{ Length = 100; Width = 8; Height = 4; CameraDistanceFront = 70; CameraDistanceSide = 70; CameraDistanceVertical = 70 }

$er = [LuaCheck]::Check($t); if ($er) { throw "LuaCheck: $er" }
if ($DryRun) { 'dry run, nothing written' } else { [IO.File]::WriteAllText("$G\$rel", $t, $enc); "written, LuaCheck OK" }

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
