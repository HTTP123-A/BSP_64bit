"""One install of BIG2 into out\\game. python big2.py PLAN.json copy | go
PLAN: {"tag","dll","dllmd5","pdb","host","hostmd5","ini":{"sec":{"key":val|null}},"packages":[["NAME",dir-with-game-paths,"note"]],"notelog"}
copy = builds out\\game_<tag> for the laptops (hard links, nothing in out\\game changes); go = snapshot, then installs exactly those files. Refuses while the game runs."""
import sys,os,re,json,time,hashlib,subprocess,configparser,shutil
H=r'C:\BSP\Battlestation Pacifics\MOD\hybrid'; GAME=H+r'\out\game'; PIPE=r'C:\BSP\Battlestation Pacifics\MOD\pipeline'; TOOLS=r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'; BK=r'D:\BSP_backup'
P=json.load(open(sys.argv[1],encoding='utf-8')); mode=sys.argv[2]; tag=P['tag']; md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()[:8]
def busy(): return subprocess.run(['powershell','-NoProfile','-Command',"@(Get-CimInstance Win32_Process | ? { $_.ExecutablePath -like '*\\hybrid\\out\\game\\*' }).Count"],capture_output=True,text=True,creationflags=0x08000000).stdout.strip()!='0'
files=[]   # (source, relative path)
if P.get('dll'): assert md(P['dll'])==P['dllmd5'][:8].upper(); files.append((P['dll'],'bsp_ultra.dll'))
if P.get('pdb'): files.append((P['pdb'],'bsp_ultra.pdb'))
if P.get('host'): assert md(P['host'])==P['hostmd5'][:8].upper(); files.append((P['host'],'bsp_r4host.exe'))
for n,d,_ in P['packages']:
    for r,_d,fs in os.walk(d):
        for f in fs: files.append((os.path.join(r,f),os.path.relpath(os.path.join(r,f),d)))
assert len({r.lower() for _,r in files})==len(files),'two sources for one file'
def ini(t):
    for s,kv in P['ini'].items():
        m=re.search(r'(?ms)^\['+re.escape(s)+r'\][^\r\n]*\r?\n(.*?)(?=^\[|\Z)',t)
        if not m: t=t.rstrip('\n')+f'\n[{s}]\n'; m=re.search(r'(?ms)^\['+re.escape(s)+r'\][^\r\n]*\r?\n(.*?)(?=^\[|\Z)',t)
        b=m[1]
        for k,v in kv.items():
            pat=r'(?m)^'+re.escape(k)+r'=[^\n]*\n?'
            if v is None: b=re.sub(pat,'',b)
            elif re.search(pat,b): b=re.sub(pat,lambda _:f'{k}={v}\n',b,count=1)
            else: b=f'{k}={v}\n'+b
        t=t[:m.start(1)]+b+t[m.end(1):]
    c=configparser.ConfigParser(interpolation=None,strict=False); c.optionxform=str; c.read_string(t)
    for s,kv in P['ini'].items():
        for k,v in kv.items(): assert c.get(s,k,fallback=None)==v,(s,k,c.get(s,k,fallback=None))
    return t
cur=open(GAME+r'\bsp_ultra.ini',encoding='utf-8-sig').read(); new=ini(cur)
print('files',len(files),'| new in the game:',[r for _,r in files if not os.path.exists(GAME+'\\'+r)])
if mode=='copy':
    a=[sys.executable,'-I','tools/make_test_copy.py',f'game_{tag}','--from','out/game']
    for s,r in files: a+=['--file',f'{s}={r}']
    print(subprocess.run(a,cwd=H,capture_output=True,text=True).stdout[-400:]); f=H+rf'\out\game_{tag}\bsp_ultra.ini'
    t=ini(open(f,encoding='utf-8-sig').read()); open(f+'.new','w',encoding='utf-8').write(t); os.replace(f+'.new',f)
    for s,r in files: assert md(H+rf'\out\game_{tag}\{r}')==md(s),r
    print('copy ready',f,md(f),{r:md(H+rf'\out\game_{tag}\{r}') for r in ('bsp_ultra.dll','bsp_r4host.exe','xlive.dll','bsp_hybrid.exe')}); sys.exit()
