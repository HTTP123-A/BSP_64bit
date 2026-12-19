# hidden_run.ps1 - one hidden flight of a test package on the second Windows test machine (lane B tools/win4060, 17/12).
# Runs ONLY from an ssh session (Windows session 0, services window station): nothing can reach the owner's console session.
# No OS input (no SendInput): the game runs with window=0 input=0 (live.ini) and the test module's autostart (mission=) plays the mission.
# Keys (steps key:VK) are posted as WM_KEYDOWN/WM_KEYUP to the game's own hidden windows: the top-level one (the xlive profile picker reads it)
# and the message-only window guest64_keys (live.ini posted=1, imp_live.cpp; builds before it ignore posted=1 and cannot pass the title screen).
# Steps (subset of probe.exe): w:S  key:VK[:MS]  click  rclick  move:DX:DY  until:TEXT:S (text in logs\guest64.log)  end (stop event = a clean quit)
# Verdict: $R\VERDICT.txt (PASS / FAIL / INCONCLUSIVE + facts), as the Lenovo gate's base() + the smoke's mission lines.
# Pictures: the renderer's own PNG path (d3d9.ini shot_clock / shots / shot_dir), never a screen grab.
# Usage: powershell -File hidden_run.ps1 -Name RUN [-Pkg dir_with_BSP64] [-Mission IJN12] [-Play 60] [-Limit 900] [-Shots "600,1800"] [-ShotClock 10] [-Extra "k=v;k=v"] [-D3d9Extra "k=v;k=v"]
param([Parameter(Mandatory)][string]$Name, [string]$Pkg = '', [string]$Mission = 'IJN12', [string]$Play = '60', [int]$Limit = 900,
      [string]$Shots = '600,1800,3000', [int]$ShotClock = 10, [string]$Extra = '', [string]$D3d9Extra = '', [string]$Data = '', [string]$TestDll = '', [string]$Steps = '')
