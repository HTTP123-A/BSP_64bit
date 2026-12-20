r"""Main PC lane for a staged build. python main61.py PLAN.json
Re-reads the plan before every step, so steps can be added while it runs. One step = one fresh game session through pipeline\_side_main (no key presses: midwmain.ps1, or harbour.ps1 for "harbour").
Only with MAIN_USERGATE_OFF.txt and without PAUSE.txt; dayguard.py closes our game when the user is back, the step is then repeated. A step whose ini has no DX11 'DAT' line, or g4 / n4 (writers), is never run here.
Result: pipeline\reports\AUTOTEST_<name>.md + sheets. Ends 14/12 06:40 (main61 for the night)."""
import sys,os,glob,time,shutil,hashlib,json,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
sys.path.insert(0,G.HYB+r'\tools'); import make_test_copy as MT
from PIL import Image
rd=lambda:json.load(open(sys.argv[1],encoding='utf-8')); P=rd(); t0=time.time(); md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()[:8]
D=G.PIPE+'\\'+P['dir']; OUT=G.REP+rf"\AUTOTEST_{P['name']}.md"; C=G.HYB+'\\out\\'+P['copy']; SM=G.PIPE+r'\_side_main'; GATE=G.PIPE+r'\MAIN_USERGATE_OFF.txt'
late=lambda:time.strftime('%Y%m%d%H%M')>='202612140640'
def p(*a):
    l=time.strftime('%d/%m %H:%M:%S ')+' '.join(map(str,a)); print(l,flush=True); open(OUT,'a',encoding='utf-8').write(l+'\n')
def wait(f):
    while not f():
        if late(): p('TIME LIMIT 06:40, stopped'); sys.exit()
        time.sleep(5)
ok_line=lambda h:any(h in l.upper() and ('DAT' in l.upper() or 'DUOC CAI' in l.upper()) and not any(w in l.upper() for w in ('KHONG DAT','KHONG DUOC','DUNG BAY')) for l in open(G.PIPE+r'\MAIN_DLL_OK.txt',errors='replace'))
def files(dst,ini,h,d=None,dll=None):   # a variant may name another staged folder and its DLL
    D=G.PIPE+'\\'+(d or P['dir']); assert md(D+r'\bsp_ultra.dll')==(dll or P['dll']) and md(D+'\\'+ini)==h,ini
    os.makedirs(dst,exist_ok=True); shutil.copy2(D+r'\bsp_ultra.dll',dst+r'\d.new'); shutil.copy2(D+'\\'+ini,dst+r'\i.new'); MT.ini_set(dst+r'\i.new','crash','no_gpf_box','1')
    os.replace(dst+r'\d.new',dst+r'\bsp_ultra.dll'); os.replace(dst+r'\i.new',dst+r'\bsp_ultra.ini')
def run(s,n):
    q=G.gate_spec(n,P['copy'],'main',s.get('prio',90),exe='bsp_hybrid_t.exe'); i=len(s.get('missions','').split('+')); g=q['game_dir']; g['exclude']=list(dict.fromkeys(g['exclude']+['profiles','unlocked.json','killcount.json','_auto']))
    if s.get('film'):   # DX11 13/12: opening films with the main-thread sampler
        files(C,s['ini'],s['inimd5']); g.update(script='analysis/automation/scenarios/film.ps1',args=f"-Run {n.lower()} -Label {n.lower()} -Missions {s['missions']}",timeout_min=30); q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':[f'fi_ok>={i}','fi_bad==0']}
    elif s.get('harbour'):
        shutil.rmtree(C+r'\_variants',ignore_errors=True)
        for v,x in s['variants'].items(): files(C+'\\_variants\\'+v,*x)
        g.update(script='analysis/automation/scenarios/harbour.ps1',args=f"-Run {n.lower()} -Label {n.lower()} -Seq {s['harbour']} -SamplerSeq none -Near",timeout_min=60); q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':[f"hb_passes>={len(s['harbour'])}",'hb_bad==0']}
    elif s.get('script'):   # 13/12: a scenario without key presses, e.g. flight_jet3.ps1
        files(C,s['ini'],s['inimd5']); g.update(script='analysis/automation/scenarios/'+s['script'],args=f"-Run {n.lower()} -Label {n.lower()} -Missions {s['missions']}",timeout_min=40); q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':s.get('checks') or [f"fl_missions>={s.get('rounds',i)}",'fl_gone==0']}
    else:
        files(C,s['ini'],s['inimd5']); g.update(script='analysis/automation/scenarios/midwmain.ps1',args=f"-Run {n.lower()} -Label {n.lower()} -Missions {s['missions']}",timeout_min=15+6*i); q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':[f'st_ok>={i}','st_bad==0']}
    if s.get('entry'):   # A73: BSP.exe + its ini into the copy; worker = bsp_hybrid_t.exe, the only name dayguard closes
        X=['BSP.exe','bsp_entry.ini']+list(s.get('more',{})); E=G.PIPE+'\\'+P['dir']; assert all(md(E+'\\'+f)==h for f,h in s.get('more',{}).items()); assert md(E+r'\BSP.exe')==s['entry'][0] and md(E+r'\bsp_entry.ini')==s['entry'][1]
        for f in X: shutil.copy2(E+'\\'+f,C+'\\'+f+'.new')
        MT.ini_set(C+r'\bsp_entry.ini.new','entry','worker','bsp_hybrid_t.exe')
        for f in X: os.replace(C+'\\'+f+'.new',C+'\\'+f)
    q['timeout_min']=g['timeout_min']+10; json.dump(q,open(SM+f'\\{n.lower()}.json.new','w'),indent=1); os.replace(SM+f'\\{n.lower()}.json.new',SM+f'\\{n.lower()}.json')
    wait(lambda:glob.glob(G.REP+rf'\{n}_2*.md')); return G.report(n,t0)
