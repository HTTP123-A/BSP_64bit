# main_input_guard.ps1 - 10/12 user via coordinator: while the main PC is open for game tests (MOD\pipeline\MAIN_ENABLED.txt),
# any mouse/keyboard input of the user while a test game runs -> kill the game at once and close the main PC
# (MAIN_HALT_<stamp>.txt: main_allowed() refuses main until someone resolves it). The pipeline drives games without
# SendInput (bsp_cmd.txt / DLL key injection), so GetLastInputInfo only moves for the person at the PC.
# Runs in the user's desktop session (started detached from it). Log: MOD\pipeline\reports\main_guard_<date>.log
$ErrorActionPreference = 'Continue'
$tool = Split-Path -Parent $MyInvocation.MyCommand.Path
$pipe = Join-Path (Split-Path -Parent (Split-Path -Parent $tool)) 'pipeline'
$gate = Join-Path $pipe 'MAIN_ENABLED.txt'
$log = Join-Path $pipe ("reports\main_guard_{0:yyyyMMdd}.log" -f (Get-Date))
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} {1}" -f (Get-Date), $t) -Encoding utf8 }
$mtx = New-Object System.Threading.Mutex($false, 'Global\BSP_MAIN_INPUT_GUARD')
try { $own = $mtx.WaitOne(0) } catch [System.Threading.AbandonedMutexException] { $own = $true }
if (-not $own) { exit 0 }
Add-Type 'using System; using System.Runtime.InteropServices; public static class MgIdle { [StructLayout(LayoutKind.Sequential)] struct LII { public uint cb, t; } [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref LII i); public static uint Last() { var i = new LII(); i.cb = 8; GetLastInputInfo(ref i); return i.t; } }'
# 10/12 user (watches main over Moonlight): the test game window to the front - restore + raise, checked every ~5 s,
# no TOPMOST kept (set and cleared at once), no keys or mouse
Add-Type 'using System; using System.Runtime.InteropServices; public static class MgWin { [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow(); [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr h); [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int c); [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h); [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr h, IntPtr a, int x, int y, int cx, int cy, uint f); public static void Raise(IntPtr h) { if (IsIconic(h)) ShowWindow(h, 9); SetWindowPos(h, new IntPtr(-1), 0, 0, 0, 0, 0x43); SetWindowPos(h, new IntPtr(-2), 0, 0, 0, 0, 0x43); SetForegroundWindow(h); } }'
$lastRaise = [datetime]::MinValue
Say "guard pid $PID start"
$t0 = $null
while (Test-Path $gate) {
    # only a PIPELINE game (main GAME_LOCK held by PIPE-...): the user's own game is never touched
    $lock = 'C:\BSP\Battlestation Pacifics\MOD\analysis\GAME_LOCK.txt'
    $pipeRun = (Test-Path $lock) -and ((Get-Content $lock -TotalCount 1 -ErrorAction SilentlyContinue) -like 'PIPE-*')
    # 11/12 (DX11/L): by path only - test copies under MOD, never the user's hybrid\out\game
    $g = if ($pipeRun) { @(Get-CimInstance Win32_Process -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^(battlestationspacific|bsp_hybrid|bsp_native64)' -and $_.ExecutablePath -and $_.ExecutablePath.StartsWith('C:\BSP\Battlestation Pacifics\MOD\', 'OrdinalIgnoreCase') -and -not $_.ExecutablePath.StartsWith('C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game\', 'OrdinalIgnoreCase') }) } else { @() }
    if ($g.Count -eq 0) { $t0 = $null; Start-Sleep -Seconds 2; continue }
    if (((Get-Date) - $lastRaise).TotalSeconds -ge 5) {
        $lastRaise = Get-Date
        foreach ($p in $g) { $pp = Get-Process -Id $p.ProcessId -EA 0; if (-not $pp) { continue }; $h = $pp.MainWindowHandle
            if ($h -ne [IntPtr]::Zero -and [MgWin]::GetForegroundWindow() -ne $h) { [MgWin]::Raise($h); Say "raised $($p.Name) window" } }
    }
    if ($null -eq $t0) { $t0 = [MgIdle]::Last(); Say "game up ($($g[0].Name)); watching input" }
    elseif ([MgIdle]::Last() -ne $t0) {
        $g | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue; Say "KILL $env:COMPUTERNAME pid $($_.ProcessId) $($_.Name) from $($_.ExecutablePath) (user input during a pipeline game)" }
        $f = Join-Path $pipe 'MAIN_HALT.txt'   # = bsppipeline MAIN_HALT: main_allowed() refuses main while it exists
        Set-Content $f "$(Get-Date -Format s) user input on the main PC during a test game: game killed, main closed (main_input_guard). Rename to MAIN_HALT_<date>_resolved.txt to reopen." -Encoding utf8
        Say "USER INPUT -> killed $($g.Name -join ','), wrote $f"
        $t0 = $null
    }
    Start-Sleep -Milliseconds 500
}
Say 'gate gone; guard exits'
$mtx.ReleaseMutex()
