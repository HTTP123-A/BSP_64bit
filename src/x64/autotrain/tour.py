# tour.py TRAIN NAME [--copy] [boot.ini lines;...] step step ... : the package of a train on the laptop LG with a real window; tests/boot's probe.exe presses the keys (steps: package/probe.cpp).
# Settings and saves lie in the package's own folder user\ there: nothing of a real profile is touched. Pictures, logs and the count of calls -> obj/tour/NAME. One flight per machine (lock of remote.py).
import os, re, shutil, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import HIDDEN, ROOT, TREE, Train, read
import remote

TASK = 'BSPAUTOTOUR'


def stop_flight(m):
    """the scheduled task, probe.exe and the game of a flight on machine m, ended for sure (16/12 lane C: a stopped flight blocked the Lenovo queue for 47 min)"""
    m.ps(r"Stop-ScheduledTask -TaskName %s -EA 0; Get-Process probe,boot*,Battle*,bsp* -EA 0 | Stop-Process -Force -EA 0; Start-Sleep 3; (Get-Process probe,boot*,Battle*,bsp* -EA 0).Count" % TASK)


def main(words):
    copy = '--copy' in words
    train, name, ini, *steps = [w for w in words if w != '--copy']
    t, m = Train(train), remote.machine(os.environ.get('TOUR_ON', 'LG'))
    if m.name not in ('Lap', 'LG'):                                          # class 44: runs with a real window and keys only on the laptops, never on the owner's PC
        raise SystemExit('tour.py: %s is not a test laptop' % m.name)
    far = m.far_folder + r'\pkg'
    near = ROOT + '/obj/tour/' + name
    shutil.rmtree(near, ignore_errors=True)
    os.makedirs(near, exist_ok=True)
    remote.cool(m.name)
    with m.one, remote.Alone(m.near + '/flight.lock'):
        # 16/12 lane C: a flight whose tour.py was killed (TerminateProcess: no finally) leaves probe + game running while its lock is free again.
        # Inside the lock no other flight can own them: whatever still runs after 10 minutes is an orphan and is stopped, probe included.
        waited = 0
        while m.ps("(Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay|probe)' }).Count").strip() not in ('', '0'):
            if waited >= 600:
                print('tour.py: orphan probe/game of an earlier flight after %d s: stopped' % waited, flush=True); stop_flight(m); break
            time.sleep(10); waited += 10
        m.ps(r"New-Item -ItemType Directory -Force '%s' | Out-Null" % far)
        if copy:
            tar = ROOT + '/obj/tour/p.tar'
            subprocess.run([r'C:\Windows\System32\tar.exe', '-cf', tar, '-C', t.path('.'), 'BSP64'], check=True, creationflags=HIDDEN)
            m.cp([tar, TREE + '/obj/pkg/probe.exe'], m.far('pkg/'))
            os.remove(tar)
            print(m.ps(r"Remove-Item '%s\BSP64' -Recurse -Force -EA 0; tar -xf '%s\p.tar' -C '%s'; Remove-Item '%s\p.tar'; $f = '%s\BSP64\boot.ini'; (Get-Content $f -Encoding UTF8) -replace '^game=.*', 'game=%s' | Set-Content $f -Encoding UTF8; Copy-Item $f '%s\boot.ini.base'" % (far, far, far, far, far, (r'C:\BSP_old\BSP_test' if m.name == 'Lap' else r'C:\BSP_test'), far)))
        m.cp([t.path('BSP64/bin/clean/replace.ini')], m.far('pkg/BSP64/bin/clean/replace.ini'))
        TK = ('mission', 'play', 'end', 'dump', 'fixed', 'speed')                  # class 45: these go to bin\\test\\test.ini with the test module, never to the player's boot.ini
        test = [x for x in ini.split(';') if x.split('=')[0] in TK]; ini = ';'.join(x for x in ini.split(';') if x.split('=')[0] not in TK)
        m.ps(r"Remove-Item '%s\BSP64\bin\test' -Recurse -Force -EA 0" % far)
        if test or os.environ.get('BSP_TESTALWAYS'):     # K1: the test module also in plain starts (LIFTED_HIT traps; autostart does nothing without mission=)
            m.ps(r"New-Item -ItemType Directory -Force '%s\BSP64\bin\test' | Out-Null" % far)
            with open(near + '/test.ini', 'w') as f:
                f.write('enabled=1\n' + ''.join(x + '\n' for x in test))
            m.cp([os.environ.get('BSP_TESTDLL', ROOT + '/../autotrain_x/obj/test_module/bsp_test.dll'), near + '/test.ini'] + [x for x in os.environ.get('BSP_TESTEXTRA', '').split(';') if x], m.far('pkg/BSP64/bin/test/'))     # the switches change more often than the program
        with open(near + '/mute.ps1', 'w', encoding='utf-8-sig') as f:         # only our own program is muted, the machine's volume stays
            f.write(remote.MUTE + "foreach ($k in 1..600) { if ([Mute]::Pids([uint32[]]@(Get-Process boot*,Battle* -EA 0 | % Id)) -gt 0) { break }; Start-Sleep -Milliseconds 100 }\n")
        m.cp([near + '/mute.ps1'], m.far('pkg/mute.ps1'))
        go = r"""Start-Process powershell -WindowStyle Hidden -ArgumentList '-NoProfile','-ExecutionPolicy','Bypass','-File','%s\mute.ps1'
Copy-Item '%s\boot.ini.base' '%s\BSP64\boot.ini'; Add-Content '%s\BSP64\boot.ini' @('','box=0','%s')
New-Item -ItemType Directory -Force '%s\BSP64\logs\boot' | Out-Null; %sRemove-Item '%s\BSP64\logs\boot\calls.txt','%s\out' -Recurse -EA 0
& '%s\probe.exe' '%s\BSP64\Battlestations Pacific x64.exe' '%s\out' %s
'ended' | Set-Content '%s\done.txt'""" % (far, far, far, far, "','".join(x for x in ini.split(';') if x), far,
           ('' if os.environ.get('BSP_COUNT_KEEP') else "Set-Content '%s\\BSP64\\logs\\boot\\count_calls.txt' '*' -Encoding ASCII; " % far),   # 17/12 lane B: BSP_COUNT_KEEP=1 keeps the train's own count list
           far, far, far, far, far, ' '.join("'%s'" % s for s in steps), far)
        # 17/12 lane B (tools/render_replay): BSP_D3D9_EXTRA="record=...;record_clock=30;..." -> the renderer's [d3d9] keys the launcher does not pass on.
        # The launcher rewrites bin\boot\d3d9.ini at every start, so the game reads our own copy (G64_D3D9_INI) = the launcher's lines + these.
        extra = [x for x in os.environ.get('BSP_D3D9_EXTRA', '').split(';') if x]
        if extra:
            with open(near + '/rec_d3d9.ini', 'w') as f:
                f.write('[d3d9]\nrenderer=2\nsync=1\nmsaa=4\nrender_thread=1\noverlay=0\npacket=0\nshort_path=1\nshort_many=5\n' + ''.join(x + '\n' for x in extra))
            m.cp([near + '/rec_d3d9.ini'], m.far('pkg/rec_d3d9.ini'))
            go = ("$env:G64_D3D9_INI = '%s\\rec_d3d9.ini'\n" % far) + go
        with open(near + '/go.ps1', 'w', encoding='utf-8-sig') as f:
            f.write(go)
        m.cp([near + '/go.ps1'], m.far('pkg/go.ps1'))
        print(m.ps(r"""Remove-Item '%s\done.txt' -EA 0; $a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless powershell -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "%s\go.ps1"'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 40); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName %s -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName %s""" % (far, far, TASK, TASK)))
        end = time.time() + 2400; done = False
        try:                                                                 # stopped (Ctrl+C, exception, timeout): probe and game go BEFORE the lock is given back
            while time.time() < end and not done:
                done = m.ps(r"Test-Path '%s\done.txt'" % far).strip() == 'True'
                done or time.sleep(4)
        finally:
            if not done:
                print('tour.py: flight did not end by itself: probe and game stopped', flush=True); stop_flight(m)
        open(m.near + '/tour_end.txt', 'w').close()
        m.ps("Unregister-ScheduledTask -TaskName %s -Confirm:$false" % TASK)
        for f in ('out/*', 'BSP64/logs/*.log', 'BSP64/logs/*.txt', 'BSP64/logs/boot/calls.txt', 'BSP64/user/user_folders/csidl_5/Battlestations-Pacific/save/0/player', 'BSP64/user/user_folders/csidl_5/Battlestations-Pacific/options.txt'):
            subprocess.run([m.space['SCP'], '-q', *m.space['O'], m.far('pkg/' + f), near + '/'], stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN)
        print(m.ps(r"gci '%s\BSP64\user' -Recurse -File | %% { $_.FullName.Substring(%d) + ' ' + $_.Length + ' ' + $_.LastWriteTime.ToString('HH:mm:ss') }" % (far, len(far) + 12)))
    print(read(near + '/probe.txt'))


