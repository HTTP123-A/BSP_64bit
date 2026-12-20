# python apply_off.py <file with ADDRESS=0/1 lines> "<note>" : puts switch lines into the installed game (backup, both logs); refuses while the game runs
import sys,re,shutil,subprocess,time
G=r'C:\BSP\BSP_Source\out\game'; M=r'C:\BSP\Battlestation Pacifics\MOD'; F=G+r'\bin\clean\replace.ini'
r=subprocess.run(['powershell','-NoProfile','-Command',r"(Get-CimInstance Win32_Process | ? {$_.ExecutablePath -like 'C:\BSP\BSP_Source\out\*'}).Name"],capture_output=True,text=True).stdout.strip()
if r: sys.exit('game runs: '+r)
ad=re.compile(rb'^\s*([0-9A-Fa-f]{8})\s*=\s*([01])')
want={m.group(1).upper():m.group(2) for l in open(sys.argv[1],'rb').read().splitlines() if (m:=ad.match(l))}
b=open(F,'rb').read(); nl=b'\r\n' if b'\r\n' in b else b'\n'; seen=set(); ch=[]; out=[]
for l in b.rstrip().split(b'\n'):
    l=l.rstrip(b'\r'); m=ad.match(l); a=m and m.group(1).upper()
    if a in want:
        seen.add(a)
        if m.group(2)!=want[a]: ch.append(a); l=a+b'='+want[a]
    out.append(l)
for a in want.keys()-seen: ch.append(a); out.append(a+b'='+want[a])
if not ch: sys.exit('nothing to change')
t=time.strftime('%Y%m%d_%H%M%S'); shutil.copy2(F,M+rf'\_backup_game64\replace_{t}.ini'); open(F,'wb').write(nl.join(out)+nl)
s=time.strftime('%d/%m %H:%M ')+f"replace.ini: {len(ch)} dòng ("+' '.join(a.decode()+'='+want[a].decode() for a in ch[:20])+f"). {sys.argv[2]} Lùi: _backup_game64\\replace_{t}.ini\n"
for p in (M+r'\install_log.txt',G+r'\_ultra_tools\docs\install_log.txt'): open(p,'a',encoding='utf-8').write(s)
sys.stdout.reconfigure(encoding='utf-8'); print(s)
