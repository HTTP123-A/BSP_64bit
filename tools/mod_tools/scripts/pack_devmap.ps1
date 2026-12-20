# Builds (once) the global device remap for all ship-pack scripts: key "id|hash" -> target id
. "$PSScriptRoot\common.ps1"
$ST = 'C:\BSP\Battlestation Pacifics\MOD\_staging_packs'
$mapFile = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\gd5_device_map.csv'
$skip = 'Bismarck Scripts','Hannover Scripts','Prinz Eugen script','U-2501 Scripts'
$scripts = Get-ChildItem $ST -Recurse -File -Include *.lua,*.txt | ? { $_.Length -gt 3000 -and $_.FullName -notmatch '\\Weser\\Weser\\Weser\\' -and $skip -notcontains $_.BaseName } | sort FullName
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$variants = @{}   # id -> list of hashes
$rows = @()
foreach ($s in $scripts) {
    $t = [IO.File]::ReadAllText($s.FullName, $enc); $c = [LuaVC]::StripComments($t)
    foreach ($d in [LuaVC]::Parse($t, 'ArcadeTable')) {
        $body = $c.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1)
        if ($d.Fields.ContainsKey('DamageMin') -or $d.Fields.ContainsKey('V0')) { throw "bullet entry in $($s.Name) id $($d.Id) - not handled" }
        $h = [BitConverter]::ToString((New-Object Security.Cryptography.MD5CryptoServiceProvider).ComputeHash([Text.Encoding]::UTF8.GetBytes((Norm $body)))).Replace('-', '').Substring(0, 12)
        if (-not $variants[$d.Id]) { $variants[$d.Id] = New-Object System.Collections.Generic.List[string] }
        if (-not $variants[$d.Id].Contains($h)) { $variants[$d.Id].Add($h) }
        $rows += [pscustomobject]@{ Script = $s.BaseName; Id = $d.Id; Hash = $h; Comment = $d.HeaderComment; Identical = ($kDev[$d.Id] -and (Norm $kDev[$d.Id].Body) -eq (Norm $body)) }
    }
}
$used = New-Object System.Collections.Generic.HashSet[int]; foreach ($k in $kDev.Keys) { [void]$used.Add([int]$k) }
$next = 620; $map = @{}
foreach ($r in ($rows | sort Id, Hash)) {
    $key = "$($r.Id)|$($r.Hash)"; if ($map.ContainsKey($key)) { continue }
    if ($r.Identical) { $map[$key] = [pscustomobject]@{ Key = $key; Orig = $r.Id; Target = $r.Id; Action = 'use-KK'; Comment = $r.Comment } ; continue }
    if (-not $kDev[$r.Id] -and $variants[$r.Id].Count -eq 1 -and -not ($map.Values | ? { $_.Target -eq $r.Id })) { $map[$key] = [pscustomobject]@{ Key = $key; Orig = $r.Id; Target = $r.Id; Action = 'add-same-id'; Comment = $r.Comment }; [void]$used.Add($r.Id); continue }
    while ($used.Contains($next)) { $next++ }
    $map[$key] = [pscustomobject]@{ Key = $key; Orig = $r.Id; Target = $next; Action = 'add-remapped'; Comment = $r.Comment }; [void]$used.Add($next); $next++
}
$map.Values | sort Orig, Target | Export-Csv $mapFile -NoType -Encoding utf8
"device map: $($map.Count) variants -> " + (($map.Values | group Action | % { "$($_.Name)=$($_.Count)" }) -join ' ') + "; remapped range " + (($map.Values | ? Action -eq 'add-remapped' | measure Target -Min -Max) | % { "$($_.Minimum)-$($_.Maximum)" })
