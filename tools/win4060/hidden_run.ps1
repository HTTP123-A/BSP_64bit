# hidden_run.ps1 - one hidden flight of a test package on the second Windows test machine (lane B tools/win4060, 17/12).
# Runs ONLY from an ssh session (Windows session 0, services window station): nothing can reach the owner's console session.
# No OS input (no SendInput): the game runs with window=0 input=0 (live.ini) and the test module's autostart (mission=) plays the mission.
# Keys (steps key:VK) are posted as WM_KEYDOWN/WM_KEYUP to the game's own hidden windows: the top-level one (the xlive profile picker reads it)
# and the message-only window guest64_keys (live.ini posted=1, imp_live.cpp; builds before it ignore posted=1 and cannot pass the title screen).
# Steps (subset of probe.exe): w:S  key:VK[:MS]  click  rclick  move:DX:DY  until:TEXT:S (text in logs\guest64.log)  end (stop event = a clean quit)
# Verdict: $R\VERDICT.txt (PASS / FAIL / INCONCLUSIVE + facts), as the Lenovo gate's base() + the smoke's mission lines.
# Pictures: the renderer's own PNG path (d3d9.ini shot_clock / shots / shot_dir), never a screen grab.
# -TestIni "resume=1;k=v" adds lines to test.ini (resume=1: start the mission as the menu's "continue from checkpoint" Yes does, savetrip 20/12)
# Usage: powershell -File hidden_run.ps1 -Name RUN [-Pkg dir_with_BSP64] [-Mission IJN12] [-Play 60] [-Limit 900] [-Shots "600,1800"] [-ShotClock 10] [-Extra "k=v;k=v"] [-D3d9Extra "k=v;k=v"]
param([Parameter(Mandatory)][string]$Name, [string]$Pkg = '', [string]$Mission = 'IJN12', [string]$Play = '60', [int]$Limit = 900,
      [string]$Shots = '600,1800,3000', [int]$ShotClock = 10, [string]$Extra = '', [string]$D3d9Extra = '', [string]$Data = '', [string]$TestDll = '', [string]$Steps = '', [string]$TestIni = '', [int]$Guard = 0, [string]$CaptureIni = '')
