# hidden_run.ps1 - one hidden flight of a test package on the second Windows test machine (lane B tools/win4060, 17/12).
# Runs ONLY from an ssh session (Windows session 0, services window station): nothing can reach the owner's console session.
# No OS input (no SendInput): the game runs with window=0 input=0 (live.ini) and the test module's autostart (mission=) plays the mission.
# Keys (steps key:VK) are posted as WM_KEYDOWN/WM_KEYUP to the game's own hidden windows: the top-level one (the xlive profile picker reads it)
# and the message-only window guest64_keys (live.ini posted=1, imp_live.cpp; builds before it ignore posted=1 and cannot pass the title screen).
# Steps (subset of probe.exe): w:S  key:VK[:MS]  click  rclick  move:DX:DY  until:TEXT:S (text in logs\guest64.log)  end (stop event = a clean quit)
# Verdict: $R\VERDICT.txt (PASS / FAIL / INCONCLUSIVE + facts), as the Lenovo gate's base() + the smoke's mission lines.
# Pictures: the renderer's own PNG path (d3d9.ini shot_clock / shots / shot_dir), never a screen grab.
# -TestIni "resume=1;k=v" adds lines to test.ini (resume=1: start the mission as the menu's "continue from checkpoint" Yes does, savetrip 20/12)
# Usage: powershell -File hidden_run.ps1 -Name RUN [-Pkg dir_with_BSP64] [-Mission IJN12] [-Play 60] [-Limit 900] [-Shots "600,1800"] [-ShotClock 10] [-Extra "k=v;k=v"] [-D3d9Extra "k=v;k=v"] [-Res 1280x720]
param([Parameter(Mandatory)][string]$Name, [string]$Pkg = '', [string]$Mission = 'IJN12', [string]$Play = '60', [int]$Limit = 900,
      [string]$Shots = '600,1800,3000', [int]$ShotClock = 10, [string]$Extra = '', [string]$D3d9Extra = '', [string]$Data = '', [string]$TestDll = '', [string]$Steps = '', [string]$TestIni = '', [int]$Guard = 0, [string]$CaptureIni = '', [string]$Res = '',
      [int]$Desk = 0, [string]$Prio = 'BelowNormal', [int]$Cores = 0, [int]$Visible = 0, [int]$SelfTest = 0)
