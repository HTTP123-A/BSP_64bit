param([string]$Stem, [int]$Tid = 0, [int]$FromMs = 0, [int]$ToMs = [int]::MaxValue, [int]$Bucket = 0x100)
# Reports where the sampled thread spends time: module share, hottest exe buckets, callers of hot library code.
$mods = Import-Csv "$Stem.modules.csv" | % { [pscustomobject]@{ B = [int64]$_.base; E = [int64]$_.base + [int64]$_.size; N = $_.name } } | sort B
$bases = [int64[]]($mods | % { $_.B })
function ModOf([int64]$a) { $i = [Array]::BinarySearch($bases, $a); if ($i -lt 0) { $i = (-bnot $i) - 1 }; if ($i -ge 0 -and $a -lt $mods[$i].E) { return $mods[$i] }; $null }
$all = Import-Csv "$Stem.samples.csv"
if (-not $Tid) { $Tid = [int](($all | group tid | sort Count -Desc | select -First 1).Name) }
$smp = @($all | ? { [int]$_.tid -eq $Tid -and [int]$_.ms -ge $FromMs -and [int]$_.ms -le $ToMs })
$tot = $smp.Count; "thread $Tid : $tot samples"
$modH = @{}; $exeH = @{}; $libCaller = @{}
foreach ($x in $smp) {
    $eip = [Convert]::ToInt64($x.eip, 16); $m = ModOf $eip; $mn = if ($m) { $m.N } else { '?' }; $modH[$mn]++
    if ($mn -eq 'battlestationspacific.exe') { $k = $eip - ($eip % $Bucket); $exeH[$k]++ }
    else {
        # attribute library time to the first exe address on the stack (ret, then EBP frames)
        foreach ($c in @($x.ret, $x.f1, $x.f2, $x.f3, $x.f4)) { $ca = [Convert]::ToInt64($c, 16); $cm = ModOf $ca; if ($cm -and $cm.N -eq 'battlestationspacific.exe') { $k = "$mn <- {0:X6}" -f ($ca - ($ca % $Bucket)); $libCaller[$k]++; break } }
    }
}
"--- module share"; $modH.GetEnumerator() | sort Value -Desc | select -First 14 | % { "{0,-30} {1,7} {2,6:P1}" -f $_.Key, $_.Value, ($_.Value / $tot) }
"--- hottest exe code (bucket 0x{0:X})" -f $Bucket; $exeH.GetEnumerator() | sort Value -Desc | select -First 25 | % { "  {0:X8}  {1,6} {2,6:P1}" -f $_.Key, $_.Value, ($_.Value / $tot) }
"--- library time by exe caller"; $libCaller.GetEnumerator() | sort Value -Desc | select -First 20 | % { "  {0,-40} {1,6} {2,6:P1}" -f $_.Key, $_.Value, ($_.Value / $tot) }
