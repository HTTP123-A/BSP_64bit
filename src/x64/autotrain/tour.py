# tour.py TRAIN NAME [--copy] [boot.ini lines;...] step step ... : the package of a train on the laptop LG with a real window; tests/boot's probe.exe presses the keys (steps: package/probe.cpp).
# Settings and saves lie in the package's own folder user\ there: nothing of a real profile is touched. Pictures, logs and the count of calls -> obj/tour/NAME. One flight per machine (lock of remote.py).
import os, re, shutil, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import HIDDEN, ROOT, TREE, Train, read
import remote

TASK = 'BSPAUTOTOUR'


def main(words):
    copy = '--copy' in words
    train, name, ini, *steps = [w for w in words if w != '--copy']
    t, m = Train(train), remote.machine('LG')
    far = m.far_folder + r'\pkg'
    near = ROOT + '/obj/tour/' + name
    shutil.rmtree(near, ignore_errors=True)
    os.makedirs(near)
    with m.one, remote.Alone(m.near + '/flight.lock'):
        while m.ps("(Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay)' }).Count").strip() not in ('', '0'):
            time.sleep(10)
        m.ps(r"New-Item -ItemType Directory -Force '%s' | Out-Null" % far)
        if copy:
            tar = ROOT + '/obj/tour/p.tar'
            subprocess.run([r'C:\Windows\System32\tar.exe', '-cf', tar, '-C', t.path('.'), 'BSP64'], check=True, creationflags=HIDDEN)
            m.cp([tar, TREE + '/obj/pkg/probe.exe'], m.far('pkg/'))
            os.remove(tar)
            print(m.ps(r"Remove-Item '%s\BSP64' -Recurse -Force -EA 0; tar -xf '%s\p.tar' -C '%s'; Remove-Item '%s\p.tar'; $f = '%s\BSP64\boot.ini'; (Get-Content $f -Encoding UTF8) -replace '^game=.*', 'game=C:\BSP_test' | Set-Content $f -Encoding UTF8; Copy-Item $f '%s\boot.ini.base'" % ((far,) * 6)))
        go = r"""Copy-Item '%s\boot.ini.base' '%s\BSP64\boot.ini'; Add-Content '%s\BSP64\boot.ini' @('','%s')
New-Item -ItemType Directory -Force '%s\BSP64\logs\boot' | Out-Null; Set-Content '%s\BSP64\logs\boot\count_calls.txt' '*' -Encoding ASCII; Remove-Item '%s\BSP64\logs\boot\calls.txt','%s\out' -Recurse -EA 0
& '%s\probe.exe' '%s\BSP64\Battlestations Pacific x64.exe' '%s\out' %s
'ended' | Set-Content '%s\done.txt'""" % (far, far, far, "','".join(x for x in ini.split(';') if x), far, far, far, far, far, far, far, ' '.join("'%s'" % s for s in steps), far)
        with open(near + '/go.ps1', 'w', encoding='utf-8-sig') as f:
            f.write(go)
        m.cp([near + '/go.ps1'], m.far('pkg/go.ps1'))
        print(m.ps(r"""Remove-Item '%s\done.txt' -EA 0; $a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless powershell -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "%s\go.ps1"'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 40); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName %s -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName %s""" % (far, far, TASK, TASK)))
        end = time.time() + 2400
        while time.time() < end and m.ps(r"Test-Path '%s\done.txt'" % far).strip() != 'True':
            time.sleep(4)
        m.ps("Unregister-ScheduledTask -TaskName %s -Confirm:$false" % TASK)
        for f in ('out/*', 'BSP64/logs/*.log', 'BSP64/logs/*.txt', 'BSP64/logs/boot/calls.txt'):
            subprocess.run([m.space['SCP'], '-q', *m.space['O'], m.far('pkg/' + f), near + '/'], stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN)
        print(m.ps(r"gci '%s\BSP64\user' -Recurse -File | %% { $_.FullName.Substring(%d) + ' ' + $_.Length + ' ' + $_.LastWriteTime.ToString('HH:mm:ss') }" % (far, len(far) + 12)))
    print(read(near + '/probe.txt'))


if __name__ == '__main__':
    main(sys.argv[1:])