# 23.12 main PC (machines/main.env, M_MODE=local): no ssh, so no session 0. -Desk 1 = this script starts itself again (-Desk 2) on a NEW, never shown desktop
#   (WinSta0\bsp_hidden_<run>) with no console window; the game it starts inherits that desktop, so nothing reaches the owner's desktop (WinSta0\Default).
#   -Cores N: this script and the game only on the last N logical processors (the rest stay free for builds; Idle priority starved the game
#   under a 10-compiler build: 6 % CPU, no title screen in 2 min). Any other session than 0 without -Desk 2 on a bsp_hidden_ desktop is refused, as before.
# -Visible 1 (only the Lenovo, w4060_run.sh W4060_VISIBLE=1): from session 0, run once more in the logged-on user's session through a one-shot task (deleted after), window=1.
# -SelfTest 1: the input guard must refuse a planted foreign PID (prints SELFTEST PASS / FAIL); no game is started.
$ErrorActionPreference = 'Stop'
trap { $t = (Get-Date -Format HH:mm:ss) + " ERROR: $_ (line $($_.InvocationInfo.ScriptLineNumber))"; if ($log) { Add-Content $log $t }; $t; break }   # 23.12: the hidden-desktop start has no console: the reason must reach hidden_run.txt
$menu = $Mission -eq 'NONE'; if ($menu) { $Mission = '' }   # -Mission NONE: no autostart, the steps drive the menu; the verdict then rests on the steps (20/12)
$W = Split-Path -Parent $MyInvocation.MyCommand.Path                       # D:\test\w4060 (this file, data, packages, runs)
if (-not $Pkg) { $Pkg = Join-Path $W 'pkg' }; if (-not $Data) { $Data = Join-Path $W 'game' }; if (-not $TestDll) { $TestDll = Join-Path $W 'bsp_test.dll' }
$me = [System.Diagnostics.Process]::GetCurrentProcess(); $Self = $MyInvocation.MyCommand.Path; $SP = $PSBoundParameters
function again($extra) {   # a small script that calls this one again with the same arguments (+ extra); a file, so no command line quoting and no 261-character task limit
  $a = @($SP.GetEnumerator() | ? { $_.Key -notin 'Desk', 'Visible' } | % { "-$($_.Key) '" + ([string]$_.Value -replace "'", "''") + "'" })
  $f = Join-Path $W ('again_' + $Name + '.ps1'); ("& '" + ($Self -replace "'", "''") + "' " + ($a -join ' ') + " $extra; exit `$LASTEXITCODE") | Set-Content $f -Encoding UTF8; $f }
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
  public static string Key(uint[] pids, uint vk, int ms) { Check(pids); var t = Targets(pids, true); uint sc = MapVirtualKey(vk, 0);
      foreach (var h in t) PostMessage(h, 0x100, (IntPtr)vk, (IntPtr)(1 | (sc << 16))); System.Threading.Thread.Sleep(ms);
      foreach (var h in t) PostMessage(h, 0x101, (IntPtr)vk, unchecked((IntPtr)(int)(1 | (sc << 16) | 0xC0000000))); return t.Count + " window(s), " + Feeds(pids).Count + " of them guest64_keys"; }
  public static string Mouse(uint[] pids, uint down, uint up, int ms) { Check(pids); var t = Feeds(pids); foreach (var h in t) PostMessage(h, down, IntPtr.Zero, IntPtr.Zero); System.Threading.Thread.Sleep(ms); foreach (var h in t) PostMessage(h, up, IntPtr.Zero, IntPtr.Zero); return t.Count + " guest64_keys"; }
  public static string KeyEdge(uint[] pids, uint vk, uint m) { Check(pids); var t = Targets(pids, true); uint sc = MapVirtualKey(vk, 0); uint lp = 1 | (sc << 16) | (m == 0x101 ? 0xC0000000u : 0u); foreach (var h in t) PostMessage(h, m, (IntPtr)vk, (IntPtr)(long)lp); return t.Count + " window(s)"; }
  public static string Post(uint[] pids, uint m) { Check(pids); var t = Feeds(pids); foreach (var h in t) PostMessage(h, m, IntPtr.Zero, IntPtr.Zero); return t.Count + " guest64_keys"; }
  public static string Move(uint[] pids, int dx, int dy) { Check(pids); var t = Feeds(pids); foreach (var h in t) PostMessage(h, 0x8001, (IntPtr)dx, (IntPtr)dy); return t.Count + " guest64_keys"; }
  // 23.12 input guard: every key / mouse / stop goes only to the process this script started (Own) and its children, checked here again with the
  // process table (parent chain to the root, started after it: a reused PID does not pass). Anything else throws "REFUSED", nothing is posted.
  static uint root; static DateTime rootStart;
  public static void Own(uint pid) { root = pid; rootStart = System.Diagnostics.Process.GetProcessById((int)pid).StartTime; }
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)] struct PE { public uint size, usage, pid; public IntPtr heap; public uint module, threads, parent; public int pri; public uint flags; [MarshalAs(UnmanagedType.ByValTStr, SizeConst=260)] public string name; }
  [DllImport("kernel32.dll")] static extern IntPtr CreateToolhelp32Snapshot(uint f, uint p);
  [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Process32FirstW(IntPtr s, ref PE e);
  [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] static extern bool Process32NextW(IntPtr s, ref PE e);
  [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
  public static bool Mine(uint pid) {
    if (root == 0) return false; var par = new Dictionary<uint, uint>(); var s = CreateToolhelp32Snapshot(2, 0); var e = new PE(); e.size = (uint)Marshal.SizeOf(e);
    for (bool ok = Process32FirstW(s, ref e); ok; ok = Process32NextW(s, ref e)) par[e.pid] = e.parent; CloseHandle(s);
    for (uint q = pid, n = 0; n < 64; n++) {
      if (q == root) { try { return System.Diagnostics.Process.GetProcessById((int)pid).StartTime >= rootStart.AddSeconds(-1); } catch { return false; } }
      uint u; if (!par.TryGetValue(q, out u) || u == 0 || u == q) return false; q = u; }
    return false; }
  public static uint[] Check(uint[] pids) { foreach (var q in pids) if (!Mine(q)) throw new Exception("REFUSED: input to pid " + q + ", not the game this run started (pid " + root + ")"); return pids; }
  // 23.12 a new desktop that is never shown (main PC: no session 0 without ssh); the child runs there with no console window
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)] struct SI { public int cb; public string r, desk, title; public int x, y, w, h, cx, cy, fill, flags; public short show, r2; public IntPtr r3, i, o, e; }
  [StructLayout(LayoutKind.Sequential)] struct PI { public IntPtr hp, ht; public uint pid, tid; }
  [DllImport("kernel32.dll", CharSet=CharSet.Unicode, SetLastError=true)] static extern bool CreateProcess(string app, StringBuilder cmd, IntPtr pa, IntPtr ta, bool inh, uint flags, IntPtr env, string dir, ref SI si, out PI pi);
  [DllImport("kernel32.dll")] static extern uint WaitForSingleObject(IntPtr h, uint ms);
  [DllImport("kernel32.dll")] static extern bool GetExitCodeProcess(IntPtr h, out uint c);
  [DllImport("user32.dll", CharSet=CharSet.Unicode, SetLastError=true)] static extern IntPtr CreateDesktop(string n, IntPtr d, IntPtr m, uint f, uint a, IntPtr sa);
  [DllImport("user32.dll")] static extern bool CloseDesktop(IntPtr h);
  public static int RunHidden(string desk, string cmd, uint prio) {
    IntPtr d = CreateDesktop(desk, IntPtr.Zero, IntPtr.Zero, 0, 0x10000000, IntPtr.Zero); if (d == IntPtr.Zero) return -1000 - Marshal.GetLastWin32Error();
    var si = new SI(); si.cb = Marshal.SizeOf(si); si.desk = "WinSta0\\" + desk; PI pi;
    if (!CreateProcess(null, new StringBuilder(cmd), IntPtr.Zero, IntPtr.Zero, false, 0x08000000 | prio, IntPtr.Zero, null, ref si, out pi)) { int er = Marshal.GetLastWin32Error(); CloseDesktop(d); return -2000 - er; }
    WaitForSingleObject(pi.hp, 0xFFFFFFFF); uint c; GetExitCodeProcess(pi.hp, out c); CloseHandle(pi.hp); CloseHandle(pi.ht); CloseDesktop(d); return (int)c; }
}
'@
$st0 = [HW]::Station()
if ($SelfTest) {   # plant -> caught: a process of ours that is not the game root's child, this shell, its parent and explorer must all be refused; the root and its child pass
  $si = New-Object Diagnostics.ProcessStartInfo 'cmd.exe', '/c ping -n 20 127.0.0.1 >nul'; $si.UseShellExecute = $false; $si.CreateNoWindow = $true
  $own = [Diagnostics.Process]::Start($si); [HW]::Own([uint32]$own.Id); Start-Sleep 1
  $other = [Diagnostics.Process]::Start($si); $kid = @(Get-CimInstance Win32_Process -Filter "ParentProcessId=$($own.Id)" | % { [uint32]$_.ProcessId })
  $chk = @(); foreach ($q in @([uint32]$own.Id) + $kid) { try { [void][HW]::Key(@($q), 13, 10); $chk += "ok: own pid $q accepted" } catch { $chk += "FAIL: own pid $q refused ($($_.Exception.InnerException.Message))" } }
  $plant = @([uint32]$other.Id, [uint32]$PID, [uint32](Get-CimInstance Win32_Process -Filter "ProcessId=$PID").ParentProcessId) + @(Get-Process explorer -EA 0 | % { [uint32]$_.Id })
  foreach ($q in $plant) { foreach ($m in 'Key', 'Mouse', 'Post', 'Move') { try { switch ($m) { 'Key' { [void][HW]::Key(@($q), 13, 10) } 'Mouse' { [void][HW]::Mouse(@($q), 0x201, 0x202, 10) } 'Post' { [void][HW]::Post(@($q), 0x201) } 'Move' { [void][HW]::Move(@($q), 1, 1) } }; $chk += "FAIL: planted pid $q NOT caught by $m" } catch { if ($_.Exception.InnerException.Message -like 'REFUSED*') { $chk += "ok: planted pid $q caught by $m" } else { $chk += "FAIL: $m $q $_" } } } }
  $own, $other | % { try { $_.Kill() } catch {} }; $kid | % { Stop-Process -Id $_ -Force -EA 0 }
  $chk; if (@($chk | ? { $_ -like 'FAIL*' }).Count) { 'SELFTEST FAIL'; exit 1 } else { "SELFTEST PASS ($($chk.Count) checks, station $st0)"; exit 0 } }
