. "$PSScriptRoot\common.ps1"
$ST = 'C:\BSP\Battlestation Pacifics\MOD\_staging_packs'
$ORIG = 'C:\BSP\Battlestation Pacifics\_backup_KK_original'
$skip = 'Bismarck Scripts','Hannover Scripts','Prinz Eugen script','U-2501 Scripts'
$kVC  = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$oDev = Load-Table "$ORIG\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'
$packFiles = @{}; Get-ChildItem $ST -Recurse -File | % { $k = $_.Name.ToLower(); if (-not $packFiles[$k]) { $packFiles[$k] = @() }; $packFiles[$k] += $_.FullName }
$scripts = Get-ChildItem $ST -Recurse -File -Include *.lua,*.txt | ? { $_.Length -gt 3000 -and $_.FullName -notmatch '\\Weser\\Weser\\Weser\\' -and $skip -notcontains $_.BaseName }
$units = @(); $devs = @()
foreach ($s in $scripts) {
    $t = [IO.File]::ReadAllText($s.FullName, $enc)
    $pack = $s.FullName.Substring($ST.Length + 1).Split('\')[0]
    $vcs = [LuaVC]::Parse($t, 'VehicleClass'); $arc = [LuaVC]::Parse($t, 'ArcadeTable')
    $c = [LuaVC]::StripComments($t)
    $own = @{}; foreach ($d in $arc) { $own[$d.Id] = $d }
    foreach ($d in $arc) {
        $body = $c.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1)
        $isB = $d.Fields.ContainsKey('DamageMin') -or $d.Fields.ContainsKey('V0')
        $k = if ($isB) { $kBul[$d.Id] } else { $kDev[$d.Id] }
        $st = if (-not $k) { 'free' } elseif ((Norm $k.Body) -eq (Norm $body)) { 'identical' } elseif ($k.Comment -eq $d.HeaderComment) { 'stats' } else { 'CLASH' }
        $meshes = [regex]::Matches($body, '"([^"]+\.mmod)"', 'IgnoreCase') | % { $m = $_.Groups[1].Value; $n = [IO.Path]::GetFileName($m).ToLower(); $m + $(if (Test-Path (Join-Path $KK $m)) { '(KK)' } elseif ($packFiles[$n]) { '(pack)' } else { '(NONE)' }) } | sort -u
        $bul = [regex]::Matches($body, '\["Bullet"\]\s*=\s*(\d+)') | % { [int]$_.Groups[1].Value } | sort -u
        $devs += [pscustomobject]@{ Pack = $pack; Script = $s.BaseName; Id = $d.Id; Kind = $(if ($isB) { 'B' } else { 'D' }); Comment = $d.HeaderComment; Status = $st; KK = $(if ($k) { $k.Comment } else { '' }); Meshes = ($meshes -join ' '); Bullets = (($bul | % { "$_" + $(if ($kBul[$_]) { '' } elseif ($own[$_]) { '(own)' } else { '(MISS)' }) }) -join ',') }
    }
    foreach ($v in $vcs) {
        $body = $c.Substring($v.BodyStart, $v.BodyEnd - $v.BodyStart + 1); $r = Get-Refs $body
        $mesh = ($r.Meshes | select -First 1); $mn = if ($mesh) { [IO.Path]::GetFileName($mesh).ToLower() } else { '' }
        $guns = foreach ($g in ($r.Guns | sort -u)) { if ($own[$g]) { "$g(own)" } elseif ($kDev[$g]) { if ($oDev[$g]) { "$g" } else { "$g(KK-new!)" } } else { "$g(MISS)" } }
        $efx = $r.Efx | ? { -not $kEff[$_] }
        $name = ($v.HeaderComment -replace '\s*\d{4}\s*$', '').Trim()
        $dup = $kVC.Values | ? { $_.Comment -and $name.Length -ge 4 -and $_.Comment -match [regex]::Escape(($name -split ' ')[0]) } | % { "$($_.Id)=$($_.Comment)" } | select -First 4
        $units += [pscustomobject]@{ Pack = $pack; Script = $s.BaseName; Id = $v.Id; Comment = $v.HeaderComment; Type = $v.Fields['Type']; Race = $v.Fields['Race']; IdInKK = $(if ($kVC[$v.Id]) { $kVC[$v.Id].Comment } else { '' })
            Mesh = $mesh + $(if (-not $mesh) { '' } elseif (Test-Path (Join-Path $KK $mesh)) { '(KK)' } elseif ($packFiles[$mn]) { '(pack)' } else { '(NONE)' })
            Guns = ($guns -join ','); MissEfx = ($efx -join ','); SimilarKK = ($dup -join '; ') }
    }
}
$units | Export-Csv "$sp\pack_units.csv" -NoType -Encoding utf8
$devs | Export-Csv "$sp\pack_devices.csv" -NoType -Encoding utf8
"=== UNITS ($($units.Count))"
$units | % { "{0,-4} {1,-28} {2,-11} r{3} [{4}] idKK='{5}' mesh={6}`n      guns: {7}  missEfx:[{8}]  similarKK: {9}" -f $_.Id,$_.Comment,$_.Type,$_.Race,$_.Pack.Substring(0,[Math]::Min(10,$_.Pack.Length)),$_.IdInKK,$_.Mesh,$_.Guns,$_.MissEfx,$_.SimilarKK }
"=== DEVICES summary: " + (($devs | group Status | % { "$($_.Name)=$($_.Count)" }) -join ' ')
"=== duplicate device ids across packs with different bodies:"
$devs | group Id | ? { ($_.Group | select -ExpandProperty Comment -Unique).Count -gt 1 } | % { "  $($_.Name): " + (($_.Group | % { "$($_.Script):'$($_.Comment)'" } | sort -u) -join ' | ') } | select -First 30
