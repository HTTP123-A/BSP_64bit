param([int[]]$Ids, [double]$MinGap = 3.0, [int]$MaxAdd = 12)
# Proposes extra AA platforms on spare mesh slots: clone nearest same-side AA platform (gun + windows)
. "$PSScriptRoot\slots.ps1"
$kVC = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'; $kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$plans = @()
# template-slot filter: positions present in many different meshes are leftover template dummies
if (-not $global:slotSig) { $global:slotSig = @{}; $ms = @{}; foreach ($vv in $kVC.Values) { $mm = [regex]::Match($vv.Body, '"([^"]+\.mmod)"', 'IgnoreCase').Groups[1].Value.ToLower(); if ($mm -match 'ships/') { $ms[$mm] = 1 } }
    foreach ($mm in $ms.Keys) { $pp = Join-Path $KK $mm; if (Test-Path $pp) { foreach ($s in (Get-MeshSlots $pp | ? Ident -eq 'slot')) { $k = "$($s.X)|$($s.Y)|$($s.Z)"; if (-not $global:slotSig[$k]) { $global:slotSig[$k] = New-Object System.Collections.Generic.HashSet[string] }; [void]$global:slotSig[$k].Add($mm) } } } }
foreach ($id in $Ids) {
    $v = $kVC[$id]; $mesh = [regex]::Match($v.Body, '"([^"]+\.mmod)"', 'IgnoreCase').Groups[1].Value
    $sl = @(Get-MeshSlots (Join-Path $KK $mesh) | ? Ident -eq 'slot'); $pl = @(Get-Platforms $v.Raw)
    $byIdx = @{}; foreach ($s in $sl) { $byIdx[$s.Index] = $s }
    $usedPos = @($pl | ? { $byIdx[$_.Key] } | % { $byIdx[$_.Key] })
    $aaPl = @($pl | ? { $_.Gun -and $kDev[[int]$_.Gun] -and $kDev[[int]$_.Gun].Fields['Function'] -match 'AAMACHINEGUN' -and $byIdx[$_.Key] })
    if (-not $aaPl.Count) { "$id $($v.Comment): no AA platforms to clone"; continue }
    $aaY = $aaPl | % { $byIdx[$_.Key].Y } | measure -Min -Max; $maxX = ($usedPos | % { [math]::Abs($_.X) } | measure -Max).Maximum
    $taken = New-Object System.Collections.Generic.List[object]; foreach ($u in $usedPos) { $taken.Add($u) }
    $cands = foreach ($s in ($sl | ? { ($pl | % Key) -notcontains $_.Index })) {
        if ($s.Y -lt $aaY.Minimum - 2 -or $s.Y -gt $aaY.Maximum + 3) { continue }
        if ([math]::Abs($s.X) -gt $maxX + 1) { continue }; if ($global:slotSig["$($s.X)|$($s.Y)|$($s.Z)"].Count -gt 6) { continue }
        $gap = ($taken | % { [math]::Sqrt([math]::Pow($_.X - $s.X, 2) + [math]::Pow($_.Y - $s.Y, 2) + [math]::Pow($_.Z - $s.Z, 2)) } | measure -Min).Minimum
        if ($gap -lt $MinGap) { continue }
        # nearest AA platform on the same side (centreline slots may use either side)
        $side = [math]::Sign([math]::Round($s.X, 1))
        $near = $aaPl | ? { $side -eq 0 -or [math]::Sign([math]::Round($byIdx[$_.Key].X, 1)) -eq $side } | sort { $p = $byIdx[$_.Key]; [math]::Sqrt([math]::Pow($p.X - $s.X, 2) + [math]::Pow($p.Z - $s.Z, 2)) } | select -First 1
        if (-not $near) { continue }
        $taken.Add($s)
        [pscustomobject]@{ Ship = $id; Name = $v.Comment; Slot = $s.Index; X = $s.X; Y = $s.Y; Z = $s.Z; Gap = [math]::Round($gap, 1); CloneOf = $near.Key; Gun = $near.Gun; GunName = $kDev[[int]$near.Gun].Comment; Windows = $near.Windows; Raw = $near.Raw }
    }
    $plans += @($cands | sort { [math]::Abs($_.Z) } | select -First $MaxAdd)
}
$plans
