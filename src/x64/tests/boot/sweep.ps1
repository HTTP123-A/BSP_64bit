# sweep.ps1 : runs on a laptop in its own folder. queue.txt: NAME MISSION[,MISSION...] PLAY SPEED ; a name with r\NAME\exit.txt is done. Order of the file; read again before every run, so is replace.ini.
# A fifth word BUILD or BUILD:NAME=VALUE: boot.exe from the folder BUILD instead of build, and an environment variable.
# Waits (does not give up) while somebody uses the machine, another game runs or PAUSE.txt is there. Ends when the queue is empty or a program stays.
$R = $PSScriptRoot; Set-Location $R; [void](New-Item -ItemType Directory -Force r)
Add-Type 'using System; using System.Runtime.InteropServices; public static class Idle { [StructLayout(LayoutKind.Sequential)] struct L { public uint cb, t; } [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref L i); [DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint f); public static double S() { var i = new L(); i.cb = 8; GetLastInputInfo(ref i); return (uint)(Environment.TickCount - (int)i.t) / 1000.0; } }'
Add-Type 'using System; using System.Runtime.InteropServices; public static class Qos { [StructLayout(LayoutKind.Sequential)] struct P { public uint v, c, s; } [DllImport("kernel32.dll")] static extern bool SetProcessInformation(IntPtr h, int k, ref P p, int n); public static bool Full(IntPtr h) { var p = new P(); p.v = 1; p.c = 1; p.s = 0; return SetProcessInformation(h, 4, ref p, 12); } }'
function Say($t) { "$(Get-Date -Format 'dd.MM HH:mm:ss') $t" | Add-Content sweep.log }
[void][Idle]::SetThreadExecutionState(2147483649); $env:G64_INI = "$R\data\bsp_ultra.ini"; Say 'start'; $why = ''
while ($true) {
    if (Test-Path STAYS.txt) { Say 'STAYS.txt: end'; break }
    $j = Get-Content queue.txt | ? { $_.Trim() } | ? { -not (Test-Path "r\$($_.Split(' ')[0])\exit.txt") } | Select-Object -First 1
    if (-not $j) { Say 'queue empty: end'; break }
    $w = if (Test-Path PAUSE.txt) { 'PAUSE.txt' } elseif ([Idle]::S() -lt 300) { 'somebody uses this machine' } elseif (Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay|common|fast)' }) { 'another game runs' } else { '' }
    if ($w) { if ($w -ne $why) { Say "wait: $w"; $why = $w }; Start-Sleep 20; continue }; $why = ''
    $n, $m, $play, $speed, $opt = $j.Split(' '); $bd, $ev = "$opt".Split(':'); if (-not $bd) { $bd = 'build' }; if ($ev) { $ek, $evv = $ev.Split('='); Set-Item "env:$ek" $evv } else { $ek = '' }; $D = "$R\r\$n"; $count = $m.Split(',').Count; $limit = [int](($play -as [int]) / ($speed -as [double]) * 4 + 240) * $count
    if (Test-Path $D) { Remove-Item $D -Recurse -Force -EA 0 }
    foreach ($x in 'boot', 'clean', 'game') { [void](New-Item -ItemType Directory -Force "$D\$x") }
    Copy-Item "$R\data\*" "$D\game" -Recurse; Copy-Item "$R\$bd\boot.exe" "$D\boot_$n.exe"; Copy-Item "$R\build\bink64.dll" $D; [void](New-Item -ItemType HardLink "$D\boot.pdb" -Target "$R\$bd\boot.pdb"); Copy-Item replace.ini "$D\clean\replace.ini"
    "exe=$R\build\bsp_guest.exe`nbase=BASE`noverlay=$D\game`nlimit=$limit`nargs=skipLogos skipTitle`nmission=$m`nplay=$play`nspeed=$speed`nend=2`n" | Set-Content "$D\boot\paths.txt" -NoNewline -Encoding ascii
    "sound=2`nfilms=1`n" | Set-Content "$D\boot\live.ini" -NoNewline -Encoding ascii
    "[d3d9]`nrenderer=2`nlib=$R\build\bsp_r4.dll`nanalysis=$R\build\analysis`nmsaa=4`nsync=0`nshot_dir=$D`nshots=600,2100,3600`nrender_thread=1`noverlay=0`n" | Set-Content "$D\boot\d3d9.ini" -NoNewline -Encoding ascii
    $t = Get-Date; $p = Start-Process "$D\boot_$n.exe" -WorkingDirectory $D -RedirectStandardOutput "$D\live.txt" -RedirectStandardError "$D\err.txt" -WindowStyle Hidden -PassThru; $null = $p.Handle; if ($ek) { Remove-Item "env:$ek" }; Start-Sleep 3; Get-Process "boot_$n" -EA 0 | % { [void][Qos]::Full($_.Handle) }; $asked = ''; $peak = 0; $hm = 0
    while (-not $p.WaitForExit(4000)) {
        $s = ((Get-Date) - $t).TotalSeconds; $g = Get-Process "boot_$n" -EA 0 | Sort-Object WorkingSet64 -Descending | Select-Object -First 1
        if ($g) { $pm = [int]($g.PrivateMemorySize64 / 1MB); $peak = [math]::Max($peak, $pm); $hm = [math]::Max($hm, $g.HandleCount); "$([int]$s)`t$pm`t$($g.HandleCount)`t$($g.Threads.Count)" | Add-Content "$D\mem.tsv" }
        if (-not $asked) { $a = if ([Idle]::S() -lt 5) { 'used' } elseif ($s -gt $limit + 30) { 'limit' } else { '' }
            if ($a) { $asked = $a; $from = $s; Say "$n asked to stop: $a"; try { [void][Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$($p.Id)").Set() } catch { Say "$n no stop event" } } }      # the program leaves by itself; it is never ended from outside
        elseif ($s -gt $from + 120) { "$n $($p.Id)" | Set-Content STAYS.txt; Say "$n STAYS, pid $($p.Id): end"; exit } }
    Start-Sleep 1; if (Get-Process "boot_$n" -EA 0) { Start-Sleep 30; if (Get-Process "boot_$n" -EA 0) { "$n" | Set-Content STAYS.txt; Say "$n second process STAYS: end"; exit } }
    if ($asked -eq 'used') { Say "$n stopped for the user, comes again"; continue }
    $x = "exit $($p.ExitCode) seconds $([int]((Get-Date) - $t).TotalSeconds) peak_private_MB $peak handles $hm $asked"
    Get-ChildItem "$D\game" -Recurse -File | ? { $_.LastWriteTime -gt $t -and $_.Name -match 'script|lua|debug' } | % { "new $($_.Name)" } | Set-Content "$D\new.txt"
    Remove-Item "$D\boot_$n.exe", "$D\boot.pdb", "$D\game" -Recurse -Force -EA 0; $x | Set-Content "$D\exit.txt"; Say "$n $m $x"
}