assert mode=='go'
if busy(): sys.exit('the game is running: nothing changed')
a=[sys.executable,TOOLS+r'\snapshot.py','take','PRE_'+tag.upper()]
X=[r for _,r in files if '\\' in r]; a+=(['--extra']+X) if X else []
s=subprocess.run(a,capture_output=True,text=True); print(s.stdout.strip(),s.stderr[-300:]); assert s.returncode==0; snap=s.stdout.split('\n')[0].strip(); K=json.load(open(snap+r'\manifest.json'))['files']; assert all(r in K for r in X),'snapshot incomplete'; h0=md(GAME+r'\bsp_ultra.ini'); d0=md(GAME+r'\bsp_ultra.dll')
J=H+r'\mods.json'; M=json.load(open(J,encoding='utf-8-sig')); shutil.copy2(J,snap+r'\mods.json.before'); L=M['overlays']; names=[e.get('layer') for e in L]
def layer(n,note):
    l='data/packages/'+n
    if l not in names: i=[e.get('layer') for e in L].index('data/packages/OUTGAME_CONFIG_1212'); L.insert(i,{'layer':l,'steam':False,'enabled':True,'note':note}); names.append(l)
for n,d,note in P['packages']:
    q=H+'\\data\\packages\\'+n
    if os.path.normcase(os.path.abspath(d))!=os.path.normcase(q): shutil.copytree(d,q,dirs_exist_ok=True)
    layer(n,note)
q=H+rf'\data\packages\{tag.upper()}_CFG'; os.makedirs(q,exist_ok=True); open(q+r'\bsp_ultra.ini.iniset','w').write(f'; {tag} {time.strftime("%Y-%m-%d %H:%M")}\n'+''.join(f'[{a}]\n'+''.join(f'{k}={v}\n' for k,v in kv.items() if v is not None) for a,kv in P['ini'].items())); layer(f'{tag.upper()}_CFG',P['notelog'])
for e in L:
    if e.get('layer') in ['data/packages/'+x for x in P.get('disable_layers',[])]: e['enabled']=False; e['note']=str(e.get('note',''))+f' | off since {tag}: fixed in the DLL'
assert not busy(),'game started: nothing changed in out\\game'
for s,r in files: g=GAME+'\\'+r; os.makedirs(os.path.dirname(g),exist_ok=True); shutil.copy2(s,g+'.new'); os.replace(g+'.new',g)
open(GAME+r'\bsp_ultra.ini.new','w',encoding='utf-8').write(new); os.replace(GAME+r'\bsp_ultra.ini.new',GAME+r'\bsp_ultra.ini')
json.dump(M,open(J+'.new','w',encoding='utf-8'),indent=2,ensure_ascii=False); os.replace(J+'.new',J)
for s,r in files: assert md(GAME+'\\'+r)==md(s),r
r=subprocess.run([sys.executable,'-I',H+r'\tools\regen_outgame_config.py'],cwd=H,capture_output=True,text=True); h=md(GAME+r'\bsp_ultra.ini')
open(PIPE+r'\OUTGAME_PROMOTED.txt','a').write(f'{h} {tag.upper()}: {P["notelog"]} (auto-test {time.strftime("%m-%d %H:%M")})\n')
open(H+r'\out\_promote_backup\PROMOTIONS.log','a').write(f'{time.strftime("%Y-%m-%d %H:%M:%S")} INSTALL {tag.upper()}: ini {h0} -> {h}; DLL {d0} -> {md(GAME+chr(92)+"bsp_ultra.dll")}; {len(files)} files; {P["notelog"]}; rollback: python {TOOLS}\\snapshot.py back {snap}\n')
print(time.strftime('%H:%M:%S'),'INSTALLED',{f:md(GAME+'\\'+f) for f in ('bsp_ultra.dll','bsp_ultra.ini','bsp_r4host.exe','xlive.dll','bsp_hybrid.exe')},'regen',r.returncode,r.stdout.strip()[-90:],'| ROLLBACK: python',TOOLS+r'\snapshot.py back',snap)
