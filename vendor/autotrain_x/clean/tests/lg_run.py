# frame times on the LG, alone there (after its owner of the hour gave it free): lg_run.py push EXE | go NAME "words" [NAME "words" ...] | get
#   INI=boot/train_replace.ini: switches of the common build, the words change single lines (-luab luab -weapon_cpp); without it clean/replace.ini (all off)
#   go: environment MISSION PLAY SPEED END LIMIT as in bootrun.py; the runs follow each other in C:\BSP_test\one64\w, hidden, renderer off, no sound.
#   It refuses when a game runs there or the machine was used in the last IDLE (300) seconds; run.ps1 stops before the next run when somebody uses it.
import sys,os,re,subprocess,base64,shutil
H=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); C=H+'\\clean'; LAP=os.environ.get('MACH')=='Lap'; L=C+'\\obj\\t\\'+('lapw' if LAP else 'lgw'); R=r'D:\BSP_test\one64\w' if LAP else r'C:\BSP_test\one64\w'; BASE=r'C:\BSP_old\BSP_test' if LAP else r'C:\BSP_test'
#   MACH=Lap: the laptop (own folder D:\BSP_test\one64\w, game data read only from C:\BSP_old\BSP_test). SHOW=1: the game window is visible, one picture of it into <run>\win.png
HOST=re.search((r"Lap" if LAP else "LG")+r" = @\{ Host = '([^']*)",open(H+r'\..\..\..\analysis\automation\bspauto.ps1',encoding='utf-8',errors='replace').read())[1]; SSH=r'C:\Windows\System32\OpenSSH\ssh.exe'; SCP=SSH.replace('ssh.exe','scp.exe'); O=['-o','BatchMode=yes','-o','ConnectTimeout=10','-o','LogLevel=ERROR']
def ps(s):
    r=subprocess.run([SSH,*O,HOST,'powershell -NoProfile -NonInteractive -EncodedCommand '+base64.b64encode(("$ProgressPreference='SilentlyContinue'; "+s).encode('utf-16le')).decode()],stdin=subprocess.DEVNULL,capture_output=True,creationflags=0x08000000)
    return '\n'.join(l.rstrip() for l in (r.stdout+r.stderr).decode('mbcs','replace').splitlines() if 'CLIXML' not in l and not l.startswith('<Objs'))
def cp(a,b):
    r=subprocess.run([SCP,'-q','-r',*O,*a,b],stdin=subprocess.DEVNULL,creationflags=0x08000000); assert not r.returncode,'scp'
