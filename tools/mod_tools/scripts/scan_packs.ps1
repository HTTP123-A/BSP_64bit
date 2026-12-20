. "$PSScriptRoot\common.ps1"
Add-Type -AssemblyName System.IO.Compression.FileSystem

$kVC  = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'

# enum ids per enum block
$enumIds = @{}; $enumNames = @{}; $cur = $null
foreach ($l in [IO.File]::ReadAllLines("$KK\universe\library\global.enums", $enc)) {
    if ($l -match '^\s*enum\s+(\w+)') { $cur = $matches[1]; continue }
    if ($cur -and $l -match '^\s*([^\s=]+)\s*=\s*(\d+)') {
        $id = [int]$matches[2]; $nm = $matches[1]
        if (-not $enumIds[$id]) { $enumIds[$id] = @() }; $enumIds[$id] += "$cur.$nm"
        $enumNames["$cur.$nm".ToLower()] = $id
    }
}

$zips = 'Imperium Romanium (Italian Bundle).zip','Le Hornet.zip','Lothringen (1)-20261118T164329Z-1-001.zip',
        'Ushakov-20261118T164410Z-1-001.zip','Viva La Marine Nationale (French Bundle).zip',
        'Weser-20261118T164453Z-1-001.zip','War Navy (German Bundle).zip'
$report = @()
foreach ($z in $zips) {
    $a = [IO.Compression.ZipFile]::OpenRead("C:\BSP\Battlestation Pacifics\MOD\$z")
    $scripts = $a.Entries | ? { $_.Name -match '\.(lua|txt)$' -and $_.Length -gt 1000 }
    $seen = @{}
    foreach ($s in $scripts) {
        $r = New-Object IO.StreamReader($s.Open(), $enc); $t = $r.ReadToEnd(); $r.Close()
        $key = (Norm $t).GetHashCode(); if ($seen[$key]) { continue }; $seen[$key] = 1
        $c = [LuaVC]::StripComments($t)
        $vcs = [LuaVC]::Parse($t, 'VehicleClass')
        $arc = [LuaVC]::Parse($t, 'ArcadeTable')
        foreach ($v in $vcs) {
            $cm = $v.HeaderComment
            $mesh = ([regex]::Match($c.Substring($v.BodyStart, $v.BodyEnd - $v.BodyStart), '"([^"]+\.mmod)"', 'IgnoreCase')).Groups[1].Value
            $k = $kVC[$v.Id]
            $report += [pscustomobject]@{ Pack = $z.Split('(-')[0].Trim().Replace('.zip',''); File = $s.Name; Kind = 'Vehicle'; Id = $v.Id; Comment = $cm
                Type = $v.Fields['Type']; KKUses = $(if ($k) { "VC:" + $k.Comment } else { '' }) + $(if ($enumIds[$v.Id]) { " ENUM:" + ($enumIds[$v.Id] -join ',') } else { '' }); Status = $(if ($k -or $enumIds[$v.Id]) { 'CLASH' } else { 'free' }); Mesh = $mesh }
        }
        foreach ($d in $arc) {
            $isBullet = $d.Fields.ContainsKey('DamageMin') -or $d.Fields.ContainsKey('V0')
            $tbl = if ($isBullet) { $kBul } else { $kDev }
            $k = $tbl[$d.Id]
            $body = $c.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1)
            $st = if (-not $k) { 'new-free' } elseif ((Norm $k.Body) -eq (Norm $body)) { 'identical' } elseif ($k.Comment -eq $d.HeaderComment) { 'same-name-diff-stats' } else { 'CLASH' }
            $bref = ([regex]::Match($body, '\["Bullet"\]\s*=\s*(\d+)')).Groups[1].Value
            $bst = ''
            if ($bref) { $bst = if ($kBul[[int]$bref]) { "bullet $bref ok(" + $kBul[[int]$bref].Comment + ")" } else { "bullet $bref MISSING" } }
            $report += [pscustomobject]@{ Pack = $z.Split('(-')[0].Trim().Replace('.zip',''); File = $s.Name; Kind = $(if ($isBullet) { 'Bullet' } else { 'Device' }); Id = $d.Id; Comment = $d.HeaderComment
                Type = $d.Fields['Type']; KKUses = $(if ($k) { $k.Comment } else { '' }); Status = $st; Mesh = $bst }
        }
    }
    $a.Dispose()
}
$report | Export-Csv "$sp\pack_scan.csv" -NoType -Encoding utf8
$report
