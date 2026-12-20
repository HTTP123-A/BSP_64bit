# Helpers: read weapon slots from .mmod (AuxP/Identifier "slot"/Points) and platforms from a VehicleClass body
. "$PSScriptRoot\common.ps1"
function Get-MeshSlots([string]$path) {
    $b = [IO.File]::ReadAllBytes($path); $s = $enc.GetString($b); $res = New-Object System.Collections.Generic.List[object]
    $i = 0; $n = 0
    while (($i = $s.IndexOf('AuxP', $i)) -ge 0) {
        $idp = $s.IndexOf('Identifier', $i); if ($idp -lt 0 -or $idp - $i -gt 16) { $i += 4; continue }
        $len = [BitConverter]::ToInt32($b, $idp + 14); $ident = $enc.GetString($b, $idp + 18, $len); $slotNo = [BitConverter]::ToInt32($b, $idp + 18 + $len)
        $pp = $s.IndexOf('Points', $idp); if ($pp -lt 0 -or $pp - $idp -gt 60) { $i += 4; continue }
        $cnt = [BitConverter]::ToInt32($b, $pp + 6); $f = for ($k = 0; $k -lt 9; $k++) { [BitConverter]::ToSingle($b, $pp + 10 + 4 * $k) }
        $n++
        $ax = @(($f[3] - $f[0]), ($f[5] - $f[2])); $az = @(($f[6] - $f[0]), ($f[8] - $f[2]))
        $res.Add([pscustomobject]@{ Index = $slotNo; Order = $n; Ident = $ident; X = [math]::Round($f[0], 2); Y = [math]::Round($f[1], 2); Z = [math]::Round($f[2], 2)
            AxisX = "$([math]::Round($ax[0],2)),$([math]::Round($ax[1],2))"; AxisZ = "$([math]::Round($az[0],2)),$([math]::Round($az[1],2))"; Yaw = [math]::Round([math]::Atan2($az[0], $az[1]) * 57.2958) })
        $i = $pp + 10 + 36
    }
    $res
}
function Get-Platforms([string]$body) {
    $c = [LuaVC]::StripComments($body); $m = [regex]::Match($c, '\["Platforms"\]\s*=\s*\{'); if (-not $m.Success) { return @() }
    $o = $m.Index + $m.Length - 1; $d = 0; $res = @(); $i = $o
    for (; $i -lt $c.Length; $i++) {
        $ch = $c[$i]
        if ($ch -eq '{') { $d++; if ($d -eq 2) { $k = [regex]::Match($c.Substring([Math]::Max(0, $i - 30), [Math]::Min(30, $i)), '\[(\d+)\]\s*=\s*$'); $start = $i; $key = if ($k.Success) { [int]$k.Groups[1].Value } else { -1 } } }
        elseif ($ch -eq '}') { if ($d -eq 2) { $pb = $c.Substring($start, $i - $start + 1)
                $gun = ([regex]::Match($pb, '\["Gun"\]\s*=\s*\{[^}]*?=\s*(\d+)')).Groups[1].Value
                $w = [regex]::Matches($pb, '\["(Min|Max)HorzAngle"\]\s*=\s*([^,\r\n]+)') | % { "$($_.Groups[1].Value)=$($_.Groups[2].Value.Trim())" }
                $res += [pscustomobject]@{ Key = $key; Gun = $gun; Name = ([regex]::Match($pb, '\["Name"\]\s*=\s*"([^"]*)"')).Groups[1].Value; Windows = ($w -join ' '); Raw = $pb } }
            $d--; if ($d -eq 0) { break } }
        elseif ($ch -eq '"') { $i++; while ($i -lt $c.Length -and $c[$i] -ne '"') { $i++ } }
    }
    $res
}
