# hidden_run.ps1 - one hidden flight of a test package on the second Windows test machine (lane B tools/win4060, 17/12).
# Runs ONLY from an ssh session (Windows session 0, services window station): nothing can reach the owner's console session.
# No OS input (no SendInput): the game runs with window=0 input=0 (live.ini) and the test module's autostart (mission=) plays the mission.
# Keys (steps key:VK) are posted as WM_KEYDOWN/WM_KEYUP to the game's own hidden windows: the top-level one (the xlive profile picker reads it)
# and the message-only window guest64_keys (live.ini posted=1, imp_live.cpp; builds before it ignore posted=1 and cannot pass the title screen).
# Steps (subset of probe.exe): w:S  key:VK[:MS]  click  rclick  mclick  move:DX:DY  at:X:Y[:S]  over:WIDGET[:S]  until:TEXT:S (text in logs\guest64.log)  close (the window's close button)  end (stop event = a clean quit)
# Verdict: $R\VERDICT.txt (PASS / FAIL / INCONCLUSIVE + facts), as the Lenovo gate's base() + the smoke's mission lines.
#   at:X:Y = the pointer to X, Y of the menu (0..1 over the 4:3 menu, the middle part of the wide layout); over:WIDGET = onto this widget (end of its path, e.g. Left2_pc_FrameBox
#   = START / SELECT, Right2_pc_FrameBox = BACK), once the game's own hit test finds it there. Both wait up to S (20) seconds and steer by what the game
#   says (logs\gui_widgets.txt, src/x64/test/gui_probe.cpp, test.ini gui=1: set by itself), so they work at every resolution. Never reached = FAIL.
#   move:DX:DY = mouse counts (480 = the height of the menu): only for relative moves; from a screen edge it depends on the layout (24.12 siege11).
# -Wide 1 (with -Res): the game's wide layout. In full screen the game asks the DESKTOP for its shape (1024x768 in session 0 = 4:3 menu, stretched), in a window the
#   size asked for: options.txt gets 'Fullscreen 0' too (the window is hidden anyway). No wide layout in the run = INCONCLUSIVE.
# Pictures: the renderer's own PNG path (d3d9.ini shot_clock / shots / shot_dir), never a screen grab.
# -TestIni "resume=1;k=v" adds lines to test.ini (resume=1: start the mission as the menu's "continue from checkpoint" Yes does, savetrip 20/12)
# Usage: powershell -File hidden_run.ps1 -Name RUN [-Pkg dir_with_BSP64] [-Mission IJN12] [-Play 60] [-Limit 900] [-Shots "600,1800"] [-ShotClock 10] [-Extra "k=v;k=v"] [-D3d9Extra "k=v;k=v"] [-Res 1280x720]
param([Parameter(Mandatory)][string]$Name, [string]$Pkg = '', [string]$Mission = 'IJN12', [string]$Play = '60', [int]$Limit = 900,
      [string]$Shots = '600,1800,3000', [int]$ShotClock = 10, [string]$Extra = '', [string]$D3d9Extra = '', [string]$Data = '', [string]$TestDll = '', [string]$Steps = '', [string]$TestIni = '', [int]$Guard = 0, [string]$CaptureIni = '', [string]$Res = '', [int]$LoadWait = 600,
      [int]$Desk = 0, [string]$Prio = 'BelowNormal', [int]$Cores = 0, [int]$Visible = 0, [int]$SelfTest = 0, [string]$Overlay = '', [string]$Slot = '', [string]$Beat = '', [int]$Wide = 0, [string]$RunId = '')
