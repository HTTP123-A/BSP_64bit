# python save5q.py NAME COPY [PRIO] [MISSION] [PROFILE] : stage 5 on the laptop (scenario save5.ps1: option, checkpoint, quit, start again). Sheet in analysis\autotest_sheets. Ends after 6 h
import sys,glob,time,re,os
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
from PIL import Image
k,c=sys.argv[1:3]; pr=float(sys.argv[3]) if len(sys.argv)>3 else 445; m=sys.argv[4] if len(sys.argv)>4 else 'JM03'; t0=time.time(); s=G.gate_spec(k,c,'laptop',pr); pf=sys.argv[5] if len(sys.argv)>5 else ''; s['game_dir'].update(script='analysis/automation/scenarios/save5'+(sys.argv[6] if len(sys.argv)>6 else 'b' if pf else '')+'.ps1',args=f'-Run {k.lower()} -Label {k.lower()} -Mission {m}'+(f' -ProfileFile {pf}' if pf else ''),timeout_min=35); s['game_dir']['exclude']+=['crash_unhandled.txt','hook_calls.tsv']
s['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':['s5_bad==0']}; G.put(s,G.SIDE); print(time.strftime('%H:%M:%S'),'queued',flush=True)
while not glob.glob(G.REP+rf'\{k}_2*.md'):
    if time.time()-t0>21600: sys.exit('time limit')
    time.sleep(4)
R=G.MOD+rf'\analysis\campaign_matrix\{k.lower()}'; print(time.strftime('%H:%M:%S'),G.report(k,t0).splitlines()[0]); print(open(R+r'\save5.txt',encoding='utf-8-sig').read()[-1800:])
L=R+r'\cases\bsp_ultra.log'; g=open(L,errors='replace').read() if os.path.exists(L) else ''; g=g[g.rfind('bsp_ultra loaded md5'):]; print(g[:60],'heapcheck_bad',re.findall(r'heapcheck_bad=(\d+)',g)[-1:],[l[:300] for l in re.findall(r'(?m)^.*(?:CRASH AV|CRASH UNH|ARGCHK summ).*$',g)][-4:])
P=sorted(glob.glob(R+r'\shots\*.png')); W=Image.new('RGB',(1920,270*((len(P)+3)//4)))
for i,f in enumerate(P): W.paste(Image.open(f).convert('RGB').resize((480,270)),(i%4*480,i//4*270))
W.save(G.MOD+rf'\analysis\autotest_sheets\{k}.png')
