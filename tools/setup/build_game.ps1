# build_game.ps1 - after the tools are installed (tools\setup\setup.ps1 -Mode Builder calls this at its end): check, build, put the game data in place,
# install the program into the game folder (out\game), verify. 17/12 (lane D): the build is THE product build, tools\build\product.py
# (player.py -> pack_player.py, the same as lane B's packages), installed by bspx install (game guard, backup, byte compare, rollback);
# the old build.py + tools\_retired\old_build_20261219\package.py path (out\bin, old layout) is retired. Running it again on an existing out\game is safe:
# identical copies become links again, our shaders stay, nothing is deleted.
#   powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1             everything
#   powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1 -CheckOnly  only the checks, changes nothing
#   -SkipBuild   do not build again (install the last package of product.py)      -Jobs N   so many compilers at once (default: local.json jobs, else half the cores, at most 8)
#   -Experiment  the build yields to a product build of another worktree (tests)      -Game DIR   the game folder (default out\game; same NTFS drive as assets\)
# Needs before: Visual Studio 2022 (any edition, any folder) with the C++ x64/x86 tools and a Windows 11 SDK, Python 3.12+, Git, and the folder assets\
# copied from the old PC. Tools that setup.ps1 found outside PATH are read from tools\setup\found_tools.json (not in git).
# Changes only: local.json (written when missing or when it points to folders that are not on this PC; the old one is kept as local.json.old_<time>),
# out\ (build, out\game, out\package) and the game= line of out\game\boot.ini. It does not change any tracked file.
# Log: everything shown here, with the output of product.py (player.py, pack_player.py), bspx install and the other Python steps, also goes to out\logs\build_<time>.log (-LogFile PATH
# to choose it); on an error the last 30 lines are shown again with the path of that file. That file is what to send when the build fails.
# Messages are plain ASCII English so that Windows PowerShell 5.1 shows them in any code page.
param([switch]$CheckOnly, [switch]$SkipBuild, [switch]$Experiment, [int]$Jobs = 0, [string]$LogFile = '', [string]$Game = '')
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path.TrimEnd('\')
if (-not $Game) { $Game = Join-Path $Root 'out\game' } else { $Game = [IO.Path]::GetFullPath($Game).TrimEnd('\') }
$Assets = Join-Path $Root 'assets'
$script:bad = 0
$Found = $null; $ff = Join-Path $PSScriptRoot 'found_tools.json'
if (Test-Path $ff) { try { $Found = Get-Content $ff -Raw | ConvertFrom-Json } catch {} }
function FoundPath($n) { if ($Found -and $Found.PSObject.Properties[$n] -and $Found.$n -and (Test-Path -LiteralPath $Found.$n)) { return $Found.$n } return $null }
if (-not $LogFile) { $LogFile = Join-Path $Root ('out\logs\build_' + (Get-Date -Format 'yyyyMMdd_HHmmss') + '.log') }
New-Item -ItemType Directory -Force (Split-Path $LogFile) | Out-Null
function Log($t) { Add-Content -LiteralPath $LogFile -Value $t -Encoding UTF8 }
function Say($t) { Write-Host $t; Log $t }
function Ok($t) { Write-Host ('  OK   ' + $t) -ForegroundColor Green; Log ('  OK   ' + $t) }
function Bad($t) { Write-Host ('  ERROR ' + $t) -ForegroundColor Red; Log ('  ERROR ' + $t); $script:bad++ }
function Step($t) { Write-Host ''; Write-Host ('== ' + $t) -ForegroundColor Cyan; Log ''; Log ('== ' + $t) }
function Finish([int]$code, [string]$text) {
    Step $text
    if ($code -ne 0) {
        Write-Host ''; Write-Host '---- last 30 lines of the build log ----' -ForegroundColor Yellow
        Get-Content -LiteralPath $LogFile -Tail 30 | ForEach-Object { Write-Host ('  ' + $_) }
        Write-Host '----' -ForegroundColor Yellow
    }
    Write-Host ('Build log (send this file when something fails): ' + $LogFile) -ForegroundColor Cyan
    exit $code
}
# Python: unbuffered so that the log follows the work; PYTHONUTF8=0 keeps the text encoding the build was tested with (Python 3.12, the
# Windows code page) also on Python 3.15+, where UTF-8 mode becomes the default (PEP 686)
$env:PYTHONUNBUFFERED = '1'; $env:PYTHONUTF8 = '0'
function Invoke-Py([string[]]$a, [switch]$Quiet) {
    # runs Python; stdout and stderr go to the log (and to the screen unless -Quiet); returns the exit code, the lines in $script:PyOut.
    # stderr must not stop this script: Windows PowerShell 5.1 turns redirected stderr into errors
    $script:PyOut = @()
    $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    try {
        & $Py @PyPre @a 2>&1 | ForEach-Object { $l = "$_"; $script:PyOut += $l; Log $l; if (-not $Quiet) { Write-Host $l } }
        $code = $LASTEXITCODE
    } catch { Log ('  (could not start python: ' + $_.Exception.Message + ')'); $code = -1 }
    finally { $ErrorActionPreference = $old }
    return $code
}
Log ('build_game.ps1 ' + (Get-Date -Format 's') + ' on ' + [Environment]::OSVersion.VersionString + ', PowerShell ' + $PSVersionTable.PSVersion)

Step "1. Checking this PC ($Root)"
if ($Root -match '[^\x20-\x7E]') { Bad "the folder path has accented characters: $Root. Move the repository to a plain path, e.g. C:\BSP\BSP_Source" } else { Ok 'folder path is plain ASCII' }
$drive = Get-PSDrive -Name $Root.Substring(0, 1) -ErrorAction SilentlyContinue
$fs = (Get-Volume -DriveLetter $Root.Substring(0, 1) -ErrorAction SilentlyContinue).FileSystem
if ($fs -and $fs -ne 'NTFS') { Bad "drive $($Root.Substring(0,2)) is $fs, NTFS is needed (hard links)" } else { Ok 'NTFS drive' }
if ($drive -and $drive.Free -lt 40GB) { Bad ('{0:N0} GB free, about 40 GB are needed (assets 25 GB + build)' -f ($drive.Free / 1GB)) } else { Ok 'enough free space' }

# Python 3.12+ with capstone
$Py = $null; $PyPre = @()
$cands = @(@('py', '-3'), @('python')); $fp = FoundPath 'python'; if ($fp) { $cands = @(, @($fp)) + $cands }
foreach ($c in $cands) {
    $exe = $c[0]; $pre = @($c | Select-Object -Skip 1)
    $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    try { $v = & $exe @pre -c 'import sys; print(sys.version_info[0]*100+sys.version_info[1])' 2>$null; if ([int]"$v" -ge 312) { $Py = $exe; $PyPre = $pre; break } } catch {} finally { $ErrorActionPreference = $old }
}
if (-not $Py) { Bad 'Python 3.12 or newer is missing (python.org, tick "Add python.exe to PATH")' } else {
    $null = Invoke-Py @('-c', 'import sys; print(sys.version)') -Quiet
    Ok ('Python: ' + $Py + ' ' + ($PyPre -join ' ') + ' (' + ($script:PyOut -join ' ') + ')')
    if ((Invoke-Py @('-c', 'import capstone; print(capstone.__version__)') -Quiet) -ne 0) {
        if ($CheckOnly) { Bad ('the package capstone is missing or does not load: ' + ($script:PyOut | Select-Object -Last 1) + '. Run  python -m pip install capstone') }
        else { Say '  installing the package capstone ...'; if ((Invoke-Py @('-m', 'pip', 'install', '--user', 'capstone')) -ne 0) { Bad 'could not install capstone' } else { Ok 'capstone installed' } }
    } else { Ok ('capstone ' + ($script:PyOut | Select-Object -Last 1)) }
}
function RunPy { $c = Invoke-Py (@('-B') + $args); if ($c -ne 0) { throw ('failed (exit ' + $c + '): python ' + ($args -join ' ')) } }

# Visual Studio C++ and the SDK: the same search as the build (tools\build\toolchain.py: found_tools.json, then vswhere, any edition and folder)
if ($Py) {
    $code = Invoke-Py @('-B', '-c', "import sys; sys.path.insert(0, r'$Root\tools\build'); import toolchain as t; print(t.vcvars(32)); print(t.fxc()); print(t.git())") -Quiet
    $tc = @($script:PyOut)
    if ($code -ne 0 -or $tc.Count -lt 3) { Bad ('Visual Studio 2022 with the C++ x64/x86 tools or the Windows SDK (fxc.exe) is missing: run tools\setup\setup.cmd (Builder). ' + ($tc -join ' | ')) }
    else {
        Ok ('Visual Studio C++: ' + (Split-Path (Split-Path (Split-Path (Split-Path $tc[0])))))
        Ok ('Windows SDK: ' + $tc[1])
        if ($tc[2] -eq 'git' -and -not (Get-Command git -ErrorAction SilentlyContinue)) { Bad 'Git missing: run tools\setup\setup.cmd (Builder)' } else { Ok ('git: ' + $tc[2]) }
    }
    # line ends: a checkout converted by core.autocrlf=true breaks the build (port.py overlay rules); tools\build\eolcheck.py prints the fix
    $c = Invoke-Py @('-B', (Join-Path $Root 'tools\build\eolcheck.py')) -Quiet
    if ($c -eq 1) { Bad (($script:PyOut) -join "`n    ") } elseif ($c -eq 0) { Ok ($script:PyOut | Select-Object -Last 1) } else { Say ('  note ' + ($script:PyOut -join ' ')) }
}

Step '2. Checking assets\ (game data copied from the old PC)'
$need = @('layout.tsv', 'ref\bsp_hybrid.exe', 'shaders\shfx_report.csv', 'shaders\shaders_sm5', 'shaders\shaders_bin')
# shader caches (shaders_sm5\cso*) are made again by the renderer, shader_overlays are optional: setup.ps1 reports them, not counted here
foreach ($n in $need) { if (Test-Path (Join-Path $Assets $n)) { Ok "assets\$n" } else { Bad "missing assets\$n" } }
if ($Py -and (Test-Path (Join-Path $Assets 'layout.tsv'))) {
    $null = Invoke-Py @('-B', '-c', "import os,re,sys; a=sys.argv[1]; k=re.compile(r'shaders.(shaders_sm5.cso|shader_overlays.)',re.I); r=[l.split('\t') for l in open(a+'/layout.tsv',encoding='utf-8') if l.strip() and l[0]!='#' and not k.match(l)]; m=[x[0] for x in r if not os.path.isfile(os.path.join(a,x[0]))]; print(len(r),len(m)); [print(x) for x in m[:10]]", $Assets) -Quiet
    $miss = @($script:PyOut)
    $cnt = ($miss | Select-Object -First 1) -split ' '
    if ([int]$cnt[1] -gt 0) { Bad (("assets\ is missing {0} of {1} files, for example:`n    " -f $cnt[1], $cnt[0]) + (($miss | Select-Object -Skip 1) -join "`n    ")) } else { Ok ("all {0} files of layout.tsv present" -f $cnt[0]) }
}

if ($Game.Substring(0, 2).ToLower() -ne $Root.Substring(0, 2).ToLower() -and (Test-Path (Join-Path $Assets 'models'))) {
    $ad = (Get-Item (Join-Path $Assets 'models')).Target; if (-not $ad) { $ad = $Assets }
    if ([string]$ad -and ([string]$ad).Substring(0, 2).ToLower() -ne $Game.Substring(0, 2).ToLower()) { Bad "the game folder $Game is on another drive than assets\ (hard links need the same drive)" }
}
if ($script:bad -gt 0) { Finish 1 "$script:bad error(s): fix them and run again. Nothing was changed." }
if ($CheckOnly) { Finish 0 'Checks done, no errors (-CheckOnly: nothing built).' }

Step '3. local.json (the folders of this PC)'
$lj = Join-Path $Root 'local.json'
$write = $true
if (Test-Path $lj) {
    try { $old = Get-Content $lj -Raw | ConvertFrom-Json; if ($old.game -and ((Resolve-Path $old.game -ErrorAction SilentlyContinue).Path -eq $Game)) { $write = $false } } catch {}
    if ($write) { $keep = "$lj.old_" + (Get-Date -Format 'yyyyMMdd_HHmmss'); Move-Item $lj $keep; Say "  the old local.json points to another PC, kept as: $keep" }
}
if ($write) {
    $j0 = $Jobs; if ($j0 -le 0) { $j0 = [Math]::Min(8, [Math]::Max(2, [int]([Environment]::ProcessorCount / 2))) }
    $cfg = [ordered]@{ game = $Game; shaders = (Join-Path $Assets 'shaders'); saves = (Join-Path $Root 'out\saves'); jobs = $j0; owner_folders = @((Join-Path $Root 'out'), $Game) }
    [IO.File]::WriteAllText($lj, ($cfg | ConvertTo-Json), (New-Object Text.UTF8Encoding($false)))
    Ok "wrote local.json (game=$Game, jobs=$j0)"
} else {
    # owner_folders: tools\build\playing.py (the game guard of the build and of bspx install) needs it; an older local.json may lack it
    $cur = Get-Content $lj -Raw | ConvertFrom-Json
    if (-not $cur.PSObject.Properties['owner_folders']) {
        Copy-Item $lj ("$lj.old_" + (Get-Date -Format 'yyyyMMdd_HHmmss'))
        $cur | Add-Member -NotePropertyName owner_folders -NotePropertyValue @((Join-Path $Root 'out'), $Game)
        [IO.File]::WriteAllText($lj, ($cur | ConvertTo-Json), (New-Object Text.UTF8Encoding($false)))
        Ok 'local.json kept, owner_folders added (the game guard needs it; old copy kept as local.json.old_<time>)'
    } else { Ok 'local.json already fits this PC, kept' }
}
if ($Jobs -le 0) { try { $Jobs = [int](Get-Content $lj -Raw | ConvertFrom-Json).jobs } catch {} }
New-Item -ItemType Directory -Force $Game | Out-Null

Push-Location $Root
try {
    $last = Join-Path $Root 'out\package\last_product.txt'
    if (-not $SkipBuild) {
        Step '4. Build: tools\build\product.py = player.py + pack_player.py (an hour or more the first time; later only what changed)'
        $pa = @('tools\build\product.py'); if ($Jobs -gt 0) { $pa += @('--jobs', "$Jobs") }; if ($Experiment) { $pa += '--experiment' }
        RunPy @pa
    }
    if (-not (Test-Path $last)) { throw 'no package of product.py yet (out\package\last_product.txt): run without -SkipBuild' }
    $pkg = (Get-Content $last -TotalCount 1).Trim(); $label = Split-Path (Split-Path $pkg) -Leaf
    Ok "package $pkg"

    Step '5. Placing the game data into the game folder (hard links of assets\, no extra space)'
    RunPy tools\build\assets.py place $Game

    Step '6. Installing the program into the game folder (bspx install: game guard, backup, byte compare, rollback)'
    $ia = @('tools\bspx\bspx.py', 'install'); if ($Game -ne (Join-Path $Root 'out\game')) { $ia += @('--game', $Game) }
    RunPy @ia $pkg $label 'setup build_game.ps1'

    Step '7. boot.ini: the line game= points to the game folder of this PC'
    $ini = Join-Path $Game 'boot.ini'
    $txt = [IO.File]::ReadAllText($ini, [Text.Encoding]::UTF8)
    $txt = [regex]::Replace($txt, '(?m)^game=[^\r\n]*', ('game=' + $Game.Replace('$', '$$')))
    [IO.File]::WriteAllText($ini, $txt, (New-Object Text.UTF8Encoding($true)))
    Ok "game=$Game"

    Step '8. Final check'
    $c = Invoke-Py @('-B', 'tools\build\assets.py', 'check', $Game) -Quiet
    $script:PyOut | Select-Object -Last 5 | ForEach-Object { Write-Host $_ }
    if ($c -ne 0) { Bad 'assets.py check reported problems (see the log)' }
    $bt = Join-Path $Game 'bin\build.txt'; if (Test-Path $bt) { Ok ('installed build: ' + (Get-Content $bt -TotalCount 1)) }
    $files = @('Battlestations Pacific x64.exe', 'boot.ini', 'bin\build.txt', 'bin\clean\replace.ini', 'bin\imports\films\bink64\bink64.dll', 'bin\renderer\analysis\shfx_report.csv', 'movies', 'sound', 'models')
    foreach ($f in $files) { if (Test-Path (Join-Path $Game $f)) { Ok $f } else { Bad "missing out\game\$f" } }
} catch { Bad $_.Exception.Message; Log $_.ScriptStackTrace } finally { Pop-Location }

if ($script:bad -gt 0) { Finish 1 "Finished with $script:bad error(s) (see ERROR above)." }
Say ('  To play, open ' + (Join-Path $Game 'Battlestations Pacific x64.exe') + '  (settings: boot.ini in the same folder, edit with Notepad)')
Finish 0 'DONE.'