# 23.12 main PC (machines/main.env, M_MODE=local): no ssh, so no session 0. -Desk 1 = this script starts itself again (-Desk 2) on a NEW, never shown desktop
#   (WinSta0\bsp_hidden_<run>) with no console window; the game it starts inherits that desktop, so nothing reaches the owner's desktop (WinSta0\Default).
#   -Cores N: this script and the game only on the last N logical processors (the rest stay free for builds; Idle priority starved the game
#   under a 10-compiler build: 6 % CPU, no title screen in 2 min). Any other session than 0 without -Desk 2 on a bsp_hidden_ desktop is refused, as before.
# -Visible 1 (only the Lenovo, w4060_run.sh W4060_VISIBLE=1): from session 0, run once more in the logged-on user's session through a one-shot task (deleted after), window=1.
# -Slot S (slots 24.12, machines/win4060_2.env M_SLOT=2): a second flight slot on the same PC, root of its own (D:\test\w4060_2). The game's one-start lock
#   (launcher.cpp: Local\BSP_x64_package) would refuse the second game, so the run's boot.ini gets instance=S (launchers from slots 24.12 on name the lock
#   ..._instance_S); a package built before that gets the lock's name changed in THIS run's copy of the exe (Local\BSP_x64_packag<S>, one place, same
#   length; the package itself is not touched). Every root (any slot) holds <root>\root_in_use.lock open while it flies: a second flight in the same root is REFUSED.
# -SelfTest 1: the input guard must refuse a planted foreign PID (prints SELFTEST PASS / FAIL); no game is started.
$ErrorActionPreference = 'Stop'
trap { $t = (Get-Date -Format HH:mm:ss) + " ERROR: $_ (line $($_.InvocationInfo.ScriptLineNumber))"; if ($log) { Add-Content $log $t }; $t; break }   # 23.12: the hidden-desktop start has no console: the reason must reach hidden_run.txt
$menu = $Mission -eq 'NONE'; if ($menu) { $Mission = '' }   # -Mission NONE: no autostart, the steps drive the menu; the verdict then rests on the steps (20/12)
$W = Split-Path -Parent $MyInvocation.MyCommand.Path                       # D:\test\w4060 (this file, data, packages, runs)
if (-not $Pkg) { $Pkg = Join-Path $W 'pkg' }; if (-not $Data) { $Data = Join-Path $W 'game' }; if (-not $TestDll) { $TestDll = Join-Path $W 'bsp_test.dll' }
# 24.12 (train1 GUNDOTS_TRAIN / SAMFX_TRAIN: a 4-6 min load on a busy disk, the keys after 'until:MISSION start:120;w:60' landed on the loading screen): a step
# 'until:MISSION start:S' waits for 'MISSION loaded' (state 0Dh, the test module's line) when the module writes it, up to S + LoadWait s; older modules: 'MISSION start' as before
$loadedLine = $false; try { $loadedLine = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($TestDll)).Contains('MISSION loaded: id') } catch {}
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
  public static string Close(uint[] pids) { Check(pids); int n = 0; foreach (var h in Of(pids)) { var c = new StringBuilder(256); GetClassName(h, c, 256); if (c.ToString() == "Battlestations Pacific") { PostMessage(h, 0x10, IntPtr.Zero, IntPtr.Zero); ++n; } } return n + " window(s)"; }   // 25.12: WM_CLOSE, as the window's close button and alt+F4 send it
  public static string Move(uint[] pids, int dx, int dy) { Check(pids); var t = Feeds(pids); foreach (var h in t) PostMessage(h, 0x8001, (IntPtr)dx, (IntPtr)dy); return t.Count + " guest64_keys"; }
  // 24.12 the mouse steps at: / over:. Aim() is one round: reads the probe's text and says what to do next. A count moves the pointer 1/480 (AA3910); the loop
  // is closed (the next file says where it is), so no resolution, edge or speed setting is assumed. what: "X:Y" or a widget name.
  public class Turn { public long seq; public bool there; public int dx, dy; public string say = ""; }
  static float F(string t) { return float.Parse(t, System.Globalization.CultureInfo.InvariantCulture); }
  public static Turn Aim(string text, string what, bool widget) {
    var t = new Turn(); var l = (text ?? "").Split('\n'); long end = -1; float px = 0, py = 0, x = 0, y = 0, tx = 0.004f, ty = 0.004f; bool on = false, known = false, seen = false, hit = false; string under = "nothing", scr = "";
    foreach (var q in l) { var v = q.Trim().Split(' ');
      if (v[0] == "seq" && v.Length == 2) long.TryParse(v[1], out t.seq);
      else if (v[0] == "screen" && v.Length == 4) scr = ", screen " + v[1] + "x" + v[2] + (v[3] == "1" ? " wide layout" : " 4:3 layout");
      else if (v[0] == "end" && v.Length == 2) long.TryParse(v[1], out end);
      else if (v[0] == "pointer" && v.Length == 4) { px = F(v[1]); py = F(v[2]); on = v[3] != "0"; known = true; }
      else if (v[0] == "widget" && v.Length == 7) { bool h = v[1] == "1"; if (h) under = v[6];
        if (widget && !hit && ("." + v[6]).EndsWith("." + what, StringComparison.OrdinalIgnoreCase)) { seen = true; hit = h; x = (F(v[2]) + F(v[4])) / 2; y = (F(v[3]) + F(v[5])) / 2; tx = Math.Max(0.002f, (F(v[4]) - F(v[2])) / 8); ty = Math.Max(0.002f, (F(v[5]) - F(v[3])) / 8); } } }   // well inside: the middle quarter
    if (!known || end != t.seq) { t.seq = 0; t.say = "no pointer data from the game"; return t; }
    if (!widget) { var a = what.Split(':'); x = F(a[0]); y = F(a[1]); }
    t.say = "pointer " + px.ToString("F3") + " " + py.ToString("F3") + ", under it " + under + scr;
    if (widget && !seen) { t.say = "widget not on the screen; " + t.say; return t; }
    t.say = "target " + x.ToString("F3") + " " + y.ToString("F3") + "; " + t.say; if (!on) { t.say = "the pointer is switched off; " + t.say; return t; }
    float ex = x - px, ey = y - py; bool near = Math.Abs(ex) <= tx && Math.Abs(ey) <= ty;
    t.there = near && (!widget || hit); if (near) return t;
    t.dx = (int)Math.Round(ex * 480); t.dy = (int)Math.Round(ey * 480); return t; }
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
if ($SelfTest -eq 1) {   # plant -> caught: a process of ours that is not the game root's child, this shell, its parent and explorer must all be refused; the root and its child pass
  $si = New-Object Diagnostics.ProcessStartInfo 'cmd.exe', '/c ping -n 20 127.0.0.1 >nul'; $si.UseShellExecute = $false; $si.CreateNoWindow = $true
  $own = [Diagnostics.Process]::Start($si); [HW]::Own([uint32]$own.Id); Start-Sleep 1
  $other = [Diagnostics.Process]::Start($si); $kid = @(Get-CimInstance Win32_Process -Filter "ParentProcessId=$($own.Id)" | % { [uint32]$_.ProcessId })
  $chk = @(); foreach ($q in @([uint32]$own.Id) + $kid) { try { [void][HW]::Key(@($q), 13, 10); $chk += "ok: own pid $q accepted" } catch { $chk += "FAIL: own pid $q refused ($($_.Exception.InnerException.Message))" } }
  $plant = @([uint32]$other.Id, [uint32]$PID, [uint32](Get-CimInstance Win32_Process -Filter "ProcessId=$PID").ParentProcessId) + @(Get-Process explorer -EA 0 | % { [uint32]$_.Id })
  foreach ($q in $plant) { foreach ($m in 'Key', 'Mouse', 'Post', 'Move', 'Close') { try { switch ($m) { 'Key' { [void][HW]::Key(@($q), 13, 10) } 'Mouse' { [void][HW]::Mouse(@($q), 0x201, 0x202, 10) } 'Post' { [void][HW]::Post(@($q), 0x201) } 'Move' { [void][HW]::Move(@($q), 1, 1) } 'Close' { [void][HW]::Close(@($q)) } }; $chk += "FAIL: planted pid $q NOT caught by $m" } catch { if ($_.Exception.InnerException.Message -like 'REFUSED*') { $chk += "ok: planted pid $q caught by $m" } else { $chk += "FAIL: $m $q $_" } } } }
  $own, $other | % { try { $_.Kill() } catch {} }; $kid | % { Stop-Process -Id $_ -Force -EA 0 }
  $chk; if (@($chk | ? { $_ -like 'FAIL*' }).Count) { 'SELFTEST FAIL'; exit 1 } else { "SELFTEST PASS ($($chk.Count) checks, station $st0)"; exit 0 } }