done=set()
while not late():
    S=[s for s in rd()['steps'] if s['tag'] not in done]
    if not S: time.sleep(10); continue
    s=S[0]; done.add(s['tag'])
    if s.get('need'): wait(lambda:any(all(w in l.upper() for w in s['need']) and 'DAT' in l.upper() and 'KHONG DAT' not in l.upper() for l in open(G.PIPE+r'\MAIN_DLL_OK.txt',errors='replace')))   # e.g. a second DLL's hash
    if s.get('after'): wait(lambda:os.path.exists(G.REP+'\\'+s['after'][0]) and s['after'][1] in open(G.REP+'\\'+s['after'][0],encoding='utf-8').read())
    hs=[s['inimd5']] if 'ini' in s else [x[1] for x in s['variants'].values()]; names=[s['ini']] if 'ini' in s else [x[0] for x in s['variants'].values()]
    assert not any('writers' in x for x in names),'writers never on main'
    wait(lambda:not glob.glob(SM+r'\*.json'))   # never change the copy while a run uses it
    wait(lambda:all(ok_line(h) for h in hs) and os.path.exists(GATE) and not os.path.exists(SM+r'\PAUSE.txt'))
    for a in range(1,6):
        n=f"{P['name']}_{s['tag']}"+(f'_R{a}' if a>1 else ''); meas=G.PIPE+r'\MEASURE_ON_MAIN.txt'; quiet=s.get('harbour') or s.get('film')
        if quiet: open(meas,'w').write(time.strftime('%d/%m %H:%M')+f' auto-test: speed measurement {n}, removed when it ends\n')
        p('---',n,names,s.get('missions',s.get('harbour'))); ts=time.strftime('%Y-%m-%d %H:%M:%S'); 
        try: t=run(s,n)
        finally:
            if quiet and os.path.exists(meas): os.remove(meas)
        cut=any(l[:19]>=ts and 'user is back' in l and P['copy'] in l for l in open(G.REP+r'\KILLS_20261212.log',encoding='utf-8',errors='replace'))
        if not cut: break
        p(n,'closed because the user came back, repeated later'); wait(lambda:os.path.exists(GATE) and not os.path.exists(SM+r'\PAUSE.txt'))
    R=G.MOD+rf'\analysis\campaign_matrix\{n.lower()}'
    for f in ('steer.txt','harbour.txt','film.txt'):
        if os.path.exists(R+'\\'+f): [p('  ',l[:170]) for l in open(R+'\\'+f,encoding='utf-8-sig',errors='replace').read().splitlines()[-14:]]
    L=glob.glob(R+r'\cases\*bsp_ultra*.log'); g=open(max(L,key=os.path.getmtime),errors='replace').read() if L else open(C+r'\bsp_ultra.log',errors='replace').read(); g=g[g.rfind('bsp_ultra loaded md5'):]
    bad=re.findall(r'heapcheck_bad=(\d+)',g); cr=[l[:420] for l in re.findall(r'(?m)^.*(?:CRASH AV|CRASH UNH|CRASH dump|ARGCHK (?:MISS|EXTRA)|REFUSED).*$',g)]; real=[l for l in cr if 'ReadMode' not in l]
    ok='PASS' in t.splitlines()[0] and P['dll'] in g[:80].upper() and bad[-1:]==['0'] and not real; p('  heapcheck_bad',bad[-1:]); [p('  ',l) for l in re.findall(r'(?m)^.*(?:lift_lab:|esp_bad|efused).*$',g)[-6:]+cr]
    for w in glob.glob(R+r'\cases\*r4host*.log')[-1:]:
        hd=re.findall(r'host_frames=(\d+) host_draws=(\d+)',open(w,errors='replace').read())
        if hd and int(hd[-1][1])<int(hd[-1][0]): ok=False; p('  BLACK SCREEN: the host drew',hd[-1])
    Q=sorted(glob.glob(R+r'\shots\*.png'),key=os.path.getmtime)
    if Q:
        W=Image.new('RGB',(1920,360*((len(Q)+2)//3)))
        for j,f in enumerate(Q): W.paste(Image.open(f).convert('RGB').resize((640,360)),(j%3*640,j//3*360))
        W.save(G.MOD+rf'\analysis\autotest_sheets\{n}.png')
    p(n,'CLEAN, look at the sheet' if ok else 'NOT CLEAN, look at the sheet')
p('finished')
