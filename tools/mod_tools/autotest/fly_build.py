r"""Flies a staged build without a session. python fly_build.py PLAN.json
PLAN: {"name":"A60","dir":"staged_a60","dll":"5A9C418E","ok":["5A9C418E"],"steps":[{"tag":"E0","ini":"e0_as_a58.ini","inimd5":"C821C55E","add_skip":"","machine":"lggram|laptop",
"copy":"game_x","missions":"IJN01+USN01","startup":true,"menu":false}, ...]}
Waits for a MAIN_DLL_OK.txt line that holds every word of "ok" (stops on KHONG DAT / DUNG BAY; 'KHONG CHAY tren main' is a limit, not a refusal: read the lines yourself), then runs the steps in order and STOPS at the first one that isn't clean.
Result: pipeline\reports\AUTOTEST_<name>.md (one line per step, calls of 4F0FB0 / 851850, hooked functions, crash lines), picture sheets in analysis\autotest_sheets: LOOK AT THEM,
"clean" here only means no crash, no heap fault, normal exit, all missions flown. Run detached: see docs\handoff\AUTOTEST.md"""
import sys,os,glob,time,shutil,hashlib,subprocess,json,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
sys.path.insert(0,G.HYB+r'\tools'); import make_test_copy as MT
P=json.load(open(sys.argv[1],encoding='utf-8')); t0=time.time(); md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()[:8]; D=G.MOD+'\\pipeline\\'+P['dir']; OUT=G.REP+rf"\AUTOTEST_{P['name']}.md"
def p(*a):
    l=time.strftime('%d/%m %H:%M:%S ')+' '.join(map(str,a)); print(l,flush=True); open(OUT,'a',encoding='utf-8').write(l+'\n')
def wait(f,h=12):
    t=time.time()
    while not f():
        if time.time()-t>h*3600: p('TIME LIMIT, stopped'); sys.exit(1)
        time.sleep(8)
L=lambda:[l.strip() for l in open(G.MOD+r'\pipeline\MAIN_DLL_OK.txt',errors='replace') if all(w in l.upper() for w in P['ok'])]
wait(lambda:any('DAT' in l.upper() for l in L()),24); p('approval:',L()[-1][:200])
if any('KHONG DAT' in l.upper() or 'DUNG BAY' in l.upper() for l in L()): p('not approved, stopped'); sys.exit(1)
assert md(D+r'\bsp_ultra.dll')==P['dll'],'dll hash'
busy=lambda c:any(c in open(f,encoding='utf-8-sig',errors='replace').read() for f in glob.glob(G.INBOX+r'\*.json')+glob.glob(G.PIPE+r'\_side_*\*.json'))
def put(s):
    wait(lambda:any(s['inimd5'] in l.upper() and ('DAT' in l.upper() or 'DUOC CAI' in l.upper()) for l in open(G.MOD+r'\pipeline\MAIN_DLL_OK.txt',errors='replace')),24)   # every ini needs its own line from DX11
    C=G.HYB+'\\out\\'+s['copy']; wait(lambda:not busy('"hybrid/out/'+s['copy']+'"')); assert not os.path.exists(C+r'\lift_lab.txt'),C; assert md(D+'\\'+s['ini'])==s['inimd5'],s['ini']
    for a,n in (('bsp_ultra.dll','bsp_ultra.dll'),(s['ini'],'bsp_ultra.ini')):
        shutil.copy2(D+'\\'+a,C+'\\'+n+'.new')
        if n.endswith('ini'):
            f=C+'\\'+n+'.new'; MT.ini_set(f,'crash','no_gpf_box','1')
            if s['machine']=='laptop': MT.ini_set(f,'crash','dump_dir','D:\\BSP_dumps\\'+s['copy'])
            for q in s.get('set',[]): MT.ini_set(f,*q)   # [section, key, value]
            if s.get('add_skip'): v=re.search(r'(?ms)^\[lift_lab\].*?^skip=([^\r\n]*)',open(f,encoding='utf-8-sig').read())[1]; MT.ini_set(f,'lift_lab','skip',v+','+s['add_skip'])
        os.replace(C+'\\'+n+'.new',C+'\\'+n)
    for n,h in s.get('extra',{}).items():   # A73: BSP.exe, bsp_entry.ini
        assert md(D+'\\'+n)==h,n; shutil.copy2(D+'\\'+n,C+'\\'+n+'.new'); os.replace(C+'\\'+n+'.new',C+'\\'+n)
