# lap_rec.py push|start|state|look "PS"|get NAME|del NAME : recording runs on the third laptop, one after the other, in its own folder D:\BSP_test\one64\shadow
#   queue lines in obj/shadow/queue.txt: NAME MISSION PLAY AT (AT = SHADOW_AT of rec_rt.cpp). The run script is tests/boot/sweep.ps1 with the changes below (no picture, environment of the recorder, free space).
#   get -> D:\BSP_dumps\shadow\NAME ; del removes the finished run there
import os,sys,runpy,subprocess,shutil
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); os.environ['MACH']='Lap'; g=runpy.run_path('clean/tests/lg_run.py',run_name='x'); ps=g['ps']; cp=g['cp']
R=r'D:\BSP_test\one64\shadow'; far=lambda p:g['HOST']+':'+(R+'\\'+p).replace('\\','/'); T=r'C:\Windows\System32\tar.exe'; a=sys.argv[1]; O=r'D:\BSP_dumps\shadow'
def script():
    s=open('tests/boot/sweep.ps1',encoding='utf-8').read()
    def r(x,y):
        nonlocal s
        assert s.count(x)==1,(s.count(x),x); s=s.replace(x,y)
    r('base=BASE','base='+g['BASE']); r('nrenderer=2','nrenderer=0')
    r('$n, $m, $play, $speed, $opt = $j.Split(\' \');','$n, $m, $play, $at = $j.Split(\' \'); $speed = 1; $opt = \'\'; if ((Get-PSDrive D).Free -lt 14GB) { Say \'less than 14 GB free: end\'; break }; $env:SHADOW_OUT = "$R\\r\\$n\\s"; $env:SHADOW_AT = $at;')
    r("elseif ([Idle]::S() -lt 300)","elseif ((Test-Path ..\\sweep\\STAYS.txt) -or (Test-Path ..\\w\\STAYS.txt)) { 'a program of another helper stays' } elseif ([Idle]::S() -lt 300)")
    r('* 4 + 240','* 8 + 600'); r("$s -gt $from + 120","$s -gt $from + 300")
    open('obj/shadow/lap.ps1','w',encoding='utf-8').write(s); cp(['obj/shadow/lap.ps1'],far('sweep.ps1')); cp(['obj/shadow/queue.txt'],far('queue.txt'))
if a=='script': cp=lambda *x:None; script()
elif a=='push':
    P='obj/shadow/pack'; shutil.rmtree(P,ignore_errors=True); shutil.copytree('obj/sweep/pack/data',P+'/data'); shutil.copytree('obj/sweep/pack/build',P+'/build',ignore=shutil.ignore_patterns('boot.*'))
    for f in('boot.exe','boot.pdb'): shutil.copy2('obj/shadow/'+f,P+'/build/'+f)
    shutil.copy2('boot/train3_replace.ini',P+'/replace.ini'); ps("New-Item -ItemType Directory -Force '%s' | Out-Null"%R); subprocess.run([T,'-cf','obj/shadow/p.tar','-C',P,'build','data','replace.ini'],check=True); cp(['obj/shadow/p.tar'],far('p.tar')); os.remove('obj/shadow/p.tar'); script()
    print(ps("Set-Location '%s'; tar -xf p.tar; Remove-Item p.tar; (Get-FileHash -Algorithm MD5 build\\boot.exe).Hash; (Get-PSDrive D).Free/1GB"%R))
elif a=='script+queue': script()
elif a=='start':
    open('obj/shadow/go.cmd','w',newline='').write('@powershell -NoProfile -ExecutionPolicy Bypass -File "%s\\sweep.ps1" > "%s\\out.txt" 2>&1\r\n'%(R,R)); cp(['obj/shadow/go.cmd'],far('go.cmd'))
    print(ps(r"""$a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless cmd.exe /c "%s\go.cmd"' -WorkingDirectory '%s'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -Priority 4 -ExecutionTimeLimit (New-TimeSpan -Hours 6); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName BSPSHADOW -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName BSPSHADOW; Start-Sleep 4; Unregister-ScheduledTask -TaskName BSPSHADOW -Confirm:$false; Get-Content '%s\sweep.log' -Tail 3; Get-Content '%s\out.txt' -EA 0"""%(R,R,R,R)))
elif a=='state': print(ps("Set-Location '%s'; Get-Content sweep.log -Tail 5; Get-Content out.txt -EA 0 | select -first 10; (Get-PSDrive D).Free/1GB; Get-ChildItem r\\*\\s -File -EA 0 | %% { \"$($_.Directory.Parent.Name) $($_.Name) $([int]($_.Length/1MB)) MB\" }"%R))
elif a=='look': print(ps("Set-Location '%s'; "%R+sys.argv[2]))
elif a=='get':
    n=sys.argv[2]; os.makedirs(O+'\\'+n,exist_ok=True); cp(['-C','-r',far('r/'+n)],O+'\\tmp_'+n)
    t=O+'\\tmp_'+n; t=t+'\\'+n if os.path.isdir(t+'\\'+n) else t
    for f in os.listdir(t+'\\s'): os.replace(t+'\\s\\'+f,O+'\\'+n+'\\'+f)
    shutil.rmtree(O+'\\'+n+'\\run',ignore_errors=True); shutil.move(t,O+'\\'+n+'\\run'); print(n,sum(os.path.getsize(O+'\\'+n+'\\'+f) for f in os.listdir(O+'\\'+n))>>20,'MB')
elif a=='del': print(ps("Set-Location '%s'; if (Test-Path 'r\\%s\\s') { Remove-Item 'r\\%s\\s' -Recurse -Force }; (Get-PSDrive D).Free/1GB"%(R,sys.argv[2],sys.argv[2])))
