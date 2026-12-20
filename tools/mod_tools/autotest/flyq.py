# python flyq.py NAME COPY laptop|lggram|main [PRIO] [MISSIONS] : one section-2 flight, then one line per mission + picture sheet scratchpad\NAME.png. Ends after 9 h
import sys,os,glob,time,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
k,c,m=sys.argv[1:4]; pr=float(sys.argv[4]) if len(sys.argv)>4 else 330; mi=sys.argv[5] if len(sys.argv)>5 else 'IJN01+USN01+USN21+USN03+CHG08+USN05'; t0=time.time()
s=G.gate_spec(k,c,m,pr,exe='bsp_hybrid_t.exe' if m=='main' else 'bsp_hybrid.exe'); s['game_dir'].update(script='analysis/automation/scenarios/flight.ps1',args=f'-Run {k.lower()} -Label {k.lower()} -Missions {mi}',timeout_min=60); s['timeout_min']=60; s['game_dir']['exclude']+=['crash_unhandled.txt','ckpt']
n=len(mi.split('+')); s['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':[f'fl_missions>={n}',f'fl_control>={n}','fl_gone==0']}
G.put(s,{'laptop':G.SIDE,'lggram':G.INBOX,'main':G.PIPE+r'\_side_main'}[m]); print(time.strftime('%H:%M:%S'),'queued',flush=True)
while not glob.glob(os.path.join(G.REP,k+'_2*.md')):
    if time.time()-t0>32400: sys.exit('time limit')
    time.sleep(4)
R=G.MOD+rf'\analysis\campaign_matrix\{k.lower()}'; t=G.report(k,t0); print(time.strftime('%H:%M:%S'),t.splitlines()[0]); print(open(R+r'\flight.txt',encoding='utf-8-sig',errors='replace').read())
L=R+r'\cases\bsp_ultra.log'; g=open(L,errors='replace').read() if os.path.exists(L) else ''; g=g[g.rfind('bsp_ultra loaded md5'):]; print('heapcheck_bad',re.findall(r'heapcheck_bad=(\d+)',g)[-1:],[l[:300] for l in re.findall(r'(?m)^.*(?:CRASH AV|CRASH UNH|CRT invalid|ARGCHK (?:MISS|EXTRA|summ)).*$',g)][-6:])
h=R+r'\cases\bsp_r4host.log'; print([l.strip()[:120] for l in open(h,errors='replace') if 'exit code' in l][-1:] if os.path.exists(h) else 'no host log')
from PIL import Image
P=sorted(glob.glob(R+r'\shots\*.png'),key=os.path.getmtime)
if P:
    W=Image.new('RGB',(640*3,360*((len(P)+2)//3)))
    for i,f in enumerate(P): W.paste(Image.open(f).convert('RGB').resize((640,360)),(i%3*640,i//3*360))
    W.save(rf'C:\BSP\Battlestation Pacifics\MOD\analysis\autotest_sheets\{k}.png')
