# lap_profile.py - the profile screen on a test laptop, as autotrain/tour.py flies a package (TOUR_ON=Lap default, LG allowed, never another PC).
#   python -B tests/picker/lap_profile.py [--package <BSP64 folder>] [--freeze <player freeze>] [--name NAME]
# Package: a train's BSP64 (default the newest autotrain/obj/trains/G*/BSP64) with boot.exe + renderer\bsp_r4.dll of this build (out/player/freeze).
# Its user\ is emptied except xlive_stub.ini (no saves, no profile list): a fresh install. Nothing of a real profile is touched.
# Run 1: title -> Enter -> the screen opens on "new profile" -> types TEST -> Enter -> main menu -> quit.   Run 2: Enter -> the list shows TEST -> Enter -> main menu -> quit.
# Results -> obj/lap_profile/NAME (run1/, run2/: pictures, probe.txt, guest64.log; result.txt PASS/FAIL with the reasons).
# --damaged: run 1 as above (it makes save\0), then the save is damaged on the laptop before each later run, which selects TEST and presses Enter on
#   the title film: run 2 = player cut to half, run 3 = player 0 bytes + quick 300 bytes of junk, run 4 = valid gone + player junk. result.txt then
#   says per run whether the main menu came (and when), what the log said about the save, and the files after the run (nothing is judged PASS there).
# Steps of probe.exe (package/probe.cpp): until:TEXT:SECONDS waits for TEXT in logs\guest64.log (TEXT without ':'), key:VK, shot:NAME, w:SECONDS, altf4.
import argparse, glob, os, re, shutil, subprocess, sys, time
AT = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\autotrain\autotrain'
sys.path.insert(0, AT)
from common import HIDDEN, ROOT, TREE   # noqa: E402  (autotrain's own tree, laptops and probe.exe)
import remote                           # noqa: E402

H = os.path.normpath(os.path.dirname(os.path.abspath(__file__)) + '/../../../..')
TASK = 'BSPPROFILETEST'
TITLE = []                                                                                            # "game state 1 -> 2" is not logged by this build: wait for the screen
# The game calls XShowSigninUI itself at start (~13 s, before the films), so the profile screen is up without a key; after the choice the
# title film (pacifictheme.bik, "press Enter") waits for one Enter, then the main menu opens (seen on the Lenovo 16/12 09:1x).
RUN1 = TITLE + ['until:screen open (0 profiles:120', 'w:3', 'front', 'w:1', 'shot:01_new_profile', 'key:84', 'key:69', 'key:83', 'key:84', 'w:1', 'shot:02_typed',
                'key:13', 'until:signed in as:20', 'until:pacifictheme.bik:120', 'w:3', 'shot:03_title', 'key:13', 'until:top page:60', 'w:5', 'shot:04_main_menu', 'altf4', 'w:3', 'shot:04b_after_altf4', 'key:37', 'key:13', 'w:7']
SAVE = r'BSP64\user\user_folders\csidl_5\Battlestations-Pacific\save\0'
DAMAGE = (('run2', "$f = '%s\\player'; $b = [IO.File]::ReadAllBytes($f); [IO.File]::WriteAllBytes($f, [byte[]]$b[0..([int]($b.Length / 2) - 1)])"),
          ('run3', "[IO.File]::WriteAllBytes('%s\\player', [byte[]]@()); $r = New-Object Random 7; $j = New-Object byte[] 300; $r.NextBytes($j); [IO.File]::WriteAllBytes('%s\\quick', $j)"),
          ('run4', "Remove-Item '%s\\valid' -EA 0; $r = New-Object Random 9; $j = New-Object byte[] 304; $r.NextBytes($j); [IO.File]::WriteAllBytes('%s\\player', $j)"))
RUN2 = TITLE + ['until:screen open (1 profiles:120', 'w:3', 'front', 'w:1', 'shot:05_list', 'key:13', 'until:signed in as:20', 'until:pacifictheme.bik:120', 'w:3', 'key:13', 'until:top page:60', 'w:5', 'shot:06_main_menu', 'altf4', 'w:3', 'shot:06b_after_altf4', 'key:37', 'key:13', 'w:7']