if P.get('stop_plan'):   # end an older plan of ours: its waiting runner and its queued specs, a running flight finishes by itself
    q="Get-CimInstance Win32_Process | ? { $_.Name -eq 'python.exe' -and $_.CommandLine -like '*fly_build.py "+P['stop_plan']+"*' } | % { Stop-Process -Id $_.ProcessId; 'KILL CN pid ' + $_.ProcessId + ' python fly_build.py "+P['stop_plan']+" (own runner, replaced)' }"
    o=subprocess.run(['powershell','-NoProfile','-Command',q],capture_output=True,text=True,creationflags=0x08000000).stdout.strip(); p('older plan:',o or 'not running'); n=json.load(open(P['stop_plan']))['name'].lower()
    if o: open(G.REP+r'\KILLS_20261212.log','a').write(time.strftime('%Y-%m-%d %H:%M:%S ')+o+'\n')
    for s in P['steps'][:1]:
        for f in glob.glob((G.SIDE if s['machine']=='laptop' else G.INBOX)+rf'\{n}_*.json'):
            if n+'_' in os.path.basename(f) and not any(os.path.basename(f)[:-5].upper()+'] lock taken' in l for l in open(G.REP+time.strftime(r'\watch_%Y%m%d.log'),encoding='utf-8',errors='replace')): shutil.move(f,G.PIPE+r'\_withdrawn'); p('withdrawn',os.path.basename(f))
