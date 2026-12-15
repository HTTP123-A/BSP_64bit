# setup.ps1 - one-click setup of a Windows 10/11 x64 PC for the Battlestations Pacific 64-bit port.
#   -Mode Player    only what is needed to PLAY a built package (Direct3D 11 check; nothing else has to be installed)
#   -Mode Builder   everything to BUILD from source (Visual Studio 2022 Build Tools + Windows SDK, Python 3.12 + capstone, Git), then offers to build
#                   (default when run inside the source repository)
#   -CheckOnly      only check and report, change nothing
#   -DryRun         print what would be downloaded and installed (commands, sizes, time), change nothing
#   -Yes            no questions (accepts the licence/package agreements of the listed tools for you)
#   -IncludeOptional   also install tools marked optional in tools.json (e.g. the VC++ runtime, which this build does not need)
#   -GameDir PATH   Player: the installed game folder (movies, sound, models); also -GameData. Without it: common install folders
#                   (Steam libraries, retail) are searched, else it asks. Builder: not used, assets\ of the repository is checked
#   -Target PATH    Player: the folder of the unpacked package (holds boot.ini and "Battlestations Pacific x64.exe"); without it the
#                   current folder is used when it is a package, else it asks. Its boot.ini gets game=<game folder> (backup boot.ini.bak_<time>)
#   -NoBuild        Builder: stop after the tools, do not offer to build.   -SkipBuild / -Jobs N: passed on to build_game.ps1
# Double-click: tools\setup\setup.cmd. The list of tools, versions, sizes and sources is tools.json (the one list; docs must match it).
# Safety: never uninstalls or downgrades, never changes antivirus or security settings, never writes into the game data, can be run again.
# Admin rights are asked (UAC) only by the installers that need them. Log: %LOCALAPPDATA%\BSP64\setup_<time>.log
# Plain ASCII on purpose: Windows PowerShell 5.1 reads scripts without BOM in the ANSI code page.
[CmdletBinding()]
param(
    [ValidateSet('', 'Player', 'Builder')][string]$Mode = '',
    [switch]$CheckOnly, [switch]$DryRun, [switch]$Yes, [switch]$IncludeOptional,
    [Alias('GameDir')][string]$GameData = '', [string]$Target = '',
    [switch]$NoBuild, [switch]$SkipBuild, [int]$Jobs = 0
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version 2
$Here = $PSScriptRoot
$RepoRoot = (Resolve-Path (Join-Path $Here '..\..')).Path.TrimEnd('\')
$IsRepo = Test-Path (Join-Path $RepoRoot 'build.py')
if (-not $Mode) { if ($IsRepo) { $Mode = 'Builder' } else { $Mode = 'Player' } }
$Cfg = Get-Content (Join-Path $Here 'tools.json') -Raw | ConvertFrom-Json
$Started = Get-Date
$script:Py = $null; $script:GameDataPath = $null; $script:GameDataOk = $false; $script:PackageDir = $null; $script:Online = $false; $script:NativeExit = 0; $script:HasWinget = $false

# ---------- output and log ----------
$LogDir = Join-Path $env:LOCALAPPDATA 'BSP64'
New-Item -ItemType Directory -Force $LogDir | Out-Null
$LogFile = Join-Path $LogDir ('setup_' + $Started.ToString('yyyyMMdd_HHmmss') + '.log')
function Out-Line([string]$t = '', [string]$c = '') {
    if ($c) { Write-Host $t -ForegroundColor $c } else { Write-Host $t }
    Add-Content -Path $LogFile -Value $t -Encoding UTF8
}
function Out-Step([string]$t) { Out-Line ''; Out-Line ('== ' + $t) 'Cyan' }
$script:Results = New-Object System.Collections.ArrayList
function Add-Result([string]$status, [string]$item, [string]$detail) {
    [void]$script:Results.Add([pscustomobject]@{ Status = $status; Item = $item; Detail = $detail })
}
function Show-Results([string]$title) {
    Out-Step $title
    $colors = @{ PASS = 'Green'; WARN = 'Yellow'; FAIL = 'Red'; INFO = 'Gray' }
    foreach ($r in $script:Results) { Out-Line ('  {0,-5} {1,-20} {2}' -f $r.Status, $r.Item, $r.Detail) $colors[$r.Status] }
}
function Ask([string]$q) {
    if ($Yes) { Out-Line ($q + ' [y/N] y (-Yes)'); return $true }
    try { $a = Read-Host ($q + ' [y/N]') } catch { Out-Line '  (no console to ask: taken as No)'; return $false }
    Add-Content -Path $LogFile -Value ($q + ' -> ' + $a) -Encoding UTF8
    return ($a -match '^\s*(y|yes)\s*$')
}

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
        if (-not ('BspD3D11Probe' -as [type])) { Add-Type -TypeDefinition $src -Language CSharp }
        $fl = [BspD3D11Probe]::Level()
        if ($fl -lt 0) { return [pscustomobject]@{ Ok = $false; Text = ('no hardware Direct3D 11 device (0x{0:X8})' -f $fl) } }
        return [pscustomobject]@{ Ok = ($fl -ge 0xb000); Text = ('{0}_{1}' -f ($fl -shr 12), (($fl -shr 8) -band 0xF)) }
    } catch {
        # fallback: dxdiag text report
        $f = Join-Path $env:TEMP ('bsp64_dxdiag_' + [guid]::NewGuid().ToString('N') + '.txt')
        try {
            $p = Start-Process dxdiag -ArgumentList '/whql:off', '/t', $f -PassThru -WindowStyle Hidden
            if (-not $p.WaitForExit(120000)) { try { $p.Kill() } catch {} }
            $line = Select-String -Path $f -Pattern 'Feature Levels:\s*(.+)$' | Select-Object -First 1
            if ($line) {
                $best = $line.Matches[0].Groups[1].Value.Split(',')[0].Trim()
                return [pscustomobject]@{ Ok = ($best -match '^(1[1-9])_'); Text = $best + ' (dxdiag)' }
            }
        } catch {} finally { Remove-Item $f -ErrorAction SilentlyContinue }
        return [pscustomobject]@{ Ok = $false; Text = 'could not be read (no Direct3D 11 probe, no dxdiag result)' }
    }
}

