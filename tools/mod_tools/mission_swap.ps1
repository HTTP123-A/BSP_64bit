# Doi tau trong nhiem vu (chay ngoai game, thoat game truoc).
# Sua truc tiep loai tau (Type = E ShipClasses : X) cua tung don vi trong file .scn cua nhiem vu.
# Ten don vi giu nguyen nen script nhiem vu van chay. Moi file .scn duoc sao luu ban goc 1 lan truoc khi sua.
#
#   powershell -ExecutionPolicy Bypass -File mission_swap.ps1                 # menu tuong tac
#   ... mission_swap.ps1 list   -Mission IJN06                                # liet ke tau cua nhiem vu
#   ... mission_swap.ps1 set    -Mission IJN06 -Unit "Kaga" -To Akagi2CR      # doi 1 tau (To = ten enum hoac ID)
#   ... mission_swap.ps1 reset  -Mission IJN06                                # tra nhiem vu ve ban goc
#   ... mission_swap.ps1 reset  -Mission all                                  # tra tat ca ve ban goc
#   ... mission_swap.ps1 status                                               # cac nhiem vu dang bi doi
param([ValidateSet('menu', 'list', 'set', 'reset', 'status')][string]$Cmd = 'menu', [string]$Mission, [string]$Unit, [string]$To)
$ErrorActionPreference = 'Stop'
$KK = 'C:\BSP\BSP_Source\out\game'
$BK = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\mission_swap_orig'
$STATE = Join-Path $PSScriptRoot 'mission_swap_state.csv'
$LOG = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
$enc = [Text.Encoding]::GetEncoding(28591)
$ShipTypes = 'BattleShip', 'Cruiser', 'Destroyer', 'MotherShip', 'Submarine', 'TorpedoBoat'
if (-not ('LuaVC' -as [type])) { Add-Type -Path (Join-Path $PSScriptRoot 'scripts\LuaVC.cs') }

