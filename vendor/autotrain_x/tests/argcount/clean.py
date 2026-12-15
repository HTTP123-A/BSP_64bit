# clean.py [--own DIR] - every call of a game function in our C++ (gen_src\modules, gen_src\dll\features, own) compared with the exe (exe.py): number of argument words against ret n.
# Classes: FIXED wrong count for a known address; SLOT count that no table has at this slot; FUNC count that the exe function it stands in never has for this slot; CDECL arguments for a plain ret (checked at the exe's call places).
import re,glob,sys,os,collections,pickle,bisect
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
OWN=sys.argv[sys.argv.index('--own')+1] if '--own' in sys.argv else 'clean/own'; GEN='clean/gen_src'
fs=[f.replace('\\','/') for r in(GEN+'/modules',GEN+'/dll/features',OWN) for e in('h','cpp','inc') for f in glob.glob(r+'/**/*.'+e,recursive=True)]
fs=[f for f in fs if not re.search(r'_lift\d?/|/lift/|lifted|/tests?/|rl_|fx_lift|adapter64',f)]
def strip(t):   # comments and strings blanked, same length
    f=lambda m: re.sub(r'[^\n]',' ',m.group(0)) if m.group(0)[0]=='/' else '"'+' '*(len(m.group(0))-2)+'"'
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',f,t,flags=re.S)
RAW={f:open(f,encoding='utf8',errors='replace').read() for f in fs}; TXT={f:strip(t) for f,t in RAW.items()}
K=collections.defaultdict(dict)
for f,t in TXT.items():
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)[uU]?\s*[,;}\n]',t): K[m.group(1)].setdefault(f,int(m.group(2),0))
    for m in re.finditer(r'#define\s+(\w+)\s+\(?(0[xX][0-9A-Fa-f]+)[uU]?\)?',t): K[m.group(1)].setdefault(f,int(m.group(2),0))
def const(x,f):
    x=x.strip(); x=re.sub(r'(?:static_cast<[^<>]*>|\(u32\)|\(uint32_t\)|reinterpret_cast<[^<>]*>)','',x).strip()
    while x.startswith('(') and x.endswith(')'): x=x[1:-1].strip()
    m=re.fullmatch(r'(0[xX][0-9A-Fa-f]+|\d+)[uU]?[lL]?',x)
    if m: return int(m.group(1),0)
    m=re.fullmatch(r'(?:\w+::)*([A-Za-z_]\w*)',x)
    if m and m.group(1) in K:
        d=K[m.group(1)]; 
        if f in d: return d[f]
        if len(set(d.values()))==1: return next(iter(d.values()))
        p=os.path.dirname(f); c={v for g,v in d.items() if os.path.dirname(g)==p}
        if len(c)==1: return next(iter(c))
        q='/'.join(f.split('/')[:5]); c={v for g,v in d.items() if g.startswith(q)}
        if len(c)==1: return next(iter(c))
    return None
def close(t,i):   # i at an opening bracket -> index after its partner
    o=t[i]; c={'(':')','{':'}','<':'>','[':']'}[o]; n=0
    for j in range(i,min(len(t),i+60000)):
        if t[j]==o: n+=1
        elif t[j]==c and not(c=='>' and t[j-1]=='-'):
            n-=1
            if not n: return j+1
    return None
def split(s):
    r=[]; n=0; a=0; ang=0
    for i,ch in enumerate(s):
        if ch in'({[': n+=1
        elif ch in')}]': n-=1
        elif ch=='<' and re.search(r'(?:_cast|Ref|Vector|List|At|field|global|Ptr32|ptr|word|F|U|M)$',s[:i]): ang+=1
        elif ch=='>' and ang: ang-=1
        elif ch==',' and not n and not ang: r.append(s[a:i].strip()); a=i+1
    if s[a:].strip(): r.append(s[a:].strip())
    return r