if ($me.SessionId -eq 0 -and $Visible -eq 1) {   # Lenovo only (w4060_run.sh refuses W4060_VISIBLE elsewhere): one-shot task in the logged-on user's session, deleted after
  $f = again '-Visible 2'; $tn = 'bsp_visible_' + ($Name -replace '[^\w]', '_'); $t0v = Get-Date; $vr = Join-Path $W "runs\$Name\VERDICT.txt"
  schtasks /Create /TN $tn /TR "powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File `"$f`"" /SC ONCE /ST 23:59 /IT /F | Out-Null
  schtasks /Run /TN $tn | Out-Null; 'visible run started in the user session (task ' + $tn + ')'
  while (((Get-Date) - $t0v).TotalSeconds -lt $Limit + 300) { Start-Sleep 5; if ((Test-Path $vr) -and (Get-Item $vr).LastWriteTime -gt $t0v) { break } }
  schtasks /Delete /TN $tn /F | Out-Null; Remove-Item $f -EA 0; Get-Content (Join-Path $W "runs\$Name\hidden_run.txt") -EA 0; if (Test-Path $vr) { exit 0 } else { 'INFRA: the visible run wrote no VERDICT.txt'; exit 7 } }
elseif ($me.SessionId -eq 0) { }                                             # ssh session 0 (win4060, lg, lenovo): as before
elseif ($Desk -eq 1 -and $st0 -eq 'WinSta0\Default') {                     # main PC: start again on a new hidden desktop and wait for it
  $f = again '-Desk 2'; $dn = 'bsp_hidden_' + ($Name -replace '[^\w]', '_') + '_' + $PID; $pf = @{ Idle = 0x40; BelowNormal = 0x4000 }[$Prio]; if (-not $pf) { $pf = 0x4000 }
  $c = [HW]::RunHidden($dn, "powershell.exe -NoProfile -ExecutionPolicy Bypass -File `"$f`"", [uint32]$pf); Remove-Item $f -EA 0
  Get-Content (Join-Path $W "runs\$Name\hidden_run.txt") -EA 0; if ($c -lt 0) { "INFRA: hidden desktop start failed ($c)"; exit 7 }; exit $c }
