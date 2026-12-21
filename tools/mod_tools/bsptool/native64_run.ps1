# native64_run.ps1 - run a native 64-bit exe (bsp_native64*.exe) on a test machine for the pipeline (10/12, native-exe).
# Called by bsppipeline AFTER it holds the machine's GAME_LOCK (take_machine); this script does not lock.
#   . bspauto.ps1; Set-BspTarget Lap|LG|W4060; . native64_run.ps1; Invoke-N64Run -Zip <local zip> -Exe <name> -Pkg <pkg>
#       -RunsB64 <base64 json [{args, env, timeout_s}]> -Collect <names> -Out <local dir>
# On the machine: <parent of game folder>\n64run\<pkg> (never the game folder), unpacked fresh each time, removed at the end
# unless -Keep. Each run starts in the interactive desktop session (scheduled task, like Start-Game) with cwd = that folder,
# --game "<game folder>" appended unless the args already name --game. W4060: input-abort (user rule) - any keyboard/mouse
# input on the machine during a run kills the exe and the run is marked INPUT_ABORT.
# Output lines: N64RUN <i> rc <n> [timeout|input_abort] ; N64GOT <file> ; N64MISS <file>
# 10/12 user: an idle test laptop logs out / locks while a headless run plays. Keep the machine awake while the pipeline
# uses it: a BSPAWAKE task in the desktop session calls SetThreadExecutionState(ES_CONTINUOUS|ES_SYSTEM_REQUIRED|
# ES_DISPLAY_REQUIRED) every 30 s until the time in <auto>\awake_until.txt (each spec start pushes it forward), then exits
# and the flags drop with the process. No power settings or policies are changed.
function Set-N64Awake([int]$Minutes = 60) {
    $auto = $script:Bsp.LapAuto
    $until = (Get-Date).AddMinutes($Minutes).ToString('s')
    $ps = @"
Add-Type 'using System; using System.Runtime.InteropServices; public static class N64Awake { [DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint f); }'
`$f = '$auto\awake_until.txt'
while ((Test-Path `$f) -and ((Get-Date) -lt [datetime](Get-Content `$f -Raw).Trim())) { [void][N64Awake]::SetThreadExecutionState([uint32]2147483651); Start-Sleep 30 }
"@
    Write-BspFile "$auto\awake_until.txt" $until
    # Start-BspInteractive may register it as BSPAWAKE2 (seen on the laptop 10/12): look at both names
    $state = Invoke-Bsp "@(Get-ScheduledTask -ErrorAction SilentlyContinue | Where-Object { `$_.TaskName -like 'BSPAWAKE*' -and `$_.State -eq 'Running' }).Count" | Select-Object -Last 1
    $state = if ("$state".Trim() -ne '0') { 'Running' } else { '' }
    if ("$state".Trim() -ne 'Running') {
        Write-BspFile "$auto\bsp_awake.ps1" $ps
        $null = Start-BspInteractive "$auto\bsp_awake.ps1" -Task 'BSPAWAKE'
        "awake task started until $until"
    } else { "awake extended until $until" }
}

function Invoke-N64Run([string]$Zip, [string]$Exe, [string]$Pkg, [string]$RunsB64, [string[]]$Collect = @(),
                       [string]$Out, [switch]$Keep, [string]$Game = '') {
    # 10/12: -Game = the assembled out\game synced to the machine (bsppipeline game_src); default the machine's game
    $game = if ($Game) { $Game } else { Get-BspGameDir }
    $main = $script:Bsp.Target -eq 'Main'
    # main (10/12): own folder outside the Steam copy; the Steam copy is only read through --game
    $root = if ($main) { 'C:\BSP\BSP_Source\out\n64run' } else { (Split-Path $game) + '\n64run' }
    $work = $root + '\' + ($Pkg -replace '[^A-Za-z0-9_.-]', '_')
    $runs = [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($RunsB64)) | ConvertFrom-Json
    $abortOnInput = $script:Bsp.Target -in 'W4060', 'Main'
    New-Item -ItemType Directory -Force $Out | Out-Null
    Invoke-Bsp "if (Test-Path '$work') { Remove-Item -Recurse -Force '$work' }; New-Item -ItemType Directory -Force '$work' | Out-Null" | Out-Null
    if ($main) { Copy-Item -LiteralPath $Zip $work } else { Copy-BspToRemote @($Zip) $work }
    $zn = Split-Path $Zip -Leaf
    $r = Invoke-Bsp "Expand-Archive -LiteralPath '$work\$zn' -DestinationPath '$work' -Force; Remove-Item '$work\$zn'; if (Test-Path '$work\$Exe') { 'UNPACKED' }"
    if (-not ($r -match 'UNPACKED')) { "N64RUN 0 rc -1 unpack_failed: $($r -join ' | ')"; return }
    $i = 0
    foreach ($run in @($runs)) {
        $i++
        $tmo = if ($run.timeout_s) { [int]$run.timeout_s } else { 600 }
        $args_ = "$($run.args)"
        if ($args_ -notmatch '--game\b') { $args_ = "$args_ --game `"$game`"" }
        $envLines = ''
        if ($run.env) { foreach ($p in $run.env.PSObject.Properties) { $envLines += "`$env:$($p.Name) = '$("$($p.Value)".Replace("'", "''"))'`r`n" } }
        $idle = 'Add-Type ''using System; using System.Runtime.InteropServices; public static class N64Idle { [StructLayout(LayoutKind.Sequential)] struct LII { public uint cb, t; } [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref LII i); public static uint Last() { var i = new LII(); i.cb = 8; GetLastInputInfo(ref i); return i.t; } }'''
        $script_ = @"
`$ErrorActionPreference = 'Continue'
Set-Location '$work'
$envLines
$idle
`$t0 = [N64Idle]::Last()
`$p = Start-Process -FilePath '$work\$Exe' -ArgumentList '$($args_.Replace("'", "''"))' -WorkingDirectory '$work' -PassThru -RedirectStandardOutput '$work\run$($i)_stdout.txt' -RedirectStandardError '$work\run$($i)_stderr.txt'   # window-ok: the game exe (GUI); the wrapper itself runs hidden
`$null = `$p.Handle   # keep the handle: without it ExitCode stays empty after Start-Process -PassThru
`$why = ''
`$sw = [Diagnostics.Stopwatch]::StartNew()
while (-not `$p.HasExited) {
    Start-Sleep -Milliseconds 500
    if (`$sw.Elapsed.TotalSeconds -gt $tmo) { `$why = 'timeout'; break }
    if (`$$abortOnInput -and [N64Idle]::Last() -ne `$t0) { `$why = 'input_abort'; break }
}
if (`$why) { Stop-Process -Id `$p.Id -Force -ErrorAction SilentlyContinue; Start-Sleep 1; `$rc = -1 } else { `$p.WaitForExit(); `$rc = `$p.ExitCode }
"rc `$rc `$why" | Set-Content -Encoding ASCII '$work\run$($i)_rc.txt'
"@
        Write-BspFile "$work\run$i.ps1" $script_
        $null = Start-BspInteractive "$work\run$i.ps1" -Wait ($tmo + 90) -Task "BSPN64"
        $rc = (Invoke-Bsp "if (Test-Path '$work\run$($i)_rc.txt') { Get-Content '$work\run$($i)_rc.txt' } else { 'rc -1 no_result' }") | Select-Object -Last 1
        "N64RUN $i $("$rc".Trim())"
        foreach ($f in @("run$($i)_stdout.txt", "run$($i)_stderr.txt")) {
            if ($main) { Copy-Item -LiteralPath "$work\$f" (Join-Path $Out $f) -ErrorAction SilentlyContinue } else { Copy-BspFromRemote "$work\$f" (Join-Path $Out $f) }
        }
        if ($main -and "$rc" -match 'input_abort') {   # user rule: input on main = game off + main closed
            Set-Content (Join-Path (Split-Path -Parent (Split-Path -Parent $PSScriptRoot)) 'pipeline\MAIN_HALT.txt') "$(Get-Date -Format s) user input during native run $Pkg (native64_run): main closed" -Encoding utf8
            "N64RUN $($i + 1) rc -1 input_abort"; break
        }
    }
    foreach ($f in $Collect) {
        $leaf = Split-Path $f -Leaf
        $have = Invoke-Bsp "Test-Path '$work\$f'" | Select-Object -Last 1
        if ("$have".Trim() -eq 'True') {
            if ($main) { Copy-Item -LiteralPath "$work\$f" (Join-Path $Out $leaf) } else { Copy-BspFromRemote "$work\$f" (Join-Path $Out $leaf) }
            "N64GOT $f" } else { "N64MISS $f" }
    }
    if (-not $Keep) { Invoke-Bsp "Remove-Item -Recurse -Force '$work' -ErrorAction SilentlyContinue" | Out-Null }
    Remove-BspTempTasks
}
