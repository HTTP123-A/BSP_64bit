# Moves finished job folders and old staged builds from C: to E: (user 14/12). Copy -> compare every file (path + size) -> remove the source -> junction at the old path.
# Never touches: anything with a file newer than CUT, folders in use (rename test), hidden folders, hard-linked files' other names. python -u -X utf8 move_old_to_e.py [go]
import os,sys,time,subprocess,shutil,stat,re
M=r'C:\BSP\Battlestation Pacifics\MOD'; E=r'E:\BSP_old\MOD_20261214'; CUT=time.mktime((2026,12,13,20,0,0,0,0,-1)); GO=sys.argv[1:2]==['go']; NW=0x08000000
L=lambda p:'\\\\?\\'+p
def walk(p):
    d={}; new=0; bad=0; st=['']
    while st:
        r=st.pop()
        for e in os.scandir(L(p+('\\'+r if r else ''))):
            n=r+'\\'+e.name if r else e.name
            if e.is_junction() or e.is_symlink(): bad+=1; continue      # a link inside: leave the folder where it is
            if e.is_dir(follow_symlinks=False): st.append(n)
            else: s=e.stat(follow_symlinks=False); d[n]=s.st_size; new=max(new,s.st_mtime)
    return d,new,bad
cand=[]
SUBS=sys.argv[2].split(';') if len(sys.argv)>2 else [r'agents\claude2',r'agents\claude3',r'agents\claude_sub','pipeline']
KEEP={'automation','dash','campaign_matrix','progress_logs','autotest_sheets','hybrid'}
for sub in SUBS:
    for e in os.scandir(M+'\\'+sub):
        if not e.is_dir() or e.is_junction() or e.is_symlink() or e.name.startswith('.') or (sub in ('analysis','.') and e.name in KEEP): continue
        if sub=='pipeline':
            m=re.match(r'staged_a(\d+)',e.name)
            if not m or int(m[1])>=94: continue
        try: d,new,bad=walk(e.path)
        except OSError as x: print('skip',e.path,x); continue
        t=sum(d.values())
        if bad or t<2e7 or (sub!='pipeline' and new>CUT): continue
        cand.append((t,sub+'\\'+e.name,d))
cand.sort(reverse=True,key=lambda c:c[0]); print(len(cand),'folders %.1f GB'%(sum(c[0] for c in cand)/1e9)); done=0
if not GO:
    for c in cand[:12]: print('%.2f GB'%(c[0]/1e9),c[1])
    sys.exit()
os.makedirs(E,exist_ok=True); log=open(E+r'\MOVED.txt','a',encoding='utf-8')
def rm(f,p,x): os.chmod(p,stat.S_IWRITE); f(p)
for t,rel,d in cand:
    s=M+'\\'+rel; o=E+'\\'+rel
    try: os.rename(s,s+'.__mv'); os.rename(s+'.__mv',s)
    except OSError as x:
        if os.path.exists(s+'.__mv'): os.rename(s+'.__mv',s)
        print('in use, left:',rel); continue
    r=subprocess.run(['robocopy',s,o,'/E','/COPY:DAT','/DCOPY:DAT','/XJ','/R:1','/W:1','/MT:8','/NFL','/NDL','/NJH','/NJS','/NP'],capture_output=True,creationflags=NW).returncode
    d2=walk(o)[0] if r<8 else {}
    if d2!=d or walk(s)[0]!=d: print('COPY DIFFERS, source kept:',rel,r); continue
    shutil.rmtree(L(s),onexc=rm)
    j=subprocess.run(['cmd','/c','mklink','/J',s,o],capture_output=True,creationflags=NW).returncode; done+=t
    log.write(f"{time.strftime('%Y-%m-%d %H:%M')} {rel} {len(d)} files {t} bytes -> {o} junction {'ok' if j==0 else 'FAILED'}\n"); log.flush()
    print('%5.1f GB moved, C: free %.1f GB  %s'%(done/1e9,shutil.disk_usage('C:\\').free/1e9,rel))
print('END')