def slot(x,f):   # ('v',offset) / ('d',va) / None
    c=const(x,f)
    if c is not None: return ('d',c) if exe.text(c) else None
    m=re.fullmatch(r'\s*(?:\w+::)?(?:vfn|vf|vslot|vfunc|virt|vt)\s*(\(.*\))\s*',x,re.S)
    if m:
        a=split(m.group(1)[1:-1])
        o=const(a[-1],f) if a else None
        if o is not None and o<0x400: return ('v',o)
    m=re.fullmatch(r'\s*(?:\w+\.)?(?:u32|r32|rd|U|M|w)\s*\((.*)\+\s*([\w:]+)\s*\)\s*',x,re.S)
    if m:
        o=const(m.group(2),f); b=m.group(1).strip()
        if o is not None and o<0x400: return ('v',o)
    m=re.fullmatch(r'\s*(?:\w+\.)?(?:u32|r32|rd|U|M)\s*\(((?:\w+\.)?(?:u32|r32|U|M)\s*\([^()]*\))\)\s*',x,re.S)
    if m: return ('v',0)
    return None
BR={'call','call_v','call_i','call_d','call_f','callf','call_x','call_fc','callr','callrf','callFloat','callRegisters','callFloatRegisters','callGame','call_edx','calls','call_inplace_'}
TP={'thiscall':1,'fastcall':2,'cdecl_':0,'stdcall_':0,'cdecl':0,'stdcall':0}
FE={'CallF':3,'Call':3,'CallI':3,'CallV':3}
VH={'vc','ar_vt','vci','vcf','vcv'}; ALIAS={}
for f,t in TXT.items():
    for m in re.finditer(r'inline\s+[\w:<>]+\s+(\w+)\s*\(([^()]*initializer_list<\w+>\s*(\w+)[^()]*)\)\s*(?:const\s*)?\{\s*(?:return\s+)?(?:\w+[.:]+)*(\w+)\s*\(',t):
        n=m.group(1); i=m.end()-1; e=close(t,i)
        if not e or n in BR or n in VH: continue
        a=split(t[i+1:e-1]); s=[slot(x,f) for x in a[:2]]; s=next((x for x in s if x),None)
        if s and m.group(3) in a: ALIAS.setdefault((n,os.path.dirname(f)),s)
WRAP={}   # templates that hand on a...: name -> (folder, target, parameters before a...)
for f,t in TXT.items():
    for m in re.finditer(r'template\s*<[^;{}]*?\.\.\.\s*\w+>\s*inline\s+[^;{}()]*?(\w+)\s*\(([^()]*)\)\s*\{\s*(?:return\s+)?(?:\w+::)*(thiscall|fastcall|cdecl_|stdcall_|vcall)\s*<([^;{}()]*)>\s*\(([^;{}()]*)\)',t):
        ta=split(m.group(4)); p=split(m.group(2)); a=split(m.group(5)); o=const(ta[1],f) if len(ta)>1 else None
        if o is None or not a or not a[-1].endswith('...'): continue
        skip=1 if m.group(3)=='vcall' else TP[m.group(3)]; WRAP.setdefault((m.group(1),'/'.join(f.split('/')[:4])),(('v' if m.group(3)=='vcall' else 'd',o),len(p)-1,len(a)-1-skip))
