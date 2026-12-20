r"""python inst_src.py STAGED DLL8 TAG go : DLL + pdb only into C:\BSP\BSP_Source\out\game. Needs a MAIN_DLL_OK line for DLL8 with DUOC CAI, the game closed, save_guard taken first. Backup D:\BSP_backup\<time>_PRE_<TAG>."""
import sys,os,shutil,hashlib,time,subprocess
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=r'C:\BSP\BSP_Source\out\game'; st,dll,tag=sys.argv[1:4]; S=M+'\\pipeline\\'+st; md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()
L=[l for l in open(M+r'\pipeline\MAIN_DLL_OK.txt',errors='replace') if dll in l.upper()]; assert any('DUOC CAI' in l.upper() for l in L),'no install line from DX11'
assert md(S+r'\bsp_ultra.dll').startswith(dll),'staged dll'
def busy(): return subprocess.run(['powershell','-NoProfile','-ExecutionPolicy','Bypass','-File',M+r'\hybrid\tools\copy_in_use.ps1',G],capture_output=True,text=True)
r=busy(); assert r.returncode==0,'game folder in use: '+r.stdout
print('game closed; now',md(G+r'\bsp_ultra.dll')[:8],'ini',md(G+r'\bsp_ultra.ini')[:8],'->',dll)
if sys.argv[4:]!=['go']: sys.exit()
g=subprocess.run([sys.executable,M+r'\tools\bsptool\save_guard.py','take','PRE_'+tag],capture_output=True,text=True); assert g.returncode==0,g.stdout+g.stderr; print(g.stdout.strip()[-120:])
B=r'D:\BSP_backup'+time.strftime('\\%Y%m%d_%H%M%S_PRE_')+tag; os.makedirs(B)
for f in ('bsp_ultra.dll','bsp_ultra.pdb','bsp_ultra.ini'): shutil.copy2(G+'\\'+f,B); assert md(B+'\\'+f)==md(G+'\\'+f)
for f in ('bsp_ultra.pdb','bsp_ultra.dll'): shutil.copy2(S+'\\'+f,G+'\\'+f+'.new'); assert md(G+'\\'+f+'.new')==md(S+'\\'+f)
assert busy().returncode==0,'game started meanwhile, nothing changed'
for f in ('bsp_ultra.pdb','bsp_ultra.dll'): os.replace(G+'\\'+f+'.new',G+'\\'+f)
print(time.strftime('%H:%M:%S'),'INSTALLED',md(G+r'\bsp_ultra.dll')[:8],'ini',md(G+r'\bsp_ultra.ini')[:8],'| back: copy bsp_ultra.* from',B)
