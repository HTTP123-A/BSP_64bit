# build_game.ps1 - after the tools are installed (tools\setup\setup.ps1 -Mode Builder calls this at its end): check, build, put the game data in place,
# make the game folder out\game, verify.
#   powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1             everything
#   powershell -ExecutionPolicy Bypass -File tools\setup\build_game.ps1 -CheckOnly  only the checks, changes nothing
#   -SkipBuild   do not build again (out\bin is already there)      -Jobs N   so many compilers at once (default: half the cores)
# Needs before: Visual Studio 2022 (any edition, any folder) with the C++ x64/x86 tools and a Windows 11 SDK, Python 3.12+, Git, and the folder assets\
# copied from the old PC. Tools that setup.ps1 found outside PATH are read from tools\setup\found_tools.json (not in git).
# Changes only: local.json (written when missing or when it points to folders that are not on this PC; the old one is kept as local.json.old_<time>),
# out\ (build, out\game, out\package) and the game= line of out\game\boot.ini. It does not change any tracked file.
# Messages are plain ASCII English so that Windows PowerShell 5.1 shows them in any code page.
param([switch]$CheckOnly, [switch]$SkipBuild, [int]$Jobs = 0)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path.TrimEnd('\')
$Game = Join-Path $Root 'out\game'
$Assets = Join-Path $Root 'assets'
$script:bad = 0
$Found = $null; $ff = Join-Path $PSScriptRoot 'found_tools.json'
if (Test-Path $ff) { try { $Found = Get-Content $ff -Raw | ConvertFrom-Json } catch {} }
function FoundPath($n) { if ($Found -and $Found.PSObject.Properties[$n] -and $Found.$n -and (Test-Path -LiteralPath $Found.$n)) { return $Found.$n } return $null }
function Say($t) { Write-Host $t }
function Ok($t) { Write-Host ('  OK   ' + $t) -ForegroundColor Green }
function Bad($t) { Write-Host ('  ERROR ' + $t) -ForegroundColor Red; $script:bad++ }
function Step($t) { Write-Host ''; Write-Host ('== ' + $t) -ForegroundColor Cyan }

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
    try { $v = & $exe @pre -c 'import sys; print(sys.version_info[0]*100+sys.version_info[1])' 2>$null; if ([int]$v -ge 312) { $Py = $exe; $PyPre = $pre; break } } catch {}
}
if (-not $Py) { Bad 'Python 3.12 or newer is missing (python.org, tick "Add python.exe to PATH")' } else {
    Ok ('Python: ' + $Py + ' ' + ($PyPre -join ' '))
    & $Py @PyPre -c 'import capstone' 2>$null
    if ($LASTEXITCODE -ne 0) {
        if ($CheckOnly) { Bad 'the package capstone is missing: run  python -m pip install capstone' }
        else { Say '  installing the package capstone ...'; & $Py @PyPre -m pip install --user capstone; if ($LASTEXITCODE -ne 0) { Bad 'could not install capstone' } else { Ok 'capstone installed' } }
    } else { Ok 'capstone' }
}
function RunPy { & $Py @PyPre -B @args; if ($LASTEXITCODE -ne 0) { throw ('failed: python ' + ($args -join ' ')) } }

# Visual Studio C++ and the SDK: the same search as the build (tools\build\toolchain.py: found_tools.json, then vswhere, any edition and folder)
if ($Py) {
    $old = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    try { $tc = @(& $Py @PyPre -B -c "import sys; sys.path.insert(0, r'$Root\tools\build'); import toolchain as t; print(t.vcvars(32)); print(t.fxc()); print(t.git())" 2>$null) } catch { $tc = @() }
    $ErrorActionPreference = $old
    if ($LASTEXITCODE -ne 0 -or @($tc).Count -lt 3) { Bad 'Visual Studio 2022 with the C++ x64/x86 tools or the Windows SDK (fxc.exe) is missing: run tools\setup\setup.cmd (Builder)' }
    else {
        Ok ('Visual Studio C++: ' + (Split-Path (Split-Path (Split-Path (Split-Path $tc[0])))))
        Ok ('Windows SDK: ' + $tc[1])
        if ($tc[2] -eq 'git' -and -not (Get-Command git -ErrorAction SilentlyContinue)) { Bad 'Git missing: run tools\setup\setup.cmd (Builder)' } else { Ok ('git: ' + $tc[2]) }
    }
}