elseif ($Desk -eq 2 -and $st0 -like 'WinSta0\bsp_hidden_*') { }            # we are the second start, on the hidden desktop
elseif ($Visible -eq 2 -and $st0 -eq 'WinSta0\Default') { }                # the Lenovo's visible run (its one-shot task)
else { 'REFUSED: session ' + $me.SessionId + ', station ' + $st0 + ': not session 0 and not a bsp_hidden_ desktop: a window could reach the owner'; exit 9 }
$R = Join-Path $W ('runs\' + $Name); if (Test-Path $R) { Move-Item $R ($R + '.old_' + (Get-Date -Format HHmmss)) }
New-Item -ItemType Directory -Force "$R\shots" | Out-Null
$log = "$R\hidden_run.txt"; function say($t) { $l = (Get-Date -Format HH:mm:ss) + ' ' + $t; Add-Content $log $l; $l }
say "run $Name pkg $Pkg data $Data mission $Mission play $Play limit $Limit s; this shell: session $($me.SessionId), station $([HW]::Station())"
$s1 = @(Get-Process | ? { $_.SessionId -ne 0 } | % { $_.Id }); say "session-1+ processes before: $($s1.Count)"
robocopy "$Pkg\BSP64" "$R\BSP64" /E /NFL /NDL /NJH /NJS /NP | Out-Null
say "overlay files: $(@(Get-ChildItem "$R\BSP64\user\scripts" -Recurse -File -EA 0).Count)"
$B = "$R\BSP64"; $ini = Get-Content "$B\boot.ini" -Encoding UTF8
$set = @{ game = $Data; window = $(if ($Visible -eq 2) { '1' } else { '0' }); input = '0'; pad = '0'; sound = '0' }
$ini = $ini | % { $k = ($_ -split '=')[0]; if ($set.ContainsKey($k)) { "$k=" + $set[$k] } else { $_ } }
$ini += @('', 'box=0', 'posted=1'); foreach ($x in ($Extra -split ';' | ? { $_ })) { $ini += $x }
$ini | Set-Content "$B\boot.ini" -Encoding UTF8
New-Item -ItemType Directory -Force "$B\bin\test", "$B\logs\boot" | Out-Null; if (Test-Path "$B\bin\boot\time_calls.txt") { Copy-Item "$B\bin\boot\time_calls.txt" "$B\logs\boot" }; if (Test-Path "$B\bin\boot\count_calls.txt") { Copy-Item "$B\bin\boot\count_calls.txt" "$B\logs\boot" }; if ($CaptureIni) { New-Item -ItemType Directory -Force "$B\boot" | Out-Null; ($CaptureIni -replace ';', "`r`n") | Set-Content "$B\boot\capture_calls.txt" -Encoding ASCII }; Copy-Item $TestDll "$B\bin\test\bsp_test.dll"   # -CaptureIni "snapshot=1;snapshot_after=18": a world snapshot of the running mission (boot\captures\snap_<pid>.bin), for the Linux host
("enabled=1`nmission=$Mission`nplay=$Play`nend=1`n" + (($TestIni -split ';' | ? { $_ } | % { $_ + "`n" }) -join '')) | Set-Content "$B\bin\test\test.ini" -Encoding ASCII
"[d3d9]`r`nrenderer=2`r`nsync=0`r`nmsaa=4`r`nrender_thread=1`r`noverlay=0`r`npacket=0`r`nshort_path=1`r`nshort_many=5`r`nshots=$Shots`r`nshot_clock=$ShotClock`r`nshot_dir=$R\shots`r`n" + (($D3d9Extra -split ';' | ? { $_ } | % { $_ + "`r`n" }) -join '') | Set-Content "$R\d3d9.ini" -Encoding ASCII   # -D3d9Extra "gpu_file=...;gpu_clock=15": renderer keys (gpuprof 18/12)
$env:G64_D3D9_INI = "$R\d3d9.ini"
# L20.2 (Linux shader cache, ring parity): -D3d9Extra 'shader_dump=1' = the renderer also writes every shader it compiles to analysis\shader_cache
# (BSP_SHADER_CACHE=dump: the Linux package reads only that cache); 'ops_file=NAME' = ring.cpp's list of packet OPs, copied into analysis\ at the end
if ($D3d9Extra -match 'shader_dump=1') { New-Item -ItemType Directory -Force "$R\analysis\shader_cache" | Out-Null; $env:BSP_SHADER_CACHE = 'dump'; $env:BSP_SHADER_CACHE_DIR = "$R\analysis\shader_cache" }
if ($D3d9Extra -match 'probe=') { New-Item -ItemType Directory -Force "$R\analysis" | Out-Null; $env:BSP_ANALYSIS_OUT = "$R\analysis" }   # pixel probe (probe=x,y@clock): the renderer writes its dump frame (r4_dump\*.png) and r4_probe lines there
if ($Cores -gt 0 -and $Cores -lt [Environment]::ProcessorCount) { $n = [Environment]::ProcessorCount; $me.ProcessorAffinity = [IntPtr][long](((1L -shl $Cores) - 1) -shl ($n - $Cores)); say "cores: $Cores of $n (affinity 0x$('{0:X}' -f [long]$me.ProcessorAffinity))" }   # the game inherits it
$me.PriorityClass = $Prio                                         # the launcher and the game inherit it (CreateProcess without a priority flag)
$exe = "$B\Battlestations Pacific x64.exe"; $p = Start-Process -FilePath $exe -WorkingDirectory $B -PassThru; $null = $p.Handle; [HW]::Own([uint32]$p.Id)   # the handle keeps ExitCode readable (window-ok: the game itself, a GUI program; this script runs hidden)
$resWanted = if ($Res) { $Res -replace 'x', ' ' } else { '1920 1080' }   # -Res 1280x720 (23.12, HUD pictures): any size, the same way as the measurement's 1080
if ($Res -or $Name -cmatch '^[WL][SP][afct]\d') {   # measurement at 1920x1080: the launcher writes the desktop size of session 0 (1024x768) into options.txt; put 1080 back before the game reads it
  $of = "$R\BSP64\user\user_folders\csidl_5\Battlestations-Pacific\options.txt"; $n = 0; $u2 = Get-Date
  while (((Get-Date) - $u2).TotalSeconds -lt 10) { try { $tx = [IO.File]::ReadAllText($of); if ($tx -match 'Resolution 1024 768') { [IO.File]::WriteAllText($of, ($tx -replace 'Resolution 1024 768', "Resolution $resWanted")); $n++; break } } catch {}; Start-Sleep -Milliseconds 5 }
  say "options.txt: $resWanted set $n time(s) after $([int]((Get-Date) - $u2).TotalMilliseconds) ms (measurement)" }
function tree { $all = @(Get-CimInstance Win32_Process -Property ProcessId, ParentProcessId); $r = @([uint32]$p.Id); do { $n = $r.Count; $r = @($r + @($all | ? { $r -contains $_.ParentProcessId -and $r -notcontains $_.ProcessId } | % { [uint32]$_.ProcessId })) } while ($r.Count -gt $n); [uint32[]]$r }
say "started pid $($p.Id), session $($p.SessionId) (the game: same window station as this shell)"
$armed = $true; try { [void][HW]::Check(@([uint32]$PID)); $armed = $false; say 'input guard NOT armed: a planted pid (this shell) passed' } catch { say 'input guard armed: a planted pid (this shell) is refused' }   # 23.12, each flight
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
if ($D3d9Extra -match 'ops_file=([^;]+)') { $of = $Matches[1]; New-Item -ItemType Directory -Force "$R\analysis" | Out-Null; Get-ChildItem $B -Recurse -Filter $of -EA 0 | Select-Object -First 1 | % { Copy-Item $_.FullName "$R\analysis\$of" } }
Copy-Item "$B\logs" "$R\logs" -Recurse -EA 0; if (Test-Path "$B\word_watch.log") { Copy-Item "$B\word_watch.log" "$R\logs\word_watch.log" -EA 0 }; Get-ChildItem $B -Recurse -Filter bsp_r4host.log -EA 0 | % { Copy-Item $_.FullName "$R\logs\bsp_r4host.log" -EA 0 }; if ($D3d9Extra -match 'probe=') { New-Item -ItemType Directory -Force "$R\analysis" | Out-Null; foreach ($f in "$B\bin\bsp_r4lib.log", "$B\bin\r4_dump") { if (Test-Path $f) { Copy-Item $f "$R\analysis" -Recurse -Force -EA 0 } } }   # the renderer (in the process) writes its log and the dump frame next to bin\
$sh = @(Get-ChildItem "$R\shots" -Filter *.png -EA 0); say "shots: $($sh.Count) PNG in $R\shots"
if (Test-Path $gl) { $g = Get-Content $gl -EA 0
  foreach ($k in 'profile: screen open', 'profile: signed in as', 'MISSION start', 'MISSION loaded', 'MISSION played', 'MISSION RESULT', 'MISSION back at the menu', 'end of the test', 'QUIT', 'STOP', 'guest fault', 'K3: ', 'K2_DEAD_CALL', 'swap', 'Swap', 'device', 'ring: ') {
    $m = @($g | Select-String -SimpleMatch $k); say ("grep '$k': $($m.Count)" + $(if ($m.Count) { ' | ' + ($m[0].Line.Substring(0, [Math]::Min(160, $m[0].Line.Length))) + $(if ($m.Count -gt 1) { ' | last: ' + $m[-1].Line.Substring(0, [Math]::Min(160, $m[-1].Line.Length)) }) })) } }
else { say 'no guest64.log' }
$why = @(); if (-not $armed) { $why += 'INPUT_GUARD_NOT_ARMED' }; $c = $p.ExitCode; if ($c -ne 0 -and -not ($c -eq 98 -and $byus)) { $why += "exit=$c" }   # 98 = ended by our stop event (step end / time limit): no error
if (-not (Test-Path $gl)) { $v = 'INCONCLUSIVE'; $why += 'no guest64.log (INFRA)' } else {
  $g = Get-Content $gl -Raw -EA 0; $st = [regex]::Match($g, '.*STOP.*').Value;   # case-sensitive, as the Lenovo gate's grep (the stop event line says 'stop')
  if ($st) { $why += "STOP[$($st.Substring(0, [Math]::Min(120, $st.Length)))]" }
  $f = ([regex]::Matches($g, 'guest fault')).Count; if ($f) { $why += "faults=$f" }; $d = ([regex]::Matches($g, 'K2_DEAD_CALL')).Count; if ($d) { $why += "K2_DEAD_CALL=$d" }
  $u = ([regex]::Matches($g, 'BSPCHECK shot class unfinished')).Count; if ($u) { $why += "UNFINISHED_SHOT=$u" }   # a shot class fired / kept without BulletClass_AcquireAndFinalise: no look at +A8h, its first bomb / torpedo reads [0 + 0Ch] (B20.8 USNAS; launch.cpp keepFinished)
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
