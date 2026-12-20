# Bat/tat ban model mod cho cac tau dung trong nhiem vu (Kantai Kessen).
# Cach dung (thoat game truoc):
#   powershell -ExecutionPolicy Bypass -File swap_models.ps1 status
#   powershell -ExecutionPolicy Bypass -File swap_models.ps1 mod        # nhiem vu dung ban mod
#   powershell -ExecutionPolicy Bypass -File swap_models.ps1 original   # tra ve ban goc
# Co che: hoan doi noi dung VehicleClass (va muc unitlib) giua ID goc (Main) va ID ban mod (Alt).
# ID khong doi, nen script nhiem vu va file .scn khong can sua. Chay 2 lan la tra lai nhu cu.
param([ValidateSet('status', 'mod', 'original')][string]$Mode = 'status', [string[]]$Only = @())

$KK = 'C:\BSP\BSP_Source\out\game'
$Pairs = @(
    @{ Name = 'Akagi';    Main = 50; Alt = 967; ModMesh = 'models/ships/japan/Akagi2.mmod' }
    @{ Name = 'Yorktown'; Main = 2;  Alt = 890; ModMesh = 'models/ships/us/Hornet.mmod' }
)
$enc = [Text.Encoding]::GetEncoding(28591)
$vcPath = "$KK\scripts\datatables\autoload\vehicleclasses.lua"; $ulPath = "$KK\scripts\datatables\unitlib.lua"
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'

