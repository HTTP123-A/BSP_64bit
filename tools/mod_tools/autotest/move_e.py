r"""python move_e.py plan|go [MINUTES] : moves the approved old builds (bsp_ultra_*.dll / .pdb in _attic\20261211_builds older than A41 06AD19C0) to E:\BSP_old_builds.
One file at a time: copy, compare size + MD5, only then the source goes. List: E:\BSP_old_builds\MOVED.tsv (old path, size, MD5, new path). Idle priority, waits while a bsp_hybrid / bsp_r4host runs on this PC. Never follows links."""
import sys,os,glob,hashlib,shutil,time,subprocess,ctypes
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(),0x40)
B=r'C:\BSP\Battlestation Pacifics\MOD\_attic\20261211_builds'; E=r'E:\BSP_old_builds\20261211_builds'; LIST=r'E:\BSP_old_builds\MOVED.tsv'; KEEP=('06ad19c0','a5e123b1','4888be45','dfee0528','c7b8ebce')
def md(f):
    h=hashlib.md5()
    with open(f,'rb') as g:
        for b in iter(lambda:g.read(4<<20),b''): h.update(b)
    return h.hexdigest().upper()
a41=os.path.getmtime(B+r'\bsp_ultra_06ad19c0.dll'); dl={os.path.basename(f)[10:18].lower():os.path.getmtime(f) for f in glob.glob(B+r'\bsp_ultra_*.dll')}
F=[f for f in sorted(glob.glob(B+r'\bsp_ultra_????????.dll')+glob.glob(B+r'\bsp_ultra_????????.pdb')) if (h:=os.path.basename(f)[10:18].lower()) not in KEEP and max(dl.get(h,9e9),os.path.getmtime(f))<a41 and not os.path.islink(f)]
S=sum(os.path.getsize(f) for f in F); print(time.strftime('%H:%M:%S'),'A41 from',time.strftime('%d/%m %H:%M',time.localtime(a41)),'| to move',len(F),'files',round(S/2**30,1),'GB of',len(glob.glob(B+r'\bsp_ultra_*')),'| with more than one link:',sum(os.stat(f).st_nlink>1 for f in F),flush=True)
new=sorted(dl,key=dl.get); print('newest moved:',[(h,time.strftime('%d/%m %H:%M',time.localtime(dl[h]))) for h in new if dl[h]<a41][-3:],'kept:',len([h for h in new if dl[h]>=a41]))
if sys.argv[1]!='go': sys.exit()
os.makedirs(E,exist_ok=True); t0=time.time(); lim=float(sys.argv[2])*60 if len(sys.argv)>2 else 7200
def game(): o=subprocess.run(['tasklist','/FO','CSV','/NH'],capture_output=True,text=True,creationflags=0x08000000).stdout.lower(); return 'bsp_hybrid' in o or 'bsp_r4host' in o
n=z=0
for f in F:
    while game():
        if time.time()-t0>lim: break
        time.sleep(15)
    if time.time()-t0>lim: print('time limit'); break
    g=E+'\\'+os.path.basename(f); s=os.path.getsize(f); m=md(f)
    if not (os.path.exists(g) and md(g)==m): shutil.copy2(f,g+'.part'); assert os.path.getsize(g+'.part')==s and md(g+'.part')==m,g; os.replace(g+'.part',g)
    open(LIST,'a',encoding='utf-8').write(f'{f}\t{s}\t{m}\t{g}\n'); os.remove(f); n+=1; z+=s
print(time.strftime('%H:%M:%S'),'moved',n,'of',len(F),'files',round(z/2**30,1),'GB; C: free',round(shutil.disk_usage('C:\\').free/2**30,1),'GB')
