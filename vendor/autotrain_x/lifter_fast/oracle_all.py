# oracle_all.py [from] : every function of the fast set (game_fast2/gen) through oracle.py, 4,000 at a time, results obj/fast/all/NN.tsv; can be stopped and started again. Idle priority, OJ processes (default 5). Summary: obj/fast/all/sum.txt
import sys,os,re,glob,subprocess,collections
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/..'); O='obj/fast/all'; os.makedirs(O,exist_ok=True)
V=sorted({int(v,16) for f in glob.glob('game_fast2/gen/g_*.cpp') if 'table' not in f for v in re.findall(r'^void f_(\w{8})\(Cpu& c\) \{',open(f).read(),re.M)}); V=[v for v in V if v<0xBF6000]; print(len(V),'functions')
for k in range(0,len(V),4000):
    r='%s/%02d.tsv'%(O,k//4000)
    if os.path.exists(r): continue
    open(O+'/list.txt','w').write('\n'.join('%08X'%v for v in V[k:k+4000]))
    x=subprocess.run([sys.executable,'-B','lifter_fast/oracle.py',O+'/list.txt'],env=dict(os.environ,ORAD='oraall',OJ=os.environ.get('OJ','5')),capture_output=True,text=True,creationflags=0x08000040); open(O+'/%02d.log'%(k//4000),'w').write(x.stdout+x.stderr)
    if 'with a verdict' in x.stdout: os.replace('obj/fast/oraall/result.tsv',r)
    c=collections.Counter(l.split('\t')[3] for f in glob.glob(O+'/*.tsv') for l in open(f,encoding='utf-8')); open(O+'/sum.txt','w').write(str(c)+'\n'); print(k//4000,x.returncode,c,flush=True)