# ---------- 1. machine checks ----------
function Test-Machine {
    $os = Get-CimInstance Win32_OperatingSystem
    $build = [int]$os.BuildNumber
    $bits = '32-bit'; if ([Environment]::Is64BitOperatingSystem) { $bits = '64-bit' }
    $osText = '{0} (build {1}), {2}' -f $os.Caption, $build, $bits
    if (-not [Environment]::Is64BitOperatingSystem -or [version]$os.Version -lt [version]'10.0') { Add-Result FAIL 'Windows' ($osText + ' - Windows 10/11 64-bit needed') }
    elseif ($build -lt 19041) { Add-Result WARN 'Windows' ($osText + ' - older than Windows 10 2004, not tested') }
    else { Add-Result PASS 'Windows' $osText }

    $psv = $PSVersionTable.PSVersion
    if ($psv -ge [version]'5.1') { Add-Result PASS 'PowerShell' ("$psv " + $PSVersionTable.PSEdition) } else { Add-Result FAIL 'PowerShell' "$psv - 5.1 or newer needed" }

    if (Test-Admin) { Add-Result INFO 'Admin rights' 'yes' } else { Add-Result INFO 'Admin rights' 'no - installers that need them will ask (UAC)' }

    $ram = [math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB, 1)
    if ($Mode -eq 'Builder') {
        if ($ram -ge 15) { Add-Result PASS 'RAM' "$ram GB" } elseif ($ram -ge 7) { Add-Result WARN 'RAM' "$ram GB - set ""jobs"": 2 in local.json" } else { Add-Result FAIL 'RAM' "$ram GB - 8 GB or more needed to build" }
    } else {
        if ($ram -ge 7) { Add-Result PASS 'RAM' "$ram GB" } elseif ($ram -ge 4) { Add-Result WARN 'RAM' "$ram GB - 8 GB recommended" } else { Add-Result FAIL 'RAM' "$ram GB - too little" }
    }

    $cpu = @(Get-CimInstance Win32_Processor)
    $cores = ($cpu | Measure-Object NumberOfCores -Sum).Sum; $threads = ($cpu | Measure-Object NumberOfLogicalProcessors -Sum).Sum
    $cpuText = '{0} cores / {1} threads ({2})' -f $cores, $threads, ($cpu[0].Name -replace '\s+', ' ').Trim()
    $minCores = 2; if ($Mode -eq 'Builder') { $minCores = 4 }
    if ($cores -ge $minCores) { Add-Result PASS 'CPU' $cpuText } else { Add-Result WARN 'CPU' ($cpuText + ' - slow') }

    $all = @(Get-CimInstance Win32_VideoController)
    $gpus = @($all | Where-Object { $_.Name -and $_.Name -notmatch 'Remote|Basic Display|Virtual|Parsec|Indirect' })
    if (-not $gpus) { $gpus = $all }
    foreach ($g in $gpus) {
        $dt = 'unknown'; $age = $null
        if ($g.DriverDate) { $dt = ([datetime]$g.DriverDate).ToString('yyyy-MM-dd'); $age = [int]((Get-Date) - [datetime]$g.DriverDate).TotalDays }
        $t = '{0}, driver {1} ({2})' -f $g.Name, $g.DriverVersion, $dt
        if ($null -ne $age -and $age -gt 3 * 365) { Add-Result WARN 'GPU / driver' ($t + ' - driver older than 3 years, update it') } else { Add-Result PASS 'GPU / driver' $t }
    }
    $d3d = Get-D3D11Level
    if ($d3d.Ok) { Add-Result PASS 'Direct3D 11' ('feature level ' + $d3d.Text) } else { Add-Result FAIL 'Direct3D 11' ($d3d.Text + ' - 11_0 needed; update the graphics driver') }

    try {
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
        $rq = [Net.WebRequest]::Create('https://aka.ms/'); $rq.Method = 'HEAD'; $rq.Timeout = 8000; $rq.AllowAutoRedirect = $false
        $rs = $rq.GetResponse(); $rs.Close(); $script:Online = $true
    } catch [Net.WebException] {
        if ($_.Exception.Response) { $script:Online = $true }
    } catch {}
    if ($script:Online) { Add-Result PASS 'Internet' 'reachable' } else { Add-Result WARN 'Internet' 'not reachable - needed only to download missing tools' }

    $lp = $null; try { $lp = (Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Control\FileSystem' -Name LongPathsEnabled -ErrorAction Stop).LongPathsEnabled } catch {}
    if ($lp -eq 1) { Add-Result PASS 'Long paths' 'enabled' }
    else { Add-Result WARN 'Long paths' 'off - keep the folders short (e.g. C:\BSP\BSP_Source); this script does not change it' }

    if ($Mode -eq 'Builder') { Add-Result INFO 'Antivirus (advice)' 'a build writes very many files; you may add an exclusion for <repository>\out yourself. Not changed here.' }
    else { Add-Result INFO 'Antivirus (advice)' 'if bin\boot.exe is blocked, allow it in your antivirus. Not changed here.' }
}

# ---------- disk ----------
function Test-Disk([double]$needSystemExtra) {
    $need = [double]$Cfg.disk_gb.$Mode.target
    $where = $RepoRoot
    if ($Mode -eq 'Player') { if ($Target) { $where = $Target } else { $where = $Here } }
    $d = Get-FreeGB $where
    if (-not $d) { Add-Result WARN 'Disk' "cannot read the drive of $where"; return }
    $txt = '{0} {1} GB free, about {2} GB needed' -f $d.Root, $d.FreeGB, $need
    if ($d.FreeGB -lt $need) { Add-Result FAIL 'Disk (target)' ($txt + ' - ' + $Cfg.disk_gb.$Mode.note) } else { Add-Result PASS 'Disk (target)' $txt }
    if ($Mode -eq 'Builder' -and $d.Fs -and $d.Fs -ne 'NTFS') { Add-Result FAIL 'File system' "$($d.Root) is $($d.Fs); NTFS is needed (hard links)" }
    if ($needSystemExtra -gt 0) {
        $s = Get-FreeGB $env:SystemDrive
        $want = $needSystemExtra
        $t = '{0} {1} GB free, about {2} GB more for Visual Studio Build Tools' -f $s.Root, $s.FreeGB, $needSystemExtra
        if ($s.Root -eq $d.Root) { $want += $need; $t += ' (same drive: about ' + $want + ' GB in total)' }
        if ($s.FreeGB -lt $want) { Add-Result FAIL 'Disk (system)' $t } else { Add-Result PASS 'Disk (system)' $t }
    }
}

# ---------- game data (only read) ----------
function Test-GameData {
    $gd = $Cfg.game_data.$Mode
    if ($Mode -eq 'Builder') {
        if ($RepoRoot -match '[^\x20-\x7E]') { Add-Result FAIL 'Repository path' "$RepoRoot has accented characters; move it to a plain path such as C:\BSP\BSP_Source" }
        else { Add-Result PASS 'Repository path' $RepoRoot }
        $a = Join-Path $RepoRoot 'assets'
        $miss = @()
        foreach ($f in $gd.files) { if (-not (Test-Path -LiteralPath (Join-Path $a $f) -PathType Leaf)) { $miss += "assets\$f" } }
        foreach ($f in $gd.dirs) { if (-not (Test-Path -LiteralPath (Join-Path $a $f) -PathType Container)) { $miss += "assets\$f\" } }
        if ($miss) { Add-Result FAIL 'Game data (assets\)' ('missing: ' + ($miss -join ', ') + ' - copy assets\ from a PC that has the game (not in git)'); return }
        $rows = 0; $lost = 0; $first = ''
        foreach ($l in [IO.File]::ReadLines((Join-Path $a 'layout.tsv'))) {
            if (-not $l -or $l[0] -eq '#') { continue }
            $rows++; $p = $l.Split("`t")[0]
            if (-not [IO.File]::Exists((Join-Path $a $p))) { $lost++; if (-not $first) { $first = $p } }
        }
        if ($lost) { Add-Result FAIL 'Game data (assets\)' ("{0} of {1} files missing, e.g. assets\{2} - copy assets\ again (robocopy /E copies only what is missing)" -f $lost, $rows, $first) }
        else { Add-Result PASS 'Game data (assets\)' ("all {0} files of layout.tsv present (only read)" -f $rows) }
        return
    }
    # Player: the installed original game folder
    $path = $GameData
    if (-not $path) {
        foreach ($p in (Get-GameCandidates $gd)) {
            if (@($gd.dirs | Where-Object { -not (Test-Path -LiteralPath (Join-Path $p $_) -PathType Container) }).Count -eq 0) { $path = $p; Out-Line "  game folder found: $p"; break }
        }
    }
    if (-not $path -and -not $Yes) {
        try { $path = ([string](Read-Host 'Folder of the installed game (the one with movies, sound, models); Enter to skip')).Trim('"', ' ') } catch { $path = '' }
    }
    if (-not $path) { Add-Result WARN 'Game data' 'not given (-GameData PATH). You need your own copy of the game; no game file is shipped.'; return }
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

# ---------- Player: game= in the package's boot.ini ----------
function Find-Package {
    $cands = @()
    if ($Target) { $cands += $Target } else { $cands += (Get-Location).Path }
    foreach ($d in $cands) {
        if ((Test-Path -LiteralPath (Join-Path $d 'boot.ini') -PathType Leaf) -and ((Test-Path -LiteralPath (Join-Path $d 'Battlestations Pacific x64.exe')) -or (Test-Path -LiteralPath (Join-Path $d 'bin\boot.exe')))) { return (Resolve-Path -LiteralPath $d).Path.TrimEnd('\') }
    }
    if ($Target) { Out-Line "  $Target is not a package folder (no boot.ini next to ""Battlestations Pacific x64.exe"")" 'Yellow'; return $null }
    if ($Yes) { return $null }
    try { $d = ([string](Read-Host 'Folder of the unpacked BSP64 package (with boot.ini); Enter to skip')).Trim('"', ' ') } catch { $d = '' }
    if ($d -and (Test-Path -LiteralPath (Join-Path $d 'boot.ini') -PathType Leaf)) { return (Resolve-Path -LiteralPath $d).Path.TrimEnd('\') }
    if ($d) { Out-Line "  $d has no boot.ini" 'Yellow' }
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
    $pkg = Find-Package
    if (-not $pkg) { Add-Result WARN 'boot.ini game=' 'no package folder given (-Target PATH): set game= in its boot.ini by hand'; return }
    $script:PackageDir = $pkg
    $ini = Join-Path $pkg 'boot.ini'
    $f = Read-TextKeep $ini
    $m = [regex]::Match($f.Text, '(?m)^[ \t]*game[ \t]*=([^\r\n]*)')
    $before = ''; if ($m.Success) { $before = $m.Groups[1].Value.Trim() }
    $shown = $before; if (-not $shown) { $shown = '(empty)' }
    Out-Line "  package: $pkg"
    Out-Line "  boot.ini game= now:   $shown"
    if (-not $script:GameDataOk) { Add-Result WARN 'boot.ini game=' "left as it is ($shown): no valid game folder (-GameDir PATH)"; return }
    $want = $script:GameDataPath
    if ($before.TrimEnd('\') -eq $want) { Out-Line "  boot.ini game= after: $want (already set, nothing written)" 'Green'; Add-Result PASS 'boot.ini game=' "$want (already set)"; return }
    Out-Line "  boot.ini game= after: $want" 'Yellow'
    if (-not $write) { Add-Result INFO 'boot.ini game=' "would set game=$want (was $shown); a backup boot.ini.bak_<time> would be made"; return }
    if (-not (Ask "Write game=$want into $($ini)?")) { Add-Result WARN 'boot.ini game=' "not changed ($shown)"; return }
    $line = 'game=' + $want
    if ($m.Success) { $new = $f.Text.Substring(0, $m.Index) + $line + $f.Text.Substring($m.Index + $m.Length) }
    else { $new = $line + $f.Nl + $f.Text }
    $bak = $ini + '.bak_' + (Get-Date -Format 'yyyyMMdd_HHmmss')
    Copy-Item -LiteralPath $ini -Destination $bak
    $bytes = $f.Enc.GetPreamble() + $f.Enc.GetBytes($new)
    [IO.File]::WriteAllBytes($ini, [byte[]]$bytes)
    Out-Line "  written; backup: $bak" 'Green'
    Add-Result PASS 'boot.ini game=' "$want (was $shown; backup $(Split-Path $bak -Leaf))"
}

# ---------- tool states ----------
$script:VsWhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$script:VsSetup = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\setup.exe'
function Find-Python {
    foreach ($c in @(@('py', '-3'), @('python'))) {
        $exe = $c[0]; $pre = @($c | Select-Object -Skip 1)
        $cmd = Get-Command $exe -ErrorAction SilentlyContinue | Select-Object -First 1
        if (-not $cmd -or $cmd.Source -match '\\WindowsApps\\') { continue }   # the Microsoft Store stub is not Python
        $o = Invoke-Native $exe ($pre + @('-c', 'import sys,struct;print(''%d.%d.%d %d'' % (sys.version_info[:3] + (struct.calcsize(''P'')*8,)))'))
        if ($o -and ("$o" -match '^(\d+\.\d+\.\d+) (\d+)')) { return [pscustomobject]@{ Exe = $exe; Pre = $pre; Version = [version]$Matches[1]; Bits = [int]$Matches[2] } }
    }
    return $null
}
function Get-ToolState($t) {
    $s = [pscustomobject]@{ Ok = $false; Detail = ''; Missing = @(); Partial = $false; Blocked = $false }
    switch ($t.check.type) {
        'vcredist' {
            foreach ($k in 'HKLM:\SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64', 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\VisualStudio\14.0\VC\Runtimes\x64') {
                try { $r = Get-ItemProperty $k -ErrorAction Stop; if ($r.Installed -eq 1) { $v = ConvertTo-Ver $r.Version; $s.Detail = "version $v"; $s.Ok = ($v -ge (ConvertTo-Ver $t.check.min_version)); break } } catch {}
            }
            if (-not $s.Detail) { $s.Detail = 'not installed' } elseif (-not $s.Ok) { $s.Detail += ' (older than ' + $t.check.min_version + ')' }
        }
        'vs_buildtools' {
            if (-not (Test-Path $script:VsWhere)) { $s.Detail = 'Visual Studio Installer not found'; $s.Missing = @($t.components); break }
            $json = (Invoke-Native $script:VsWhere @('-products', '*', '-all', '-format', 'json', '-include', 'packages', '-utf8')) -join "`n"
            $inst = @(); if ($json) { $inst = @($json | ConvertFrom-Json) }
            $bt = $inst | Where-Object { $_.installationPath -and ($_.installationPath.TrimEnd('\') -eq $t.install_path) } | Select-Object -First 1
            if (-not $bt) {
                $other = ($inst | ForEach-Object { $_.displayName }) -join ', '
                $s.Detail = 'not in ' + $t.install_path; if ($other) { $s.Detail += " (found: $other - not used by the build)" }
                $s.Missing = @($t.components); break
            }
            $v = ConvertTo-Ver $bt.installationVersion
            if ($v -lt (ConvertTo-Ver $t.check.min_version) -or $v -ge (ConvertTo-Ver $t.check.max_version)) { $s.Detail = "version $v is not 17.x"; $s.Blocked = $true; break }
            $ids = @($bt.packages | ForEach-Object { $_.id })
            foreach ($c in $t.components) {
                $have = $ids -contains $c
                if (-not $have -and $c -match 'Windows11SDK\.(\d+)$') {   # a newer Windows 11 SDK is fine too
                    $want = [int]$Matches[1]
                    $have = @($ids | Where-Object { $_ -match 'Windows11SDK\.(\d+)$' -and [int]$Matches[1] -ge $want }).Count -gt 0
                }
                if (-not $have) { $s.Missing += $c }
            }
            $vc32 = Join-Path $t.install_path 'VC\Auxiliary\Build\vcvars32.bat'
            $fxc = @(Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\bin\10.*\x64\fxc.exe" -ErrorAction SilentlyContinue | Where-Object { (ConvertTo-Ver $_.Directory.Parent.Name) -ge (ConvertTo-Ver $t.check.sdk_min) } | Sort-Object { ConvertTo-Ver $_.Directory.Parent.Name })
            $msvc = @(Get-ChildItem (Join-Path $t.install_path 'VC\Tools\MSVC') -Directory -ErrorAction SilentlyContinue | Sort-Object { ConvertTo-Ver $_.Name } | ForEach-Object { $_.Name })
            $mv = 'none'; if ($msvc) { $mv = $msvc[-1] }
            $sv = 'none'; if ($fxc) { $sv = $fxc[-1].Directory.Parent.Name }
            $s.Detail = 'version {0}, MSVC {1}, SDK {2}' -f $v, $mv, $sv
            if (-not (Test-Path $vc32) -and -not ($s.Missing -contains 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64')) { $s.Missing += 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64' }
            if (-not $fxc -and -not ($s.Missing -contains 'Microsoft.VisualStudio.Component.Windows11SDK.26100')) { $s.Missing += 'Microsoft.VisualStudio.Component.Windows11SDK.26100' }
            $s.Partial = ($s.Missing.Count -gt 0); $s.Ok = -not $s.Partial
        }
        'python' {
            $py = Find-Python; $script:Py = $null
            if (-not $py) { $s.Detail = 'not found (py launcher or python on PATH)'; break }
            $s.Detail = '{0} {1} {2}-bit' -f (($py.Exe + ' ' + ($py.Pre -join ' ')).Trim()), $py.Version, $py.Bits
            if ($py.Bits -ne 64) { $s.Detail += ' - 64-bit needed' } elseif ($py.Version -lt (ConvertTo-Ver $t.check.min_version)) { $s.Detail += ' - older than ' + $t.check.min_version }
            else { $s.Ok = $true; $script:Py = $py }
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
            if (-not (Get-Command $t.check.command -ErrorAction SilentlyContinue)) { $s.Detail = 'not found on PATH'; break }
            $o = (Invoke-Native $t.check.command @($t.check.args)) -join ' '
            $m = [regex]::Match($o, $t.check.regex)
            if (-not $m.Success) { $s.Detail = "unreadable version: $o"; break }
            $v = ConvertTo-Ver $m.Groups[1].Value; $s.Detail = "version $v"
            if ($v -ge (ConvertTo-Ver $t.check.min_version)) { $s.Ok = $true } else { $s.Detail += ' - older than ' + $t.check.min_version }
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
function Get-VsArgs($t) { return ('--wait --quiet --norestart --nocache --installPath "' + $t.install_path + '" --config "' + (Join-Path $Here $t.vsconfig) + '"') }
function Get-WingetArgs($t) {
    $a = @('install', '--id', $t.winget.id, '--exact', '--source', 'winget', '--scope', $t.winget.scope, '--silent', '--accept-package-agreements', '--accept-source-agreements', '--disable-interactivity')
    if ($t.id -eq 'vs_buildtools') { $a += @('--override', (Get-VsArgs $t)) }
    elseif (Get-Prop $t.winget 'override') { $a += @('--override', $t.winget.override) }
    return $a
}
function New-Plan($t, $st) {
    $p = [pscustomobject]@{ Tool = $t; Kind = ''; Display = @(); DownloadMB = [double]$t.download_mb; Minutes = [double]$t.minutes; Admin = [bool]$t.needs_admin }
    if ($t.id -eq 'python_packages') { $p.Kind = 'pip'; $p.Display = @('py -3 -m pip install --user --disable-pip-version-check -r tools\setup\requirements.txt'); return $p }
    if ($t.id -eq 'vs_buildtools' -and $st.Partial) {
        $p.Kind = 'vs_modify'
        $share = $st.Missing.Count / [math]::Max(1, @($t.components).Count)
        $p.DownloadMB = [math]::Round($t.download_mb * $share); $p.Minutes = [math]::Round($t.minutes * $share)
        $p.Display = @('"' + $script:VsSetup + '" modify --installPath "' + $t.install_path + '" ' + (($st.Missing | ForEach-Object { "--add $_" }) -join ' ') + ' --quiet --norestart   (adds only, removes nothing)')
        return $p
    }
    if ($script:HasWinget -and (Get-Prop $t 'winget')) {
        $p.Kind = 'winget'
        $p.Display = @('winget ' + ((Get-WingetArgs $t | ForEach-Object { if ($_ -match '\s') { "'" + $_ + "'" } else { $_ } }) -join ' '))
    } elseif (Get-Prop $t 'fallback') {
        $p.Kind = 'download'
        $al = Get-Prop $t.fallback 'args'; if ($t.id -eq 'vs_buildtools') { $al = Get-VsArgs $t }
        $h = 'Authenticode signer "' + $t.fallback.signer + '"'; if ($t.fallback.sha256) { $h = 'SHA256 ' + $t.fallback.sha256 + ' + ' + $h }
        $p.Display = @(('download ' + $t.fallback.url), "check $h", "run: $al")
    } else {
        $p.Kind = 'manual'; $p.Display = @('no winget and no direct download: install it by hand from ' + $t.page + ', then run this script again')
    }
    return $p
}

# ---------- install ----------
function Invoke-Installer([string]$file, [string]$argline, [bool]$admin) {
    $sp = @{ FilePath = $file; ArgumentList = $argline; Wait = $true; PassThru = $true }
    if ($admin -and -not (Test-Admin)) { $sp.Verb = 'RunAs'; Out-Line '  Windows will ask for permission (UAC) for this step.' 'Yellow' }
    $pr = Start-Process @sp
    return $pr.ExitCode
}
function Invoke-Plan($p) {
    $t = $p.Tool
    switch ($p.Kind) {
        'pip' {
            $req = Join-Path $Here $t.requirements
            $null = Invoke-Native $script:Py.Exe ($script:Py.Pre + @('-m', 'ensurepip', '--user'))
            $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
            & $script:Py.Exe @($script:Py.Pre + @('-m', 'pip', 'install', '--user', '--disable-pip-version-check', '-r', $req)) 2>&1 | ForEach-Object { Out-Line ('    ' + $_) }
            $code = $LASTEXITCODE; $ErrorActionPreference = $old
            return $code
        }
        'vs_modify' {
            $st = Get-ToolState $t
            $a = 'modify --installPath "' + $t.install_path + '" ' + (($st.Missing | ForEach-Object { "--add $_" }) -join ' ') + ' --quiet --norestart'
            return (Invoke-Installer $script:VsSetup $a $true)
        }
        'winget' {
            $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
            $wa = Get-WingetArgs $t
            & winget @wa 2>&1 | ForEach-Object { Out-Line ('    ' + $_) }
            $code = $LASTEXITCODE; $ErrorActionPreference = $old
            if ($code -eq -1978335189 -or $code -eq -1978335135) { $code = 0 }   # already installed / no newer version: checked again anyway
            return $code
        }
        'download' {
            $dir = Join-Path $env:TEMP ('BSP64_setup_' + [guid]::NewGuid().ToString('N')); New-Item -ItemType Directory $dir | Out-Null
            $file = Join-Path $dir ([IO.Path]::GetFileName(([uri]$t.fallback.url).AbsolutePath))
            Out-Line "  downloading $($t.fallback.url)"
            [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
            $pp = $ProgressPreference; $ProgressPreference = 'SilentlyContinue'
            try { Invoke-WebRequest -Uri $t.fallback.url -OutFile $file -UseBasicParsing } finally { $ProgressPreference = $pp }
            if ($t.fallback.sha256) {
                $h = (Get-FileHash $file -Algorithm SHA256).Hash
                if ($h -ne $t.fallback.sha256.ToUpper()) { Out-Line "  SHA256 mismatch: $h" 'Red'; return 1 }
                Out-Line '  SHA256 OK'
            }
            $sig = Get-AuthenticodeSignature $file
            if ($sig.Status -ne 'Valid' -or $sig.SignerCertificate.Subject -notmatch [regex]::Escape($t.fallback.signer)) { Out-Line ('  signature not valid or not from ' + $t.fallback.signer + ': ' + $sig.Status) 'Red'; return 1 }
            Out-Line ('  signature OK: ' + $sig.SignerCertificate.Subject)
            $al = Get-Prop $t.fallback 'args'; if ($t.id -eq 'vs_buildtools') { $al = Get-VsArgs $t }
            return (Invoke-Installer $file $al ([bool]$t.needs_admin))
        }
        default { Out-Line ('  ' + $p.Display[0]) 'Red'; return 1 }
    }
}

# =================== main ===================
$flags = @(); foreach ($n in 'CheckOnly', 'DryRun', 'Yes', 'IncludeOptional', 'NoBuild', 'SkipBuild') { if ((Get-Variable $n).Value) { $flags += "-$n" } }
Out-Line ('BSP64 setup, mode {0} {1}' -f $Mode, ($flags -join ' ')) 'Cyan'
Out-Line ('  started {0}, log {1}' -f $Started.ToString('yyyy-MM-dd HH:mm:ss'), $LogFile)
if ($Mode -eq 'Builder' -and -not $IsRepo) { Out-Line '  ERROR: -Mode Builder must be run from tools\setup inside the source repository (build.py not found two folders up).' 'Red'; exit 1 }

Out-Step '1. Checking this PC'
Test-Machine
Test-GameData

Out-Step '2. Tools (tools.json)'
$script:HasWinget = Test-Winget
$tools = @($Cfg.tools | Where-Object { $_.modes -contains $Mode })
$plans = @(); $states = @{}
foreach ($t in $tools) {
    $st = Get-ToolState $t; $states[$t.id] = $st
    $want = $t.required -or $IncludeOptional
    if ($st.Ok) {
        Out-Line ('  {0}: already present, skip ({1})' -f $t.name, $st.Detail) 'Green'
        Add-Result PASS $t.id $st.Detail
    } elseif ($st.Blocked) {
        Out-Line ('  {0}: {1} - left as it is (this script never up- or downgrades across versions)' -f $t.name, $st.Detail) 'Red'
        Add-Result FAIL $t.id $st.Detail
    } elseif (-not $want) {
        Out-Line ('  {0}: {1} - optional, not installed (-IncludeOptional installs it).' -f $t.name, $st.Detail) 'Gray'
        Out-Line ('      ' + $t.used_for) 'Gray'
        Add-Result INFO $t.id ($st.Detail + ' (optional, not needed by this build)')
    } else {
        if ($t.check.type -eq 'vs_buildtools' -and $st.Partial) {
            Out-Line ('  {0}: present ({1}), components:' -f $t.name, $st.Detail) 'Yellow'
            foreach ($c in $t.components) { if ($st.Missing -contains $c) { Out-Line "      $c : missing, will install" 'Yellow' } else { Out-Line "      $c : already present, skip" 'Green' } }
        } else {
            Out-Line ('  {0}: missing, will install ({1})' -f $t.name, $st.Detail) 'Yellow'
            if ($t.check.type -eq 'vs_buildtools') { foreach ($c in $t.components) { Out-Line "      $c : missing, will install" 'Yellow' } }
        }
        $plans += New-Plan $t $st
        Add-Result WARN $t.id ($st.Detail + ' - to install')
    }
}
$sysExtra = 0
if ($states.ContainsKey('vs_buildtools') -and -not $states['vs_buildtools'].Ok -and -not $states['vs_buildtools'].Partial) { $sysExtra = [double]$Cfg.disk_gb.Builder.system_extra_if_vs_missing }
Test-Disk $sysExtra
if ($plans -and -not $script:Online) { Add-Result FAIL 'Internet' 'needed to download the missing tools' }
if ($plans) { if ($script:HasWinget) { Add-Result INFO 'winget' 'available, used for the installs' } else { Add-Result INFO 'winget' 'not available - official downloads are used instead (signature checked)' } }

if ($Mode -eq 'Player') { Out-Step 'Package: game= in boot.ini'; Set-BootIni (-not ($CheckOnly -or $DryRun)) }
Show-Results 'Check results'
$fails = @($script:Results | Where-Object { $_.Status -eq 'FAIL' })

if ($plans) {
    Out-Step '3. What would be downloaded and installed'
    $sumMB = 0; $sumMin = 0
    foreach ($p in $plans) {
        $adm = 'no admin'; if ($p.Admin) { $adm = 'asks for admin (UAC)' }
        Out-Line ('  {0}' -f $p.Tool.name)
        Out-Line ('      about {0:N0} MB download, about {1} min, {2}' -f $p.DownloadMB, $p.Minutes, $adm)
        foreach ($d in $p.Display) { Out-Line ('      ' + $d) 'Gray' }
        $sumMB += $p.DownloadMB; $sumMin += $p.Minutes
    }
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
    foreach ($p in $plans) {
        Out-Line ('  -> ' + $p.Tool.name) 'Cyan'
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
    foreach ($t in $tools) {
        $st = Get-ToolState $t
        if ($st.Ok) { Add-Result PASS $t.id $st.Detail } elseif (-not ($t.required -or $IncludeOptional)) { Add-Result INFO $t.id ($st.Detail + ' (optional)') } else { Add-Result FAIL $t.id $st.Detail }
    }
    Show-Results '5. Final check'
    if (@($script:Results | Where-Object { $_.Status -eq 'FAIL' })) { Out-Line '  Some tools are still not ready (see FAIL).' 'Red'; exit 1 }
}

if ($Mode -eq 'Builder' -and -not $NoBuild) {
    if (Ask 'Build the game now and set up out\game (an hour or more the first time)?') {
        $ba = @{}; if ($SkipBuild) { $ba.SkipBuild = $true }; if ($Jobs -gt 0) { $ba.Jobs = $Jobs }
        & (Join-Path $Here 'build_game.ps1') @ba
        $code = $LASTEXITCODE
        Out-Line ('  build_game.ps1 finished with exit code {0}. Log of this setup: {1}' -f $code, $LogFile)
        exit $code
    }
}
Show-Next
Out-Line ''; Out-Line 'DONE.' 'Green'
exit 0
