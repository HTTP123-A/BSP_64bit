r"""Coordinator 13/12: redist\gfwlivesetup.exe was stored in full in ~354 test copies (63 GB). Keeps one reference in hybrid\out\_shared_ref and
makes the identical ones hard links to it. python link_gfwl.py N|all   Every file is hashed; temp link, fsutil check, atomic swap, never a delete
first. Skips links, junctions, out\game and copies in use / queued. Stops when the user's game runs or a speed measurement is on."""
import os,sys,glob,hashlib,shutil,subprocess,time,json
R=r'C:\BSP\Battlestation Pacifics\MOD'; O=R+r'\hybrid\out'; REL=r'redist\gfwlivesetup.exe'; REF=O+r'\_shared_ref\gfwlivesetup.exe'; LOG=R+r'\pipeline\reports\LINK_GFWL_20261213.log'; NW=0x08000000
def h(f):
    m=hashlib.sha256()
    with open(f,'rb') as x:
        for b in iter(lambda:x.read(1<<20),b''): m.update(b)
    return m.hexdigest()
def say(*a):
    l=time.strftime('%H:%M:%S ')+' '.join(map(str,a)); print(l,flush=True); open(LOG,'a',encoding='utf-8').write(l+'\n')
def stop():
    if os.path.exists(R+r'\pipeline\MEASURE_ON_MAIN.txt'): return 'speed measurement'
    o=subprocess.run(['tasklist','/FI','IMAGENAME eq bsp_hybrid.exe','/NH'],capture_output=True,text=True,creationflags=NW).stdout
    return 'game runs' if 'bsp_hybrid.exe' in o.lower() else ''
used={'game','game_a41u','game_big3','game_big4a54','game_a53_lean'}
for f in glob.glob(R+r'\pipeline\inbox\*.json')+glob.glob(R+r'\pipeline\_side_*\*.json'):
    try: used.add(json.load(open(f,encoding='utf-8-sig'))['game_dir']['src'].replace('\\','/').split('/')[-1])
    except Exception: pass
free=lambda:shutil.disk_usage('C:\\').free/1e9
src=O+r'\game_a20d_tint_b3'+'\\'+REL
if not os.path.exists(REF):
    os.makedirs(os.path.dirname(REF),exist_ok=True)
    with open(src,'rb') as a,open(REF+'.part','wb') as b: shutil.copyfileobj(a,b,1<<20)
    assert h(REF+'.part')==h(src); os.rename(REF+'.part',REF)
H=h(REF); rid=os.stat(REF); say('reference',REF,H[:16],'free %.1f GB'%free())
n=0; lim=10**9 if sys.argv[1]=='all' else int(sys.argv[1]); diff=0
for c in sorted(glob.glob(O+r'\game*')):
    if n>=lim: break
    if os.path.basename(c) in used or not os.path.isdir(c) or os.lstat(c).st_file_attributes&0x400 or os.lstat(c+r'\redist').st_file_attributes&0x400 if os.path.isdir(c+r'\redist') else True: continue
    f=c+'\\'+REL
    if not os.path.isfile(f) or os.lstat(f).st_file_attributes&0x400: continue
    s=os.stat(f)
    if s.st_nlink!=1 or s.st_size!=rid.st_size: continue
    w=stop()
    if w: say('STOP:',w,'after',n); sys.exit(2)
    if h(f)!=H: diff+=1; say('different, left alone',f); continue
    t=f+'.lnk_tmp'
    if os.path.exists(t): say('temp exists, skipped',t); continue
    os.link(REF,t); q=subprocess.run(['fsutil','hardlink','list',t],capture_output=True,text=True,creationflags=NW).stdout
    if r'\_shared_ref\gfwlivesetup.exe' not in q or os.stat(t).st_ino!=rid.st_ino: os.remove(t); say('link check failed, left alone',f); continue
    os.replace(t,f); assert os.stat(f).st_ino==rid.st_ino; n+=1; say('linked',f)
say('done',n,'linked,',diff,'different, free %.1f GB'%free())