LOCK = r'C:\BSP\g2d_wt\tools\lenovo\lenovo_lock.py'   # 17/12 lane B: the ONE Lenovo lock (usage in that file); every flight on Lap holds it


def locked_main(words):
    if os.environ.get('TOUR_ON', 'LG') == 'a40':     # 17/12: headless A40 under Wine/DXVK - LOGIC ONLY (never fps/pictures); its own lock (flock on the A40)
        sys.path.insert(0, r'C:\BSP\g2d_wt\tools\a40'); import a40_tour
        return a40_tour.main(words)
    if os.environ.get('TOUR_ON', 'LG') != 'Lap':
        return main(words)
    name = ([w for w in words if w != '--copy'] + ['?', '?'])[1]
    r = subprocess.run([sys.executable, '-B', LOCK, 'acquire', 'tour.py:' + name, '--wait', os.environ.get('LENOVO_LOCK_WAIT', '3600')], capture_output=True, text=True, creationflags=HIDDEN)
    sys.stderr.write(r.stderr)
    if r.returncode:
        raise SystemExit('tour.py: Lenovo busy (lenovo_lock.py status), flight %s not started' % name)
    tok, nested = r.stdout.strip(), os.environ.get('LENOVO_LOCK_TOKEN') == r.stdout.strip()
    try:
        return main(words)
    finally:
        if not nested:
            subprocess.run([sys.executable, '-B', LOCK, 'release', tok], capture_output=True, creationflags=HIDDEN)


if __name__ == '__main__':
    locked_main(sys.argv[1:])