Step '2. Checking assets\ (game data copied from the old PC)'
$need = @('layout.tsv', 'ref\bsp_hybrid.exe', 'shaders\shfx_report.csv', 'shaders\shaders_sm5', 'shaders\shaders_bin')
# shader caches (shaders_sm5\cso*) are made again by the renderer, shader_overlays are optional: setup.ps1 reports them, not counted here
foreach ($n in $need) { if (Test-Path (Join-Path $Assets $n)) { Ok "assets\$n" } else { Bad "missing assets\$n" } }
if ($Py -and (Test-Path (Join-Path $Assets 'layout.tsv'))) {
    $miss = & $Py @PyPre -B -c "import os,re,sys; a=sys.argv[1]; k=re.compile(r'shaders.(shaders_sm5.cso|shader_overlays.)',re.I); r=[l.split('\t') for l in open(a+'/layout.tsv',encoding='utf-8') if l.strip() and l[0]!='#' and not k.match(l)]; m=[x[0] for x in r if not os.path.isfile(os.path.join(a,x[0]))]; print(len(r),len(m)); [print(x) for x in m[:10]]" $Assets
    $cnt = ($miss | Select-Object -First 1) -split ' '
    if ([int]$cnt[1] -gt 0) { Bad ("assets\ is missing {0} of {1} files, for example:`n    " -f $cnt[1], $cnt[0]) + (($miss | Select-Object -Skip 1) -join "`n    ") } else { Ok ("all {0} files of layout.tsv present" -f $cnt[0]) }
}

if ($script:bad -gt 0) { Step "$script:bad error(s): fix them and run again. Nothing was changed."; exit 1 }
if ($CheckOnly) { Step 'Checks done, no errors (-CheckOnly: nothing built).'; exit 0 }

Step '3. local.json (the folders of this PC)'
$lj = Join-Path $Root 'local.json'
$write = $true
if (Test-Path $lj) {
    try { $old = Get-Content $lj -Raw | ConvertFrom-Json; if ($old.game -and ((Resolve-Path $old.game -ErrorAction SilentlyContinue).Path -eq $Game)) { $write = $false } } catch {}
    if ($write) { $keep = "$lj.old_" + (Get-Date -Format 'yyyyMMdd_HHmmss'); Move-Item $lj $keep; Say "  the old local.json points to another PC, kept as: $keep" }
}
if ($write) {
    if ($Jobs -le 0) { $Jobs = [Math]::Max(2, [int]([Environment]::ProcessorCount / 2)) }
    $cfg = [ordered]@{ game = $Game; shaders = (Join-Path $Assets 'shaders'); saves = (Join-Path $Root 'out\saves'); jobs = $Jobs }
    [IO.File]::WriteAllText($lj, ($cfg | ConvertTo-Json), (New-Object Text.UTF8Encoding($false)))
    Ok "wrote local.json (game=$Game, jobs=$Jobs)"
} else { Ok 'local.json already fits this PC, kept' }
New-Item -ItemType Directory -Force $Game | Out-Null

Push-Location $Root
try {
    if (-not $SkipBuild) {
        Step '4. Build (an hour or more the first time; later only what changed)'
        RunPy build.py
    }
    Step '5. Placing the game data into out\game (hard links of assets\, no extra space)'
    RunPy tools\build\assets.py place $Game

    Step '6. Installing the program for the player into out\game'
    RunPy tools\package.py --to $Game

    Step '7. boot.ini: the line game= points to the game folder of this PC'
    $ini = Join-Path $Game 'boot.ini'
    $txt = [IO.File]::ReadAllText($ini, [Text.Encoding]::UTF8)
    $txt = [regex]::Replace($txt, '(?m)^game=[^\r\n]*', ('game=' + $Game.Replace('$', '$$')))
    [IO.File]::WriteAllText($ini, $txt, (New-Object Text.UTF8Encoding($true)))
    Ok "game=$Game"

    Step '8. Final check'
    & $Py @PyPre -B tools\build\assets.py check $Game | Select-Object -Last 5
    if ($LASTEXITCODE -ne 0) { Bad 'assets.py check reported problems (see above)' }
    $files = @('Battlestations Pacific x64.exe', 'boot.ini', 'bin\boot.exe', 'bin\bsp_guest.exe', 'bin\renderer\bsp_r4.dll', 'bin\imports\films\bink64\bink64.dll', 'bin\renderer\analysis\shfx_report.csv', 'movies', 'sound', 'models')
    foreach ($f in $files) { if (Test-Path (Join-Path $Game $f)) { Ok $f } else { Bad "missing out\game\$f" } }
} catch { Bad $_.Exception.Message } finally { Pop-Location }

if ($script:bad -gt 0) { Step "Finished with $script:bad error(s) (see ERROR above)."; exit 1 }
Step 'DONE. To play, open'
Say ('    ' + (Join-Path $Game 'Battlestations Pacific x64.exe'))
Say '  (settings: boot.ini in the same folder, edit with Notepad)'
exit 0
