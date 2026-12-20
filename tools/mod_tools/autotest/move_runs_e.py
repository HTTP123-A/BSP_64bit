r"""python move_runs_e.py plan|go [MINUTES]: moves finished run folders analysis\campaign_matrix\* last written before 13/12 00:00 to E:\BSP_old_runs\campaign_matrix.
Kept: anything named in progress_stages.json or a waiting spec, and folders with links/junctions. Per folder: copy, compare names + sizes + MD5, then each source file goes. List: E:\BSP_old_runs\MOVED.tsv. Idle priority, waits while a game runs."""
import sys,os,glob,hashlib,shutil,time,subprocess,ctypes
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(),0x40)
M=r'C:\BSP\Battlestation Pacifics\MOD'; B=M+r'\analysis\campaign_matrix'; E=r'E:\BSP_old_runs\campaign_matrix'; LIST=r'E:\BSP_old_runs\MOVED.tsv'; CUT=time.mktime((2026,12,13,0,0,0,0,0,-1))
def md(f):
    h=hashlib.md5()
    with open(f,'rb') as g:
        for b in iter(lambda:g.read(4<<20),b''): h.update(b)
    return h.hexdigest().upper()
isl=lambda p: os.path.islink(p) or os.path.isjunction(p)
ref=' '.join(open(f,encoding='utf-8-sig',errors='replace').read().lower() for f in [M+r'\analysis\dash\progress_stages.json']+glob.glob(M+r'\pipeline\inbox\*.json')+glob.glob(M+r'\pipeline\_side_*\*.json')+glob.glob(M+r'\tools\autotest\*.json'))
def files(d):
    o=[]
    for r,ds,fs in os.walk(d):
        if any(isl(os.path.join(r,x)) for x in ds+fs): return None
        o+=[os.path.join(r,x) for x in fs]
    return o
T=[]; skip={'referenced':[],'recent':0,'links':[]}
for d in sorted(glob.glob(B+r'\*')):
    if not os.path.isdir(d) or isl(d): continue
    n=os.path.basename(d).lower()
    f=files(d)
    if f is None: skip['links'].append(n); continue
    if not f: continue
    if max(os.path.getmtime(x) for x in f)>=CUT: skip['recent']+=1; continue
    if n in ref: skip['referenced'].append(n); continue
    T.append((d,f,sum(os.path.getsize(x) for x in f)))
print(time.strftime('%H:%M:%S'),'to move',len(T),'folders',sum(len(f) for _,f,_ in T),'files',round(sum(s for *_,s in T)/2**30,1),'GB | recent',skip['recent'],'| referenced',len(skip['referenced']),skip['referenced'][:6],'| with links',skip['links'][:6],flush=True)
if sys.argv[1]!='go': print('largest:',[(os.path.basename(d),round(s/2**30,2)) for d,_,s in sorted(T,key=lambda t:-t[2])[:6]]); sys.exit()
os.makedirs(E,exist_ok=True); t0=time.time(); lim=float(sys.argv[2])*60 if len(sys.argv)>2 else 7200
def game(): o=subprocess.run(['tasklist','/FO','CSV','/NH'],capture_output=True,text=True,creationflags=0x08000000).stdout.lower(); return 'bsp_hybrid' in o or 'bsp_r4host' in o
n=z=0
for d,f,s in T:
    while game() and time.time()-t0<lim: time.sleep(15)
    if time.time()-t0>lim: print('time limit'); break
    H=[]
    for x in f:
        g=E+x[len(B):]; os.makedirs(os.path.dirname(g),exist_ok=True); h=md(x)
        if not (os.path.exists(g) and md(g)==h): shutil.copy2(x,g+'.part'); assert md(g+'.part')==h,g; os.replace(g+'.part',g)
        H.append((x,os.path.getsize(x),h,g))
    assert sorted(files(d))==sorted(f),d
    with open(LIST,'a',encoding='utf-8') as L: L.writelines('\t'.join(map(str,q))+'\n' for q in H)
    for x,*_ in H: os.remove(x)
    for r,ds,fs in os.walk(d,topdown=False): os.rmdir(r)
    n+=1; z+=s
print(time.strftime('%H:%M:%S'),'moved',n,'of',len(T),'folders',round(z/2**30,1),'GB; C: free',round(shutil.disk_usage('C:\\').free/2**30,1),'GB')
