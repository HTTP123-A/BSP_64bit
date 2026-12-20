param([int[]]$Ids, [int]$MaxAdd = 12, [switch]$DryRun)
. "$PSScriptRoot\slots.ps1"
$vcPath = "$KK\scripts\datatables\autoload\vehicleclasses.lua"; $nl = "`r`n"
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
foreach ($id in $Ids) {
    $plan = @(& "$PSScriptRoot\aa_plan.ps1" -Ids $id -MaxAdd $MaxAdd)
    if (-not $plan.Count) { "$id`: nothing to add"; continue }
    $t = [IO.File]::ReadAllText($vcPath, $enc); $c = [LuaVC]::StripComments($t)
    $e = [LuaVC]::Parse($t, 'VehicleClass') | ? { $_.Id -eq $id } | select -First 1
    $body = $c.Substring($e.BodyStart, $e.BodyEnd - $e.BodyStart + 1)
    $m = [regex]::Match($body, '\["Platforms"\]\s*=\s*\{'); $o = $e.BodyStart + $m.Index + $m.Length - 1
    $d = 0; for ($j = $o; $j -lt $c.Length; $j++) { if ($c[$j] -eq '{') { $d++ } elseif ($c[$j] -eq '}') { $d--; if ($d -eq 0) { break } } elseif ($c[$j] -eq '"') { $j++; while ($c[$j] -ne '"') { $j++ } } }
    $close = $j
    $before = $t.Substring(0, $close).TrimEnd(); $sep = if ($before.EndsWith(',') -or $before.EndsWith('{')) { '' } else { ',' }
    $ins = $sep + $nl + "`t`t-- [EXTRA AA $(Get-Date -f yyyy-MM-dd)] spare mesh slots, cloned from nearest same-side AA platform" + $nl
    foreach ($p in $plan) { $raw = ($p.Raw -replace '[ \t]+\r?\n', $nl).Trim(); $ins += "`t`t[$($p.Slot)] = -- extra AA: $($p.GunName) (clone of P[$($p.CloneOf)])$nl`t`t$raw,$nl" }
    $new = $before + $ins + "`t" + $t.Substring($close)
    if (-not $DryRun) { [IO.File]::WriteAllText($vcPath, $new, $enc); Add-Content $log -Encoding utf8 "  + VC $id $($e.HeaderComment): +$($plan.Count) AA platforms on spare slots [$((($plan | % { "$($_.Slot)<-P$($_.CloneOf)/g$($_.Gun)" }) -join ' '))]" }
    "$id $($e.HeaderComment): +$($plan.Count) AA -> slots " + (($plan | % Slot) -join ',')
}
