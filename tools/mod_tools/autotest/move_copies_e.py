r"""python move_copies_e.py NAMES.txt plan|go [MINUTES]: old test copies hybrid\out\game_* -> E:\BSP_old_copies\<name>. Rules of hybrid\tools\archive_copies.py, safer:
a file only this copy has (all its links are inside the copy) is copied, MD5 compared, then removed here; a file that other folders still link to only loses its link (names kept in _links.txt.gz).
Copies with a junction, in use, or written since 13/12 00:00 (ini) are skipped. List: E:\BSP_old_copies\MOVED.tsv. Idle priority, waits while a game runs."""
import sys,os,hashlib,shutil,time,subprocess,ctypes,collections,gzip
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(),0x40)
H=r'C:\BSP\Battlestation Pacifics\MOD\hybrid'; E=r'E:\BSP_old_copies'; LIST=E+r'\MOVED.tsv'; N=[l.strip() for l in open(sys.argv[1]) if l.strip()]; go=sys.argv[2]=='go'; t0=time.time(); lim=float(sys.argv[3])*60 if len(sys.argv)>3 else 7200
def md(f):
    h=hashlib.md5()
    with open(f,'rb') as g:
        for b in iter(lambda:g.read(4<<20),b''): h.update(b)
    return h.hexdigest().upper()
rp=lambda p: bool(os.lstat(p).st_file_attributes & 0x400)
def game(): o=subprocess.run(['tasklist','/FO','CSV','/NH'],capture_output=True,text=True,creationflags=0x08000000).stdout.lower(); return 'bsp_hybrid' in o or 'bsp_r4host' in o
used=lambda n: subprocess.run(['powershell','-NoProfile','-ExecutionPolicy','Bypass','-File',H+r'\tools\copy_in_use.ps1',n],capture_output=True,creationflags=0x08000000).returncode!=0
if go: os.makedirs(E,exist_ok=True)
done=size=0
for n in N:
    d=H+'\\out\\'+n; assert n.startswith('game_') and '\\' not in n and '/' not in n,n
    if not os.path.isdir(d): print('gone',n); continue
    while go and game() and time.time()-t0<lim: time.sleep(15)
    if time.time()-t0>lim: print('time limit'); break
    F=[]; bad=rp(d)
    for r,ds,fs in os.walk(d):
        if any(rp(os.path.join(r,x)) for x in ds+fs): bad=True; break
        F+=[os.path.join(r,x) for x in fs]
    ini=d+r'\bsp_ultra.ini'
    if bad or used(n) or (os.path.exists(ini) and os.path.getmtime(ini)>=time.mktime((2026,12,13,0,0,0,0,0,-1))): print('skip',n,'(junction)' if bad else '(in use or recent)',flush=True); continue
    S={f:os.stat(f) for f in F}; c=collections.Counter(s.st_ino for s in S.values())
    own=[f for f in F if c[S[f].st_ino]>=S[f].st_nlink]; link=[f for f in F if c[S[f].st_ino]<S[f].st_nlink]; z=sum(S[f].st_size for f in own); size+=z; done+=1
    if go:
        for f in own:
            g=E+'\\'+n+f[len(d):]; os.makedirs(os.path.dirname(g),exist_ok=True); h=md(f)
            if not (os.path.exists(g) and md(g)==h): shutil.copy2(f,g+'.part'); assert md(g+'.part')==h,g; os.replace(g+'.part',g)
            open(LIST,'a',encoding='utf-8').write(f'{f}\t{S[f].st_size}\t{h}\t{g}\n')
        os.makedirs(E+'\\'+n,exist_ok=True); gzip.open(E+'\\'+n+r'\_links.txt.gz','wt',encoding='utf-8').writelines(f[len(d)+1:]+'\n' for f in link)
        for f in link: assert os.stat(f).st_nlink>1,f; os.remove(f)
        for f in own: os.remove(f)
        for r,ds,fs in os.walk(d,topdown=False): os.rmdir(r)
    print('moved' if go else 'would move',n,len(own),'own files',z>>20,'MB,',len(link),'links',flush=True)
print(time.strftime('%H:%M:%S'),'copies',done,round(size/2**30,1),'GB; C: free',round(shutil.disk_usage('C:\\').free/2**30,1),'GB')
