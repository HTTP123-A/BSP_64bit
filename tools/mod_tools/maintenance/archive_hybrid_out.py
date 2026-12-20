# Moves MOD\hybrid\out (390 old 32-bit test copies, hard-linked to each other) to E:, every file once. (owner 15/12: what is not used any more goes to E:)
#   E:\BSP_old\MOD_20261214\hybrid\out\<folder>\<path>   each file where it was seen first; PLAIN folders complete, with a junction on C:
#   E:\BSP_old\MOD_20261214\hybrid\out_lists\<folder>.tsv.gz   path, size, mtime, place of the content: enough to make any folder again (restore <folder> <target>)
# Order per folder: copy what is new -> read back and compare sha1 -> write the list -> check the source is unchanged -> remove it. Links inside are listed, never followed.
import os,sys,gzip,time,stat,shutil,hashlib,subprocess,ctypes
from concurrent.futures import ThreadPoolExecutor
B=r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out'; E=r'E:\BSP_old\MOD_20261214\hybrid\out'; LISTS=E+'_lists'; NW=0x08000000
PLAIN={'game','game_big3','game_srcw','game_r4test'}; FRESH=time.mktime((2026,12,14,20,0,0,0,0,-1))
L=lambda p:'\\\\?\\'+p
def walk(p):
    files=[]; links=[]; st=['']
    while st:
        r=st.pop()
        for e in os.scandir(L(p+('\\'+r if r else ''))):
            n=r+'\\'+e.name if r else e.name
            if e.is_junction() or e.is_symlink(): links.append((n,os.readlink(e.path)))
            elif e.is_dir(follow_symlinks=False): st.append(n)
            else: s=os.stat(e.path,follow_symlinks=False); files.append((n,s.st_size,s.st_mtime_ns,s.st_ino))
    return files,links
def sha(p):
    h=hashlib.sha1()
    with open(L(p),'rb') as f:
        while b:=f.read(1<<20): h.update(b)
    return h.digest()
def copy(a):
    s,d=a; os.makedirs(L(os.path.dirname(d)),exist_ok=True); shutil.copy2(L(s),L(d)); return sha(s)==sha(d)
def rm(f,p,x): os.chmod(p,stat.S_IWRITE); f(p)
plain=lambda n: n in PLAIN or not (n.startswith('game_') or n=='b12main')
def prio(): ctypes.windll.kernel32.SetPriorityClass(ctypes.c_void_p(-1),0x4000)
def step1(n):           # list one folder (other process)
    prio(); src=B+'\\'+n
    try:
        files,links=walk(src)
        with gzip.open(LISTS+'\\'+n+'.walk.gz','wt',encoding='utf-8',compresslevel=1) as g:
            g.writelines(f'{r}\t{s}\t{m}\t{i}\n' for r,s,m,i in files); g.writelines(f'LINK\t{x}\t{y}\n' for x,y in links)
        return n,len(files),max([f[2] for f in files],default=0)/1e9
    except OSError as x: return n,-1,str(x)
def step3(n):           # contents are safe on E: -> source unchanged? -> remove it
    prio(); src=B+'\\'+n; t=LISTS+'\\'+n+'.tsv.gz'; want=set(); wl=set()
    for l in gzip.open(t+'.part','rt',encoding='utf-8'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='LINK': wl.add((q[1],q[2]))
        else: want.add((q[0],int(q[1]),int(q[2]),int(q[3])))
    try:
        files,links=walk(src)
        if set(files)!=want or set(links)!=wl: return n+' CHANGED, source kept'
        os.rename(src,src+'.__mv')
    except OSError as x: return f'{n} in use, left: {x}'
    os.replace(t+'.part',t); shutil.rmtree(L(src+'.__mv'),onexc=rm); j=''
    if plain(n): j=' junction '+('ok' if subprocess.run(['cmd','/c','mklink','/J',src,E+'\\'+n],capture_output=True,creationflags=NW).returncode==0 else 'FAILED')
    return f'{n} {len(want)} files removed{j}'
def main(names):
    from concurrent.futures import ProcessPoolExecutor
    prio(); os.makedirs(L(LISTS),exist_ok=True); place={}; log=open(LISTS+r'\MOVED.txt','a',encoding='utf-8')
    al=[e.name for e in os.scandir(B) if e.is_dir() and not e.is_junction() and not e.is_symlink()]
    al.sort(key=lambda n:(not plain(n),n!='game',n!='b12main',n)); al=[n for n in al if not names or n in names]
    say=lambda *a:print(time.strftime('%H:%M:%S'),*a,flush=True)
    with ProcessPoolExecutor(10) as pool:
        res={n:(k,new) for n,k,new in pool.map(step1,al)}; keep=[]
        for n in al:
            k,new=res[n]
            if k<0 or (new>FRESH and not names): say('left:',n,'error '+str(new) if k<0 else 'fresh')
            else: keep.append(n)
        say('listed',len(al),'folders,',sum(res[n][0] for n in keep),'entries to go')
        todo=[]; size=0
        for f in os.scandir(LISTS):          # contents saved by an earlier run
            if f.name.endswith('.tsv.gz') and f.name[:-7] not in keep:
                for l in gzip.open(f.path,'rt',encoding='utf-8'):
                    q=l.rstrip('\n').split('\t')
                    if q[0]!='LINK': place[int(q[3])]=(q[4],int(q[1]),int(q[2]))
        for n in keep:
            w=LISTS+'\\'+n+'.walk.gz'
            with gzip.open(LISTS+'\\'+n+'.tsv.gz.part','wt',encoding='utf-8',compresslevel=3) as g:
                for l in gzip.open(w,'rt',encoding='utf-8'):
                    q=l.rstrip('\n').split('\t')
                    if q[0]=='LINK': g.write(l); continue
                    s,m,i=int(q[1]),int(q[2]),int(q[3]); k=place.get(i); known=k is not None and k[1:]==(s,m)
                    if plain(n) or not known: todo.append((B+'\\'+n+'\\'+q[0],E+'\\'+n+'\\'+q[0])); size+=s
                    if not known: place[i]=(n+'\\'+q[0],s,m)
                    g.write(f'{q[0]}\t{s}\t{m}\t{i}\t{place[i][0]}\n')
            os.remove(w)
        say('to copy',len(todo),'files %.1f GB'%(size/1e9)); done=0; bad=0
        with ThreadPoolExecutor(8) as ex:
            for ok in ex.map(copy,todo,chunksize=1):
                done+=1; bad+=not ok
                if done%10000==0: say('copied',done,'bad',bad)
        if bad: say('BAD COPIES, nothing removed:',bad); sys.exit(1)
        say('all copied and compared')
        for r in pool.map(step3,keep[::-1]): log.write(time.strftime('%Y-%m-%d %H:%M ')+r+'\n'); log.flush(); say(r,'| C: free %.1f GB'%(shutil.disk_usage('C:\\').free/1e9))
    say('END')
def restore(n,target):
    for l in gzip.open(LISTS+'\\'+n+'.tsv.gz','rt',encoding='utf-8'):
        p=l.rstrip('\n').split('\t')
        if p[0]=='LINK': print('link:',p[1],'->',p[2]); continue
        d=target+'\\'+p[0]; os.makedirs(L(os.path.dirname(d)),exist_ok=True); shutil.copy2(L(E+'\\'+p[4]),L(d))
if __name__=='__main__':
    if sys.argv[1:2]==['restore']: restore(sys.argv[2],sys.argv[3])
    elif sys.argv[1:2]==['go']: main(set(sys.argv[2:]))
