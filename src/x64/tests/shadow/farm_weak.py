# farm_weak.py JOB PROGRAM_ON_BIG WANT.lst [DRIVERS.lst] : real recorded calls (w) and calls by the exe's own callers on real objects (v) for the functions of WANT, four battles, through the farm. JOB must begin with real
import subprocess,sys,os
W=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..').replace('\\','/')+'/'; O=W+'obj/shadow/farm/'; B='big:/home/phuong/bsp_ci/agents/shadow/'; job,prog,want=sys.argv[1:4]; dr=sys.argv[4] if len(sys.argv)>4 else O+'drivers.lst'
D=[l.strip() for l in open(dr) if l.strip()]; n=180; C=[D[i::len(D)//n+1] for i in range(len(D)//n+1)]; P=[]
for x in('ijn15b','usn15b','ijn11b','ijn01b'):
    for s in(3,2): P.append(f'prog0 w {x} {s} w_{x}{s} 00401000')
for k,c in enumerate(C):
    for x in('ijn15b','usn15b','ijn11b','ijn01b'): P.append(f'prog0 v {x} 3 v_{x}3_{k} '+','.join(c))
f=O+'p_'+job+'.txt'; open(f,'w',newline='\n').write('\n'.join(P)+'\n')
F=['prog0='+B+prog,'want.lst='+os.path.abspath(want)]+['fn_ora/%s=big:/home/phuong/bsp_ci/agents/fn_ora/%s'%(a,a) for a in('bsp_hybrid.exe','recipes.txt','dict.txt')]+[W+'tests/shadow/linux/piece.sh',W+'tests/shadow/linux/readers.tsv']
F+=[f'{x}/{a}={B}{x}/{a}' for x in('ijn15b','usn15b','ijn11b','ijn01b') for a in('pages.bin','functions.tsv','stubs.tsv','mem_2.idx','mem_3.idx','calls_2.bin','calls_3.bin')]
r=subprocess.run([sys.executable,W+'../../../tools/farm/farm.py','put',job,'bash piece.sh {piece}',*F,'--pieces',f,'--cores','4','--need','4','--limit','1200','--on','a40','--who','a1d8'],capture_output=True,text=True,encoding='utf8',errors='replace',creationflags=0x08000000); print(len(P),'pieces',r.stdout[-400:],r.stderr[-800:])