$ErrorActionPreference = 'Stop'
$W = Split-Path -Parent $MyInvocation.MyCommand.Path                       # D:\test\w4060 (this file, data, packages, runs)
if (-not $Pkg) { $Pkg = Join-Path $W 'pkg' }; if (-not $Data) { $Data = Join-Path $W 'game' }; if (-not $TestDll) { $TestDll = Join-Path $W 'bsp_test.dll' }
$me = [System.Diagnostics.Process]::GetCurrentProcess()
if ($me.SessionId -ne 0) { 'REFUSED: not in session 0 (session ' + $me.SessionId + '): a window could reach the owner'; exit 9 }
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
  public static string Move(uint[] pids, int dx, int dy) { var t = Feeds(pids); foreach (var h in t) PostMessage(h, 0x8001, (IntPtr)dx, (IntPtr)dy); return t.Count + " guest64_keys"; }
}
'@
$R = Join-Path $W ('runs\' + $Name); if (Test-Path $R) { Move-Item $R ($R + '.old_' + (Get-Date -Format HHmmss)) }
New-Item -ItemType Directory -Force "$R\shots" | Out-Null
$log = "$R\hidden_run.txt"; function say($t) { $l = (Get-Date -Format HH:mm:ss) + ' ' + $t; Add-Content $log $l; $l }
say "run $Name pkg $Pkg data $Data mission $Mission play $Play limit $Limit s; this shell: session $($me.SessionId), station $([HW]::Station())"
$s1 = @(Get-Process | ? { $_.SessionId -ne 0 } | % { $_.Id }); say "session-1+ processes before: $($s1.Count)"
robocopy "$Pkg\BSP64" "$R\BSP64" /E /NFL /NDL /NJH /NJS /NP | Out-Null
$B = "$R\BSP64"; $ini = Get-Content "$B\boot.ini" -Encoding UTF8
$set = @{ game = $Data; window = '0'; input = '0'; pad = '0'; sound = '0' }
$ini = $ini | % { $k = ($_ -split '=')[0]; if ($set.ContainsKey($k)) { "$k=" + $set[$k] } else { $_ } }
$ini += @('', 'box=0', 'posted=1'); foreach ($x in ($Extra -split ';' | ? { $_ })) { $ini += $x }
$ini | Set-Content "$B\boot.ini" -Encoding UTF8
New-Item -ItemType Directory -Force "$B\bin\test", "$B\logs\boot" | Out-Null; Copy-Item $TestDll "$B\bin\test\bsp_test.dll"
"enabled=1`nmission=$Mission`nplay=$Play`nend=1`n" | Set-Content "$B\bin\test\test.ini" -Encoding ASCII
"[d3d9]`r`nrenderer=2`r`nsync=0`r`nmsaa=4`r`nrender_thread=1`r`noverlay=0`r`npacket=0`r`nshort_path=1`r`nshort_many=5`r`nshots=$Shots`r`nshot_clock=$ShotClock`r`nshot_dir=$R\shots`r`n" + (($D3d9Extra -split ';' | ? { $_ } | % { $_ + "`r`n" }) -join '') | Set-Content "$R\d3d9.ini" -Encoding ASCII   # -D3d9Extra "gpu_file=...;gpu_clock=15": renderer keys (gpuprof 18/12)
$env:G64_D3D9_INI = "$R\d3d9.ini"
$me.PriorityClass = 'BelowNormal'                                         # the launcher and the game inherit it (CreateProcess without a priority flag)
$exe = "$B\Battlestations Pacific x64.exe"; $p = Start-Process -FilePath $exe -WorkingDirectory $B -PassThru; $null = $p.Handle   # the handle keeps ExitCode readable
function tree { $all = @(Get-CimInstance Win32_Process -Property ProcessId, ParentProcessId); $r = @([uint32]$p.Id); do { $n = $r.Count; $r = @($r + @($all | ? { $r -contains $_.ParentProcessId -and $r -notcontains $_.ProcessId } | % { [uint32]$_.ProcessId })) } while ($r.Count -gt $n); [uint32[]]$r }
say "started pid $($p.Id), session $($p.SessionId) (the game: same window station as this shell)"
$gl = "$B\logs\guest64.log"; $t0 = Get-Date; $seen = @{}
function has($t) { (Test-Path $gl) -and ((Get-Content $gl -Raw -EA 0) -match [regex]::Escape($t)) }
function look { foreach ($h in [HW]::Of((tree))) { $d = [HW]::Describe($h); if (-not $seen[$d]) { $seen[$d] = 1; say "window: $d" } } }
$left = { $Limit - ((Get-Date) - $t0).TotalSeconds }
if (-not $Steps) { $Steps = "until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;until:MISSION RESULT:$([int]$Play * 3 + 120)" }
$untils = @{}; $byus = $false
foreach ($st in ($Steps -split ';' | ? { $_ })) {
  if ($p.HasExited -or (& $left) -le 0) { break }
  $v = $st -split ':'; $k = $v[0]; look
  switch ($k) {
    'w' { Start-Sleep -Seconds ([double]$v[1]) }
    'key' { $ms = if ($v.Count -gt 2) { [int]$v[2] } else { 80 }; say "key $($v[1]): $([HW]::Key((tree), [uint32]$v[1], $ms))" }
    'click' { say "click: $([HW]::Mouse((tree), 0x201, 0x202, $(if ($v.Count -gt 1) { [int]$v[1] } else { 100 })))" }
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
Copy-Item "$B\logs" "$R\logs" -Recurse -EA 0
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
  $ms = ([regex]::Matches($g, 'MISSION start ')).Count; $ld = ([regex]::Matches($g, 'MISSION loaded')).Count; $rs = ([regex]::Matches($g, 'MISSION RESULT')).Count
  $facts = "mission start=$ms loaded=$ld result=$rs, untils: " + (($untils.Keys | % { "$_=$($untils[$_])" }) -join ', ')
  $v = if ($why.Count) { 'FAIL' } elseif ($ms -ge 1 -and $ld -ge 1 -and $rs -ge 1) { 'PASS' } else { 'INCONCLUSIVE' } }
$line = "$v $Name : $($why -join ' ') $facts (shots $($sh.Count))"; say "VERDICT $line"; Set-Content "$R\VERDICT.txt" $line -Encoding UTF8
