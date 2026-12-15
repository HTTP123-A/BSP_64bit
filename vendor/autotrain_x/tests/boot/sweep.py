# sweep.py push|start|state|get|look "PS" ; environment MACH=Lap for the third laptop, else the LG. Every mission of the owner's list, hidden, on a laptop; sweep.ps1 does the work there.
#   push = obj/sweep/pack (build, data = the files in which the laptop's game differs from the owner's, replace.ini); queue NAME MISSION PLAY SPEED lines from obj/sweep/queue_MACH.txt; get -> obj/sweep/MACH/NAME
import os,sys,runpy,subprocess,re
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); g=runpy.run_path('clean/tests/lg_run.py',run_name='x'); M='Lap' if os.environ.get('MACH')=='Lap' else 'LG'
R=(r'D:' if M=='Lap' else r'C:')+r'\BSP_test\one64\sweep'; far=lambda p:g['HOST']+':'+(R+'\\'+p).replace('\\','/'); ps=g['ps']; cp=g['cp']; a=sys.argv[1]
def files(*w):
    if 'ps1' in w: open('obj/sweep/sweep_%s.ps1'%M,'w',encoding='utf-8').write(open('tests/boot/sweep.ps1',encoding='utf-8').read().replace('base=BASE','base='+g['BASE'])); cp(['obj/sweep/sweep_%s.ps1'%M],far('sweep.ps1'))
    if 'queue' in w: cp(['obj/sweep/queue_%s.txt'%M],far('queue.txt'))
    if 'ini' in w: cp(['obj/sweep/pack/replace.ini'],far('replace.ini'))
if a=='push':
    ps("New-Item -ItemType Directory -Force '%s' | Out-Null"%R); t='obj/sweep/p.tar'; subprocess.run([r'C:\Windows\System32\tar.exe','-cf',t,'-C','obj/sweep/pack','build','data','replace.ini'],check=True); cp([t],far('p.tar')); files('ps1','queue'); print(ps("Set-Location '%s'; tar -xf p.tar; Remove-Item p.tar; Get-FileHash -Algorithm MD5 build\\boot.exe,build\\bsp_r4.dll | %% Hash"%R))
elif a=='files': files(*sys.argv[2:])
elif a=='start':
    open('obj/sweep/go.cmd','w',newline='').write('@powershell -NoProfile -ExecutionPolicy Bypass -File "%s\\sweep.ps1" > "%s\\out.txt" 2>&1\r\n'%(R,R)); cp(['obj/sweep/go.cmd'],far('go.cmd'))
    print(ps(r"""$a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless cmd.exe /c "%s\go.cmd"' -WorkingDirectory '%s'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -Priority 4 -ExecutionTimeLimit (New-TimeSpan -Hours 20); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName BSPSWEEP -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName BSPSWEEP; Start-Sleep 4; Unregister-ScheduledTask -TaskName BSPSWEEP -Confirm:$false; Get-Content '%s\sweep.log' -Tail 3; Get-Content '%s\out.txt' -EA 0"""%(R,R,R,R)))
elif a=='state': print(ps("Set-Location '%s'; Get-Content sweep.log -Tail %s; Get-Content out.txt -EA 0 | select -first 10"%(R,sys.argv[2] if len(sys.argv)>2 else 5)))
elif a=='look': print(ps("Set-Location '%s'; "%R+sys.argv[2]))
elif a=='get':
    os.makedirs('obj/sweep/'+M,exist_ok=True); have={n for n in os.listdir('obj/sweep/'+M) if os.path.exists('obj/sweep/%s/%s/exit.txt'%(M,n))}
    N=[n.strip() for n in ps("Get-ChildItem '%s\\r' -Directory | ? { Test-Path \"$($_.FullName)\\exit.txt\" } | %% Name"%R).splitlines() if n.strip() and n.strip() not in have]
    if N: ps("Set-Location '%s\\r'; tar -cf ..\\g.tar --exclude=*.dll %s"%(R,' '.join(N))); cp([far('g.tar')],'obj/sweep/g.tar'); subprocess.run([r'C:\Windows\System32\tar.exe','-xf','obj/sweep/g.tar','-C','obj/sweep/'+M],check=True)
    print(len(have),'had,',len(N),'new')