def main():
    a = argparse.ArgumentParser(); a.add_argument('--package'); a.add_argument('--freeze', default=H + '/out/player/freeze'); a.add_argument('--name', default=time.strftime('%d%H%M')); a.add_argument('--damaged', action='store_true')
    o = a.parse_args()
    pkg = o.package or max(glob.glob(ROOT + '/obj/trains/G*/BSP64'), key=os.path.getmtime)
    m = remote.machine(os.environ.get('TOUR_ON', 'Lap'))
    if m.name not in ('Lap', 'LG'):
        raise SystemExit('lap_profile.py: %s is not a test laptop' % m.name)
    near = H + '/obj/lap_profile/' + o.name; shutil.rmtree(near, ignore_errors=True); os.makedirs(near)
    stage = near + '/stage/BSP64'                                                        # the package, fresh user\, this build's two files
    shutil.copytree(pkg, stage, ignore=shutil.ignore_patterns('logs', 'user_folders', 'xlive_profiles.ini', '*.pdb'))
    for f in os.listdir(stage + '/user'):
        if f.lower() != 'xlive_stub.ini':
            p = stage + '/user/' + f; shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
    if os.path.exists(stage + '/bin/boot.exe'): shutil.copy2(o.freeze + '/boot.exe', stage + '/bin/boot.exe'); shutil.copy2(o.freeze + '/bsp_r4.dll', stage + '/bin/renderer/bsp_r4.dll')
    else: shutil.copy2(o.freeze + '/boot.exe', stage + '/Battlestations Pacific x64.exe')   # g6 layout (16/12): boot.exe is the root exe, the renderer is in it
    far = m.far_folder + r'\profile'; game = r'C:\BSP_old\BSP_test' if m.name == 'Lap' else r'C:\BSP_test'
    tar = near + '/p.tar'; subprocess.run([r'C:\Windows\System32\tar.exe', '-cf', tar, '-C', near + '/stage', 'BSP64'], check=True, creationflags=HIDDEN)
    with m.one, remote.Alone(m.near + '/flight.lock'):
        remote.cool(m.name)
        while m.ps("(Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay)' }).Count").strip() not in ('', '0'):
            time.sleep(10)
        # 20/12: the folder of the last pass must really be gone. A silent failure of Remove-Item (-EA 0: files still locked after the last game / virus scan) left its xlive_profiles.ini there:
        # run 1 then found "1 profiles" instead of "0 profiles", waited 120 s for "screen open (0 profiles" and FAILED (3 of 5 passes of B10.96, 22:57). Retry, verify, else stop with the reason.
        clean = m.ps(r"$d = '%s'; foreach ($i in 1..15) { if (Test-Path $d) { Remove-Item $d -Recurse -Force -EA 0 }; if (-not (Test-Path $d)) { break }; Start-Sleep 4 }; if (Test-Path $d) { 'NOTCLEAN' } else { New-Item -ItemType Directory -Force $d | Out-Null; 'CLEAN' }" % far)
        if 'CLEAN' not in clean.split() or 'NOTCLEAN' in clean:
            raise SystemExit('lap_profile.py: %s could not be removed on the laptop (locked files?): no pass started (%s)' % (far, clean.strip()[-200:]))
        m.cp([tar, TREE + '/obj/pkg/probe.exe'], m.far('profile/'))
        m.ps(r"tar -xf '%s\p.tar' -C '%s'; Remove-Item '%s\p.tar'; $f = '%s\BSP64\boot.ini'; (Get-Content $f -Encoding UTF8) -replace '^game=.*', 'game=%s' | Set-Content $f -Encoding UTF8" % (far, far, far, far, game))
        if m.ps(r"Test-Path '%s\BSP64\user\xlive_profiles.ini'" % far).strip() == 'True':                 # a fresh install has no profile list (see above)
            raise SystemExit('lap_profile.py: xlive_profiles.ini exists in the fresh package on the laptop: no pass started')
        plan = [('run1', RUN1, '')] + ([(r, RUN2, d) for r, d in DAMAGE] if o.damaged else [('run2', RUN2, '')]); listing = {}
        for run, steps, damage in plan:
            if damage:
                sv = far + '\\' + SAVE; m.ps(damage.replace('%s', sv))
                listing[run + ' before'] = m.ps(r"gci '%s' -File | %% { $_.Name + ' ' + $_.Length }" % sv)
            go = (r"""Remove-Item '%s\out_%s' -Recurse -EA 0; Remove-Item '%s\BSP64\logs\guest64.log' -EA 0
& '%s\probe.exe' '%s\BSP64\Battlestations Pacific x64.exe' '%s\out_%s' %s
Copy-Item '%s\BSP64\logs\guest64.log','%s\BSP64\logs\engine.log' '%s\out_%s\' -EA 0
'ended' | Set-Content '%s\done.txt'""" % (far, run, far, far, far, far, run, ' '.join("'%s'" % s for s in steps), far, far, far, run, far))
            with open(near + '/go_%s.ps1' % run, 'w', encoding='utf-8-sig') as f:
                f.write(go)
            m.cp([near + '/go_%s.ps1' % run], m.far('profile/go.ps1'))
            m.ps(r"""Remove-Item '%s\done.txt' -EA 0; $a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless powershell -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "%s\go.ps1"'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 20); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName %s -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName %s""" % (far, far, TASK, TASK))
            end = time.time() + 1200
            while time.time() < end and m.ps(r"Test-Path '%s\done.txt'" % far).strip() != 'True':
                time.sleep(4)
            m.ps("Unregister-ScheduledTask -TaskName %s -Confirm:$false" % TASK)
            os.makedirs(near + '/' + run, exist_ok=True)
            subprocess.run([m.space['SCP'], '-q', *m.space['O'], m.far('profile/out_%s/*' % run), near + '/' + run + '/'], stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN)
            if o.damaged: listing[run + ' after'] = m.ps(r"gci '%s' -File | %% { $_.Name + ' ' + $_.Length }" % (far + '\\' + SAVE))
        files = m.ps(r"gci '%s\BSP64\user' -Recurse -File | %% { $_.FullName.Substring(%d) + ' ' + $_.Length }" % (far, len(far) + 12))
        prof = m.ps(r"Get-Content '%s\BSP64\user\xlive_profiles.ini' -EA 0" % far)
    judge_damaged(near, listing, files) if o.damaged else judge(near, files, prof)


