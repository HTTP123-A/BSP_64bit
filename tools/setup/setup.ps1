# setup.ps1 - one-click setup of a Windows 10/11 x64 PC for the Battlestations Pacific 64-bit port.
#   -Mode Player    only what is needed to PLAY a built package (Direct3D 11 check; nothing else has to be installed), and game= in its boot.ini
#   -Mode Builder   everything to BUILD from source (Visual Studio 2022 C++ tools + Windows SDK, Python 3.12+ + capstone, Git), then offers to build
#                   (default when run inside the source repository)
#   -CheckOnly      only check and report, change nothing
#   -DryRun         print what would be downloaded and installed (commands, sizes, time), change nothing
#   -Yes            no questions (accepts the licence/package agreements of the listed tools for you)
#   -IncludeOptional   also install tools marked optional in tools.json (e.g. the VC++ runtime, which this build does not need)
#   -GameDir PATH   Player: the installed game folder (movies, sound, models); also -GameData. Without it: common install folders
#                   (Steam libraries, retail) are searched, else it asks. Builder: not used, assets\ of the repository is checked
#   -Target PATH    Player: the folder of the unpacked package (holds boot.ini and "Battlestations Pacific x64.exe"); without it the
#                   current folder is used when it is a package, else it asks. Its boot.ini gets game=<game folder> (backup boot.ini.bak_<time>)
#   -InstallRoot PATH  where missing tools go, e.g. D:\Tools (a full C: can go to D:); without it the script suggests one and asks.
#                   'default' = each tool's own default folder. Recorded in tools\setup\found_tools.json
#   -SelfTest       Builder: only test the build tools in seconds (compile, link and run a tiny C++ program, ml64, the 32-bit compiler, fxc,
#                   capstone, git; tools\setup\selftest.py). Also runs by itself before the build.
#   -NoBuild        Builder: stop after the tools, do not offer to build.   -SkipBuild / -Jobs N: passed on to build_game.ps1
# Double-click: tools\setup\setup.cmd. The list of tools, versions, sizes and sources is tools.json (the one list; docs must match it).
# Safety: never uninstalls or downgrades, never changes antivirus or security settings, never writes into the game data, can be run again.
# Admin rights are asked (UAC) only by the installers that need them. Log: %LOCALAPPDATA%\BSP64\setup_<time>.log
# Test hook: BSP_SETUP_VSWHERE_JSON=<file> makes the Visual Studio check read that file instead of running vswhere (to try other layouts).
# Plain ASCII on purpose: Windows PowerShell 5.1 reads scripts without BOM in the ANSI code page.
[CmdletBinding()]
param(
    [ValidateSet('', 'Player', 'Builder')][string]$Mode = '',
    [switch]$CheckOnly, [switch]$DryRun, [switch]$Yes, [switch]$IncludeOptional,
    [Alias('GameDir')][string]$GameData = '', [string]$Target = '',
    [string]$InstallRoot = '',
    [switch]$SelfTest, [switch]$NoBuild, [switch]$SkipBuild, [int]$Jobs = 0
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version 2
$Here = $PSScriptRoot
$RepoRoot = (Resolve-Path (Join-Path $Here '..\..')).Path.TrimEnd('\')
$IsRepo = Test-Path (Join-Path $RepoRoot 'tools\build\player.py')
if (-not $Mode) { if ($IsRepo) { $Mode = 'Builder' } else { $Mode = 'Player' } }
$Cfg = Get-Content (Join-Path $Here 'tools.json') -Raw | ConvertFrom-Json
$Started = Get-Date
$script:Py = $null; $script:GameDataPath = $null; $script:GameDataOk = $false; $script:PackageDir = $null
$script:Online = $false; $script:NativeExit = 0; $script:HasWinget = $false
$script:Step = 0; $script:Steps = 0
$script:TargetDrive = $null; $script:Found = [ordered]@{}; $script:VsPaths = @(); $script:Root = ''; $script:UseFound = @{}

# ---------- output, log, progress ----------
$LogDir = Join-Path $env:LOCALAPPDATA 'BSP64'
New-Item -ItemType Directory -Force $LogDir | Out-Null
$LogFile = Join-Path $LogDir ('setup_' + $Started.ToString('yyyyMMdd_HHmmss') + '.log')
$script:Colors = @{ PASS = 'Green'; WARN = 'Yellow'; FAIL = 'Red'; INFO = 'Gray' }
function Out-Line([string]$t = '', [string]$c = '') {
    if ($c) { Write-Host $t -ForegroundColor $c } else { Write-Host $t }
    Add-Content -Path $LogFile -Value $t -Encoding UTF8
}
function Out-Step([string]$t) { Out-Line ''; Out-Line ('== ' + $t) 'Cyan' }
function Start-Check([string]$what) {
    $script:Step++
    Out-Line ('  [{0}/{1}] checking {2} ...' -f $script:Step, $script:Steps, $what)
    Write-Progress -Id 1 -Activity 'BSP64 setup: checking this PC' -Status $what -PercentComplete ([math]::Min(100, 100 * ($script:Step - 1) / [math]::Max(1, $script:Steps)))
}
$script:Results = New-Object System.Collections.ArrayList
function Add-Result([string]$status, [string]$item, [string]$detail) {
    [void]$script:Results.Add([pscustomobject]@{ Status = $status; Item = $item; Detail = $detail })
    Out-Line ('        {0,-5} {1}: {2}' -f $status, $item, $detail) $script:Colors[$status]
}
function Show-Results([string]$title) {
    Write-Progress -Id 1 -Activity 'BSP64 setup' -Completed
    Out-Step $title
    foreach ($r in $script:Results) { Out-Line ('  {0,-5} {1,-20} {2}' -f $r.Status, $r.Item, $r.Detail) $script:Colors[$r.Status] }
}
function Ask([string]$q) {
    if ($Yes) { Out-Line ($q + ' [y/N] y (-Yes)'); return $true }
    try { $a = Read-Host ($q + ' [y/N]') } catch { Out-Line '  (no console to ask: taken as No)'; return $false }
    Add-Content -Path $LogFile -Value ($q + ' -> ' + $a) -Encoding UTF8
    return ($a -match '^\s*(y|yes)\s*$')
}
function Format-Time([double]$sec) { return ('{0}:{1:00}' -f [int][math]::Floor($sec / 60), [int]($sec % 60)) }

# ---------- helpers ----------
function ConvertTo-Ver($s) {
    $m = [regex]::Match([string]$s, '\d+(\.\d+){0,3}')
    if (-not $m.Success) { return $null }
    $v = $m.Value; if ($v -notmatch '\.') { $v += '.0' }
    return [version]$v
}
function Invoke-Native([string]$exe, [string[]]$argv) {
    # runs a program, returns its stdout lines; $null if it cannot be started. stderr is dropped (PS 5.1 would turn it into errors)
    $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    try { $o = & $exe @argv 2>$null; $script:NativeExit = $LASTEXITCODE; return $o }
    catch { $script:NativeExit = -1; return $null }
    finally { $ErrorActionPreference = $old }
}
function Join-Args([string[]]$a) {
    # one command line from single arguments, quoted the way Windows programs split it again
    return (($a | ForEach-Object {
        if ($_ -notmatch '[\s"]' -and $_ -ne '') { $_ }
        else { '"' + (($_ -replace '(\\*)"', '$1$1\"') -replace '(\\+)$', '$1$1') + '"' }
    }) -join ' ')
}
function Update-SessionPath {
    $m = [Environment]::GetEnvironmentVariable('Path', 'Machine'); $u = [Environment]::GetEnvironmentVariable('Path', 'User')
    $env:Path = (@($m, $u) | Where-Object { $_ }) -join ';'
}
function Test-Admin {
    $id = [Security.Principal.WindowsIdentity]::GetCurrent()
    return (New-Object Security.Principal.WindowsPrincipal($id)).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
}
function Get-FreeGB([string]$path) {
    try { $root = [IO.Path]::GetPathRoot((Resolve-Path -LiteralPath $path -ErrorAction Stop).Path) } catch { $root = [IO.Path]::GetPathRoot($path) }
    if (-not $root) { return $null }
    $d = New-Object IO.DriveInfo($root)
    return [pscustomobject]@{ Root = $root; FreeGB = [math]::Round($d.AvailableFreeSpace / 1GB, 1); Fs = $d.DriveFormat }
}
function Get-KitsRoot {
    foreach ($k in 'HKLM:\SOFTWARE\Microsoft\Windows Kits\Installed Roots', 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows Kits\Installed Roots') {
        try { $v = (Get-ItemProperty $k -Name KitsRoot10 -ErrorAction Stop).KitsRoot10; if ($v) { return $v.TrimEnd('\') } } catch {}
    }
    return (Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10')
}
function Wait-Proc($proc, [string]$label) {
    # waits for a started program; prints the elapsed time every 10 s (plain text, for consoles that hide Write-Progress)
    $null = $proc.Handle   # keeps the exit code readable in PS 5.1
    $sw = [Diagnostics.Stopwatch]::StartNew(); $next = 10
    while (-not $proc.HasExited) {
        Start-Sleep -Milliseconds 500
        Write-Progress -Id 2 -Activity $label -Status ('running for ' + (Format-Time $sw.Elapsed.TotalSeconds))
        if ($sw.Elapsed.TotalSeconds -ge $next) { Out-Line ('    ... {0}: running for {1}' -f $label, (Format-Time $sw.Elapsed.TotalSeconds)) 'Gray'; $next += 10 }
    }
    $proc.WaitForExit()
    Write-Progress -Id 2 -Activity $label -Completed
    Out-Line ('    {0}: finished after {1}, exit code {2}' -f $label, (Format-Time $sw.Elapsed.TotalSeconds), $proc.ExitCode) 'Gray'
    return $proc.ExitCode
}

# ---------- Direct3D 11 feature level ----------
function Get-D3D11Level {
    $src = @'
using System; using System.Runtime.InteropServices;
public static class BspD3D11Probe {
    [DllImport("d3d11.dll")] static extern int D3D11CreateDevice(IntPtr adapter, int driverType, IntPtr software, uint flags,
        IntPtr levels, uint numLevels, uint sdk, out IntPtr device, out int level, out IntPtr context);
    public static int Level() {
        int[] lv = { 0xc100, 0xc000, 0xb100, 0xb000, 0xa100, 0xa000 };
        GCHandle h = GCHandle.Alloc(lv, GCHandleType.Pinned);
        try {
            IntPtr d, c; int fl;
            int hr = D3D11CreateDevice(IntPtr.Zero, 1, IntPtr.Zero, 0, h.AddrOfPinnedObject(), (uint)lv.Length, 7, out d, out fl, out c);
            if (hr == unchecked((int)0x80070057))   // older runtimes do not know 12_x: ask again from 11_1 down
                hr = D3D11CreateDevice(IntPtr.Zero, 1, IntPtr.Zero, 0, new IntPtr(h.AddrOfPinnedObject().ToInt64() + 8), 4, 7, out d, out fl, out c);
            if (hr < 0) return hr;
            if (c != IntPtr.Zero) Marshal.Release(c);
            if (d != IntPtr.Zero) Marshal.Release(d);
            return fl;
        } finally { h.Free(); }
    }
}
'@
    try {
        if (-not ('BspD3D11Probe' -as [type])) { Out-Line '        (compiling a small probe, a few seconds)' 'Gray'; Add-Type -TypeDefinition $src -Language CSharp }
        $fl = [BspD3D11Probe]::Level()
        if ($fl -lt 0) { return [pscustomobject]@{ Ok = $false; Text = ('no hardware Direct3D 11 device (0x{0:X8})' -f $fl) } }
        return [pscustomobject]@{ Ok = ($fl -ge 0xb000); Text = ('{0}_{1}' -f ($fl -shr 12), (($fl -shr 8) -band 0xF)) }
    } catch {
        Out-Line '        (probe not possible, asking dxdiag instead: up to 2 minutes)' 'Gray'
        $f = Join-Path $env:TEMP ('bsp64_dxdiag_' + [guid]::NewGuid().ToString('N') + '.txt')
        try {
            $p = Start-Process dxdiag -ArgumentList '/whql:off', '/t', $f -PassThru -WindowStyle Hidden
            $sw = [Diagnostics.Stopwatch]::StartNew(); $next = 10
            while (-not $p.HasExited -and $sw.Elapsed.TotalSeconds -lt 120) {
                Start-Sleep -Milliseconds 500
                if ($sw.Elapsed.TotalSeconds -ge $next) { Out-Line ('        ... dxdiag running for ' + (Format-Time $sw.Elapsed.TotalSeconds)) 'Gray'; $next += 10 }
            }
            if (-not $p.HasExited) { try { $p.Kill() } catch {} }
            $line = Select-String -Path $f -Pattern 'Feature Levels:\s*(.+)$' | Select-Object -First 1
            if ($line) {
                $best = $line.Matches[0].Groups[1].Value.Split(',')[0].Trim()
                return [pscustomobject]@{ Ok = ($best -match '^(1[1-9])_'); Text = $best + ' (dxdiag)' }
            }
        } catch {} finally { Remove-Item $f -ErrorAction SilentlyContinue }
        return [pscustomobject]@{ Ok = $false; Text = 'could not be read (no Direct3D 11 probe, no dxdiag result)' }
    }
}

# ---------- 1. machine checks (10 steps) ----------
function Test-Machine {
    Start-Check 'Windows version'
    $os = Get-CimInstance Win32_OperatingSystem
    $build = [int]$os.BuildNumber
    $bits = '32-bit'; if ([Environment]::Is64BitOperatingSystem) { $bits = '64-bit' }
    $osText = '{0} (build {1}), {2}' -f $os.Caption, $build, $bits
    if (-not [Environment]::Is64BitOperatingSystem -or [version]$os.Version -lt [version]'10.0') { Add-Result FAIL 'Windows' ($osText + ' - Windows 10/11 64-bit needed') }
    elseif ($build -lt 19041) { Add-Result WARN 'Windows' ($osText + ' - older than Windows 10 2004, not tested') }
    else { Add-Result PASS 'Windows' $osText }

    Start-Check 'PowerShell'
    $psv = $PSVersionTable.PSVersion
    if ($psv -ge [version]'5.1') { Add-Result PASS 'PowerShell' ("$psv " + $PSVersionTable.PSEdition) } else { Add-Result FAIL 'PowerShell' "$psv - 5.1 or newer needed" }

    Start-Check 'admin rights'
    if (Test-Admin) { Add-Result INFO 'Admin rights' 'yes' } else { Add-Result INFO 'Admin rights' 'no - installers that need them will ask (UAC)' }

    Start-Check 'memory'
    $ram = [math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB, 1)
    if ($Mode -eq 'Builder') {
        if ($ram -ge 15) { Add-Result PASS 'RAM' "$ram GB" } elseif ($ram -ge 7) { Add-Result WARN 'RAM' "$ram GB - set ""jobs"": 2 in local.json" } else { Add-Result FAIL 'RAM' "$ram GB - 8 GB or more needed to build" }
    } else {
        if ($ram -ge 7) { Add-Result PASS 'RAM' "$ram GB" } elseif ($ram -ge 4) { Add-Result WARN 'RAM' "$ram GB - 8 GB recommended" } else { Add-Result FAIL 'RAM' "$ram GB - too little" }
    }

    Start-Check 'CPU'
    $cpu = @(Get-CimInstance Win32_Processor)
    $cores = ($cpu | Measure-Object NumberOfCores -Sum).Sum; $threads = ($cpu | Measure-Object NumberOfLogicalProcessors -Sum).Sum
    $cpuText = '{0} cores / {1} threads ({2})' -f $cores, $threads, ($cpu[0].Name -replace '\s+', ' ').Trim()
    $minCores = 2; if ($Mode -eq 'Builder') { $minCores = 4 }
    if ($cores -ge $minCores) { Add-Result PASS 'CPU' $cpuText } else { Add-Result WARN 'CPU' ($cpuText + ' - slow') }

    Start-Check 'graphics cards and drivers'
    $all = @(Get-CimInstance Win32_VideoController)
    $gpus = @($all | Where-Object { $_.Name -and $_.Name -notmatch 'Remote|Basic Display|Virtual|Parsec|Indirect' })
    if (-not $gpus) { $gpus = $all }
    foreach ($g in $gpus) {
        $dt = 'unknown'; $age = $null
        if ($g.DriverDate) { $dt = ([datetime]$g.DriverDate).ToString('yyyy-MM-dd'); $age = [int]((Get-Date) - [datetime]$g.DriverDate).TotalDays }
        $t = '{0}, driver {1} ({2})' -f $g.Name, $g.DriverVersion, $dt
        if ($null -ne $age -and $age -gt 3 * 365) { Add-Result WARN 'GPU / driver' ($t + ' - driver older than 3 years, update it') } else { Add-Result PASS 'GPU / driver' $t }
    }

    Start-Check 'Direct3D 11 (creates a device on the graphics card)'
    $sw = [Diagnostics.Stopwatch]::StartNew()
    $d3d = Get-D3D11Level
    $el = ' ({0:N1} s)' -f $sw.Elapsed.TotalSeconds
    if ($d3d.Ok) { Add-Result PASS 'Direct3D 11' ('feature level ' + $d3d.Text + $el) } else { Add-Result FAIL 'Direct3D 11' ($d3d.Text + ' - 11_0 needed; update the graphics driver') }

    Start-Check 'internet (up to 8 s)'
    try {
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
        $rq = [Net.WebRequest]::Create('https://aka.ms/'); $rq.Method = 'HEAD'; $rq.Timeout = 8000; $rq.AllowAutoRedirect = $false
        $rs = $rq.GetResponse(); $rs.Close(); $script:Online = $true
    } catch [Net.WebException] {
        if ($_.Exception.Response) { $script:Online = $true }
    } catch {}
    if ($script:Online) { Add-Result PASS 'Internet' 'reachable' } else { Add-Result WARN 'Internet' 'not reachable - needed only to download missing tools' }

    Start-Check 'long paths'
    $lp = $null; try { $lp = (Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Control\FileSystem' -Name LongPathsEnabled -ErrorAction Stop).LongPathsEnabled } catch {}
    if ($lp -eq 1) { Add-Result PASS 'Long paths' 'enabled' }
    else { Add-Result WARN 'Long paths' 'off - keep the folders short (e.g. C:\BSP\BSP_Source); this script does not change it' }

    Start-Check 'antivirus (advice only)'
    if ($Mode -eq 'Builder') { Add-Result INFO 'Antivirus (advice)' 'a build writes very many files; you may add an exclusion for <repository>\out yourself. Not changed here.' }
    else { Add-Result INFO 'Antivirus (advice)' 'if bin\boot.exe is blocked, allow it in your antivirus. Not changed here.' }
}

# ---------- disk (1 step) ----------
function Add-DiskResult([string]$item, [double]$free, [double]$need, [string]$text, [string]$failNote) {
    # FAIL below the need, WARN when the margin is under 20 %
    if ($free -lt $need) { Add-Result FAIL $item ($text + $failNote) }
    elseif ($free -lt $need * 1.2) { Add-Result WARN $item ('{0} - only {1:N1} GB to spare (under 20 %); free some space' -f $text, ($free - $need)) }
    else { Add-Result PASS $item $text }
}
function Test-Disk {
    Start-Check 'free disk space'
    $need = [double]$Cfg.disk_gb.$Mode.target
    $where = $RepoRoot
    if ($Mode -eq 'Player') { if ($script:PackageDir) { $where = $script:PackageDir } elseif ($Target) { $where = $Target } else { $where = $Here } }
    $d = Get-FreeGB $where
    if (-not $d) { Add-Result WARN 'Disk' "cannot read the drive of $where"; return }
    $script:TargetDrive = $d.Root
    Add-DiskResult 'Disk (target)' $d.FreeGB $need ('{0} {1} GB free, about {2} GB needed' -f $d.Root, $d.FreeGB, $need) (' - ' + $Cfg.disk_gb.$Mode.note)
    if ($Mode -eq 'Builder' -and $d.Fs -and $d.Fs -ne 'NTFS') { Add-Result FAIL 'File system' "$($d.Root) is $($d.Fs); NTFS is needed (hard links)" }
}
function Get-FixedDrives {
    return @([IO.DriveInfo]::GetDrives() | Where-Object { $_.DriveType -eq 'Fixed' -and $_.IsReady } | ForEach-Object { [pscustomobject]@{ Root = $_.RootDirectory.FullName; FreeGB = [math]::Round($_.AvailableFreeSpace / 1GB, 1) } })
}

# ---------- repository and game data (only read) ----------
function Test-Repo {
    Start-Check 'repository path'
    if ($RepoRoot -match '[^\x20-\x7E]') { Add-Result FAIL 'Repository path' "$RepoRoot has accented characters; move it to a plain path such as C:\BSP\BSP_Source" }
    else { Add-Result PASS 'Repository path' $RepoRoot }
    Start-Check 'repository files (complete clone?)'
    $key = @('tools\build\product.py', 'assets\layout.tsv', 'tools\build\toolchain.py', 'tools\lifter\gen_all.py', 'src\start\start.cpp', 'src\start\boot.ini')
    $gone = @($key | Where-Object { -not (Test-Path -LiteralPath (Join-Path $RepoRoot $_)) })
    $deleted = @()
    if ((Test-Path (Join-Path $RepoRoot '.git')) -and (Get-Command git -ErrorAction SilentlyContinue)) {
        $deleted = @(Invoke-Native 'git' @('-C', $RepoRoot, 'ls-files', '--deleted') | Where-Object { $_ })
    }
    if ($gone -or $deleted) {
        $ex = @($gone + $deleted | Select-Object -First 3) -join ', '
        Add-Result FAIL 'Repository files' ('{0} file(s) of the repository are missing (e.g. {1}): the clone is incomplete or files were deleted - clone again or run git checkout -- .' -f ([math]::Max($gone.Count, $deleted.Count)), $ex)
    } else { Add-Result PASS 'Repository files' 'all tracked files present' }
    if ((Test-Path (Join-Path $RepoRoot '.git')) -and (Get-Command git -ErrorAction SilentlyContinue)) {
        Start-Check 'line ends of the checkout (core.autocrlf)'
        $conv = @(Invoke-Native 'git' @('-C', $RepoRoot, 'ls-files', '--eol') | Where-Object { $_ -match '^i/(lf|mixed)\s+w/crlf\s' })
        $ac = (@(Invoke-Native 'git' @('-C', $RepoRoot, 'config', 'core.autocrlf')) -join '').Trim(); if (-not $ac) { $ac = '(not set)' }
        if ($conv.Count) { Add-Result FAIL 'Line ends' ("{0} tracked files were converted to CRLF (core.autocrlf={1}); the build needs the committed bytes. In the repository folder run:  git config core.autocrlf false  then  git rm -r --cached -q .  then  git reset --hard HEAD  (assets\, out\, local.json stay; local edits of tracked files are lost)" -f $conv.Count, $ac) }
        else { Add-Result PASS 'Line ends' "as committed (core.autocrlf=$ac)" }
    }
}
function Test-Assets {
    Start-Check 'game data in assets\ (reads the whole list, about 44,000 files)'
    $gd = $Cfg.game_data.Builder
    $a = Join-Path $RepoRoot 'assets'
    $lt = Join-Path $a 'layout.tsv'
    if (-not (Test-Path -LiteralPath $lt)) { Add-Result FAIL 'Game data (assets\)' 'assets\layout.tsv is missing: it is in git, so the clone is incomplete'; return }
    $groups = @($gd.groups | ForEach-Object { [pscustomobject]@{ G = $_; Re = (New-Object regex($_.match, 'IgnoreCase')); Total = 0; Lost = 0; Ex = @() } })
    $lines = [IO.File]::ReadAllLines($lt)
    $n = $lines.Count; $i = 0; $sw = [Diagnostics.Stopwatch]::StartNew(); $nextText = 3
    foreach ($l in $lines) {
        $i++
        if (($i % 500) -eq 0) {
            $pc = [int](100 * $i / $n)
            Write-Progress -Id 2 -Activity 'Checking assets\' -Status ('{0} of {1} lines' -f $i, $n) -PercentComplete $pc
            if ($sw.Elapsed.TotalSeconds -ge $nextText) { Out-Line ('        ... {0} of {1} lines ({2} %)' -f $i, $n, $pc) 'Gray'; $nextText += 3 }
        }
        if (-not $l -or $l[0] -eq '#') { continue }
        $p = $l.Split("`t")[0]
        $grp = $null; foreach ($g in $groups) { if ($g.Re.IsMatch($p)) { $grp = $g; break } }
        $grp.Total++
        if (-not [IO.File]::Exists((Join-Path $a $p))) { $grp.Lost++; if ($grp.Ex.Count -lt 2) { $grp.Ex += "assets\$p" } }
    }
    Write-Progress -Id 2 -Activity 'Checking assets\' -Completed
    $all = ($groups | Measure-Object Total -Sum).Sum; $lost = ($groups | Measure-Object Lost -Sum).Sum
    Out-Line ('        {0:N0} files listed, {1:N0} missing ({2:N1} s). Per group:' -f $all, $lost, $sw.Elapsed.TotalSeconds)
    foreach ($g in $groups) {
        if ($g.Total -eq 0) { continue }
        $c = 'Green'; if ($g.Lost) { $c = $script:Colors[$g.G.if_missing] }
        Out-Line ('          {0,-44} {1,6:N0} of {2,6:N0} present   [{3}]' -f $g.G.name, ($g.Total - $g.Lost), $g.Total, $g.G.origin) $c
    }
    $re = $gd.ref_exe; $rp = Join-Path $a $re.path
    if (-not (Test-Path -LiteralPath $rp)) { Add-Result FAIL 'assets: game program' ("assets\$($re.path) is missing - $($re.note); copy it from a PC that has it") }
    else {
        $h = (Get-FileHash -LiteralPath $rp -Algorithm MD5).Hash
        if ($h -ne $re.md5) { Add-Result FAIL 'assets: game program' ("assets\$($re.path) has MD5 $h, expected $($re.md5) - $($re.note)") } else { Add-Result PASS 'assets: game program' "assets\$($re.path) (MD5 as expected)" }
    }
    if (-not $lost) { Add-Result PASS 'Game data (assets\)' ('all {0:N0} files of layout.tsv present (only read)' -f $all); return }
    foreach ($g in $groups) {
        if (-not $g.Lost) { continue }
        Add-Result $g.G.if_missing ('assets: ' + $g.G.id) ('{0:N0} of {1:N0} missing, e.g. {2} - {3}' -f $g.Lost, $g.Total, ($g.Ex -join ', '), $g.G.note)
    }
}
function Test-GameData {
    # Player: the installed original game folder
    Start-Check 'game folder (only read)'
    $gd = $Cfg.game_data.Player
    $path = $GameData
    if (-not $path) {
        foreach ($p in (Get-GameCandidates $gd)) {
            if (@($gd.dirs | Where-Object { -not (Test-Path -LiteralPath (Join-Path $p $_) -PathType Container) }).Count -eq 0) { $path = $p; Out-Line "        game folder found: $p"; break }
        }
    }
    if (-not $path -and -not $Yes) {
        try { $path = ([string](Read-Host 'Folder of the installed game (the one with movies, sound, models); Enter to skip')).Trim('"', ' ') } catch { $path = '' }
    }
    if (-not $path) { Add-Result WARN 'Game data' 'not given (-GameDir PATH). You need your own copy of the game; no game file is shipped.'; return }
    $script:GameDataPath = $path.TrimEnd('\')
    $miss = @($gd.dirs | Where-Object { -not (Test-Path -LiteralPath (Join-Path $path $_) -PathType Container) })
    if ($miss) { Add-Result FAIL 'Game data' ("$path is missing: " + ($miss -join ', ')) }
    elseif ($path -match '[^\x20-\x7E]') { Add-Result FAIL 'Game data' "$path has accented characters; the game cannot read such a path" }
    else { $script:GameDataOk = $true; Add-Result PASS 'Game data' "$path (only read, never changed)" }
}
function Get-GameCandidates($gd) {
    # common install folders: the fixed list of tools.json, plus every Steam library (libraryfolders.vdf)
    $c = New-Object System.Collections.ArrayList
    foreach ($p in $gd.default_paths) { [void]$c.Add($p) }
    $steam = @()
    foreach ($k in 'HKCU:\Software\Valve\Steam', 'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam', 'HKLM:\SOFTWARE\Valve\Steam') {
        try { $r = Get-ItemProperty $k -ErrorAction Stop; foreach ($n in 'SteamPath', 'InstallPath') { if ($r.PSObject.Properties[$n] -and $r.$n) { $steam += ($r.$n -replace '/', '\') } } } catch {}
    }
    foreach ($sp in ($steam | Select-Object -Unique)) {
        [void]$c.Add((Join-Path $sp $gd.steam_subdir))
        $vdf = Join-Path $sp 'steamapps\libraryfolders.vdf'
        if (Test-Path -LiteralPath $vdf) {
            foreach ($m in [regex]::Matches([IO.File]::ReadAllText($vdf), '"path"\s+"([^"]+)"')) { [void]$c.Add((Join-Path ($m.Groups[1].Value -replace '\\\\', '\') $gd.steam_subdir)) }
        }
    }
    return @($c | Select-Object -Unique)
}

# ---------- Player: game= in the package's boot.ini (1 step) ----------
function Find-Package {
    $cands = @()
    if ($Target) { $cands += $Target } else { $cands += (Get-Location).Path }
    foreach ($d in $cands) {
        if ((Test-Path -LiteralPath (Join-Path $d 'boot.ini') -PathType Leaf) -and ((Test-Path -LiteralPath (Join-Path $d 'Battlestations Pacific x64.exe')) -or (Test-Path -LiteralPath (Join-Path $d 'bin\boot.exe')))) { return (Resolve-Path -LiteralPath $d).Path.TrimEnd('\') }
    }
    if ($Target) { Out-Line "        $Target is not a package folder (no boot.ini next to ""Battlestations Pacific x64.exe"")" 'Yellow'; return $null }
    if ($Yes) { return $null }
    try { $d = ([string](Read-Host 'Folder of the unpacked BSP64 package (with boot.ini); Enter to skip')).Trim('"', ' ') } catch { $d = '' }
    if ($d -and (Test-Path -LiteralPath (Join-Path $d 'boot.ini') -PathType Leaf)) { return (Resolve-Path -LiteralPath $d).Path.TrimEnd('\') }
    if ($d) { Out-Line "        $d has no boot.ini" 'Yellow' }
    return $null
}
function Read-TextKeep([string]$file) {
    # text + how it was stored (BOM, encoding, line end), so that writing it back changes only what we change
    $b = [IO.File]::ReadAllBytes($file)
    if ($b.Length -ge 3 -and $b[0] -eq 0xEF -and $b[1] -eq 0xBB -and $b[2] -eq 0xBF) { $enc = New-Object Text.UTF8Encoding($true); $t = $enc.GetString($b, 3, $b.Length - 3) }
    elseif ($b.Length -ge 2 -and $b[0] -eq 0xFF -and $b[1] -eq 0xFE) { $enc = New-Object Text.UnicodeEncoding($false, $true); $t = $enc.GetString($b, 2, $b.Length - 2) }
    else { $enc = New-Object Text.UTF8Encoding($false); $t = $enc.GetString($b) }
    $nl = "`n"; if ($t.Contains("`r`n")) { $nl = "`r`n" }
    return [pscustomobject]@{ Text = $t; Enc = $enc; Nl = $nl }
}
function Set-BootIni([bool]$write) {
    Start-Check 'package boot.ini (game=)'
    $pkg = Find-Package
    if (-not $pkg) { Add-Result WARN 'boot.ini game=' 'no package folder given (-Target PATH): set game= in its boot.ini by hand'; return }
    $script:PackageDir = $pkg
    $ini = Join-Path $pkg 'boot.ini'
    $f = Read-TextKeep $ini
    $m = [regex]::Match($f.Text, '(?m)^[ \t]*game[ \t]*=([^\r\n]*)')
    $before = ''; if ($m.Success) { $before = $m.Groups[1].Value.Trim() }
    $shown = $before; if (-not $shown) { $shown = '(empty)' }
    Out-Line "        package: $pkg"
    Out-Line "        boot.ini game= now:   $shown"
    if (-not $script:GameDataOk) { Add-Result WARN 'boot.ini game=' "left as it is ($shown): no valid game folder (-GameDir PATH)"; return }
    $want = $script:GameDataPath
    if ($before.TrimEnd('\') -eq $want) { Out-Line "        boot.ini game= after: $want (already set, nothing written)" 'Green'; Add-Result PASS 'boot.ini game=' "$want (already set)"; return }
    Out-Line "        boot.ini game= after: $want" 'Yellow'
    if (-not $write) { Add-Result INFO 'boot.ini game=' "would set game=$want (was $shown); a backup boot.ini.bak_<time> would be made"; return }
    if (-not (Ask "Write game=$want into $($ini)?")) { Add-Result WARN 'boot.ini game=' "not changed ($shown)"; return }
    $line = 'game=' + $want
    if ($m.Success) { $new = $f.Text.Substring(0, $m.Index) + $line + $f.Text.Substring($m.Index + $m.Length) }
    else { $new = $line + $f.Nl + $f.Text }
    $bak = $ini + '.bak_' + (Get-Date -Format 'yyyyMMdd_HHmmss')
    Copy-Item -LiteralPath $ini -Destination $bak
    $bytes = $f.Enc.GetPreamble() + $f.Enc.GetBytes($new)
    [IO.File]::WriteAllBytes($ini, [byte[]]$bytes)
    Out-Line "        written; backup: $bak" 'Green'
    Add-Result PASS 'boot.ini game=' "$want (was $shown; backup $(Split-Path $bak -Leaf))"
}

# ---------- tool states ----------
$script:VsWhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$script:VsSetup = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\setup.exe'
function Expand-Glob([string]$g) {
    # {drive} = every fixed drive, {VS} = every Visual Studio 2022 found, {InstallRoot}, {LOCALAPPDATA}, {USERPROFILE}
    $out = @()
    if ($g -match '\{InstallRoot\}' -and -not $script:Root) { return $out }
    $g = $g.Replace('{InstallRoot}', $script:Root).Replace('{LOCALAPPDATA}', $env:LOCALAPPDATA).Replace('{USERPROFILE}', $env:USERPROFILE)
    $bases = @($g)
    if ($g -match '\{drive\}') { $bases = @(Get-FixedDrives | ForEach-Object { $g.Replace('{drive}\', $_.Root).Replace('{drive}', $_.Root.TrimEnd('\')) }) }
    if ($g -match '\{VS\}') { $bases = @($script:VsPaths | ForEach-Object { $g.Replace('{VS}', $_) }) }
    foreach ($b in $bases) { $out += @(Resolve-Path -Path $b -ErrorAction SilentlyContinue | ForEach-Object { $_.ProviderPath }) }
    return $out
}
function Find-ToolCandidates($t) {
    # PATH, py launcher, registry (PEP 514, uninstall entries, own keys), App Paths, then a bounded folder search; 20 s at most
    # (winget list is not asked: it reads the same uninstall entries and is slow)
    $se = $t.search; $c = New-Object System.Collections.ArrayList; $seen = @{}
    $add = { param($path, $how) if ($path -and -not $seen.ContainsKey($path.ToLower()) -and (Test-Path -LiteralPath $path -PathType Leaf)) { $seen[$path.ToLower()] = 1; [void]$c.Add([pscustomobject]@{ Path = $path; How = $how }) } }
    $sw = [Diagnostics.Stopwatch]::StartNew()
    foreach ($n in $se.names) { foreach ($cmd in @(Get-Command $n -CommandType Application -All -ErrorAction SilentlyContinue)) { & $add $cmd.Source 'PATH' } }
    if ((Get-Prop $se 'py_launcher') -and (Get-Command py -ErrorAction SilentlyContinue)) {
        foreach ($l in @(Invoke-Native 'py' @('-0p'))) { if ("$l" -match '([A-Za-z]:\\.+\.exe)\s*$') { & $add $Matches[1].Trim() 'py launcher' } }
    }
    $hives = @('HKLM:\SOFTWARE', 'HKLM:\SOFTWARE\WOW6432Node', 'HKCU:\SOFTWARE')
    if (Get-Prop $se 'pep514') {
        foreach ($h in $hives) {
            foreach ($k in @(Get-Item "$h\Python\*\*\InstallPath" -ErrorAction SilentlyContinue)) {
                $ip = Get-ItemProperty $k.PSPath -ErrorAction SilentlyContinue
                $exe = $null; if ($ip -and $ip.PSObject.Properties['ExecutablePath']) { $exe = $ip.ExecutablePath }
                if (-not $exe -and $ip -and $ip.PSObject.Properties['(default)']) { $exe = Join-Path $ip.'(default)' 'python.exe' }
                & $add $exe 'registry (PEP 514)'
            }
        }
    }
    if (Get-Prop $se 'uninstall') {
        foreach ($h in $hives) {
            foreach ($k in @(Get-ChildItem "$h\Microsoft\Windows\CurrentVersion\Uninstall" -ErrorAction SilentlyContinue)) {
                $v = Get-ItemProperty $k.PSPath -ErrorAction SilentlyContinue
                if (-not $v -or -not $v.PSObject.Properties['DisplayName'] -or $v.DisplayName -notmatch $se.uninstall) { continue }
                if (-not $v.PSObject.Properties['InstallLocation'] -or -not $v.InstallLocation) { continue }
                foreach ($n in $se.names) { & $add (Join-Path $v.InstallLocation $n) 'registry (installed programs)'; & $add (Join-Path $v.InstallLocation ('cmd\' + $n)) 'registry (installed programs)' }
            }
        }
    }
    foreach ($rv in @(Get-Prop $se 'registry_values')) {
        if (-not $rv) { continue }
        foreach ($h in $hives) { try { $x = (Get-ItemProperty ($h + '\' + $rv.key.Substring(9)) -Name $rv.value -ErrorAction Stop).($rv.value); & $add (Join-Path $x $rv.exe) 'registry' } catch {} }
    }
    foreach ($ap in @(Get-Prop $se 'app_paths')) {
        if (-not $ap) { continue }
        foreach ($h in 'HKLM:\SOFTWARE', 'HKCU:\SOFTWARE') { try { $x = (Get-ItemProperty "$h\Microsoft\Windows\CurrentVersion\App Paths\$ap" -ErrorAction Stop).'(default)'; & $add $x.Trim('"') 'App Paths' } catch {} }
    }
    $nf = 0
    foreach ($g in $se.globs) {
        if ($sw.Elapsed.TotalSeconds -gt 20) { Out-Line '        (folder search stopped after 20 s)' 'Yellow'; break }
        foreach ($f in (Expand-Glob $g)) { & $add $f 'folder search' }
        $nf++
    }
    Out-Line ('        searched PATH, registry, App Paths and {0} folder patterns on {1} in {2:N1} s: {3} candidate(s)' -f $nf, ((Get-FixedDrives | ForEach-Object { $_.Root.TrimEnd('\') }) -join ' '), $sw.Elapsed.TotalSeconds, $c.Count) 'Gray'
    return @($c)
}
function Test-OnPath([string]$exe) {
    $dir = (Split-Path $exe).TrimEnd('\')
    return @(($env:Path -split ';') | Where-Object { $_ -and $_.TrimEnd('\') -ieq $dir }).Count -gt 0
}
function Select-Python($t) {
    $best = $null
    foreach ($c in (Find-ToolCandidates $t)) {
        if ($c.Path -match '\\WindowsApps\\python3?\.exe$') { $o = Invoke-Native $c.Path @('-c', 'print(1)'); if ("$o" -ne '1') { continue } }   # the Store stub is not Python
        $o = Invoke-Native $c.Path @('-c', 'import sys,struct;print(''%d.%d.%d %d'' % (sys.version_info[:3] + (struct.calcsize(''P'')*8,)))')
        if (-not ($o -and ("$o" -match '^(\d+\.\d+\.\d+) (\d+)'))) { continue }
        $v = [version]$Matches[1]; $bits = [int]$Matches[2]
        Out-Line ('          {0} {1}-bit  {2}  (found via {3})' -f $v, $bits, $c.Path, $c.How) 'Gray'
        if ($bits -ne 64 -or $v -lt (ConvertTo-Ver $t.check.min_version) -or $v -ge (ConvertTo-Ver $t.check.max_version)) { continue }
        if (-not $best -or $v -gt $best.Version) { $best = [pscustomobject]@{ Exe = $c.Path; Pre = @(); Version = $v; Bits = $bits; How = $c.How } }
    }
    return $best
}
function Select-Command($t) {
    $best = $null
    foreach ($c in (Find-ToolCandidates $t)) {
        $o = (Invoke-Native $c.Path @($t.check.args)) -join ' '
        $m = [regex]::Match($o, $t.check.regex); if (-not $m.Success) { continue }
        $v = ConvertTo-Ver $m.Groups[1].Value
        Out-Line ('          {0}  {1}  (found via {2})' -f $v, $c.Path, $c.How) 'Gray'
        if ($v -lt (ConvertTo-Ver $t.check.min_version)) { continue }
        $onPath = Test-OnPath $c.Path
        if (-not $best -or ($onPath -and -not $best.OnPath) -or ($onPath -eq $best.OnPath -and $v -gt $best.Version)) { $best = [pscustomobject]@{ Path = $c.Path; Version = $v; How = $c.How; OnPath = $onPath } }
    }
    return $best
}
function Get-VsInstances {
    if ($env:BSP_SETUP_VSWHERE_JSON) { return @(Get-Content $env:BSP_SETUP_VSWHERE_JSON -Raw | ConvertFrom-Json) }
    if (-not (Test-Path $script:VsWhere)) { return @() }
    $json = (Invoke-Native $script:VsWhere @('-products', '*', '-version', '[17.0,18.0)', '-format', 'json', '-include', 'packages', '-utf8')) -join "`n"
    if (-not $json) { return @() }
    return @($json | ConvertFrom-Json)
}
function Get-VsMissing($inst, $t) {
    $ids = @($inst.packages | ForEach-Object { $_.id })
    $miss = @()
    foreach ($c in $t.components) {
        $have = $ids -contains $c
        if (-not $have -and $c -match 'Windows11SDK\.(\d+)$') {   # a newer Windows 11 SDK is fine too, also one installed outside this Visual Studio
            $want = [int]$Matches[1]
            $have = @($ids | Where-Object { $_ -match 'Windows11SDK\.(\d+)$' -and [int]$Matches[1] -ge $want }).Count -gt 0
            if (-not $have) { $have = @(Get-ChildItem (Join-Path (Get-KitsRoot) 'bin\10.*\x64\fxc.exe') -ErrorAction SilentlyContinue | Where-Object { (ConvertTo-Ver $_.Directory.Parent.Name) -ge (ConvertTo-Ver $t.check.sdk_min) }).Count -gt 0 }
        }
        if (-not $have) { $miss += $c }
    }
    if (-not (Test-Path -LiteralPath (Join-Path $inst.installationPath 'VC\Auxiliary\Build\vcvars32.bat')) -and -not ($miss -contains 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64')) { $miss += 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64' }
    return , $miss
}
function Get-ToolState($t) {
    $s = [pscustomobject]@{ Ok = $false; Detail = ''; Missing = @(); Partial = $false; Instance = $null }
    switch ($t.check.type) {
        'vcredist' {
            foreach ($k in 'HKLM:\SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64', 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\VisualStudio\14.0\VC\Runtimes\x64') {
                try { $r = Get-ItemProperty $k -ErrorAction Stop; if ($r.Installed -eq 1) { $v = ConvertTo-Ver $r.Version; $s.Detail = "version $v"; $s.Ok = ($v -ge (ConvertTo-Ver $t.check.min_version)); break } } catch {}
            }
            if (-not $s.Detail) { $s.Detail = 'not installed' } elseif (-not $s.Ok) { $s.Detail += ' (older than ' + $t.check.min_version + ')' }
        }
        'vs_buildtools' {
            # any Visual Studio 2022 (Build Tools, Community, Professional, Enterprise) in any folder; the one that misses least is used
            $best = $null; $bestMiss = $null
            $script:VsPaths = @()
            foreach ($inst in (Get-VsInstances)) {
                if (-not $inst.installationPath) { continue }
                $script:VsPaths += $inst.installationPath.TrimEnd('\')
                $v = ConvertTo-Ver $inst.installationVersion
                if ($v -lt (ConvertTo-Ver $t.check.min_version) -or $v -ge (ConvertTo-Ver $t.check.max_version)) { continue }
                $mi = Get-VsMissing $inst $t
                $better = ($null -eq $best) -or ($mi.Count -lt $bestMiss.Count) -or ($mi.Count -eq $bestMiss.Count -and $inst.productId -match 'BuildTools' -and $best.productId -notmatch 'BuildTools')
                if ($better) { $best = $inst; $bestMiss = $mi }
            }
            if (-not $best) { $s.Detail = 'no Visual Studio 2022 found'; $s.Missing = @($t.components); break }
            $s.Instance = $best.installationPath.TrimEnd('\'); $s.Missing = $bestMiss
            $msvc = @(Get-ChildItem (Join-Path $s.Instance 'VC\Tools\MSVC') -Directory -ErrorAction SilentlyContinue | Sort-Object { ConvertTo-Ver $_.Name } | ForEach-Object { $_.Name })
            $fxc = @(Get-ChildItem (Join-Path (Get-KitsRoot) 'bin\10.*\x64\fxc.exe') -ErrorAction SilentlyContinue | Where-Object { (ConvertTo-Ver $_.Directory.Parent.Name) -ge (ConvertTo-Ver $t.check.sdk_min) } | Sort-Object { ConvertTo-Ver $_.Directory.Parent.Name })
            if (-not $fxc -and -not ($s.Missing -match 'Windows11SDK')) { $s.Missing += 'Microsoft.VisualStudio.Component.Windows11SDK.26100' }
            $mv = 'none'; if ($msvc) { $mv = $msvc[-1] }
            $sv = 'none'; if ($fxc) { $sv = $fxc[-1].Directory.Parent.Name }
            $name = $best.displayName; if (-not $name) { $name = $best.productId }
            $s.Detail = '{0} {1} in {2}, MSVC {3}, SDK {4}' -f $name, $best.installationVersion, $s.Instance, $mv, $sv
            $s.Partial = ($s.Missing.Count -gt 0); $s.Ok = -not $s.Partial
            $script:Found['vs'] = $s.Instance; $script:Found['kits_root'] = Get-KitsRoot
        }
        'python' {
            $py = Select-Python $t; $script:Py = $null
            if (-not $py) { $s.Detail = ('no 64-bit Python {0} to {1} found' -f $t.check.min_version, $t.check.max_version); break }
            $s.Ok = $true; $script:Py = $py; $script:Found['python'] = $py.Exe
            $s.Detail = '{0} {1}-bit at {2} (found via {3})' -f $py.Version, $py.Bits, $py.Exe, $py.How
            if (-not (Test-OnPath $py.Exe)) { $s.Detail += '; not on PATH: the build uses this full path (found_tools.json)' }
            if ($py.Version -ge (ConvertTo-Ver $t.check.tested_below)) { $s.Detail += '; newer than tested ' + $t.check.tested + ', expected to work' }
        }
        'python_packages' {
            if (-not $script:Py) { $s.Detail = 'waits for Python'; $s.Missing = @($t.packages | ForEach-Object { $_.name }); break }
            $parts = @()
            foreach ($p in $t.packages) {
                $o = Invoke-Native $script:Py.Exe ($script:Py.Pre + @('-c', ('import importlib.metadata as m; print(m.version(''' + $p.name + '''))')))
                $v = $null; if ($script:NativeExit -eq 0) { $v = ConvertTo-Ver "$o" }
                if (-not $v) { $parts += "$($p.name) missing"; $s.Missing += $p.name }
                elseif ($v -lt (ConvertTo-Ver $p.min_version)) { $parts += "$($p.name) $v (older than $($p.min_version))"; $s.Missing += $p.name }
                elseif ($v -ge (ConvertTo-Ver $p.max_version)) { $parts += "$($p.name) $v (newer than tested $($p.tested); left as it is)" }
                else { $parts += "$($p.name) $v" }
            }
            $s.Detail = $parts -join ', '; $s.Ok = ($s.Missing.Count -eq 0)
        }
        'command' {
            $b = Select-Command $t
            if (-not $b) { $s.Detail = 'not found (PATH, registry, common folders)'; break }
            $s.Detail = 'version {0} at {1} (found via {2})' -f $b.Version, $b.Path, $b.How
            if (-not $b.OnPath) {
                $s.Detail += '; not on PATH'
                if (-not $script:UseFound.ContainsKey($t.id)) {
                    if ($CheckOnly -or $DryRun) { $script:UseFound[$t.id] = $true }
                    else { $script:UseFound[$t.id] = (Ask ("$($t.id) was found at $($b.Path) but is not on PATH. Use it through its full path (PATH is not changed)?")) }
                }
                if (-not $script:UseFound[$t.id]) { $s.Detail += ' and not wanted: will install'; break }
                $s.Detail += ': the build uses this full path (found_tools.json)'
            }
            $s.Ok = $true; $script:Found[$t.id] = $b.Path
        }
    }
    return $s
}

# ---------- install plan ----------
function Test-Winget {
    if (-not (Get-Command winget -ErrorAction SilentlyContinue)) { return $false }
    $o = Invoke-Native 'winget' @('--version'); return ($script:NativeExit -eq 0 -and "$o" -match '\d')
}
function Get-Prop($o, [string]$n) { if ($o -and $o.PSObject.Properties[$n]) { return $o.$n } return $null }
function Get-ToolDir($t) { if ($script:Root -and (Get-Prop $t 'location')) { return (Join-Path $script:Root $t.location.subdir) } return $null }
function Test-VsInstallerPresent { return ((Test-Path $script:VsSetup) -or @($script:VsPaths).Count -gt 0) }
function Get-VsArgs($t) {
    $dir = Get-ToolDir $t; if (-not $dir) { $dir = $t.default_install_path }
    $a = '--wait --passive --norestart --nocache --installPath "' + $dir + '"'
    if ($script:Root -and -not (Test-VsInstallerPresent)) {   # shared components and package cache can only be placed on the first install
        $a += ' --path shared="' + (Join-Path $script:Root $t.location.shared_subdir) + '" --path cache="' + (Join-Path $script:Root $t.location.cache_subdir) + '"'
    }
    return ($a + ' --config "' + (Join-Path $Here $t.vsconfig) + '"')
}
function Get-VsModifyArgs($st) { return (@('modify', '--installPath', $st.Instance) + @($st.Missing | ForEach-Object { '--add'; $_ }) + @('--passive', '--norestart')) }
function Get-InstallerArgs($t, [string]$base) {
    # the installer's own folder option (python.org: TargetDir=)
    $dir = Get-ToolDir $t
    if ($dir -and $t.location.how -eq 'arg') { return ($base + ' ' + $t.location.arg.Replace('{dir}', $dir)) }
    return $base
}
function Get-WingetArgs($t) {
    $a = @('install', '--id', $t.winget.id, '--exact', '--source', 'winget', '--scope', $t.winget.scope, '--silent', '--accept-package-agreements', '--accept-source-agreements', '--disable-interactivity')
    if ($t.id -eq 'vs_buildtools') { $a += @('--override', (Get-VsArgs $t)) }
    elseif (Get-Prop $t.winget 'override') { $a += @('--override', (Get-InstallerArgs $t $t.winget.override)) }
    $dir = Get-ToolDir $t
    if ($dir -and $t.location.how -eq 'winget') { $a += @('--location', $dir) }
    return $a
}
function New-Plan($t, $st) {
    # Where: the folder; TargetMB on its drive; SysMB what stays on the system drive anyway
    $sys = [IO.Path]::GetPathRoot($env:SystemRoot)
    $dir = Get-ToolDir $t
    $where = $dir; $tdrive = $sys
    if ($dir) { $tdrive = [IO.Path]::GetPathRoot($dir) } elseif (Get-Prop $t 'location') { $where = 'default folder (' + $sys.TrimEnd('\') + ')' } else { $where = 'system (cannot be moved)' }
    $p = [pscustomobject]@{ Tool = $t; Kind = ''; Display = @(); DownloadMB = [double]$t.download_mb; Minutes = [double]$t.minutes; Admin = [bool]$t.needs_admin
        Where = $where; TargetDrive = $tdrive; TargetMB = [double]$t.install_mb; SysMB = [double]$t.system_drive_mb }
    if ($t.id -eq 'python_packages') { $p.Kind = 'pip'; $p.Where = 'Python user site (' + $sys.TrimEnd('\') + ')'; $p.Display = @('python -m pip install --user --disable-pip-version-check -r tools\setup\requirements.txt'); return $p }
    if ($t.id -eq 'vs_buildtools' -and $st.Instance) {
        $p.Kind = 'vs_modify'
        $share = $st.Missing.Count / [math]::Max(1, @($t.components).Count)
        $p.DownloadMB = [math]::Round($t.modify_download_mb * $share); $p.Minutes = [math]::Round($t.modify_minutes * $share)
        $p.Where = $st.Instance + ' (the Visual Studio found)'; $p.TargetDrive = [IO.Path]::GetPathRoot($st.Instance)
        $p.TargetMB = [math]::Round($t.install_mb * $share / 2); $p.SysMB = [math]::Round($t.system_drive_mb * $share)
        $p.Display = @(('"' + $script:VsSetup + '" ' + (Join-Args (Get-VsModifyArgs $st)) + '   (adds to the Visual Studio found, removes nothing)'))
        return $p
    }
    if ($script:HasWinget -and (Get-Prop $t 'winget')) {
        $p.Kind = 'winget'
        $p.Display = @('winget ' + (Join-Args (Get-WingetArgs $t)))
    } elseif (Get-Prop $t 'fallback') {
        $p.Kind = 'download'
        $al = Get-InstallerArgs $t (Get-Prop $t.fallback 'args'); if ($t.id -eq 'vs_buildtools') { $al = Get-VsArgs $t }
        $h = 'Authenticode signer "' + $t.fallback.signer + '"'; if ($t.fallback.sha256) { $h = 'SHA256 ' + $t.fallback.sha256 + ' + ' + $h }
        $p.Display = @(('download ' + $t.fallback.url), "check $h", "run: $al")
    } else {
        $p.Kind = 'manual'; $p.Display = @('no winget and no direct download: install it by hand from ' + $t.page + ', then run this script again')
    }
    return $p
}

# ---------- where to install, and is there room ----------
function Get-DriveNeeds($plans) {
    # MB per drive root: tools on their drives, the remainder on the system drive, plus the build itself on the repository drive (Builder)
    $n = @{}
    $sys = [IO.Path]::GetPathRoot($env:SystemRoot)
    foreach ($p in $plans) {
        $n[$p.TargetDrive] = [double]$n[$p.TargetDrive] + $p.TargetMB
        $n[$sys] = [double]$n[$sys] + $p.SysMB
    }
    if ($script:TargetDrive) { $n[$script:TargetDrive] = [double]$n[$script:TargetDrive] + 1024 * [double]$Cfg.disk_gb.$Mode.target }
    return $n
}
function Select-InstallRoot($plans) {
    $movable = @($plans | Where-Object { $_.Kind -in 'winget', 'download' -and (Get-Prop $_.Tool 'location') })
    if (-not $movable) { return }
    $sys = [IO.Path]::GetPathRoot($env:SystemRoot)
    $drives = Get-FixedDrives
    $mv = ($movable | ForEach-Object { [double]$_.Tool.install_mb } | Measure-Object -Sum).Sum
    Out-Step 'Where to install the missing tools'
    Out-Line ('  The tools that can be moved need about {0:N1} GB; about {1:N1} GB stays on {2} in any case.' -f ($mv / 1024), ((($plans | ForEach-Object { $_.SysMB }) | Measure-Object -Sum).Sum / 1024), $sys.TrimEnd('\'))
    foreach ($p in $movable) { if ($p.Tool.location.note) { Out-Line ('    ' + $p.Tool.id + ': ' + $p.Tool.location.note) 'Gray' } }
    Out-Line '  Free space per fixed drive (need = tools + 20 % margin, plus the build on the repository drive):'
    $best = $null; $bestScore = -1
    foreach ($d in $drives) {
        $need = $mv + [double]((($plans | ForEach-Object { $_.SysMB }) | Measure-Object -Sum).Sum) * [int]($d.Root -eq $sys)
        if ($script:TargetDrive -eq $d.Root) { $need += 1024 * [double]$Cfg.disk_gb.$Mode.target }
        $ok = ($d.FreeGB * 1024) -ge $need * 1.2
        $tag = 'too little'; if ($ok) { $tag = 'enough' }
        Out-Line ('    {0}  {1,8:N1} GB free   needs about {2,6:N1} GB here -> {3}' -f $d.Root.TrimEnd('\'), $d.FreeGB, ($need / 1024), $tag)
        $score = 0; if ($ok) { $score = 1 + [int]($script:TargetDrive -eq $d.Root) * 2 + [int]($d.Root -ne $sys) }
        if ($score -gt $bestScore -or ($score -eq $bestScore -and $best -and $d.FreeGB -gt $best.FreeGB)) { $best = $d; $bestScore = $score }
    }
    $suggest = 'default'
    if ($best -and $best.Root -ne $sys -and $bestScore -gt 0) { $suggest = Join-Path $best.Root 'Tools' }
    $root = $InstallRoot
    if (-not $root) {
        if ($Yes -or $DryRun -or $CheckOnly) { $root = $suggest; Out-Line "  Suggested install root: $suggest (-InstallRoot PATH to choose another)" }
        else {
            try { $root = ([string](Read-Host "Install root for the missing tools ('default' = their own folders on $($sys.TrimEnd('\'))) [$suggest]")).Trim('"', ' ') } catch { $root = '' }
            if (-not $root) { $root = $suggest }
        }
    }
    if ($root -eq 'default') { $script:Root = ''; Out-Line '  Install root: each tool''s default folder' } else {
        if ($root -match '[^\x20-\x7E]') { Add-Result FAIL 'Install root' "$root has accented characters"; return }
        if (-not [IO.Path]::IsPathRooted($root)) { Add-Result FAIL 'Install root' "$root is not a full path (e.g. D:\Tools)"; return }
        $script:Root = $root.TrimEnd('\'); Out-Line "  Install root: $script:Root" 'Cyan'
    }
    $script:Found['install_root'] = $script:Root
}
function Test-PlanSpace($plans) {
    $n = Get-DriveNeeds $plans
    $free = @{}; foreach ($d in (Get-FixedDrives)) { $free[$d.Root] = $d.FreeGB }
    foreach ($k in ($n.Keys | Sort-Object)) {
        $f = $free[$k]; if ($null -eq $f) { Add-Result FAIL "Disk $($k.TrimEnd('\'))" "$k is not a fixed drive of this PC"; continue }
        Add-DiskResult ('Disk ' + $k.TrimEnd('\') + ' (plan)') $f ($n[$k] / 1024) ('{0} {1} GB free, about {2:N1} GB needed by the build and the tools there' -f $k.TrimEnd('\'), $f, ($n[$k] / 1024)) ' - choose another -InstallRoot or free some space'
    }
}
function Save-Found {
    $f = Join-Path $Here 'found_tools.json'
    $o = [ordered]@{ written = (Get-Date).ToString('s'); note = 'written by tools/setup/setup.ps1 for this PC (not in git); read by tools/build/toolchain.py and tools/setup/build_game.ps1' }
    foreach ($k in $script:Found.Keys) { $o[$k] = $script:Found[$k] }
    [IO.File]::WriteAllText($f, ($o | ConvertTo-Json), (New-Object Text.UTF8Encoding($false)))
    Out-Line "  Found tools written to $f" 'Gray'
    foreach ($k in $script:Found.Keys) { Out-Line ('    {0,-12} {1}' -f $k, $script:Found[$k]) 'Gray' }
}

# ---------- install ----------
function Invoke-Installer([string]$file, [string]$argline, [bool]$admin, [string]$label) {
    $sp = @{ FilePath = $file; ArgumentList = $argline; PassThru = $true }
    if ($admin -and -not (Test-Admin)) { $sp.Verb = 'RunAs'; Out-Line '  Windows will ask for permission (UAC) for this step.' 'Yellow' }
    return (Wait-Proc (Start-Process @sp) $label)   # window-ok: the player's own installer, run by the player
}
function Invoke-Plan($p) {
    $t = $p.Tool
    switch ($p.Kind) {
        'pip' {
            $req = Join-Path $Here $t.requirements
            $null = Invoke-Native $script:Py.Exe ($script:Py.Pre + @('-m', 'ensurepip', '--user'))
            $al = Join-Args ($script:Py.Pre + @('-m', 'pip', 'install', '--user', '--disable-pip-version-check', '-r', $req))
            return (Wait-Proc (Start-Process $script:Py.Exe -ArgumentList $al -NoNewWindow -PassThru) 'pip install')
        }
        'vs_modify' {
            $st = Get-ToolState $t
            return (Invoke-Installer $script:VsSetup (Join-Args (Get-VsModifyArgs $st)) $true 'Visual Studio Installer (its window shows the progress)')
        }
        'winget' {
            # winget prints its own progress bar in this window; the elapsed time is printed every 10 s as well
            $label = 'winget ' + $t.winget.id; if ($t.id -eq 'vs_buildtools') { $label += ' (the Visual Studio Installer window shows the progress)' }
            $code = Wait-Proc (Start-Process 'winget' -ArgumentList (Join-Args (Get-WingetArgs $t)) -NoNewWindow -PassThru) $label
            if ($code -eq -1978335189 -or $code -eq -1978335135) { $code = 0 }   # already installed / no newer version: checked again anyway
            return $code
        }
        'download' {
            $dir = Join-Path $env:TEMP ('BSP64_setup_' + [guid]::NewGuid().ToString('N')); New-Item -ItemType Directory $dir | Out-Null
            $file = Join-Path $dir ([IO.Path]::GetFileName(([uri]$t.fallback.url).AbsolutePath))
            Out-Line "  downloading $($t.fallback.url)"
            [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
            $sw = [Diagnostics.Stopwatch]::StartNew()
            Invoke-WebRequest -Uri $t.fallback.url -OutFile $file -UseBasicParsing   # shows its own progress bar
            Out-Line ('  downloaded {0:N1} MB in {1}' -f ((Get-Item $file).Length / 1MB), (Format-Time $sw.Elapsed.TotalSeconds))
            if ($t.fallback.sha256) {
                $h = (Get-FileHash $file -Algorithm SHA256).Hash
                if ($h -ne $t.fallback.sha256.ToUpper()) { Out-Line "  SHA256 mismatch: $h" 'Red'; return 1 }
                Out-Line '  SHA256 OK'
            }
            $sig = Get-AuthenticodeSignature $file
            if ($sig.Status -ne 'Valid' -or $sig.SignerCertificate.Subject -notmatch [regex]::Escape($t.fallback.signer)) { Out-Line ('  signature not valid or not from ' + $t.fallback.signer + ': ' + $sig.Status) 'Red'; return 1 }
            Out-Line ('  signature OK: ' + $sig.SignerCertificate.Subject)
            $al = Get-InstallerArgs $t (Get-Prop $t.fallback 'args'); if ($t.id -eq 'vs_buildtools') { $al = Get-VsArgs $t }
            return (Invoke-Installer $file $al ([bool]$t.needs_admin) ([IO.Path]::GetFileName($file)))
        }
        default { Out-Line ('  ' + $p.Display[0]) 'Red'; return 1 }
    }
}

# ---------- self-test and build, with their output in the logs ----------
function Invoke-Logged([string]$exe, [string[]]$a) {
    # runs a program; every line of stdout and stderr goes to the screen and to the setup log; returns the exit code
    $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    try { & $exe @a 2>&1 | ForEach-Object { Out-Line ("$_") }; $code = $LASTEXITCODE }
    catch { Out-Line ('  could not start ' + $exe + ': ' + $_.Exception.Message) 'Red'; $code = -1 }
    finally { $ErrorActionPreference = $old }
    return $code
}
function Invoke-SelfTest {
    Out-Step 'Self-test of the build tools (seconds)'
    if (-not $script:Py) { $null = Get-ToolState ($Cfg.tools | Where-Object { $_.id -eq 'python' }) }
    if (-not $script:Py) { Out-Line '  no Python 3.12+ found: run setup.cmd (Builder) first' 'Red'; return 1 }
    if ($script:Found.Count) { Save-Found }   # the self-test reads what was found, like the build
    $env:PYTHONUNBUFFERED = '1'; $env:PYTHONUTF8 = '0'
    $code = Invoke-Logged $script:Py.Exe ($script:Py.Pre + @('-B', (Join-Path $Here 'selftest.py')))
    if ($code -ne 0) { Out-Line ('  The self-test failed: the build would fail the same way. Send ' + $LogFile + ' and the newest out\logs\selftest_*.log') 'Red' }
    return $code
}

# =================== main ===================
$flags = @(); foreach ($n in 'CheckOnly', 'DryRun', 'Yes', 'IncludeOptional', 'NoBuild', 'SkipBuild') { if ((Get-Variable $n).Value) { $flags += "-$n" } }
Out-Line ('BSP64 setup, mode {0} {1}' -f $Mode, ($flags -join ' ')) 'Cyan'
Out-Line ('  started {0}, log {1}' -f $Started.ToString('yyyy-MM-dd HH:mm:ss'), $LogFile)
if ($Mode -eq 'Builder' -and -not $IsRepo) { Out-Line '  ERROR: -Mode Builder must be run from tools\setup inside the source repository (tools\build\player.py not found two folders up).' 'Red'; exit 1 }

$tools = @($Cfg.tools | Where-Object { $_.modes -contains $Mode })
$script:Steps = 10 + $tools.Count + 1 + 1   # machine, tools, winget, disk
if ($Mode -eq 'Builder') { $script:Steps += 3 } else { $script:Steps += 2 }

if ($SelfTest) {
    if (-not $IsRepo) { Out-Line '  -SelfTest needs the source repository (tools\build\player.py two folders up).' 'Red'; exit 1 }
    foreach ($t in @($Cfg.tools | Where-Object { $_.id -in 'vs_buildtools', 'python', 'git' })) { $null = Get-ToolState $t }
    $code = Invoke-SelfTest
    Out-Line ('  Log: ' + $LogFile)
    exit $code
}

Out-Step '1. Checking this PC'
Test-Machine
if ($Mode -eq 'Builder') { Test-Repo; Test-Assets } else { Test-GameData; Set-BootIni (-not ($CheckOnly -or $DryRun)) }

Out-Step '2. Tools (tools.json)'
Start-Check 'winget'
$script:HasWinget = Test-Winget
if ($script:HasWinget) { Add-Result INFO 'winget' 'available' } else { Add-Result INFO 'winget' 'not available - official downloads are used instead (signature checked)' }
$plans = @(); $states = @{}
foreach ($t in $tools) {
    Start-Check $t.name
    $st = Get-ToolState $t; $states[$t.id] = $st
    $want = $t.required -or $IncludeOptional
    if ($st.Ok) { Add-Result PASS $t.id ('already present, skip (' + $st.Detail + ')') }
    elseif (-not $want) {
        Add-Result INFO $t.id ($st.Detail + ' - optional, not installed (-IncludeOptional installs it)')
        Out-Line ('        ' + $t.used_for) 'Gray'
    } else {
        if ($t.check.type -eq 'vs_buildtools' -and $st.Instance) {
            Add-Result WARN $t.id ('present, components missing, will add them (' + $st.Detail + ')')
            foreach ($c in $t.components) { if ($st.Missing -contains $c) { Out-Line "          $c : missing, will install" 'Yellow' } else { Out-Line "          $c : already present, skip" 'Green' } }
        } else {
            Add-Result WARN $t.id ('missing, will install (' + $st.Detail + ')')
            if ($t.check.type -eq 'vs_buildtools') { foreach ($c in $t.components) { Out-Line "          $c : missing, will install" 'Yellow' } }
        }
        $plans += New-Plan $t $st
    }
}
Test-Disk
if ($plans -and -not $script:Online) { Add-Result FAIL 'Internet' 'needed to download the missing tools' }
if ($plans) {
    Select-InstallRoot $plans
    $plans = @($plans | ForEach-Object { New-Plan $_.Tool $states[$_.Tool.id] })   # again, with the chosen folders
    Test-PlanSpace $plans
}

Show-Results 'Check results'
$fails = @($script:Results | Where-Object { $_.Status -eq 'FAIL' })

if ($plans) {
    Out-Step '3. Plan: what would be downloaded and installed'
    Out-Line ('  {0,-16} {1,-46} {2,9} {3,10} {4,10} {5,6}  {6}' -f 'tool', 'where', 'download', 'on target', 'on system', 'time', 'admin')
    $sumMB = 0; $sumMin = 0
    foreach ($p in $plans) {
        $adm = 'no'; if ($p.Admin) { $adm = 'UAC' }
        $w = $p.Where; if ($w.Length -gt 46) { $w = '...' + $w.Substring($w.Length - 43) }
        Out-Line ('  {0,-16} {1,-46} {2,6:N0} MB {3,7:N0} MB {4,7:N0} MB {5,3} min  {6}' -f $p.Tool.id, $w, $p.DownloadMB, $p.TargetMB, $p.SysMB, $p.Minutes, $adm)
        $sumMB += $p.DownloadMB; $sumMin += $p.Minutes
    }
    Out-Line '  Commands:'
    foreach ($p in $plans) { foreach ($d in $p.Display) { Out-Line ('    ' + $p.Tool.id + ': ' + $d) 'Gray' } }
    $size = '{0:N0} MB' -f $sumMB; if ($sumMB -ge 1024) { $size = '{0:N1} GB' -f ($sumMB / 1024) }
    Out-Line ('  TOTAL: about {0} to download, about {1} minutes (depends on the line and the disk)' -f $size, $sumMin) 'Cyan'
} else { Out-Line ''; Out-Line '  Nothing to install: every needed tool is already present.' 'Green' }

function Show-Next {
    Out-Step 'Next step'
    if ($Mode -eq 'Builder') {
        Out-Line '  Build and set up out\game (an hour or more the first time):'
        Out-Line '    powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1'
        Out-Line '  Then play: out\game\Battlestations Pacific x64.exe'
    } else {
        if ($script:PackageDir -and $script:GameDataOk) {
            Out-Line ('  Double-click "' + (Join-Path $script:PackageDir 'Battlestations Pacific x64.exe') + '"')
        } else {
            Out-Line '  1. Unpack the BSP64 package into a folder with a plain path, e.g. C:\Games\BSP64'
            Out-Line '  2. Run this again with -Target <that folder> -GameDir <installed game folder> (or set game= in its boot.ini with Notepad)'
            Out-Line '  3. Double-click "Battlestations Pacific x64.exe"'
        }
    }
    Out-Line ('  Log: ' + $LogFile)
}

if ($CheckOnly -or $DryRun) {
    if ($DryRun -and $Mode -eq 'Builder' -and -not $NoBuild) { Out-Line ''; Out-Line '  After the tools it would offer to build: tools\setup\build_game.ps1 (an hour or more the first time).' 'Gray' }
    Out-Line ''
    if ($fails) { Out-Line ('  {0} FAIL item(s) above must be fixed first.' -f $fails.Count) 'Red' }
    $what = '-CheckOnly'; if ($DryRun) { $what = '-DryRun' }
    Out-Line "  ${what}: nothing was changed." 'Cyan'
    Show-Next
    if ($fails -or ($CheckOnly -and $plans)) { exit 1 } else { exit 0 }
}

if ($fails) { Out-Line ''; Out-Line ('  STOP: {0} FAIL item(s) above. Fix them and run again. Nothing was installed.' -f $fails.Count) 'Red'; exit 1 }

if ($plans) {
    if (-not (Ask 'Install the tools listed above? This accepts their licence agreements.')) { Out-Line '  Cancelled, nothing was installed.' 'Yellow'; exit 2 }
    Out-Step '4. Installing (stops at the first failure)'
    $k = 0
    foreach ($p in $plans) {
        $k++
        Out-Line ('  [{0}/{1}] {2}' -f $k, $plans.Count, $p.Tool.name) 'Cyan'
        Write-Progress -Id 1 -Activity 'BSP64 setup: installing' -Status $p.Tool.name -PercentComplete (100 * ($k - 1) / $plans.Count)
        if ($p.Tool.id -eq 'python_packages') { $null = Get-ToolState ($tools | Where-Object { $_.id -eq 'python' }) }
        if ($p.Tool.id -eq 'python_packages' -and -not $script:Py) { Out-Line '  STOP: Python 3.12+ is still not found, cannot install its packages. Open a new window and run this script again.' 'Red'; exit 1 }
        $code = 1
        try { $code = Invoke-Plan $p } catch { Out-Line ('  error: ' + $_.Exception.Message) 'Red' }
        Update-SessionPath
        $st = Get-ToolState $p.Tool
        if (-not $st.Ok) {
            Out-Line ('  STOP: {0} is still not ready after the install (exit code {1}; {2}).' -f $p.Tool.name, $code, $st.Detail) 'Red'
            if ($code -eq 3010 -or $code -eq 1641) { Out-Line '  The installer asked for a restart: restart Windows and run this script again.' 'Yellow' }
            Out-Line ('  Or install it by hand from {0} and run this script again. Log: {1}' -f $p.Tool.page, $LogFile) 'Red'
            exit 1
        }
        Out-Line ('  OK: ' + $st.Detail) 'Green'
        if ($code -eq 3010 -or $code -eq 1641) { Out-Line '  (the installer recommends a restart of Windows)' 'Yellow' }
    }
    $script:Results.Clear()
    Out-Step '5. Checking the tools again'
    foreach ($t in $tools) {
        $st = Get-ToolState $t
        if ($st.Ok) { Add-Result PASS $t.id $st.Detail } elseif (-not ($t.required -or $IncludeOptional)) { Add-Result INFO $t.id ($st.Detail + ' (optional)') } else { Add-Result FAIL $t.id $st.Detail }
    }
    Show-Results 'Final check'
    if (@($script:Results | Where-Object { $_.Status -eq 'FAIL' })) { Out-Line '  Some tools are still not ready (see FAIL).' 'Red'; exit 1 }
}

if ($Mode -eq 'Builder') { Save-Found }
if ($Mode -eq 'Builder' -and -not $NoBuild) {
    if (Ask 'Build the game now and set up out\game (an hour or more the first time)?') {
        if ((Invoke-SelfTest) -ne 0) { Out-Line '  STOP: the build tools do not work (see the self-test above); nothing was built.' 'Red'; exit 1 }
        $buildLog = Join-Path $RepoRoot ('out\logs\build_' + (Get-Date -Format 'yyyyMMdd_HHmmss') + '.log')
        Out-Step 'Build (build_game.ps1; its output also goes to the build log)'
        $ba = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', (Join-Path $Here 'build_game.ps1'), '-LogFile', $buildLog)
        if ($SkipBuild) { $ba += '-SkipBuild' }; if ($Jobs -gt 0) { $ba += @('-Jobs', "$Jobs") }
        $ps = (Get-Process -Id $PID).Path   # the same PowerShell (5.1 or 7) as this script
        $sw = [Diagnostics.Stopwatch]::StartNew()
        $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
        try { & $ps @ba 2>&1 | ForEach-Object { Write-Host ("$_") }; $code = $LASTEXITCODE } finally { $ErrorActionPreference = $old }
        Add-Content -Path $LogFile -Value ('---- build log ' + $buildLog + ' ----') -Encoding UTF8
        if (Test-Path -LiteralPath $buildLog) { Get-Content -LiteralPath $buildLog | Add-Content -Path $LogFile -Encoding UTF8 }
        Out-Line ('  build_game.ps1 finished with exit code {0} after {1}.' -f $code, (Format-Time $sw.Elapsed.TotalSeconds))
        if ($code -ne 0 -and (Test-Path -LiteralPath $buildLog)) {
            Out-Line '---- last 30 lines of the build log ----' 'Yellow'
            Get-Content -LiteralPath $buildLog -Tail 30 | ForEach-Object { Out-Line ('  ' + $_) }
            Out-Line '----' 'Yellow'
        }
        Out-Line ('  Build log: ' + $buildLog) 'Cyan'
        Out-Line ('  Setup log (has the build log too): ' + $LogFile) 'Cyan'
        if ($code -ne 0) { Out-Line '  Send both files (or the setup log alone) when asking for help.' 'Yellow' }
        exit $code
    }
}
Show-Next
Out-Line ''; Out-Line 'DONE.' 'Green'
exit 0