$ErrorActionPreference = 'Stop'
$menu = $Mission -eq 'NONE'; if ($menu) { $Mission = '' }   # -Mission NONE: no autostart, the steps drive the menu; the verdict then rests on the steps (20/12)
$W = Split-Path -Parent $MyInvocation.MyCommand.Path                       # D:\test\w4060 (this file, data, packages, runs)
if (-not $Pkg) { $Pkg = Join-Path $W 'pkg' }; if (-not $Data) { $Data = Join-Path $W 'game' }; if (-not $TestDll) { $TestDll = Join-Path $W 'bsp_test.dll' }
$me = [System.Diagnostics.Process]::GetCurrentProcess()
if ($me.SessionId -ne 0) { 'REFUSED: not in session 0 (session ' + $me.SessionId + '): a window could reach the owner'; exit 9 }
if ($Guard) {   # 20/12 LG Gram (machines/lg.env M_GUARD=1): a laptop. Refuse on battery / under 30 % / under 4 GB free RAM; ask Windows (this process, no power setting changed) not to sleep or blank during the flight
  $bat = @(Get-CimInstance Win32_Battery -EA 0); $fr = [int]((Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory / 1024)
  if ($bat.Count -and ($bat[0].BatteryStatus -ne 2 -and $bat[0].BatteryStatus -ne 6 -and $bat[0].BatteryStatus -ne 7 -and $bat[0].BatteryStatus -ne 8 -and $bat[0].BatteryStatus -ne 9)) { 'REFUSED: not on mains (BatteryStatus ' + $bat[0].BatteryStatus + ')'; exit 8 }
  if ($bat.Count -and $bat[0].EstimatedChargeRemaining -lt 30) { 'REFUSED: battery ' + $bat[0].EstimatedChargeRemaining + ' % (under 30)'; exit 8 }
  if ($fr -lt 4096) { 'REFUSED: free RAM ' + $fr + ' MB (under 4096)'; exit 8 }
  Add-Type -MemberDefinition '[DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint f);' -Name PW -Namespace HR; [void][HR.PW]::SetThreadExecutionState([uint32]2147483651)   # ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED, ends with this thread
}
Add-Type -TypeDefinition @'
using System; using System.Text; using System.Runtime.InteropServices; using System.Collections.Generic;
public static class HW {
  delegate bool EnumProc(IntPtr h, IntPtr p);
  [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr p);
  [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32.dll")] static extern IntPtr GetProcessWindowStation();
  [DllImport("user32.dll")] static extern IntPtr GetThreadDesktop(uint t);
  [DllImport("kernel32.dll")] static extern uint GetCurrentThreadId();
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern bool GetUserObjectInformation(IntPtr h, int i, StringBuilder s, int n, out int need);
  static string Name(IntPtr h) { var s = new StringBuilder(256); int n; GetUserObjectInformation(h, 2, s, 512, out n); return s.ToString(); }
  public static string Station() { return Name(GetProcessWindowStation()) + "\\" + Name(GetThreadDesktop(GetCurrentThreadId())); }
  public static List<IntPtr> Of(uint[] pids) { var r = new List<IntPtr>(); EnumWindows((h, p) => { uint q; GetWindowThreadProcessId(h, out q); if (Array.IndexOf(pids, q) >= 0) r.Add(h); return true; }, IntPtr.Zero); return r; }
  public static string Describe(IntPtr h) { var c = new StringBuilder(256); var t = new StringBuilder(256); GetClassName(h, c, 256); GetWindowText(h, t, 256); return "0x" + h.ToString("X") + " class '" + c + "' title '" + t + "' visible " + IsWindowVisible(h); }
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string cls, string title);
  [DllImport("user32.dll")] static extern uint MapVirtualKey(uint code, uint type);
  public static List<IntPtr> Feeds(uint[] pids) { var r = new List<IntPtr>(); IntPtr h = IntPtr.Zero; while ((h = FindWindowEx((IntPtr)(-3), h, "guest64_keys", null)) != IntPtr.Zero) { uint q; GetWindowThreadProcessId(h, out q); if (Array.IndexOf(pids, q) >= 0) r.Add(h); } return r; }
  static List<IntPtr> Targets(uint[] pids, bool top) { var r = Feeds(pids); if (top) foreach (var h in Of(pids)) { var c = new StringBuilder(256); GetClassName(h, c, 256); if (c.ToString() == "Battlestations Pacific") r.Add(h); } return r; }
  public static string Key(uint[] pids, uint vk, int ms) { var t = Targets(pids, true); uint sc = MapVirtualKey(vk, 0);
      foreach (var h in t) PostMessage(h, 0x100, (IntPtr)vk, (IntPtr)(1 | (sc << 16))); System.Threading.Thread.Sleep(ms);
      foreach (var h in t) PostMessage(h, 0x101, (IntPtr)vk, unchecked((IntPtr)(int)(1 | (sc << 16) | 0xC0000000))); return t.Count + " window(s), " + Feeds(pids).Count + " of them guest64_keys"; }
  public static string Mouse(uint[] pids, uint down, uint up, int ms) { var t = Feeds(pids); foreach (var h in t) PostMessage(h, down, IntPtr.Zero, IntPtr.Zero); System.Threading.Thread.Sleep(ms); foreach (var h in t) PostMessage(h, up, IntPtr.Zero, IntPtr.Zero); return t.Count + " guest64_keys"; }
  public static string KeyEdge(uint[] pids, uint vk, uint m) { var t = Targets(pids, true); uint sc = MapVirtualKey(vk, 0); uint lp = 1 | (sc << 16) | (m == 0x101 ? 0xC0000000u : 0u); foreach (var h in t) PostMessage(h, m, (IntPtr)vk, (IntPtr)(long)lp); return t.Count + " window(s)"; }
  public static string Post(uint[] pids, uint m) { var t = Feeds(pids); foreach (var h in t) PostMessage(h, m, IntPtr.Zero, IntPtr.Zero); return t.Count + " guest64_keys"; }
  public static string Move(uint[] pids, int dx, int dy) { var t = Feeds(pids); foreach (var h in t) PostMessage(h, 0x8001, (IntPtr)dx, (IntPtr)dy); return t.Count + " guest64_keys"; }
}
'@
$R = Join-Path $W ('runs\' + $Name); if (Test-Path $R) { Move-Item $R ($R + '.old_' + (Get-Date -Format HHmmss)) }
New-Item -ItemType Directory -Force "$R\shots" | Out-Null
$log = "$R\hidden_run.txt"; function say($t) { $l = (Get-Date -Format HH:mm:ss) + ' ' + $t; Add-Content $log $l; $l }
say "run $Name pkg $Pkg data $Data mission $Mission play $Play limit $Limit s; this shell: session $($me.SessionId), station $([HW]::Station())"
$s1 = @(Get-Process | ? { $_.SessionId -ne 0 } | % { $_.Id }); say "session-1+ processes before: $($s1.Count)"
robocopy "$Pkg\BSP64" "$R\BSP64" /E /NFL /NDL /NJH /NJS /NP | Out-Null
say "overlay files: $(@(Get-ChildItem "$R\BSP64\user\scripts" -Recurse -File -EA 0).Count)"
$B = "$R\BSP64"; $ini = Get-Content "$B\boot.ini" -Encoding UTF8
$set = @{ game = $Data; window = '0'; input = '0'; pad = '0'; sound = '0' }
$ini = $ini | % { $k = ($_ -split '=')[0]; if ($set.ContainsKey($k)) { "$k=" + $set[$k] } else { $_ } }
$ini += @('', 'box=0', 'posted=1'); foreach ($x in ($Extra -split ';' | ? { $_ })) { $ini += $x }
$ini | Set-Content "$B\boot.ini" -Encoding UTF8
New-Item -ItemType Directory -Force "$B\bin\test", "$B\logs\boot" | Out-Null; if (Test-Path "$B\bin\boot\time_calls.txt") { Copy-Item "$B\bin\boot\time_calls.txt" "$B\logs\boot" }; if (Test-Path "$B\bin\boot\count_calls.txt") { Copy-Item "$B\bin\boot\count_calls.txt" "$B\logs\boot" }; if ($CaptureIni) { New-Item -ItemType Directory -Force "$B\boot" | Out-Null; ($CaptureIni -replace ';', "`r`n") | Set-Content "$B\boot\capture_calls.txt" -Encoding ASCII }; Copy-Item $TestDll "$B\bin\test\bsp_test.dll"   # -CaptureIni "snapshot=1;snapshot_after=18": a world snapshot of the running mission (boot\captures\snap_<pid>.bin), for the Linux host
("enabled=1`nmission=$Mission`nplay=$Play`nend=1`n" + (($TestIni -split ';' | ? { $_ } | % { $_ + "`n" }) -join '')) | Set-Content "$B\bin\test\test.ini" -Encoding ASCII
"[d3d9]`r`nrenderer=2`r`nsync=0`r`nmsaa=4`r`nrender_thread=1`r`noverlay=0`r`npacket=0`r`nshort_path=1`r`nshort_many=5`r`nshots=$Shots`r`nshot_clock=$ShotClock`r`nshot_dir=$R\shots`r`n" + (($D3d9Extra -split ';' | ? { $_ } | % { $_ + "`r`n" }) -join '') | Set-Content "$R\d3d9.ini" -Encoding ASCII   # -D3d9Extra "gpu_file=...;gpu_clock=15": renderer keys (gpuprof 18/12)
$env:G64_D3D9_INI = "$R\d3d9.ini"
if ($D3d9Extra -match 'probe=') { New-Item -ItemType Directory -Force "$R\analysis" | Out-Null; $env:BSP_ANALYSIS_OUT = "$R\analysis" }   # pixel probe (probe=x,y@clock): the renderer writes its dump frame (r4_dump\*.png) and r4_probe lines there
$me.PriorityClass = 'BelowNormal'                                         # the launcher and the game inherit it (CreateProcess without a priority flag)
$exe = "$B\Battlestations Pacific x64.exe"; $p = Start-Process -FilePath $exe -WorkingDirectory $B -PassThru; $null = $p.Handle   # the handle keeps ExitCode readable (window-ok: the game itself, a GUI program; this script runs hidden)
if ($Name -cmatch '^[WL][SP][afct]\d') {   # measurement at 1920x1080: the launcher writes the desktop size of session 0 (1024x768) into options.txt; put 1080 back before the game reads it
  $of = "$R\BSP64\user\user_folders\csidl_5\Battlestations-Pacific\options.txt"; $n = 0; $u2 = Get-Date
  while (((Get-Date) - $u2).TotalSeconds -lt 10) { try { $tx = [IO.File]::ReadAllText($of); if ($tx -match 'Resolution 1024 768') { [IO.File]::WriteAllText($of, ($tx -replace 'Resolution 1024 768', 'Resolution 1920 1080')); $n++; break } } catch {}; Start-Sleep -Milliseconds 5 }
  say "options.txt: 1920x1080 set $n time(s) after $([int]((Get-Date) - $u2).TotalMilliseconds) ms (measurement)" }
function tree { $all = @(Get-CimInstance Win32_Process -Property ProcessId, ParentProcessId); $r = @([uint32]$p.Id); do { $n = $r.Count; $r = @($r + @($all | ? { $r -contains $_.ParentProcessId -and $r -notcontains $_.ProcessId } | % { [uint32]$_.ProcessId })) } while ($r.Count -gt $n); [uint32[]]$r }
say "started pid $($p.Id), session $($p.SessionId) (the game: same window station as this shell)"
$gl = "$B\logs\guest64.log"; $t0 = Get-Date; $seen = @{}
function has($t) { (Test-Path $gl) -and ((Get-Content $gl -Raw -EA 0) -match [regex]::Escape($t)) }
function look { foreach ($h in [HW]::Of((tree))) { $d = [HW]::Describe($h); if (-not $seen[$d]) { $seen[$d] = 1; say "window: $d" } } }
$left = { $Limit - ((Get-Date) - $t0).TotalSeconds }
if (-not $Steps) { $Steps = "until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;until:MISSION RESULT:$([int]$Play * 3 + 120)" }
$untils = @{}; $byus = $false
function stepsrc { foreach ($st in ($Steps -split ';' | ? { $_ })) { if ($st -like 'poll:*') { $n = 0; $u1 = Get-Date; $lm = [int]($st -split ':')[1]   # poll:S = take further steps from <run>\steps.txt as they are written, until a line 'done'
      while (-not $p.HasExited -and ((Get-Date) - $u1).TotalSeconds -lt $lm) { $q = @(Get-Content "$R\steps.txt" -EA 0); if ($q.Count -gt $n) { $x = $q[$n].Trim(); $n++; if ($x -eq 'done') { break }; if ($x) { $x } } else { Start-Sleep -Milliseconds 200 } } } else { $st } } }
stepsrc | % { $st = $_
  if ($p.HasExited -or (& $left) -le 0) { return }
  $v = $st -split ':'; $k = $v[0]; look
  switch ($k) {
    'w' { Start-Sleep -Seconds ([double]$v[1]) }
    'key' { $ms = if ($v.Count -gt 2) { [int]$v[2] } else { 80 }; say "key $($v[1]): $([HW]::Key((tree), [uint32]$v[1], $ms))" }
    'click' { say "click: $([HW]::Mouse((tree), 0x201, 0x202, $(if ($v.Count -gt 1) { [int]$v[1] } else { 100 })))" }
    'sample' { try { if (-not ('Sample64' -as [type])) { Add-Type -TypeDefinition ([IO.File]::ReadAllText("$B\bin\boot\sample64.cs")) }; $sp = (tree) | % { Get-Process -Id $_ -EA 0 } | sort CPU -Descending | select -First 1
        say "sample: $([Sample64]::Run($sp.Id, "$B\bin", [int]$v[1], $(if ($v.Count -gt 2) { [int]$v[2] } else { 2 }), "$B\logs\sample64.txt"))" } catch { say "sample: FAILED $_" } }   # sample:SECONDS[:THREADS], busiest threads, needs sample64.cs in the package
    'cpu' { try { $cp = (tree) | % { Get-Process -Id $_ -EA 0 } | sort CPU -Descending | select -First 1; $c0 = $cp.TotalProcessorTime.TotalSeconds; $k0 = $cp.PrivilegedProcessorTime.TotalSeconds; $sw = [Diagnostics.Stopwatch]::StartNew(); Start-Sleep -Seconds ([int]$v[1]); $cp.Refresh()
        $t = $sw.Elapsed.TotalSeconds; say ("cpu: {0:F2} cores over {1:F1} s, {2:F2} of it kernel ({3} logical processors)" -f (($cp.TotalProcessorTime.TotalSeconds - $c0) / $t), $t, (($cp.PrivilegedProcessorTime.TotalSeconds - $k0) / $t), [Environment]::ProcessorCount) } catch { say "cpu: FAILED $_" } }   # cpu:SECONDS, processor use of the game
    'kdown' { say "kdown $($v[1]): $([HW]::KeyEdge((tree), [uint32]$v[1], 0x100))" }   # kdown:VK / kup:VK = hold a key across other steps (bomb mode = Shift held while clicking)
    'kup' { say "kup $($v[1]): $([HW]::KeyEdge((tree), [uint32]$v[1], 0x101))" }
    'mdown' { say "mdown: $([HW]::Post((tree), 0x201))" }
    'mup' { say "mup: $([HW]::Post((tree), 0x202))" }
    'rclick' { say "rclick: $([HW]::Mouse((tree), 0x204, 0x205, 100))" }
    'move' { say "move: $([HW]::Move((tree), [int]$v[1], [int]$v[2]))" }
    'end' { $byus = $true; foreach ($q in (tree)) { try { [void][System.Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$q").Set(); say "end: stop event of $q set" } catch {} } }
    'until' { $txt = ($v[1..($v.Count - 2)] -join ':'); $lim = [int]$v[-1]; $u0 = Get-Date; $hit = $false
      while (-not $p.HasExited -and ((Get-Date) - $u0).TotalSeconds -lt $lim -and (& $left) -gt 0) { if (has $txt) { $hit = $true; break }; Start-Sleep 1; look }
      $untils[$txt] = $hit; say "until '$txt': $(if ($hit) { 'yes' } else { 'NO' }) after $([int]((Get-Date) - $u0).TotalSeconds) s" }
    default { say "unknown step '$st' skipped" } }
}
while (-not $p.HasExited -and (& $left) -gt 0) { Start-Sleep 2; look }
if (-not $p.HasExited) { $byus = $true; say "time limit $Limit s: ask the game to end (stop event)"; $e = $null
  foreach ($q in (tree)) { try { $e = [System.Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$q"); [void]$e.Set(); say "stop event of $q set" } catch {} }
  if (-not $p.WaitForExit(30000)) { say 'still running after 30 s: stopped'; (tree) | % { Stop-Process -Id $_ -Force -EA 0 } } }
say "exit code $($p.ExitCode) after $([int]((Get-Date) - $t0).TotalSeconds) s"
$kids = @(Get-CimInstance Win32_Process | ? { $_.Name -match 'Battlestations' }); if ($kids) { say "game processes still there: $($kids.ProcessId -join ' ')" }
$s1b = @(Get-Process | ? { $_.SessionId -ne 0 } | % { $_.Id }); $new = @($s1b | ? { $s1 -notcontains $_ })
say ("session-1+ processes after: $($s1b.Count), new since start: $($new.Count) " + (($new | % { $q = Get-Process -Id $_ -EA 0; if ($q) { $q.Name + '/' + $q.SessionId } }) -join ' '))
Copy-Item "$B\logs" "$R\logs" -Recurse -EA 0; if (Test-Path "$B\word_watch.log") { Copy-Item "$B\word_watch.log" "$R\logs\word_watch.log" -EA 0 }; Get-ChildItem $B -Recurse -Filter bsp_r4host.log -EA 0 | % { Copy-Item $_.FullName "$R\logs\bsp_r4host.log" -EA 0 }; if ($D3d9Extra -match 'probe=') { New-Item -ItemType Directory -Force "$R\analysis" | Out-Null; foreach ($f in "$B\bin\bsp_r4lib.log", "$B\bin\r4_dump") { if (Test-Path $f) { Copy-Item $f "$R\analysis" -Recurse -Force -EA 0 } } }   # the renderer (in the process) writes its log and the dump frame next to bin\
$sh = @(Get-ChildItem "$R\shots" -Filter *.png -EA 0); say "shots: $($sh.Count) PNG in $R\shots"
if (Test-Path $gl) { $g = Get-Content $gl -EA 0
  foreach ($k in 'profile: screen open', 'profile: signed in as', 'MISSION start', 'MISSION loaded', 'MISSION played', 'MISSION RESULT', 'MISSION back at the menu', 'end of the test', 'QUIT', 'STOP', 'guest fault', 'K3: ', 'K2_DEAD_CALL', 'swap', 'Swap', 'device', 'ring: ') {
    $m = @($g | Select-String -SimpleMatch $k); say ("grep '$k': $($m.Count)" + $(if ($m.Count) { ' | ' + ($m[0].Line.Substring(0, [Math]::Min(160, $m[0].Line.Length))) + $(if ($m.Count -gt 1) { ' | last: ' + $m[-1].Line.Substring(0, [Math]::Min(160, $m[-1].Line.Length)) }) })) } }
else { say 'no guest64.log' }
$why = @(); $c = $p.ExitCode; if ($c -ne 0 -and -not ($c -eq 98 -and $byus)) { $why += "exit=$c" }   # 98 = ended by our stop event (step end / time limit): no error
if (-not (Test-Path $gl)) { $v = 'INCONCLUSIVE'; $why += 'no guest64.log (INFRA)' } else {
  $g = Get-Content $gl -Raw -EA 0; $st = [regex]::Match($g, '.*STOP.*').Value;   # case-sensitive, as the Lenovo gate's grep (the stop event line says 'stop')
  if ($st) { $why += "STOP[$($st.Substring(0, [Math]::Min(120, $st.Length)))]" }
  $f = ([regex]::Matches($g, 'guest fault')).Count; if ($f) { $why += "faults=$f" }; $d = ([regex]::Matches($g, 'K2_DEAD_CALL')).Count; if ($d) { $why += "K2_DEAD_CALL=$d" }
  $k3 = [regex]::Matches($g, 'K3: .*?(\d+) bypass'); if ($k3.Count -and $k3[$k3.Count - 1].Groups[1].Value -ne '0') { $why += "K3[$($k3[$k3.Count - 1].Groups[1].Value) bypass]" }
  # 'refused: belongs to': another owner sits on a function, so the old code runs there. Known at start-up: nine marks, plus two that autostart takes (tests only). Any other = FAIL (20/12, main menu rows)
  $known = '004254B0','008F81F0','0073D410','0073CE20','00BECEE0','0073CB10','00BECE70','00BEC1A0','00738360','00737A50','00535EE0'
  $oldMenu = '00584AE0','005884A0','00588460'; $bn = [regex]::Match([string](Get-Content "$B\bin\build.txt" -TotalCount 1 -EA 0), 'B(\d+)\.(\d+)'); $known2 = ''   # the three menu rows: known up to B10.104b, a FAIL from B10.105 on
  if ($bn.Success -and ([int]$bn.Groups[1].Value * 1000 + [int]$bn.Groups[2].Value) -le 10104) { $known += $oldMenu; if ($g -match 'set_fn 00584AE0 by \S+ refused') { $known2 = ' | known: old menu rows (repaired in B10.105)' } }
  $ref = @([regex]::Matches($g, 'set_fn ([0-9A-F]{8}) by (\S+) refused: belongs to') | ? { $known -notcontains $_.Groups[1].Value } | % { $_.Groups[1].Value + ' ' + $_.Groups[2].Value } | Select-Object -Unique)
  if ($ref.Count) { $why += "REFUSED[$($ref.Count): $($ref -join ', ')]" }
  $ms = ([regex]::Matches($g, 'MISSION start ')).Count; $ld = ([regex]::Matches($g, 'MISSION loaded')).Count; $rs = ([regex]::Matches($g, 'MISSION RESULT')).Count
  $facts = "mission start=$ms loaded=$ld result=$rs, untils: " + (($untils.Keys | % { "$_=$($untils[$_])" }) -join ', ')
  $v = if ($why.Count) { 'FAIL' } elseif ($menu) { if ($untils.Count -and -not @($untils.Values | ? { -not $_ }).Count) { 'PASS' } else { 'FAIL' } } elseif ($ms -ge 1 -and $ld -ge 1 -and $rs -ge 1) { 'PASS' } else { 'INCONCLUSIVE' } }
$line = "$v $Name : $($why -join ' ') $facts (shots $($sh.Count))$known2"; say "VERDICT $line"; Set-Content "$R\VERDICT.txt" $line -Encoding UTF8