def judge(near, files, prof):
    def log(run): p = near + '/%s/guest64.log' % run; return open(p, errors='replace').read() if os.path.exists(p) else ''
    l1, l2 = log('run1'), log('run2'); bad = []
    for run, l, need in (('run1', l1, ['profile: screen open (0 profiles', 'signed in as "test" (id 0', 'XUserCheckPrivilege', 'main menu: top page: entered']),
                         ('run2', l2, ['profile: screen open (1 profiles', 'signed in as "test" (id 0', 'main menu: top page: entered'])):
        bad += ['%s: "%s" missing in guest64.log' % (run, n) for n in need if n not in l]
    if not re.search(r'^profile=0,\d+,test\s*$', prof, re.M | re.I): bad.append('xlive_profiles.ini has no profile 0 "test": %r' % prof[:300])
    if not re.search(r'save\\0\\player ', files): bad.append('no save\\0\\player in user\\ after run 1:\n' + files[:1500])
    r = ('PASS' if not bad else 'FAIL') + '\n' + '\n'.join(bad) + '\n--- user\\ files\n' + files + '\n--- xlive_profiles.ini\n' + prof
    open(near + '/result.txt', 'w').write(r); print(r)


def judge_damaged(near, listing, files):   # what the game did with each damaged save: no PASS/FAIL, the facts
    out = []
    for run in ('run1', 'run2', 'run3', 'run4'):
        p = near + '/%s/guest64.log' % run; l = open(p, errors='replace').read() if os.path.exists(p) else ''
        t = lambda s: (re.search(r'\[\s*([\d.]+) t\d+\][^\n]*' + re.escape(s), l) or [None, None])[1]
        out.append('%s: signed in %s | XUserCheckPrivilege %s | main menu %s | message loop done %s' % (run, t('signed in as'), t('XUserCheckPrivilege('), t('top page: entered'), t('message loop: done')))
        out += ['    ' + x.strip()[:220] for x in l.splitlines() if re.search(r'save|player|quick|corrupt|damag|storage|profile:|STOP|exception|fatal', x, re.I) and 'BSPCHECK' not in x][:40]
        for k in ('before', 'after'):
            if run + ' ' + k in listing: out.append('    save\\0 %s: %s' % (k, ' | '.join(listing[run + ' ' + k].split())))
    r = '\n'.join(out) + '\n--- user\\ files\n' + files
    open(near + '/result.txt', 'w').write(r); print(r)


if __name__ == '__main__':
    main()