for s in P['steps']:
    if s.get('after'):   # [report file, text that must be in it]; stops when that plan stopped
        rd=lambda f:open(G.REP+'\\'+f,encoding='utf-8').read() if os.path.exists(G.REP+'\\'+f) else ''
        wait(lambda:any(x in rd(f) for f,x in s['after']))   # any one of [report, text] is enough
    k=f"{P['name']}_{s['tag']}"; at=s.get('attach'); at or put(s); side=G.SIDE if s['machine']=='laptop' else G.INBOX; pr=s.get('prio',440); p('---',k,s['ini'],s.get('add_skip',''),s['machine'],s['missions'])
    if s.get('startup'):
        n=k+'_RAW'; G.put(G.startup_spec(n,s['copy'],pr+5),G.INBOX); wait(lambda:glob.glob(G.REP+rf'\{n}_2*.md')); ok=G.ok_startup(G.report(n,t0)); p('start-up',ok)
        if not ok and not s.get('go_on'): p('STOPPED: start-up'); sys.exit(1)
        if not ok or s.get('only_startup'): p(k,'start-up only:','CLEAN' if ok else 'NOT CLEAN'); continue
    if s.get('menu'):
        n=k+'_MENU'; q=G.gate_spec(n,s['copy'],s['machine'],pr+4); q['game_dir'].update(script='analysis/automation/scenarios/'+s.get('menu_script','menu_run.ps1'),args=f'-Run {n.lower()} -Label {n.lower()} '+s.get('menu_args','-Passes 2'),timeout_min=40); q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch','MENU ERROR'],'checks':['menu_gone==0']+(['menu_shots>=15'] if s.get('menu_script') else ['menu_missions>=1','menu_back>=1'])}
        G.put(q,side); wait(lambda:glob.glob(G.REP+rf'\{n}_2*.md')); h=G.report(n,t0).splitlines()[0]; p('menu',h)
        if 'PASS' not in h and not s.get('go_on'): p('STOPPED: menu'); sys.exit(1)
    n=k; m=s['missions']; i=len(m.split('+')); q=G.gate_spec(n,s['copy'],s['machine'],pr,exe='bsp_hybrid.exe'); q['game_dir'].update(script='analysis/automation/scenarios/'+s.get('script','flight.ps1'),args=f'-Run {n.lower()} -Label {n.lower()} -Missions {m}'+(f" -TitleWait {s['title_wait']}" if s.get('title_wait') else '')+(f" -StaySec {s['stay']}" if s.get('stay') else ''),timeout_min=70+6*i); q['timeout_min']=70+6*i; q['game_dir']['exclude']+=['crash_unhandled.txt','hook_calls.tsv']
    q['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':[f'fl_missions>={i}','fl_gone==0']}; at or G.put(q,side); wait(lambda:glob.glob(G.REP+rf'\{n}_2*.md')); t=G.report(n,t0); R=G.MOD+rf'\analysis\campaign_matrix\{n.lower()}'
    f=R+r'\flight.txt'; fl=open(f,encoding='utf-8-sig',errors='replace').read() if os.path.exists(f) else ''; [p('  ',l[:170]) for l in fl.splitlines()]
    g=open(R+r'\cases\bsp_ultra.log',errors='replace').read() if os.path.exists(R+r'\cases\bsp_ultra.log') else ''; g=g[g.rfind('bsp_ultra loaded md5'):]; own=P['dll'] in g[:80].upper()
    bad=re.findall(r'heapcheck_bad=(\d+)',g); cr=[l[:420] for l in re.findall(r'(?m)^.*(?:EXIT code|CRASH AV|CRASH UNH|CRASH dump|ARGCHK (?:MISS|EXTRA)).*$',g)]; real=[l for l in cr if 'ReadMode' not in l]; hp=[l[:200] for l in re.findall(r'(?m)^.*(?:lift_lab:|esp_bad).*$',g)][-5:]; hk=R+r'\cases\hook_calls.tsv'
    c=[l.replace('\t',' ')[:90] for l in open(hk,errors='replace') if re.search('004F0FB0|00851850',l)] if os.path.exists(hk) else []; nf=sum(1 for _ in open(hk,errors='replace')) if os.path.exists(hk) else 0
    w=R+r'\cases\bsp_r4host.log'; ex=[l.strip()[:110] for l in open(w,errors='replace') if 'exit code' in l][-1:] if os.path.exists(w) else []
    flown='PASS' in t.splitlines()[0] or fl.count('unit ')>=i; no=[w for w in s.get('must_not_log',[]) if w in g]; Z={z:re.findall(re.escape(z)+r'=(\d+)',g) for z in s.get('zero',[])}; no+=[f'{z}={v[-1]}' if v else z+' not in the log' for z,v in Z.items() if not v or any(int(x) for x in v)]; ok=flown and own and bad[-1:]==['0'] and not real and 'exit code 0' in ''.join(ex) and not no
    ui=[l.strip()[:150] for wl in sorted(glob.glob(G.REP+r'\watch_2*.log'))[-2:] for l in open(wl,encoding='utf-8',errors='replace') if f'[{n}]' in l and ('USER INPUT' in l or 'KILL ' in l)]
    if ui: p('  INTERRUPTED BY A PERSON (INFRA), not a crash, fly it again:',ui[0])
    if no: p('  forbidden log text:',no)
    p('  heapcheck_bad',bad[-1:],'| exit',ex,'| hook_calls lines',nf,'|',c); [p('  ',l) for l in hp+cr]
    from PIL import Image
    S=sorted(glob.glob(R+r'\shots\*.png'),key=os.path.getmtime); sh=G.MOD+rf'\analysis\autotest_sheets\{n}.png'
    if S:
        W=Image.new('RGB',(1920,360*((len(S)+2)//3)))
        for j,f in enumerate(S): W.paste(Image.open(f).convert('RGB').resize((640,360)),(j%3*640,j//3*360))
        W.save(sh)
    hd=re.findall(r'host_frames=(\d+) host_draws=(\d+)',open(w,errors='replace').read()) if os.path.exists(w) else []   # 13/12: A83 flew "clean" with a black screen (host without shader data)
    if hd and int(hd[-1][1])<int(hd[-1][0]): ok=False; p(k,'BLACK SCREEN: the host drew',hd[-1][1],'draws in',hd[-1][0],'frames')
    p(k,'CLEAN, look at' if ok else 'NOT CLEAN, look at',sh)
    if not ok and s.get('go_on'): p('goes on with the next step')
    elif not ok: p('STOPPED at',k,'(a caught AV in wpn.cpp ReadMode is known and harmless: check the symbol with symx.py)'); sys.exit(1)
p('ALL STEPS CLEAN')