function Get-BlockEnd([string]$s, [int]$open) {
    # matching '}' for the '{' at $open; skips "strings", --line comments and --[[ ]] / --[==[ ]==] blocks
    $d = 0; $i = $open
    while ($i -lt $s.Length) {
        $c = $s[$i]
        if ($c -eq '"') { $i++; while ($i -lt $s.Length -and $s[$i] -ne '"') { if ($s[$i] -eq '\') { $i++ }; $i++ } }
        elseif ($c -eq '-' -and $i + 1 -lt $s.Length -and $s[$i + 1] -eq '-') {
            $m = [regex]::Match($s.Substring($i + 2, [Math]::Min(10, $s.Length - $i - 2)), '^\[(=*)\[')
            if ($m.Success) { $close = ']' + $m.Groups[1].Value + ']'; $j = $s.IndexOf($close, $i); if ($j -lt 0) { throw 'unclosed long comment' }; $i = $j + $close.Length - 1 }
            else { $j = $s.IndexOf("`n", $i); if ($j -lt 0) { $j = $s.Length }; $i = $j }
        }
        elseif ($c -eq '{') { $d++ }
        elseif ($c -eq '}') { $d--; if ($d -eq 0) { return $i } }
        $i++
    }
    throw "no matching brace from $open"
}
function Get-VC([string]$t, [int]$id) {
    $ms = [regex]::Matches($t, "(?m)^VehicleClass\[$id\]\s*=\s*(--[^\r\n]*)?\r?\n\s*\{")
    if ($ms.Count -ne 1) { throw "VehicleClass[$id]: expected 1 definition, found $($ms.Count)" }
    $m = $ms[0]; $open = $m.Index + $m.Length - 1
    [pscustomobject]@{ HeadStart = $m.Index; Header = $m.Groups[1].Value; Open = $open; Close = (Get-BlockEnd $t $open) }
}
function Get-UL([string]$t, [int]$id) {
    $ms = [regex]::Matches($t, "\[""VehicleClass""\]\s*=\s*$id\s*,"); if ($ms.Count -ne 1) { return $null }
    $o = $t.LastIndexOf('{', $ms[0].Index); [pscustomobject]@{ Open = $o; Close = (Get-BlockEnd $t $o) }
}
function Swap-Ranges([string]$t, $a, $b) {
    # a,b: @{S=start;E=end inclusive;New=text}; replace the later range first so the earlier offsets stay valid
    # (Sort-Object cannot sort hashtables by key, so order them explicitly)
    if ($a.S -lt $b.S) { $first = $b; $second = $a } else { $first = $a; $second = $b }
    if ($second.E -ge $first.S) { throw 'overlapping ranges' }
    foreach ($r in @($first, $second)) { $t = $t.Substring(0, $r.S) + $r.New + $t.Substring($r.E + 1) }; $t
}

$vc = [IO.File]::ReadAllText($vcPath, $enc); $ul = [IO.File]::ReadAllText($ulPath, $enc)
$changed = @()
foreach ($p in $Pairs) {
    if ($Only.Count -and $Only -notcontains $p.Name) { continue }
    $A = Get-VC $vc $p.Main; $B = Get-VC $vc $p.Alt
    $bodyA = $vc.Substring($A.Open, $A.Close - $A.Open + 1); $bodyB = $vc.Substring($B.Open, $B.Close - $B.Open + 1)
    $isMod = $bodyA -match [regex]::Escape('"' + $p.ModMesh + '"')
    $state = if ($isMod) { 'mod' } else { 'original' }
    Write-Host ("{0,-9} VC {1,-3} <-> VC {2,-3} : dang dung ban {3}  ({4} | {5})" -f $p.Name, $p.Main, $p.Alt, $state, $A.Header, $B.Header)
    if ($Mode -eq 'status' -or $Mode -eq $state) { continue }
    # swap header comment + body of the two VehicleClass entries
    $vc = Swap-Ranges $vc @{ S = $A.HeadStart; E = $A.Close; New = ($vc.Substring($A.HeadStart, $A.Open - $A.HeadStart) -replace [regex]::Escape($A.Header), $B.Header.Replace('$', '$$')) + $bodyB } `
                          @{ S = $B.HeadStart; E = $B.Close; New = ($vc.Substring($B.HeadStart, $B.Open - $B.HeadStart) -replace [regex]::Escape($B.Header), $A.Header.Replace('$', '$$')) + $bodyA }
    # swap unitlib entries (name/picture/description follow the model), keep their VehicleClass ids
    $ua = Get-UL $ul $p.Main; $ub = Get-UL $ul $p.Alt
    if ($ua -and $ub) {
        $ea = $ul.Substring($ua.Open, $ua.Close - $ua.Open + 1); $eb = $ul.Substring($ub.Open, $ub.Close - $ub.Open + 1)
        $na = [regex]::Replace($eb, "(\[""VehicleClass""\]\s*=\s*)$($p.Alt)(\s*,)", "`${1}$($p.Main)`$2"); $nb = [regex]::Replace($ea, "(\[""VehicleClass""\]\s*=\s*)$($p.Main)(\s*,)", "`${1}$($p.Alt)`$2")
        $ul = Swap-Ranges $ul @{ S = $ua.Open; E = $ua.Close; New = $na } @{ S = $ub.Open; E = $ub.Close; New = $nb }
    }
    $changed += "$($p.Name) VC $($p.Main)<->$($p.Alt) -> $Mode"
}
if ($changed.Count) {
    $bk = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\pre_SWAP_' + (Get-Date -f 'yyyyMMdd_HHmmss_fff'); if (Test-Path $bk) { throw "backup folder exists: $bk" }; New-Item -ItemType Directory $bk | Out-Null
    Copy-Item $vcPath, $ulPath $bk
    [IO.File]::WriteAllText($vcPath, $vc, $enc); [IO.File]::WriteAllText($ulPath, $ul, $enc)
    Add-Content $log -Encoding utf8 "[$(Get-Date -f 'yyyy-MM-dd HH:mm:ss')] MODEL SWAP (MOD\tools\swap_models.ps1 $Mode): $($changed -join '; '). Backup: $bk"
    Write-Host "Da doi: $($changed -join '; ')"; Write-Host "Backup: $bk"
} elseif ($Mode -ne 'status') { Write-Host 'Khong co gi de doi.' }

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
