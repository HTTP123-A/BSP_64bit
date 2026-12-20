param([switch]$Apply)
# Builds per-device rotation speed / reload floors by nation + calibre + mount, writes report CSV and (with -Apply) a Lua block at the end of deviceclasses.lua
. "$PSScriptRoot\common.ps1"
$devPath = "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua"
$kDev = Load-Table $devPath 'ArcadeTable'; $kVC = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$shipTypes = 'BattleShip|Cruiser|Destroyer|MotherShip|Submarine|TorpedoBoat|LandingShip|Cargo|Tanker|Transport'
$users = @{}
foreach ($v in $kVC.Values) { if ($v.Fields['Type'] -notmatch "^($shipTypes)") { continue }
    foreach ($g in ((Get-Refs $v.Body).Guns | sort -u)) { if (-not $users[[int]$g]) { $users[[int]$g] = New-Object System.Collections.Generic.List[string] }; $users[[int]$g].Add("$($v.Fields['Race'])|$($v.Comment)") } }
function Caliber($s) {
    if ($s -match '(\d+(?:\.\d+)?)\s*mm') { return [double]$matches[1] }
    if ($s -match '(\d+(?:\.\d+)?)\s*cm\b') { return [double]$matches[1] * 10 }
    if ($s -match "(\d+(?:\.\d+)?)\s*(?:''|`"|inch|in\b|pdr)") { $x = [double]$matches[1]; if ($s -match 'pdr') { return 40 }; return [math]::Round($x * 25.4) }
    return 0 }
