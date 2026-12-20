r"""inst_src9.py STAGED DLL8 TAG go : DLL, pdb, BSP.exe, bsp_entry.ini and bsp_ultra.ini (only when the installed ini is 1E1D1F3D); every hash must stand in DX11 lines into C:\BSP\BSP_Source\out\game. Needs a MAIN_DLL_OK line for DLL8 with DUOC CAI, the game closed, save_guard taken first. Backup D:\BSP_backup\<time>_PRE_<TAG>."""
import sys,os,shutil,hashlib,time,subprocess
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=r'C:\BSP\BSP_Source\out\game'; st,dll,tag=sys.argv[1:4]; S=M+'\\pipeline\\'+st; md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()
L=[l for l in open(M+r'\pipeline\MAIN_DLL_OK.txt',errors='replace') if dll in l.upper()]; assert any('DUOC CAI' in l.upper() for l in L),'no install line from DX11'
assert md(S+r'\bsp_ultra.dll').startswith(dll),'staged dll'
F=('bsp_ultra.pdb', 'bsp_entry.ini', 'bsp_ultra.ini', 'BSP.exe', 'dinput8.dll', 'au_inproc.dll', 'au_inproc64.dll', 'bsp_au64.exe', 'bsp_logic64.exe', 'bsp_r4host.exe', 'bsp_ultra.dll'); W={'bsp_entry.ini': '3E86E5BB', 'bsp_ultra.ini': 'B313FF54', 'BSP.exe': '90731C6B', 'dinput8.dll': 'AF8B6D04', 'au_inproc.dll': '740DFF35', 'au_inproc64.dll': '2F24D77B', 'bsp_au64.exe': '3FB412AD', 'bsp_logic64.exe': '74355030', 'bsp_r4host.exe': '77C762B6', 'bsp_ultra.dll': '7185EBEB'}
for f,h in W.items(): assert md(S+'\\'+f).startswith(h),f
A=open(M+r'\pipeline\MAIN_DLL_OK.txt',errors='replace').read().upper(); assert all(W[f] in A for f in ('bsp_ultra.dll','BSP.exe','dinput8.dll','bsp_ultra.ini')),'a hash is missing in the DX11 lines'
def busy(): return subprocess.run(['powershell','-NoProfile','-ExecutionPolicy','Bypass','-File',M+r'\hybrid\tools\copy_in_use.ps1',G],capture_output=True,text=True)
r=busy(); assert r.returncode==0,'game folder in use: '+r.stdout
print('game closed; now',md(G+r'\bsp_ultra.dll')[:8],'ini',md(G+r'\bsp_ultra.ini')[:8],'->',dll)
assert md(G+r'\bsp_ultra.ini')[:8]=='7674A2B9','the user changed the ini: merge [entry] input=1 + [last46] g1..g5=1 by hand'
if sys.argv[4:]!=['go']: sys.exit()
g=subprocess.run([sys.executable,M+r'\tools\bsptool\save_guard.py','take','PRE_'+tag],capture_output=True,text=True); assert g.returncode==0,g.stdout+g.stderr; print(g.stdout.strip()[-120:])
B=r'D:\BSP_backup'+time.strftime('\\%Y%m%d_%H%M%S_PRE_')+tag; os.makedirs(B)
for f in F: shutil.copy2(G+'\\'+f,B); assert md(B+'\\'+f)==md(G+'\\'+f)
for f in F: shutil.copy2(S+'\\'+f,G+'\\'+f+'.new'); assert md(G+'\\'+f+'.new')==md(S+'\\'+f)
assert busy().returncode==0,'game started meanwhile, nothing changed'
for f in F: os.replace(G+'\\'+f+'.new',G+'\\'+f)
print(time.strftime('%H:%M:%S'),'INSTALLED',md(G+r'\bsp_ultra.dll')[:8],'ini',md(G+r'\bsp_ultra.ini')[:8],'| back: copy all 11 files from',B)