# ---------- data ----------
function Load-Data {
    $vcText = [IO.File]::ReadAllText("$KK\scripts\datatables\autoload\vehicleclasses.lua", $enc)
    $vc = @{}
    foreach ($e in [LuaVC]::Parse($vcText, 'VehicleClass')) {
        $f = $e.Fields; $cm = $e.HeaderComment; if (-not $cm) { $cm = $f['Comment'] }
        $vc[[int]$e.Id] = [pscustomobject]@{ Id = [int]$e.Id; Type = ("$($f['Type'])" -replace '"', ''); Race = "$($f['Race'])"; Unlock = "$($f['Unlock'])"; UnlockID = ("$($f['UnlockID'])" -replace '"', ''); Name = ("$cm" -replace '"', '').Trim() }
    }
    $en = [IO.File]::ReadAllText("$KK\universe\library\global.enums", $enc)
    $sc = [regex]::Match($en, 'enum ShipClasses\s*\{([^}]*)\}').Groups[1].Value
    $byName = @{}; $byId = @{}
    foreach ($m in [regex]::Matches($sc, '(\w+)\s*=\s*(\d+)')) { $byName[$m.Groups[1].Value.ToLower()] = [int]$m.Groups[2].Value; if (-not $byId[[int]$m.Groups[2].Value]) { $byId[[int]$m.Groups[2].Value] = $m.Groups[1].Value } }
    $mt = [IO.File]::ReadAllText("$KK\scripts\datatables\missiontree.lua", $enc)
    $ms = foreach ($m in [regex]::Matches($mt, '\{\s*--([^\r\n]*)\r?\n\s*\["id"\]\s*=\s*"([^"]+)",\s*\r?\n\s*\["name"\]\s*=\s*"([^"]*)"')) {
        $win = $mt.Substring($m.Index, [Math]::Min(6000, $mt.Length - $m.Index))
        $scn = [regex]::Match($win, '\["sceneFile"\]\s*=\s*sceneFilePath\.\."([^"]+)"').Groups[1].Value
        if ($scn -and $scn -notmatch '(?i)^multi/|traininggrounds') { [pscustomobject]@{ Id = $m.Groups[2].Value; Name = $m.Groups[3].Value; Scn = ($scn -replace '/', '\') } }
    }
    [pscustomobject]@{ VC = $vc; EnumByName = $byName; EnumById = $byId; Missions = @($ms | sort Scn -Unique) }
}

function Find-Mission($D, [string]$q) {
    $hit = @($D.Missions | ? { $_.Id -ieq $q }); if ($hit.Count -eq 1) { return $hit[0] }
    $hit = @($D.Missions | ? { $_.Id -like "*$q*" -or $_.Name -like "*$q*" -or $_.Scn -like "*$q*" })
    if ($hit.Count -eq 1) { return $hit[0] }
    if (-not $hit.Count) { throw "Khong tim thay nhiem vu '$q'" }
    throw "'$q' khop $($hit.Count) nhiem vu: " + (($hit | select -First 10 | % { "$($_.Id) ($($_.Name))" }) -join '; ')
}

function ScnPath($m) { "$KK\universe\Scenes\missions\$($m.Scn)" }

# ship entities of a scene: name, gen, party, enum, class id, text range of the enum token
function Get-Ships($D, $m) {
    $p = ScnPath $m; $t = [IO.File]::ReadAllText($p, $enc)
    $heads = [regex]::Matches($t, 'entity "([^"]+)" \((\w+)\)\s*\{')
    $res = @()
    for ($i = 0; $i -lt $heads.Count; $i++) {
        $s = $heads[$i].Index; $e = if ($i + 1 -lt $heads.Count) { $heads[$i + 1].Index } else { $t.Length }
        $blk = $t.Substring($s, $e - $s)
        $tm = [regex]::Match($blk, '(?m)^\s*Type = E\s+ShipClasses\s*:\s*(\w+)\s*;'); if (-not $tm.Success) { continue }
        $id = $D.EnumByName[$tm.Groups[1].Value.ToLower()]; if (-not $id) { continue }
        $v = $D.VC[$id]; if (-not $v -or $ShipTypes -notcontains $v.Type) { continue }
        $party = [regex]::Match($blk, 'Party = E\s+Party\s*:\s*(\w+)').Groups[1].Value
        if (-not $party) { $party = if ($v.Race -eq '1') { '(Japanese)' } else { '(Allied)' } }
        $res += [pscustomobject]@{ Entity = $heads[$i].Groups[1].Value; Gen = $heads[$i].Groups[2].Value; Party = $party; Enum = $tm.Groups[1].Value; ClassId = $id; Class = $v; TokStart = $s + $tm.Groups[1].Index; TokLen = $tm.Groups[1].Length }
    }
    $res
}

# classes the mission script tests by id / enum: never swap from or to them
function Get-LockedClasses($D, $m) {
    $u = [IO.File]::ReadAllText((ScnPath $m), $enc)
    $ss = [regex]::Match($u, 'StageScript = S "([^"]+)"').Groups[1].Value -replace '\\\\', '\'
    $lp = "$KK\scripts\missions\$ss.lua"; if (-not $ss -or -not (Test-Path $lp)) { return @() }
    $lua = [IO.File]::ReadAllText($lp, $enc); $locked = @()
    foreach ($id in $D.VC.Keys) { $n = $D.EnumById[$id]
        if (($n -and $lua -match "(ShipClasses|VehicleClasses)\.$n\b") -or $lua -match "Class\.ID\s*[=~]=\s*$id\b" -or $lua -match "\b$id\s*[=~]=\s*[\w\.]*Class\.ID") { $locked += $id } }
    $locked
}

function Get-Candidates($D, $ship, $locked) {
    @($D.VC.Values | ? { $_.Type -eq $ship.Class.Type -and $_.Race -eq $ship.Class.Race -and $_.Unlock -eq 'true' -and $_.Id -ne $ship.ClassId -and $D.EnumById[$_.Id] -and $locked -notcontains $_.Id } | sort Name)
}

function Read-State { if (Test-Path $STATE) { @(Import-Csv $STATE) } else { @() } }
function Write-State($rows) { if ($rows.Count) { $rows | Export-Csv $STATE -NoType -Encoding utf8 } elseif (Test-Path $STATE) { Remove-Item $STATE } }

function Set-Swap($D, $m, [string]$unitName, [string]$to) {
    $ships = Get-Ships $D $m; $s = @($ships | ? { $_.Entity -ieq $unitName })
    if ($s.Count -ne 1) { throw "Khong tim thay (hoac trung) don vi '$unitName' trong $($m.Id)" }; $s = $s[0]
    $toId = if ($to -match '^\d+$') { [int]$to } else { $D.EnumByName[$to.ToLower()] }
    if (-not $toId) { throw "Khong biet loai tau '$to'" }
    $locked = Get-LockedClasses $D $m
    if ($locked -contains $s.ClassId) { throw "$($s.Entity) ($($s.Class.Name)) bi khoa: script nhiem vu kiem tra loai tau nay" }
    $cands = Get-Candidates $D $s $locked; if (@($cands | ? Id -eq $toId).Count -ne 1) { throw "Loai tau $toId khong hop le cho $($s.Entity) (phai cung loai $($s.Class.Type), cung phe, da mo khoa)" }
    $p = ScnPath $m; $bk = Join-Path $BK $m.Scn
    if (-not (Test-Path $bk)) { New-Item -ItemType Directory -Force (Split-Path $bk) | Out-Null; Copy-Item $p $bk }
    $t = [IO.File]::ReadAllText($p, $enc); $newEnum = $D.EnumById[$toId]
    $t = $t.Substring(0, $s.TokStart) + $newEnum + $t.Substring($s.TokStart + $s.TokLen)
    [IO.File]::WriteAllText($p, $t, $enc)
    $st = @(Read-State); $orig = ($st | ? { $_.Scn -eq $m.Scn -and $_.Entity -eq $s.Entity } | select -First 1)
    $origEnum = if ($orig) { $orig.Original } else { $s.Enum }
    $st = @($st | ? { -not ($_.Scn -eq $m.Scn -and $_.Entity -eq $s.Entity) })
    if ($newEnum -ne $origEnum) { $st += [pscustomobject]@{ Mission = $m.Id; Scn = $m.Scn; Entity = $s.Entity; Original = $origEnum; Current = $newEnum; Time = (Get-Date -f 'yyyy-MM-dd HH:mm') } }
    Write-State $st
    Add-Content $LOG -Encoding utf8 "[$(Get-Date -f 'yyyy-MM-dd HH:mm:ss')] MISSION SWAP $($m.Id) $($m.Scn): '$($s.Entity)' $($s.Enum) -> $newEnum (goc: $origEnum). Backup goc: $bk"
    "Da doi: $($m.Id) '$($s.Entity)' $($s.Class.Name) -> $($D.VC[$toId].Name)"
}

function Reset-Mission($D, $m) {
    $p = ScnPath $m; $bk = Join-Path $BK $m.Scn
    if (-not (Test-Path $bk)) { return "$($m.Id): chua bi doi" }
    Copy-Item $bk $p -Force; Remove-Item $bk
    Write-State @(Read-State | ? { $_.Scn -ne $m.Scn })
    Add-Content $LOG -Encoding utf8 "[$(Get-Date -f 'yyyy-MM-dd HH:mm:ss')] MISSION SWAP reset $($m.Id) $($m.Scn) ve ban goc"
    "$($m.Id): da tra ve ban goc"
}

function Show-Ships($D, $m) {
    $ships = @(Get-Ships $D $m); $locked = Get-LockedClasses $D $m; $st = @(Read-State | ? { $_.Scn -eq $m.Scn })
    "=== $($m.Id) $($m.Name)  [$($m.Scn)]"
    for ($i = 0; $i -lt $ships.Count; $i++) { $s = $ships[$i]
        $flag = if ($locked -contains $s.ClassId) { ' [KHOA - script kiem tra]' } else { '' }
        $chg = $st | ? { $_.Entity -eq $s.Entity }; if ($chg) { $flag += " [da doi, goc: $($chg.Original)]" }
        "{0,3}. {1,-10} {2,-26} {3,-11} {4}{5}" -f ($i + 1), $s.Party, $s.Entity, $s.Class.Type, $s.Class.Name, $flag }
    $ships
}

# ---------- commands ----------
$D = Load-Data
switch ($Cmd) {
    'status' { $st = @(Read-State); if (-not $st.Count) { 'Chua doi tau nao.' } else { $st | ft Mission, Entity, Original, Current, Time -Auto | Out-String -Width 200 } }
    'list' { $m = Find-Mission $D $Mission; Show-Ships $D $m | ? { $_ -is [string] } }
    'set' { $m = Find-Mission $D $Mission; Set-Swap $D $m $Unit $To }
    'reset' {
        if ($Mission -eq 'all') { foreach ($sc in @(Read-State | select -Expand Scn -Unique)) { $m = $D.Missions | ? Scn -eq $sc | select -First 1; if ($m) { Reset-Mission $D $m } } }
        else { Reset-Mission $D (Find-Mission $D $Mission) } }
    'menu' {
        while ($true) {
            $q = Read-Host "`nTim nhiem vu (ten/ID, vd 'midway', 'IJN06'), 's' = trang thai, 'q' = thoat"
            if ($q -eq 'q') { break }; if ($q -eq 's') { & $PSCommandPath status; continue }
            $hits = @($D.Missions | ? { $_.Id -like "*$q*" -or $_.Name -like "*$q*" -or $_.Scn -like "*$q*" })
            if (-not $hits.Count) { 'Khong thay.'; continue }
            for ($i = 0; $i -lt [Math]::Min(30, $hits.Count); $i++) { "{0,3}. {1,-10} {2}  [{3}]" -f ($i + 1), $hits[$i].Id, $hits[$i].Name, $hits[$i].Scn }
            $k = Read-Host 'Chon so nhiem vu'; if ($k -notmatch '^\d+$' -or [int]$k -lt 1 -or [int]$k -gt $hits.Count) { continue }
            $m = $hits[[int]$k - 1]
            while ($true) {
                $out = Show-Ships $D $m; $out | ? { $_ -is [string] } | % { Write-Host $_ }; $ships = @($out | ? { $_ -isnot [string] })
                $k = Read-Host "Chon so tau de doi, 'r' = tra nhiem vu ve goc, 'b' = quay lai"
                if ($k -eq 'b') { break }; if ($k -eq 'r') { Reset-Mission $D $m | Write-Host; continue }
                if ($k -notmatch '^\d+$' -or [int]$k -lt 1 -or [int]$k -gt $ships.Count) { continue }
                $s = $ships[[int]$k - 1]; $locked = Get-LockedClasses $D $m
                if ($locked -contains $s.ClassId) { Write-Host 'Tau nay bi khoa (script nhiem vu kiem tra loai tau).'; continue }
                $c = @(Get-Candidates $D $s $locked)
                for ($i = 0; $i -lt $c.Count; $i++) { Write-Host ("{0,3}. [{1}] {2}" -f ($i + 1), $c[$i].Id, $c[$i].Name) }
                $k2 = Read-Host "Doi '$($s.Entity)' ($($s.Class.Name)) thanh so may? (Enter = huy)"
                if ($k2 -match '^\d+$' -and [int]$k2 -ge 1 -and [int]$k2 -le $c.Count) { try { Set-Swap $D $m $s.Entity "$($c[[int]$k2 - 1].Id)" | Write-Host } catch { Write-Host "Loi: $($_.Exception.Message)" } }
            }
        }
    }
}

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