function Rad([double]$deg) { [math]::Round($deg / 57.2958, 3) }
$out = foreach ($d in $kDev.Values) {
    $f = $d.Fields; if (-not $f['HorzRotSpeed']) { continue }
    $id = [int]$d.Id; $u = $users[$id]; if (-not $u) { continue }                       # not used by any ship
    $func = "$($f['Function'])"; $type = "$($f['Type'])"; $name = ("$($d.Comment) $($f['Name'])").Trim()
    if ($func -match 'TORPEDO|CATAPULT|DEPTHCHARGE|BOMBPLATFORM' -or $type -match 'Bomb|Catapult|Torpedo|Depth|Mine') { continue }
    if ($name -match '(?i)rocket|asroc|tartar|rim-|rur|missile|\bsam\b|\basm\b|ciws|phalanx|bbrtt|hedgehog|projector') { continue }
    $mesh = ([regex]::Match($d.Body, '"models/devices/([^/"]+)/', 'IgnoreCase')).Groups[1].Value.ToLower()
    $nat = switch -regex ($mesh) { '^ussr' { 'SU'; break } '^us' { 'US'; break } '^japan' { 'JP'; break } '^kms' { 'DE'; break } '^(rn|uk)' { 'UK'; break } '^italy' { 'IT'; break } '^france' { 'FR'; break } default { '' } }
    if (-not $nat) { $r = ($u | % { $_.Split('|')[0] } | group | sort Count -Desc | select -First 1).Name; $nat = switch ($r) { '1' { 'JP' } '3' { 'UK' } '4' { 'DE' } default { 'US' } } }
    $cal = Caliber $name; if (-not $cal) { $b = ([regex]::Match($d.Body, '\["Bullet"\]\s*=\s*(\d+)')).Groups[1].Value; if ($b) { $cal = Caliber "$($kBul[[int]$b].Comment)" } }
    $multi = $name -match '(?i)triple|3X|quad|4X|vierling|twin|double|dual|2X'
    $isDP = $func -match 'FLAK' -or $name -match '(?i)\bDP\b|\bHA\b|flak|dual purpose'
    $modern = $name -match '(?i)19[5-9]\d|20[0-2]\d|mk ?42|oto|mk45|5in54|57mm|76mm'
    # ---- category -> target deg/s (H, V) and reload floor (s)
    if ($func -match 'AAMACHINEGUN' -or ($cal -gt 0 -and $cal -le 25)) {
        $cat = 'AA <=25mm'; $h = switch ($nat) { 'JP' { if ($multi) { 35 } else { 55 } } 'DE' { if ($multi) { 45 } else { 60 } } 'US' { 70 } 'UK' { 65 } default { 50 } }; $v = $h; $floor = 0
        if ($cal -gt 25 -and $cal -le 60) { $cat = 'AA 28-60mm (MG class)'; $h = switch ($nat) { 'US' { 50 } 'UK' { 40 } 'DE' { if ($multi) { 30 } else { 45 } } 'JP' { 30 } default { 40 } }; if ($modern) { $h = 50 }; $v = [math]::Round($h * 0.8) }
    } elseif ($cal -gt 25 -and $cal -le 60) {
        $cat = 'AA 28-60mm'; $h = switch ($nat) { 'US' { 50 } 'UK' { 40 } 'DE' { if ($multi) { 30 } else { 45 } } 'JP' { 30 } 'IT' { 40 } default { 40 } }; if ($modern) { $h = 50 }; $v = [math]::Round($h * 0.8); $floor = 0
    } elseif (($cal -gt 60 -and $cal -le 130) -or ($cal -eq 0 -and $func -match 'LIGHTARTILLERY|FLAK')) {
        if ($isDP) { $cat = 'DP/HA 75-130mm'; $h = switch ($nat) { 'US' { 30 } 'JP' { 20 } 'DE' { 18 } 'UK' { 20 } 'IT' { 25 } default { 20 } }; $v = [math]::Round($h * 0.7); $floor = 3 }
        else { $cat = 'Low-angle 75-130mm'; $h = 15; $v = 12; $floor = 3 }
        if ($modern) { $h = 40; $v = 30; $floor = 1 }
    } elseif ($cal -gt 130 -and $cal -le 160) { $cat = 'Medium 131-160mm'; $h = if ($isDP) { 16 } else { 14 }; $v = 10; $floor = 6 }
    elseif ($cal -gt 160 -and $cal -le 260) { $cat = 'Cruiser 161-260mm'; $h = 12; $v = 10; $floor = 11 }
    elseif ($cal -gt 260 -and $cal -le 330) { $cat = 'Heavy 261-330mm'; $h = 10; $v = 8; $floor = 15 }
    elseif ($cal -gt 330) { $cat = 'Battleship >330mm'; $h = if ($nat -eq 'JP') { 7 } else { 8 }; $v = if ($nat -eq 'JP') { 7 } else { 8 }; $floor = 24 }
    else { continue }
    $H0 = [double]$f['HorzRotSpeed']; $V0 = [double]$f['VertRotSpeed']
    $H1 = [math]::Min($H0, (Rad $h)); $V1 = if ($V0 -gt 0) { [math]::Min($V0, (Rad $v)) } else { $V0 }
    $rel = @([regex]::Matches($d.Body, '\["ReloadTime"\]\s*=\s*([\d\.]+)') | % { [double]$_.Groups[1].Value })
    $relMin = if ($rel.Count) { ($rel | measure -Minimum).Minimum } else { $null }
    [pscustomobject]@{ Id = $id; Name = $name; Nat = $nat; Cal = $cal; Cat = $cat; Func = $func
        H_old_deg = [math]::Round($H0 * 57.2958, 1); H_new_deg = [math]::Round($H1 * 57.2958, 1); V_old_deg = [math]::Round($V0 * 57.2958, 1); V_new_deg = [math]::Round($V1 * 57.2958, 1)
        H_new = $H1; V_new = $V1; Reload_old = $relMin; Reload_floor = $(if ($floor -and $relMin -ne $null -and $relMin -lt $floor) { $floor } else { '' })
        Ships = ($u | % { $_.Split('|')[1] } | sort -u | select -First 4) -join '; ' }
}
$out = $out | sort Cat, Nat, Id
$report = 'C:\BSP\Battlestation Pacifics\MOD\gun_tuning_report.csv'
$out | select Id, Nat, Cal, Cat, Name, H_old_deg, H_new_deg, V_old_deg, V_new_deg, Reload_old, Reload_floor, Ships | Export-Csv $report -NoType -Encoding utf8
"tuned guns: $($out.Count) -> report $report"
$out | group Cat | sort Name | % { $g = $_.Group; "  {0,-24} n={1,3}  H {2,6:N0} -> {3,5:N0} deg/s avg   reload floors applied: {4}" -f $_.Name, $g.Count, ($g | measure H_old_deg -Average).Average, ($g | measure H_new_deg -Average).Average, ($g | ? { $_.Reload_floor } | measure).Count }
if ($Apply) {
    $nl = "`r`n"; $inv = [Globalization.CultureInfo]::InvariantCulture
    $rot = ($out | ? { $_.H_new_deg -lt $_.H_old_deg -or $_.V_new_deg -lt $_.V_old_deg } | % { "`t[$($_.Id)] = { $($_.H_new.ToString($inv)), $($_.V_new.ToString($inv)) },`t-- $($_.Nat) $($_.Cat): $($_.Name -replace '[\r\n]', ' ')" }) -join $nl
    $rel = ($out | ? { $_.Reload_floor } | % { "`t[$($_.Id)] = $($_.Reload_floor),`t-- $($_.Name -replace '[\r\n]', ' ') (was $($_.Reload_old)s)" }) -join $nl
    $block = @"


-- [GUN TUNING $(Get-Date -f yyyy-MM-dd)] generated by Claude: slower, nation/calibre-based turret rotation + reload floors for ship guns.
-- Report: MOD\gun_tuning_report.csv. To revert: delete everything from this line to the end of the file.
local GT_ENABLE_ROTATION = true
local GT_ENABLE_RELOAD = true
local GT_ROT = {	-- [deviceId] = { HorzRotSpeed, VertRotSpeed } in rad/s
$rot
}
local GT_RELOAD_FLOOR = {	-- [deviceId] = minimum ReloadTime in seconds
$rel
}
if GT_ENABLE_ROTATION then
	for id, v in pairs(GT_ROT) do
		local d = ArcadeTable[id]
		if d then d["HorzRotSpeed"] = v[1]; d["VertRotSpeed"] = v[2] end
	end
end
if GT_ENABLE_RELOAD then
	for id, m in pairs(GT_RELOAD_FLOOR) do
		local d = ArcadeTable[id]
		if d and type(d["Bullet"]) == "table" then
			for _, b in pairs(d["Bullet"]) do
				if type(b) == "table" and type(b["ReloadTime"]) == "number" and b["ReloadTime"] < m then b["ReloadTime"] = m end
			end
		end
	end
end
-- [END GUN TUNING]
"@
    $t = [IO.File]::ReadAllText($devPath, $enc)
    if ($t.Contains('[GUN TUNING')) { throw 'gun tuning block already present' }
    [IO.File]::WriteAllText($devPath, $t.TrimEnd() + $block + $nl, $enc)
    "applied block: $(($rot -split $nl).Count) rotation entries, $(if ($rel) { ($rel -split $nl).Count } else { 0 }) reload floors"
}