WN={n for n,_ in WRAP}
ALN={n for n,_ in ALIAS}
def words(L): return len(L), any(re.search(r'\b(double|u64|uint64_t|int64_t)\b|\.\.\.|\bd(?:bits)?\(',x) for x in L)
out=[]; unresolved=[]
for f,t in TXT.items():
    for m in re.finditer(r'\b(\w+)\s*(?=[<(])',t):
        n=m.group(1); i=m.end(); tgt=None
        if n not in BR and n not in TP and n not in('vcall','callVirtual','callVirtualFloat','callVirtualRegisters') and n not in FE and n not in ALN and n not in WN and n not in VH: continue
        ta=[]
        if t[i]=='<':
            e=close(t,i); 
            if not e or e>=len(t) or t[e:e+1]!='(': continue
            ta=split(t[i+1:e-1]); i=e
        e=close(t,i)
        if not e: continue
        a=split(t[i+1:e-1]); lead=t[max(0,m.start()-60):m.start()]; kind=n
        if re.search(r'\b(?:auto|void|double|float|u32|uint32_t|int|bool|R|Vm|s32|int32_t)\s+$',lead) and re.match(r'\s*(?:const\s*)?\{',t[e:e+12]) : continue      # a definition
        if n in WN and n not in BR and n not in TP:
            w=WRAP.get((n,'/'.join(f.split('/')[:4])))
            if not w: continue
            tgt=w[0]; L=a[w[1]:]+['0']*w[2]
        elif n in TP:
            if len(ta)<2: continue
            tgt=const(ta[1],f); tgt=('d',tgt) if tgt and exe.text(tgt) else None; L=a[TP[n]:]
        elif n=='vcall':
            if len(ta)<2: continue
            o=const(ta[1],f); tgt=('v',o) if o is not None else None; L=a[1:]
        elif n.startswith('callVirtual'):
            b=[x for x in a if x.startswith('{')]; p=[x for x in a if not x.startswith('{')]
            if p and p[0] in('c','d.c','*c'): p=p[1:]
            o=const(p[1],f) if len(p)>1 else None; tgt=('v',4*o) if o is not None else None; L=split(b[0][1:-1]) if b else []
            if not b and len(p)>2 and n!='callVirtualRegisters': continue
        elif n in VH:
            b=[x for x in a if x.startswith('{')]; p=[x for x in a if not x.startswith('{')]
            o=const(p[2],f) if len(p)>2 else None; tgt=('v',o) if o is not None and o<0x400 else None; L=split(b[0][1:-1]) if b else []
            if not b and len(p)>3: continue
        elif n in FE:
            if len(a)<2: continue
            tgt=slot(a[0],f); L=a[3:]
            if not '/dll/features/' in f or not tgt: continue
        else:
            if n in ALN and n not in BR:
                tgt=ALIAS.get((n,os.path.dirname(f)))
                if not tgt: continue
            else:
                tgt=next((s for s in (slot(x,f) for x in a[:3]) if s),None)
            b=[x for x in a if x.startswith('{')]
            if not b:
                if tgt and len(a)>(4 if n in BR else 2): continue
                if any(re.fullmatch(r'a|args|arguments|words|A|w',x) for x in a): continue
                L=[]
            else: L=split(b[0][1:-1])
        if any(x.endswith('...') for x in L) or any(re.match(r'(?:args|v)\b',x) for x in a[2:]): continue
        line=t.count('\n',0,m.start())+1; w,odd=words(L)
        if tgt is None: unresolved.append((f,line,n,a[:3])); continue
        out.append((f,line,m.start(),n,tgt,w,odd))
print('calls read:',len(out),' target not resolved:',len(unresolved))
pickle.dump((out,unresolved),open('obj/argc.pkl','wb'))
SL=None; P='obj/argc_slots.pkl'
if os.path.exists(P): SL=pickle.load(open(P,'rb'))
else: SL=exe.vt_slots()[0]; SL={k:dict(v) for k,v in SL.items()}; pickle.dump(SL,open(P,'wb'))
src=lambda f,l: RAW[f].split('\n')[l-1].strip()[:150]; sh=lambda f:f.replace(GEN+'/','')
nm={}; 
for l in open('../../../migrate/bsp_names.tsv',encoding='utf8',errors='replace'):
    q=l.split('\t')
    if re.fullmatch('[0-9A-Fa-f]{6,8}',q[0]): nm[int(q[0],16)]=q[1].strip()
R=collections.defaultdict(list)
for f,l,pos,n,(k,x),w,odd in out:
    if k=='d':
        p=exe.pops(x)
        if None in p: p=frozenset(q for q in p if q is not None)
        if not p: continue
        if 4*w in p: continue
        (R['CDECL'] if p=={0} else R['FIXED']).append((f,l,'%X'%x,w,sorted(str(q) for q in p),nm.get(x,''),odd))
    else:
        s=SL.get(x,{}); tot=sum(v for q,v in s.items())
        if not s: continue
        c=s.get(4*w,0)
        if c==0 : R['SLOT'].append((f,l,'slot %X'%x,w,s,'',odd))
        elif c<0.1*tot: R['RARE'].append((f,l,'slot %X'%x,w,s,'',odd))
for k in('FIXED','SLOT','RARE','CDECL'):
    print('=====',k,len(R[k]))
    if k!='CDECL' or '--all' in sys.argv:
        for f,l,x,w,p,name,odd in sorted(R[k]): print('%s:%d %s words %d exe %s %s%s | %s'%(sh(f),l,x,w,p,name,' (double?)' if odd else '',src(f,l)))