if ($SelfTest -eq 2) {   # the mouse steps against a small copy of AA3910 (pointer, its limits, a START button), no game: both layouts reach START; plants: see each line
  function sim($wide, $gain, $what, $widget, $btn, $script) { $lo = if ($wide) { -0.15666667 } else { 0.01 }; $hi = if ($wide) { 1.1566666 } else { 0.99 }; $x = 0.5; $y = 0.5; $seq = 0; $n = 0
    $go = { param($dx, $dy) $script:x = [Math]::Min($hi, [Math]::Max($lo, $script:x + $dx / 480 * $gain)); $script:y = [Math]::Min(0.99, [Math]::Max(0.01, $script:y + $dy / 480 * $gain)) }; $script:x = $x; $script:y = $y
    $in = { $btn -and $script:x -ge 0.0974 -and $script:x -le 0.2026 -and $script:y -ge 0.8639 -and $script:y -le 0.9528 }
    if ($script) { foreach ($m in $script) { & $go $m[0] $m[1] }; return [bool](& $in) }
    while ($n -lt 30) { $seq++; $n++; $c = [Globalization.CultureInfo]::InvariantCulture; $t = "seq $seq`npointer $($script:x.ToString('F5', $c)) $($script:y.ToString('F5', $c)) 1`n" + $(if ($btn) { "widget $([int](& $in)) 0.0974 0.8639 0.2026 0.9528 _buttonhelp.Left2_pc_FrameBox`n" }) + "end $seq`n"
      $a = [HW]::Aim($t, $what, $widget); if ($a.there) { return [bool](& $in) }; & $go $a.dx $a.dy }; $false }
  $old = @(@(-5000, -5000), @(300, 300), @(-230, 130)); $chk = @(); $want = { param($n, $got, $w) $script:chk += "$(if ($got -eq $w) { 'ok' } else { 'FAIL' }): $n" }
  & $want 'over: START in the 4:3 layout' (sim $false 1 'Left2_pc_FrameBox' $true $true) $true
  & $want 'over: START in the wide layout' (sim $true 1 'Left2_pc_FrameBox' $true $true) $true
  & $want 'over: START, wide, a mouse 1.7 times faster' (sim $true 1.7 'Left2_pc_FrameBox' $true $true) $true
  & $want 'at: START in the 4:3 layout' (sim $false 1 '0.145:0.903' $false $true) $true
  & $want 'at: START in the wide layout' (sim $true 1 '0.145:0.903' $false $true) $true
  & $want 'the old fixed counts hit START in the 4:3 layout' (sim $false 1 '' $false $true $old) $true
  & $want 'PLANT wrong size: the old fixed counts miss START in the wide layout (B20.11c siege11, main PC)' (sim $true 1 '' $false $true $old) $false
  & $want 'PLANT no such widget on the screen: never there' (sim $true 1 'Left2_pc_FrameBox' $true $false) $false
  $g = "seq 7`npointer 0.15 0.9083 1`nwidget 0 0.0974 0.8639 0.2026 0.9528 _buttonhelp.Left2_pc_FrameBox`nwidget 1 0 0 1 1 _box.cover`nend 7`n"
  & $want 'PLANT a box lies over START: not there' ([HW]::Aim($g, 'Left2_pc_FrameBox', $true)).there $false
  & $want 'PLANT half a file: not there' ([HW]::Aim($g.Replace("end 7`n", '').Replace('widget 0', 'widget 1'), 'Left2_pc_FrameBox', $true)).there $false
  & $want 'PLANT pointer switched off: not there' ([HW]::Aim($g.Replace('0.9083 1', '0.9083 0').Replace('widget 0', 'widget 1'), 'Left2_pc_FrameBox', $true)).there $false
  $chk; if (@($chk | ? { $_ -like 'FAIL*' }).Count) { 'MOUSE SELFTEST FAIL'; exit 1 } else { "MOUSE SELFTEST PASS ($($chk.Count) checks)"; exit 0 } }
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
# slots 24.12: one flight per root at a time. The machine's lock keeps flights of one slot apart; this keeps apart two slots configured with the SAME root
# (they would share runs\, the dll, the driver, the result tars). The file stays open (no sharing) until this process ends, also when it is killed.
try { $rootLock = [IO.File]::Open((Join-Path $W 'root_in_use.lock'), 'OpenOrCreate', 'ReadWrite', 'None') } catch { "REFUSED: root $W is in use by another flight right now (root_in_use.lock is open): two flights must not share a root (runs, dll, driver, result tars)"; exit 10 }
$rb = [Text.Encoding]::ASCII.GetBytes("pid $PID run $Name slot '$Slot' since $(Get-Date -Format s)`r`n"); $rootLock.SetLength(0); $rootLock.Write($rb, 0, $rb.Length); $rootLock.Flush()
$R = Join-Path $W ('runs\' + $Name); if (Test-Path $R) { Move-Item $R ($R + '.old_' + (Get-Date -Format HHmmss)) }
New-Item -ItemType Directory -Force "$R\shots" | Out-Null
$log = "$R\hidden_run.txt"; function say($t) { $l = (Get-Date -Format HH:mm:ss) + ' ' + $t; Add-Content $log $l; $l }
# kitv 24.12: -RunId = the id the caller made for THIS flight (machine, time, pid); w4060_run.sh refuses a fetched result whose first line has another
say "run $Name pkg $Pkg data $Data mission $Mission play $Play limit $Limit s; this shell: session $($me.SessionId), station $([HW]::Station()); id $RunId"
# >>> lockbeat (test_lockfix.py runs this block as it is)
# lockfix 24.12: -Beat '<lock folder>|<token>' (w4060_run.sh from the kit): THIS script keeps the machine lock's heartbeat, every 60 s, but only while a
# process of this run lives (the game under $R, or a child of this script: robocopy of the package) or hidden_run.txt grows. The heartbeat is a progress signal now: a holder that hangs anywhere else
# (staging, a fetch, a sleep loop) stops beating, and `bsp.py lock machines` shows it STUCK after 10 min. The beat stops with this process.
if ($Beat) { $bl = $Beat.Split('|'); $bps = [powershell]::Create(); [void]$bps.AddScript({ param($dir, $tok, $run, $every, $me)
    $last = -1; while ($true) { Start-Sleep $every
      $alive = @(Get-Process -EA 0 | ? { $_.Path -and $_.Path.StartsWith($run + '\', 'OrdinalIgnoreCase') }).Count -gt 0
      if (-not $alive) { $alive = @(Get-CimInstance Win32_Process -Filter "ParentProcessId=$me AND Name<>'conhost.exe'" -EA 0).Count -gt 0 }   # a child of this script works (robocopy of the package, the game)
      $sz = 0; if (Test-Path "$run\hidden_run.txt") { $sz = (Get-Item "$run\hidden_run.txt").Length }
      if ($alive -or $sz -ne $last) { $last = $sz; try { $f = "$dir\owner.txt"; $q = (Get-Content $f -Raw).Trim().Split(' ')
          if ($q[0] -ne $tok) { return }; $q[5] = [DateTimeOffset]::UtcNow.ToUnixTimeSeconds(); Set-Content $f ($q -join ' ') -Encoding ASCII } catch {} } } }).AddArgument($bl[0]).AddArgument($bl[1]).AddArgument($R).AddArgument([int]($env:BSP_BEAT_S, 60 -ne $null)[0]).AddArgument($PID)
  $null = $bps.BeginInvoke(); say "lock heartbeat: $($bl[0]) while this run makes progress" }
# <<< lockbeat
$s1 = @(Get-Process | ? { $_.SessionId -ne 0 } | % { $_.Id }); say "session-1+ processes before: $($s1.Count)"
robocopy "$Pkg\BSP64" "$R\BSP64" /E /NFL /NDL /NJH /NJS /NP | Out-Null
if ($Overlay) {   # 24.12 -Overlay DIR (w4060_run.sh W4060_OVERLAY): a data overlay staged once on this machine (<root>\overlays\ov_<sha>), hard-linked into this run's BSP64\user; a file the package has stays the package's
  if (-not (Test-Path "$Overlay\_staged.txt")) { throw "no staged overlay $Overlay (w4060_run.sh stages it)" }
  $ov = (Resolve-Path $Overlay).Path.TrimEnd('\'); $u = "$R\BSP64\user"; $nl = 0; $nc = 0; $nk = 0; $t0 = Get-Date
  Get-ChildItem -LiteralPath $ov -Recurse -File | ? { $_.Name -ne '_staged.txt' } | % { $d = Join-Path $u $_.FullName.Substring($ov.Length + 1)
    if (Test-Path -LiteralPath $d) { $nk++; return }; $dd = Split-Path $d; if (-not (Test-Path -LiteralPath $dd)) { New-Item -ItemType Directory -Force $dd | Out-Null }
    try { New-Item -ItemType HardLink -Path $d -Target $_.FullName -EA Stop | Out-Null; $nl++ } catch { Copy-Item -LiteralPath $_.FullName $d; $nc++ } }
  say "overlay $ov`: $nl linked, $nc copied, $nk kept from the package ($([int]((Get-Date) - $t0).TotalSeconds) s)" }
say "overlay files: $(@(Get-ChildItem "$R\BSP64\user\scripts" -Recurse -File -EA 0).Count)"
$B = "$R\BSP64"; $ini = Get-Content "$B\boot.ini" -Encoding UTF8
$set = @{ game = $Data; window = $(if ($Visible -eq 2) { '1' } else { '0' }); input = '0'; pad = '0'; sound = '0' }
$ini = $ini | % { $k = ($_ -split '=')[0]; if ($set.ContainsKey($k)) { "$k=" + $set[$k] } else { $_ } }
$ini += @('', 'box=0', 'posted=1'); foreach ($x in ($Extra -split ';' | ? { $_ })) { $ini += $x }
$slotNote = ''; if ($Slot) {   # slots 24.12: the game's one-start lock gets this slot's name (see -Slot above)
  $sl = $Slot -replace '[^A-Za-z0-9_]', ''; if (-not $sl) { throw "bad -Slot '$Slot'" }; $ini += "instance=$sl"
  $xe = "$B\Battlestations Pacific x64.exe"; $xb = [IO.File]::ReadAllBytes($xe); $l1 = [Text.Encoding]::GetEncoding(28591); $xt = $l1.GetString($xb)
  $u = { param($t) $l1.GetString([Text.Encoding]::Unicode.GetBytes($t)) }
  if ($xt.Contains((& $u 'Local\BSP_x64_package_instance_'))) { $slotNote = "slot $sl`: the launcher knows instance= (lock Local\BSP_x64_package_instance_$sl)" }
  else { $old = (& $u "Local\BSP_x64_package`0"); $at = $xt.IndexOf($old, [StringComparison]::Ordinal); $at2 = if ($at -ge 0) { $xt.IndexOf($old, $at + 2, [StringComparison]::Ordinal) } else { -1 }
    if ($at -lt 0 -or $at2 -ge 0) { throw "slot $sl`: the exe has $(if ($at -lt 0) { 'no' } else { 'more than one' }) one-start lock name 'Local\BSP_x64_package': no second game can start beside another" }
    $ch = [Text.Encoding]::Unicode.GetBytes($sl.Substring($sl.Length - 1)); $xb[$at + 2 * 20] = $ch[0]; $xb[$at + 2 * 20 + 1] = $ch[1]; [IO.File]::WriteAllBytes($xe, $xb)
    $slotNote = "slot $sl`: this package's launcher predates instance= (slots 24.12): its one-start lock is renamed in THIS run's copy of the exe, Local\BSP_x64_package -> Local\BSP_x64_packag$($sl.Substring($sl.Length - 1)) (1 place, same length; the package is not touched)" }
  Remove-Variable xb, xt }
$ini | Set-Content "$B\boot.ini" -Encoding UTF8; if ($slotNote) { say $slotNote }
New-Item -ItemType Directory -Force "$B\bin\test", "$B\logs\boot" | Out-Null; if (Test-Path "$B\bin\boot\time_calls.txt") { Copy-Item "$B\bin\boot\time_calls.txt" "$B\logs\boot" }; if (Test-Path "$B\bin\boot\count_calls.txt") { Copy-Item "$B\bin\boot\count_calls.txt" "$B\logs\boot" }; if ($CaptureIni) { New-Item -ItemType Directory -Force "$B\boot" | Out-Null; ($CaptureIni -replace ';', "`r`n") | Set-Content "$B\boot\capture_calls.txt" -Encoding ASCII }; Copy-Item $TestDll "$R\bsp_test.dll"; Copy-Item "$R\bsp_test.dll" "$B\bin\test\bsp_test.dll"   # -CaptureIni "snapshot=1;snapshot_after=18": a world snapshot of the running mission (boot\captures\snap_<pid>.bin), for the Linux host
if ($Steps -match '(^|;)(at|over|poll|move):' -and $TestIni -notmatch '(^|;)gui=') {   # the mouse steps need the test module's gui=1 (24.12); an older module cannot do at: / over:
  if ([Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($TestDll)).Contains("gui=`0")) { $TestIni = (@($TestIni, 'gui=1') | ? { $_ }) -join ';' }
  elseif ($Steps -match '(^|;)(at|over):') { throw "the test dll $TestDll does not know gui=1, which the steps at: / over: need: bash tools/win4060/build_testdll.sh" } }
("enabled=1`nmission=$Mission`nplay=$Play`nend=1`n" + (($TestIni -split ';' | ? { $_ } | % { $_ + "`n" }) -join '')) | Set-Content "$B\bin\test\test.ini" -Encoding ASCII
"[d3d9]`r`nrenderer=2`r`nsync=0`r`nmsaa=4`r`nrender_thread=1`r`noverlay=0`r`npacket=0`r`nshort_path=1`r`nshort_many=5`r`nshots=$Shots`r`nshot_clock=$ShotClock`r`nshot_dir=$R\shots`r`n" + $(if ($Res) { "res=$Res`r`n" } else { '' }) + (($D3d9Extra -split ';' | ? { $_ } | % { $_ + "`r`n" }) -join '') | Set-Content "$R\d3d9.ini" -Encoding ASCII   # -D3d9Extra "gpu_file=...;gpu_clock=15": renderer keys (gpuprof 18/12)
$env:G64_D3D9_INI = "$R\d3d9.ini"
# slots 24.12: the renderer's shader cache is per user (%LOCALAPPDATA%\BSP\shader_cache) and each start REMOVES the folders of other builds: two slots with
# different packages would delete each other's cache while they fly (and a test run the owner's). Each root has its own; the game's F12 pictures go to the run.
$env:BSP_RUNTIME_CACHE = "$W\rcache\shader_cache"; $env:BSP_SHOT_DIR = "$R\shots"
$env:G64_ROWS_LIST = "$B\logs\rows_list.txt"   # L20.11: the rows that run (clean/replace.cpp replace_install, "ADDRESS module" a line), fetched with logs\: rows_parity.py compares it with the Linux boot's list
# 24.12 harness (train1 ddshore A/B: the train tree's dll was rebuilt between the two flights): the run keeps its own copy of the test dll ($R\bsp_test.dll,
# also what the game loads) and its hash goes into hidden_run.txt and the verdict line ('dll <8 hex>'); w4060_run.sh compares it with the dll it sent
$dllHash = (Get-FileHash "$R\bsp_test.dll" -Algorithm SHA256).Hash.ToLower(); say "test dll: $R\bsp_test.dll sha256 $dllHash (from $TestDll)"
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
  # 24.12 harness (HRES720M on the main PC: 'set 0 time(s)', device 1920x1080): the launcher writes the size of THIS desktop (session 0: 1024x768, the main
  # PC's hidden desktop: its monitor's size); any size it wrote is replaced, once the file is newer than the game's start
  $ls = '(?m)^Resolution \d+ \d+'; $wasRes = ''
  while (((Get-Date) - $u2).TotalSeconds -lt 10) { try { if ((Test-Path $of) -and (Get-Item $of).LastWriteTime -ge $p.StartTime.AddSeconds(-2)) { $tx = [IO.File]::ReadAllText($of); $mr = [regex]::Match($tx, $ls); if ($mr.Success) { $wasRes = $mr.Value; $ty = [regex]::Replace($tx, $ls, "Resolution $resWanted"); if ($Wide) { $ty = $ty -replace '(?m)^Fullscreen 1', 'Fullscreen 0' }; if ($ty -ne $tx) { [IO.File]::WriteAllText($of, $ty); $n++ }; break } } } catch {}; Start-Sleep -Milliseconds 5 }
  say "options.txt: $resWanted set $n time(s) after $([int]((Get-Date) - $u2).TotalMilliseconds) ms (the launcher wrote '$wasRes') (measurement)"
  # 24.12 harness (train1 shimmer: -Res 1280x720 -> a 640x480 device on LG, Lenovo, win4060): session 0 / a hidden desktop lists 18 modes and no 1280x720;
  # the game takes 640x480 for an options.txt size that is no mode. d3d9.ini res= (above) adds the size in builds with harness's facade.cpp; the device line is checked after the run
}
function tree { $all = @(Get-CimInstance Win32_Process -Property ProcessId, ParentProcessId); $r = @([uint32]$p.Id); do { $n = $r.Count; $r = @($r + @($all | ? { $r -contains $_.ParentProcessId -and $r -notcontains $_.ProcessId } | % { [uint32]$_.ProcessId })) } while ($r.Count -gt $n); [uint32[]]$r }
say "started pid $($p.Id), session $($p.SessionId) (the game: same window station as this shell)"
$armed = $true; try { [void][HW]::Check(@([uint32]$PID)); $armed = $false; say 'input guard NOT armed: a planted pid (this shell) passed' } catch { say 'input guard armed: a planted pid (this shell) is refused' }   # 23.12, each flight
$gl = "$B\logs\guest64.log"; $t0 = Get-Date; $seen = @{}
function has($t) { (Test-Path $gl) -and ((Get-Content $gl -Raw -EA 0) -match [regex]::Escape($t)) }
function look { foreach ($h in [HW]::Of((tree))) { $d = [HW]::Describe($h); if (-not $seen[$d]) { $seen[$d] = 1; say "window: $d" } } }
$left = { $Limit - ((Get-Date) - $t0).TotalSeconds }
if (-not $Steps) { $Steps = "until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;until:MISSION RESULT:$([int]$Play * 3 + 120)" }
$untils = @{}; $byus = $false; $missed = @()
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
    'mclick' { say "mclick: $([HW]::Mouse((tree), 0x207, 0x208, 100))" }   # 23.12: mouse button 3 (the binoculars' zoom toggle); games built before it ignore it
    'move' { say "move: $([HW]::Move((tree), [int]$v[1], [int]$v[2]))" }
    { $_ -in 'at', 'over' } { $wd = $k -eq 'over'; $what = if ($wd) { $v[1] } else { $v[1] + ':' + $v[2] }; $ls = if ($wd) { 2 } else { 3 }; $lim = if ($v.Count -gt $ls) { [double]$v[$ls] } else { 20 }
      $u0 = Get-Date; $from = 0; $n = 0; $a = $null; $hit = $false; $gf = "$B\logs\gui_widgets.txt"; $pids = tree
      while (-not $p.HasExited -and ((Get-Date) - $u0).TotalSeconds -lt $lim -and (& $left) -gt 0) {
        $tx = try { [IO.File]::ReadAllText($gf) } catch { '' }; $a = [HW]::Aim($tx, $what, $wd)
        if ($a.seq -gt $from) { if ($a.there) { $hit = $true; break }; if ($a.dx -or $a.dy) { [void][HW]::Move($pids, $a.dx, $a.dy); $n++; $from = $a.seq + 1 } }   # +1: the file written while the move was on its way is old
        Start-Sleep -Milliseconds 40 }
      $untils["$k $what"] = $hit; if (-not $hit) { $script:missed += "$k $what" }
      say "${k} ${what}: $(if ($hit) { 'there' } else { 'NOT REACHED' }) after $n move(s), $([Math]::Round(((Get-Date) - $u0).TotalSeconds, 1)) s; $(if ($a) { $a.say })" }
    'close' { say "close: $([HW]::Close((tree)))" }   # the game asks first (YES / NO, 004CA2F0), only its first films end at once
    'end' { $byus = $true; foreach ($q in (tree)) { try { [void][System.Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$q").Set(); say "end: stop event of $q set" } catch {} } }
    'until' { $txt = ($v[1..($v.Count - 2)] -join ':'); $lim = [int]$v[-1]; $u0 = Get-Date; $hit = $false; $asked = $txt
      if ($txt -eq 'MISSION start' -and $loadedLine) { $txt = 'MISSION loaded'; $lim += $LoadWait; say "until 'MISSION start': waits for 'MISSION loaded' (up to $lim s)" }
      while (-not $p.HasExited -and ((Get-Date) - $u0).TotalSeconds -lt $lim -and (& $left) -gt 0) { if (has $txt) { $hit = $true; break }; Start-Sleep 1; look }
      $untils[$asked] = $hit; say "until '$txt': $(if ($hit) { 'yes' } else { 'NO' }) after $([int]((Get-Date) - $u0).TotalSeconds) s" }
    default { say "unknown step '$st' skipped" } }
}
while (-not $p.HasExited -and (& $left) -gt 0) { Start-Sleep 2; look }
if (-not $p.HasExited) { $byus = $true; say "time limit $Limit s: ask the game to end (stop event)"; $e = $null
  foreach ($q in (tree)) { try { $e = [System.Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$q"); [void]$e.Set(); say "stop event of $q set" } catch {} }
  if (-not $p.WaitForExit(30000)) { say 'still running after 30 s: stopped'; (tree) | % { Stop-Process -Id $_ -Force -EA 0 } } }
say "exit code $($p.ExitCode) after $([int]((Get-Date) - $t0).TotalSeconds) s"
$kids = @(Get-CimInstance Win32_Process | ? { $_.Name -match 'Battlestations' }); $mine = @($kids | ? { $_.ExecutablePath -like "$R\*" }); if ($mine) { say "game processes of this run still there: $($mine.ProcessId -join ' ')" }; if ($kids.Count -gt $mine.Count) { say "other games on this PC (other slots, not touched): $(@($kids | ? { $_.ExecutablePath -notlike "$R\*" }).Count)" }   # slots 24.12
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
  # flaggpu2 24/12: GPU flags the renderer drew / flags the game had in view below 0.8 in a window of 10 s (B20.10 - B20.12 drew 0.1 of 4), or a flag texture not found. Renderer lines: guest64.log or out.txt; tools/flags/flags_judge.py reads the same
  $fg = $g; if (Test-Path "$B\logs\out.txt") { $fg += "`n" + (Get-Content "$B\logs\out.txt" -Raw -EA 0) }; $fl = ([regex]::Matches($fg, 'BSPCHECK flags_(coverage|texture) FAIL')).Count; if ($fl) { $why += "FLAGS_LOST=$fl" }
  $k3 = [regex]::Matches($g, 'K3: .*?(\d+) bypass'); if ($k3.Count -and $k3[$k3.Count - 1].Groups[1].Value -ne '0') { $why += "K3[$($k3[$k3.Count - 1].Groups[1].Value) bypass]" }
  # 'refused: belongs to': another owner sits on a function, so the old code runs there. Known at start-up: 004254B0, the engine log. The others are the marks and the two places of autostart (tests only) that took a function up to 24/12: builds made later refuse none of them. Any other = FAIL (20/12, main menu rows)
  $known = '004254B0','008F81F0','0073D410','0073CE20','00BECEE0','0073CB10','00BECE70','00BEC1A0','00738360','00737A50','00535EE0'
  $oldMenu = '00584AE0','005884A0','00588460'; $bn = [regex]::Match([string](Get-Content "$B\bin\build.txt" -TotalCount 1 -EA 0), 'B(\d+)\.(\d+)'); $known2 = ''   # the three menu rows: known up to B10.104b, a FAIL from B10.105 on
  if ($bn.Success -and ([int]$bn.Groups[1].Value * 1000 + [int]$bn.Groups[2].Value) -le 10104) { $known += $oldMenu; if ($g -match 'set_fn 00584AE0 by \S+ refused') { $known2 = ' | known: old menu rows (repaired in B10.105)' } }
  $ref = @([regex]::Matches($g, 'set_fn ([0-9A-F]{8}) by (\S+) refused: belongs to') | ? { $known -notcontains $_.Groups[1].Value } | % { $_.Groups[1].Value + ' ' + $_.Groups[2].Value } | Select-Object -Unique)
  if ($ref.Count) { $why += "REFUSED[$($ref.Count): $($ref -join ', ')]" }
  $infra = @(); if ($resWanted -and ($Res -or $Name -cmatch '^[WL][SP][afct]\d')) { $dv = [regex]::Matches($g, 'd3d9: device (\d+)x(\d+) ')
    if ($dv.Count) { $got = $dv[$dv.Count - 1].Groups[1].Value + ' ' + $dv[$dv.Count - 1].Groups[2].Value; say "res: asked $resWanted, device $got"; if ($got -ne $resWanted) { $infra += "RES[asked $($resWanted -replace ' ', 'x'), device $($got -replace ' ', 'x')$(if ($g -notmatch 'd3d9: res=') { ': this build ignores d3d9.ini res= (needs facade.cpp of harness)' })]" } }
    else { say "res: asked $resWanted, no 'd3d9: device' line"; $infra += "RES[asked $($resWanted -replace ' ', 'x'), no device line]" } }
  $sc = [regex]::Match($(try { [IO.File]::ReadAllText("$B\logs\gui_widgets.txt") } catch { '' }), '(?m)^screen (\d+) (\d+) (\d)'); if ($sc.Success) { say "menu: $($sc.Groups[1].Value)x$($sc.Groups[2].Value), $(if ($sc.Groups[3].Value -eq '1') { 'wide' } else { '4:3' }) layout" }
  if ($Wide -and $sc.Groups[3].Value -ne '1') { $infra += 'WIDE[the wide layout was asked for, the run did not have it]' }
  $ms = ([regex]::Matches($g, 'MISSION start ')).Count; $ld = ([regex]::Matches($g, 'MISSION loaded')).Count; $rs = ([regex]::Matches($g, 'MISSION RESULT')).Count
  if ($missed.Count) { $why += "MOUSE[never reached: $($missed -join ', ')]" }   # 24.12: a click beside its button is a FAIL here, not a battle that silently never starts
  $facts = "mission start=$ms loaded=$ld result=$rs, untils: " + (($untils.Keys | % { "$_=$($untils[$_])" }) -join ', ')
  $v = if ($why.Count) { 'FAIL' } elseif ($menu) { if ($untils.Count -and -not @($untils.Values | ? { -not $_ }).Count) { 'PASS' } else { 'FAIL' } } elseif ($ms -ge 1 -and $ld -ge 1 -and $rs -ge 1) { 'PASS' } else { 'INCONCLUSIVE' }
  if ($infra.Count) { $why += $infra; if ($v -eq 'PASS') { $v = 'INCONCLUSIVE' } } }   # a harness fault (wrong picture size) is no verdict on the build: never PASS
$line = "$v $Name : $($why -join ' ') $facts (shots $($sh.Count)) dll $($dllHash.Substring(0, 8))$known2"; say "VERDICT $line"; Set-Content "$R\VERDICT.txt" $line -Encoding UTF8