far=lambda p:HOST+':'+(R+'\\'+p).replace('\\','/')
RUN=r'''param($names,$limit,$idleMin)
Add-Type 'using System; using System.Runtime.InteropServices; public static class Idle { [StructLayout(LayoutKind.Sequential)] struct L { public uint cb, t; } [DllImport("user32.dll")] static extern bool GetLastInputInfo(ref L i); [DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint f); public static double S() { var i = new L(); i.cb = 8; GetLastInputInfo(ref i); return (uint)(Environment.TickCount - (int)i.t) / 1000.0; } }'
Add-Type 'using System; using System.Runtime.InteropServices; public static class Qos { [StructLayout(LayoutKind.Sequential)] struct P { public uint v, c, s; } [DllImport("kernel32.dll")] static extern bool SetProcessInformation(IntPtr h, int k, ref P p, int n); public static bool Full(IntPtr h) { var p = new P(); p.v = 1; p.c = 1; p.s = 0; return SetProcessInformation(h, 4, ref p, 12); } }'
Add-Type 'using System; using System.Text; using System.Runtime.InteropServices; public static class W { public delegate bool E(IntPtr h, IntPtr l); [StructLayout(LayoutKind.Sequential)] public struct R { public int l, t, r, b; } [DllImport("user32.dll")] static extern bool EnumWindows(E e, IntPtr l); [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint p); [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h); [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr h, out R r); [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow(); [DllImport("user32.dll")] static extern int GetClassName(IntPtr h, StringBuilder s, int n); public static string All(uint[] pids) { var o = new StringBuilder(); EnumWindows((h, l) => { uint p; GetWindowThreadProcessId(h, out p); if (Array.IndexOf(pids, p) >= 0) { R r; GetClientRect(h, out r); var c = new StringBuilder(99); GetClassName(h, c, 99); if (r.r > 100) o.Append(c + " " + r.r + "x" + r.b + (IsWindowVisible(h) ? " visible" : " hidden") + (GetForegroundWindow() == h ? " in front; " : "; ")); } return true; }, IntPtr.Zero); return o.ToString(); } }'
function Win($n) { "$n windows: " + [W]::All([uint32[]]@(Get-Process "boot_$n" -EA 0 | % Id)) }
[void][Idle]::SetThreadExecutionState(2147483651)
Set-Location $PSScriptRoot
foreach ($n in $names.Split(',')) {
    if (Test-Path STAYS.txt) { "a program of an earlier run stayed: no run"; exit }
    $i = [Idle]::S(); if ($i -lt $idleMin) { "$n SOMEBODY USES THIS MACHINE (idle $([int]$i) s): stopped"; break }
    if (Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay)' }) { "$n another game runs: stopped"; break }
    if (-not (Test-Path "$n\renderer") -and (Test-Path BSP64\bin\renderer)) { New-Item -ItemType Junction -Path "$n\renderer" -Target "$PSScriptRoot\BSP64\bin\renderer" | Out-Null }
    Copy-Item "$PSScriptRoot\boot.exe" "$n\boot_$n.exe" -Force; if (Test-Path boot.pdb) { New-Item -ItemType HardLink -Path "$n\boot.pdb" -Target "$PSScriptRoot\boot.pdb" -Force | Out-Null }; $t = Get-Date
    $p = Start-Process "$PSScriptRoot\$n\boot_$n.exe" -ArgumentList "$PSScriptRoot\$n\paths.txt" -WorkingDirectory "$PSScriptRoot\$n" -RedirectStandardOutput "$n\all.txt" -RedirectStandardError "$n\err.txt" -WindowStyle Hidden -PassThru; $null = $p.Handle; $cpu = @(); $c = @{}
    function Ask { try { [void][Threading.EventWaitHandle]::OpenExisting("Local\BSP_x64_stop_$($p.Id)").Set() } catch { "$n no stop event" } }      # the program leaves by itself; it is never ended from outside
    $asked = $false
    Start-Sleep 3; $q = Get-Process "boot_$n" -EA 0 | % { [Qos]::Full($_.Handle) }; "$n full speed (a hidden program may be put on the slow cores): $q"
    while (-not $p.WaitForExit(5000)) {
        $cpu += (Get-CimInstance Win32_Processor).LoadPercentage; $s = ((Get-Date) - $t).TotalSeconds; foreach ($b in Get-Process "boot_$n" -EA 0) { foreach ($h in $b.Threads) { try { $now = $h.TotalProcessorTime.TotalMilliseconds; if (-not $c[$h.Id]) { $c[$h.Id] = @() }; $c[$h.Id] += ,@($s, $now) } catch {} } }      # processor time of every thread
        #SHOW
        if (-not $asked -and [Idle]::S() -lt 5) { "$n SOMEBODY USES THIS MACHINE: asked to stop"; Ask; $asked = $true; $used = $true; $limit = $s }
        if (-not $asked -and $s -gt $limit + 30) { "$n over the limit: asked to stop"; Ask; $asked = $true }
        if ($s -gt $limit + 120) { "$n STAYS: pid $($p.Id), everything on this machine stops here"; Set-Content STAYS.txt "$n $($p.Id)"; exit } }
    Start-Sleep 2; $left = Get-Process | ? { $_.Name -eq "boot_$n" } | % Id; if ($left) { Start-Sleep 30; $left = Get-Process | ? { $_.Name -eq "boot_$n" } | % Id }
    if ($left) { "$n STAYS: second process $left, everything on this machine stops here"; Set-Content STAYS.txt "$n $left"; exit }
    "$n exit $($p.ExitCode) after $([int]((Get-Date) - $t).TotalSeconds) s, cpu load mean $([int]($cpu | Measure-Object -Average).Average) %"
    "$n busiest threads in the 40 s before the last 15 s, part of one core in %: " + (($c.Keys | % { $k = $_; $e = $c[$k][-1][0] - 15; $w = @($c[$k] | ? { $_[0] -ge $e - 40 -and $_[0] -le $e }); if ($w.Count -gt 3) { [pscustomobject]@{ i = $k; v = ($w[-1][1] - $w[0][1]) / ($w[-1][0] - $w[0][0]) / 10 } } } | Sort-Object v -Descending | Select-Object -First 6 | % { "$($_.i): $([math]::Round($_.v, 1))" }) -join ', ')
    Remove-Item "$n\boot_$n.exe" -EA 0; if ($used) { exit }
}
'''
if __name__=='__main__':
    a=sys.argv[1]
    if a=='push':
        ps(r"New-Item -ItemType Directory -Force '%s\imports\films\bink64' | Out-Null"%R); cp([sys.argv[2]],far('boot.exe')); cp([os.path.dirname(os.path.abspath(sys.argv[2]))+'/bsp_guest.exe'],far('bsp_guest.exe')); cp([H+'/imports/films/bink64/bink64.dll'],far('imports/films/bink64/bink64.dll'))
        cp([r'C:\BSP\BSP_Source\config\game\bsp_ultra.ini'],far('bsp_ultra.ini')); print(ps("Get-ChildItem '%s' | %% { $_.Name+' '+$_.Length }"%R))
    if a=='go':
        W=list(zip(sys.argv[2::2],sys.argv[3::2])); e=os.environ.get; lim=int(e('LIMIT','240')); idle=e('IDLE','300'); open(L+'/run.ps1','w').write(RUN.replace('-WindowStyle Hidden','-NoNewWindow').replace('#SHOW','if (-not $pic -and $s -gt 60) { $pic = $true; Win $n }') if e('SHOW') else RUN)
        for n,w in W:
            d=L+'/'+n; shutil.rmtree(d,ignore_errors=True); [os.makedirs(d+x) for x in('/clean','/game','/boot','/imports/films/bink64')]; shutil.copy2(H+'/imports/films/bink64/bink64.dll',d+'/imports/films/bink64/bink64.dll')
            w=w.split(); names={x.lstrip('-+') for x in w}; ini=[l for l in open(os.environ.get('INI',C+'/replace.ini')) if l.split('=')[0].strip() not in names and not(l.startswith('motion_') and 'INI' not in os.environ)]; ini+=['%s=%d\n'%(x.lstrip('-+'),x[0]!='-') for x in w]; open(d+'/clean/replace.ini','w').writelines(ini)
            open(d+'/boot/live.ini','w').write('films=2\nsound=2\n'+('window=1\n' if e('SHOW') else '')); open(d+'/boot/d3d9.ini','w').write('[d3d9]\n'+e('D3D','renderer=0').replace(' ','\n')+'\n')
            os.makedirs(d+'/test',exist_ok=True); shutil.copy2(H+'/obj/test_module/bsp_test.dll',d+'/test/bsp_test.dll'); open(d+'/test/test.ini','w').write('enabled=1\n')     # class 45: the test driver is a module beside boot.exe, never in boot.exe
            if e('TIMES'): shutil.copy2(e('TIMES'),d+'/boot/time_calls.txt')     # list of addresses for clean/time_calls.cpp
            x=open(H+'/obj/pkg/BSP64/user/xlive_stub.ini','rb').read(); open(d+'/game/xlive_stub.ini','wb').write(re.sub(rb'(?m)^fps=\d+',b'fps='+e('FPS','0').encode(),x))     # the game's limit of 60 off
            open(d+'/paths.txt','w').write('exe=%s\\bsp_guest.exe\nbase=%s\noverlay=%s\\%s\\game\nlimit=%d\nargs=skipLogos skipTitle\nmission=%s\nplay=%s\nspeed=%s\nend=%s\ndump=%s\nfixed=0\n'%(R,BASE,R,n,lim,e('MISSION','USN15'),e('PLAY','60'),e('SPEED','1'),e('END','2'),e('DUMP','0')))
        ps("; ".join("cmd /c rmdir '%s\\%s\\renderer' 2>$null; Remove-Item '%s\\%s' -Recurse -Force -EA 0"%(R,n,R,n) for n,_ in W)); cp([L+'/'+n for n,_ in W]+[L+'/run.ps1'],far(''))
        T='BSPONE64W'; cmd=r'@set G64_INI=%s\bsp_ultra.ini'%R+'\r\n'+r'@powershell -NoProfile -ExecutionPolicy Bypass -File "%s\run.ps1" %s %d %s > "%s\out.txt" 2>&1'%(R,','.join(n for n,_ in W),lim,idle,R)+'\r\n@echo done> "%s\\done.txt"\r\n'%R
        open(L+'/go.cmd','w',newline='').write(cmd); cp([L+'/go.cmd'],far('go.cmd'))
        print(ps(r"""Remove-Item '%s\out.txt','%s\done.txt' -EA 0; $a = New-ScheduledTaskAction -Execute 'conhost.exe' -Argument '--headless cmd.exe /c "%s\go.cmd"' -WorkingDirectory '%s'
$s = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -Priority 4 -ExecutionTimeLimit (New-TimeSpan -Hours 1); $p = New-ScheduledTaskPrincipal -UserId $env:USERNAME -LogonType Interactive
Register-ScheduledTask -TaskName %s -Action $a -Settings $s -Principal $p -Force | Out-Null; Start-ScheduledTask -TaskName %s; Start-Sleep 3; Unregister-ScheduledTask -TaskName %s -Confirm:$false; Get-Content '%s\out.txt' -EA 0"""%(R,R,R,R,T,T,T,R)))
    if a=='get':
        print(ps("Get-Content '%s\\out.txt' -EA 0; Test-Path '%s\\done.txt'"%(R,R)))
        for n in sys.argv[2:]:
            os.makedirs(L+'/'+n,exist_ok=True)
            for f in('all.txt','guest64.log'): subprocess.run([SCP,'-q',*O,far(n+'/'+f),L+'/'+n+'/'],stdin=subprocess.DEVNULL,creationflags=0x08000000)
            t=open(L+'/'+n+'/all.txt',encoding='latin1').read() if os.path.exists(L+'/'+n+'/all.txt') else ''; print(n); [print('  ',l.strip()[:520]) for l in [x for x in t.splitlines() if re.search(r'MISSION RESULT|real exit|STOP|guest fault|unhandled|host:',x) and 'weapon port' not in x][:8]]
