# main belongs to the user: as soon as there is input, the gate file goes away, main's queue pauses and only OUR test game is closed. Back on after 3 min without input (user opened main for tests again 13/12 17:40, no end time given). Ends 22:00
import ctypes,time,os,shutil,subprocess,datetime
P=r'C:\BSP\Battlestation Pacifics\MOD\pipeline'; GATE=P+r'\MAIN_USERGATE_OFF.txt'; H=P+r'\_hold\MAIN_USERGATE_OFF.txt'; PA=P+r'\_side_main\PAUSE.txt'; KL=P+r'\reports\KILLS_20261212.log'
class L(ctypes.Structure): _fields_=[('s',ctypes.c_uint),('t',ctypes.c_uint)]
def idle(): l=L(8,0); ctypes.windll.user32.GetLastInputInfo(ctypes.byref(l)); return ((ctypes.windll.kernel32.GetTickCount()-l.t)&0xffffffff)/1000
say=lambda *a:print(time.strftime('%H:%M:%S'),*a,flush=True); os.makedirs(P+r'\_hold',exist_ok=True); on=None
KILL=r"""if ($env:COMPUTERNAME -eq 'CN') { Get-CimInstance Win32_Process | ? { $_.ExecutablePath -like 'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game_*\bsp_hybrid_t.exe' } | % { $l = 'KILL {0} pid {1} {2} from {3} (user is back on main)' -f $env:COMPUTERNAME,$_.ProcessId,$_.Name,$_.ExecutablePath; Stop-Process -Id $_.ProcessId -Force; $l } }""".replace('CN',os.environ['COMPUTERNAME'])
while datetime.datetime.now()<datetime.datetime(2026,12,13,22,0):
    i=idle(); now=datetime.datetime.now()
    if i<20 and on is not False:
        if os.path.exists(GATE): shutil.move(GATE,H)
        open(PA,'a').close(); r=subprocess.run(['powershell','-NoProfile','-Command',KILL],capture_output=True,text=True,creationflags=0x08000000).stdout.strip()
        if r: open(KL,'a',encoding='utf-8').write('\n'.join(time.strftime('%Y-%m-%d %H:%M:%S ')+x for x in r.splitlines())+'\n')
        say('user input: main closed for tests',r); on=False
    elif i>180 and on is not True and now.hour*60+now.minute<1300:
        if os.path.exists(H) and not os.path.exists(GATE): shutil.move(H,GATE)
        if os.path.exists(PA): os.remove(PA)
        say('no input for 3 min: main open'); on=True
    time.sleep(2)
if os.path.exists(GATE): shutil.move(GATE,H)
