# typed.py [--own DIR] - virtual calls on Unit / Gun against the tables of these classes, and the addresses handed to the templates of shared/library_*.h against ret n.
import sys,os,pickle,re,collections,glob
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
OWN=sys.argv[sys.argv.index('--own')+1] if '--own' in sys.argv else 'clean/own'
out,_=pickle.load(open('obj/argc.pkl','rb')); VT=sorted(exe.vtables())
def word(a):
    try: return exe.u32(a)
    except Exception: return 0
unit=[v for v in VT if word(v+0x16C)==0x8162B0]
every=lambda v,n: all(exe.text(word(v+4*i)) for i in range(n))
gunfn=collections.Counter(word(v+0x1E8) for v in VT if v not in unit and every(v,0x1E8//4+1)); print('units',len(unit),' tables with slot 1E8:',[('%X'%k,n) for k,n in gunfn.most_common(12)])
gun=[v for v in VT if v not in unit and every(v,0x21C//4+1) and word(v+0x5C)==word([u for u in VT if every(u,0x21C//4+1) and u not in unit][0]+0x5C)]
big=[v for v in VT if v not in unit and every(v,0x1E8//4+1)]
def at(T,o):
    c=collections.Counter()
    for v in T:
        f=word(v+o)
        if exe.text(f):
            for p in exe.pops(f): c[p]+=1
    return dict(c)
R=re.compile(r'\b(?:const\s+)?(Unit|Entity|Ship|Plane|Gun|GameUnit)\s*\*|unit|Unit|ship|plane|gun|rack|owner|controlled')
n=0
for f,l,pos,nm,(k,x),w,odd in sorted(out,key=lambda r:r[:2]):
    if k!='v': continue
    t=open(f,encoding='utf8',errors='replace').read().split('\n'); s=t[l-1].strip()
    m=R.search(s)
    if not m: continue
    isgun=bool(re.search(r'\b(Gun|gun|rack)\b',s)); a=at(unit,x); b=at(big,x); n+=1
    if isgun: a=b
    if 4*w not in a: print('%s:%d slot %X w%d  units %s others %s | %s'%(f.split('merge/')[-1].replace('clean/gen_src/modules/',''),l,x,w,at(unit,x),b,s[:150]))
print('looked at',n)
# ---- templates of shared/: which parameter is a function and how many words it is given
SP={'insertOne':{0:4},'appendSlow':{0:4},'appendPlain':{1:4},'append':{2:4},'resize':{1:4,2:5},'fillByCopy':{1:1},'copyByCopy':{1:1},'handOnCopy':{0:4},'handOnBackward':{0:6},'insertRange':{0:3,1:1},'resizeWords':{0:1},'appendReserved':{0:1},'destroyArray':{0:1},
 'linkNew':{1:5},'insertUnique':{2:4},'insertHint':{2:4},'valueOfName':{0:1,1:4},'EndByCall':{0:0},'EndTree':{1:5},'eraseRange':{0:1,1:0,2:3},'destroyTree':{0:5},'CopyByCall':{0:1},'copyBranch':{1:5},'copyInto':{1:2},'copyTree':{1:0,2:1},'deleteObject':{0:0},'deleteFromBase':{1:0},'getSingleton':{2:0},'takeObject':{1:1}}
K=collections.defaultdict(dict); TX={}
for f in glob.glob(OWN+'/**/*',recursive=True):
    if f.endswith(('.h','.cpp','.inc')):
        TX[f]=t=open(f,encoding='utf8',errors='replace').read()
        for m in re.finditer(r'\b([A-Za-z_]\w*)\s*=\s*(0[xX][0-9A-Fa-f]+)',t): K[m.group(1)][f]=int(m.group(2),0)
def val(x,f):
    x=x.strip(); m=re.fullmatch(r'0[xX][0-9A-Fa-f]+',x)
    if m: return {int(x,0)}
    d=K.get(x.split('::')[-1],{}); return {d[f]} if f in d else {v for g,v in d.items() if os.path.dirname(g)==os.path.dirname(f)} or set(d.values())
c=collections.Counter()
for f,t in TX.items():
    for m in re.finditer(r'\b(%s)<([^<>;(){}]*(?:<[^<>]*>[^<>;(){}]*)*)>'%'|'.join(SP),t):
        a=[x for x in re.split(r',(?![^<]*>)',m.group(2))]
        if 'template' in t[t.rfind('\n',0,m.start())+1:m.start()] and m.group(1) not in('EndByCall',): pass
        for i,n in SP[m.group(1)].items():
            if i>=len(a): c['short']+=1; continue
            v={x for x in val(a[i],f) if exe.text(x)}
            if not v: c['not resolved']+=1; print('  ?',os.path.basename(f),t.count('\n',0,m.start())+1,m.group(0)[:90]); continue
            p=set().union(*(exe.pops(x) for x in v)); c['right' if 4*n in p and len(p)==1 else 'plain ret' if p=={0} else 'LOOK']+=1
            if not(4*n in p and len(p)==1): print('%s:%d %s parameter %d words %d ret %s %s'%(os.path.relpath(f,OWN),t.count('\n',0,m.start())+1,m.group(0)[:100],i,n,p,['%X'%x for x in v]))
print('templates',dict(c))
