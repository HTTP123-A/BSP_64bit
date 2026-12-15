# match.py [--own DIR] - virtual calls: each clean function against the exe function it stands in (slot offset, number of argument words). Reads obj/argc.pkl (clean.py); writes the list.
# A helper without an address of its own (inline wrapper) is judged at the functions that use it; a slot that the function itself does not call is looked for in what that exe function calls.
import re,sys,os,pickle,collections,bisect,glob
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G); sys.setrecursionlimit(10000)
OWN=sys.argv[sys.argv.index('--own')+1] if '--own' in sys.argv else 'clean/own'
out,unres=pickle.load(open('obj/argc.pkl','rb')); SL=pickle.load(open('obj/argc_slots.pkl','rb'))
REG=collections.defaultdict(set); T={}
BAD={'if','for','while','switch','return','void','auto','nullptr','static_cast','uint32_t','float','double','GAME_MEMBER','reinterpret_cast'}
HD=re.compile(r'^[ \t]*//[^\n]{0,12}?\b(?:0x|0x00|00)([4-9A-Ca-c][0-9A-Fa-f]{5})\b',re.M)
DF=re.compile(r'^[ \t]*(?:template\s*<[^\n{};]*?>\s*)?(?:inline\s+|static\s+|__declspec\(\w+\)\s+|constexpr\s+)*[\w:<>*&, ]+?[ *&](?:__\w+\s+)?(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{',re.M)
for r in('clean/gen_src',OWN):
    for f in glob.glob(r+'/**/*',recursive=True):
        f=f.replace('\\','/')
        if not f.endswith(('.h','.cpp','.inc')) or 'lift' in f: continue
        t=open(f,encoding='utf8',errors='replace').read()
        for l in t.split('\n'):
            if l.lstrip().startswith('//'): continue
            for m in re.finditer(r'\b0x(?:00)?([4-9A-Ca-c][0-9A-Fa-f]{5})u?\s*[,:)]([^;]{3,220})',l):
                for n in re.findall(r'[&\s(,:]([A-Za-z_]\w{4,})\b',m.group(2)): REG[n].add(int(m.group(1),16))
        T[f]=(t,[(m.start(),int(m.group(1),16)) for m in HD.finditer(t)],[(m.start(),m.group(1)) for m in DF.finditer(t) if m.group(1) not in BAD])
SRC={os.path.dirname(f) for f,*_ in out}
USE=collections.defaultdict(set)      # name -> places (file, function index) that use it
for f,(t,h,d) in T.items():
    for i,(a,n) in enumerate(d):
        b=d[i+1][0] if i+1<len(d) else len(t)
        for w in set(re.findall(r'\b([A-Za-z_]\w{3,})\s*(?:<[^<>;{}]*>)?\s*\(',t[a:b])): 
            if w!=n: USE[w].add((f,i))
grp=lambda f:'/'.join(f.split('/')[:4]) if f.startswith('clean/gen_src') else OWN
def ext(f,i):
    n=T[f][2][i][1]; m=re.search(r'_(?:0x|sub_|b|c|e)?([4-9a-cA-C][0-9a-fA-F]{5})(?:_t|_body|_impl|_core|_x64)?$',n); a=T[f][2][i][0]; va=set()
    if m: return {int(m.group(1),16)}
    va=set(REG.get(n,()))
    if len(va)>8: va=set()
    h=T[f][1]; j=bisect.bisect(h,(a,1<<40))-1; prev=T[f][2][i-1][0] if i else 0
    if j>=0 and h[j][0]>=prev and not va: va={h[j][1]}     # a heading between the function before and this one
    return va
def owners(f,i,seen,dep=0):
    if (f,i) in seen or dep>4: return set()
    seen.add((f,i)); va=ext(f,i)
    if va: return va
    r=set()
    u=[x for x in USE.get(T[f][2][i][1],()) if grp(x[0])==grp(f)]
    if len(u)>60: return set()
    for g,j in u: r|=owners(g,j,seen,dep+1)
    return r
C={}
def calls(va):
    if va not in C:
        try: C[va]=exe.calls(va,SL)
        except Exception as e: C[va]=None
    return C[va]
def sites(va,x):
    c=calls(va); r=[(a,p) for a,k,t,p in c or () if k=='v' and t==x]
    if r: return r,0
    for g in {t for a,k,t,p in c or () if k=='d' and t and exe.text(t)}: r+=[(a,p) for a,k,t,p in calls(g) or () if k=='v' and t==x]
    return r,1
res=collections.defaultdict(list)
for f,l,pos,n,(k,x),w,odd in out:
    if k!='v' or f not in T: continue
    d=T[f][2]; i=bisect.bisect(d,(pos,'~'))-1
    va=owners(f,i,set()) if i>=0 else set(); name=d[i][1] if i>=0 else ''
    if not va: res['NOFUNC'].append((f,l,va,name,x,w,[])); continue
    S=[]; dd=1
    for v in va:
        s,e=sites(v,x); S+=s; dd=min(dd,e if s else 1)
    if not S: res['NOSLOT'].append((f,l,va,name,x,w,[])); continue
    q=[p for a,p in S]; e=[('%X'%a,sorted(p)) for a,p in S]
    key='right' if any(p=={4*w} for p in q) else 'WRONG' if not any(4*w in p for p in q) else 'OPEN'
    res[key].append((f,l,va,name,x,w,e))
print({k:len(v) for k,v in res.items()})
pickle.dump(dict(res),open('obj/argm.pkl','wb'))
for k in res:
    if k=='right': continue
    print('=====',k,len(res[k]))
    for f,l,va,name,x,w,s in sorted(res[k],key=lambda r:r[:2]): print('%s:%d %s %s slot %X words %d %s | %s'%(f.replace('clean/gen_src/',''),l,','.join('%X'%v for v in sorted(va)[:4]),name,x,w,str(s)[:200],T[f][0].split('\n')[l-1].strip()[:130]))
