# Extends gd5_device_map.csv with the devices of one staging pack (keeps existing rows).
param([string]$Pack = 'carolrandom', [string[]]$SkipScripts = @('Hoffmann scripts'))
. "$PSScriptRoot\common.ps1"
$ST = 'C:\BSP\Battlestation Pacifics\MOD\_staging_packs'
$mapFile = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\gd5_device_map.csv'
$rows = @(Import-Csv $mapFile); $map = @{}; foreach ($r in $rows) { $map[$r.Key] = $r }
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$used = New-Object System.Collections.Generic.HashSet[int]; foreach ($k in $kDev.Keys) { [void]$used.Add([int]$k) }; foreach ($r in $rows) { [void]$used.Add([int]$r.Target) }
$next = 620; $new = @()
$scripts = Get-ChildItem -LiteralPath "$ST\$Pack" -Recurse -File | ? { $_.Extension -match '^\.(lua|txt)$' -and $_.Length -gt 3000 -and $SkipScripts -notcontains $_.BaseName } | sort FullName
foreach ($s in $scripts) {
    $t = [IO.File]::ReadAllText($s.FullName, $enc); $c = [LuaVC]::StripComments($t)
    foreach ($d in [LuaVC]::Parse($t, 'ArcadeTable')) {
        $body = $c.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1)
        $h = [BitConverter]::ToString((New-Object Security.Cryptography.MD5CryptoServiceProvider).ComputeHash([Text.Encoding]::UTF8.GetBytes((Norm $body)))).Replace('-', '').Substring(0, 12)
        $key = "$($d.Id)|$h"; if ($map.ContainsKey($key)) { "  known  $key -> $($map[$key].Target) ($($s.BaseName))"; continue }
        if ($kDev[$d.Id] -and (Norm $kDev[$d.Id].Body) -eq (Norm $body)) { $row = [pscustomobject]@{ Key = $key; Orig = $d.Id; Target = $d.Id; Action = 'use-KK'; Comment = $d.HeaderComment } }
        elseif (-not $used.Contains([int]$d.Id)) { $row = [pscustomobject]@{ Key = $key; Orig = $d.Id; Target = $d.Id; Action = 'add-same-id'; Comment = $d.HeaderComment }; [void]$used.Add([int]$d.Id) }
        else { while ($used.Contains($next)) { $next++ }; $row = [pscustomobject]@{ Key = $key; Orig = $d.Id; Target = $next; Action = 'add-remapped'; Comment = $d.HeaderComment }; [void]$used.Add($next) }
        $map[$key] = $row; $new += $row; "  NEW    $key -> $($row.Target) [$($row.Action)] $($row.Comment) ($($s.BaseName))"
    }
}
($rows + $new) | select Key, Orig, Target, Action, Comment | Export-Csv $mapFile -NoType -Encoding utf8
"map rows: $($rows.Count) + $($new.Count) new"
