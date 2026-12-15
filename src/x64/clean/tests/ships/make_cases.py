"""make_cases.py: reads own/ships (types, tables of replacements, calls) and the machine code of the exe (fn_tools/ctx.py), and writes cases_gen.h for ships_test.cpp:
  which fields of which type every made-up object has, the arguments of each function, and a note taker for every function that the tested ones call.
The machine code is kept in obj/asm.json, so a second run is fast."""
import re,glob,json,os,sys,subprocess
from concurrent.futures import ThreadPoolExecutor
H=os.path.dirname(os.path.abspath(__file__)); C=os.path.abspath(H+'/../..'); CTX=os.path.abspath(C+'/../../fn_tools/ctx.py'); rd=lambda f:open(f,encoding='utf8',errors='replace').read()
noc=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
heads=[C+'/own/script/types.h']+[C+'/own/ships/'+f for f in('ship_types.h','site_types.h','sight_types.h')]; cpps=sorted(glob.glob(C+'/own/ships/*.cpp')); calls=[C+'/own/script/calls.h',C+'/own/ships/ship_calls.h',C+'/own/ships/site_types.h']
# ---- types
SC={'float':('f',4),'s32':('i',4),'int32_t':('i',4),'u32':('u',4),'uint32_t':('u',4),'u8':('b',1),'uint8_t':('b',1),'bool':('b',1),'char':('b',1),'int16_t':('h',2),'uint16_t':('h',2),'Kind':('i',4)}
const={'kLaunchSlots':10,'kOrders':10,'kRepairKinds':6,'kPlayers':8,'kRoles':9,'kSides':3,'kCategories':97,'kContacts':8,'kOrderSlots':2}
structs={}
def body(t,i):
    d=0
    for k in range(i,len(t)):
        d+=(t[k]=='{')-(t[k]=='}')
        if d==0: return t[i+1:k],k
def collect(t):
    for m in re.finditer(r'\bstruct (\w+)\s*(?:final\s*)?(?::\s*(?:public )?([\w<>]+)\s*)?\{',t):
        b,_=body(t,m.end()-1)
        if len(b)>=0: structs[m[1]]=(m[2],b)
    for m in re.finditer(r'\benum (?:class )?(\w+)\s*:\s*(\w+)',t): SC.setdefault(m[1],SC.get(m[2],('i',4)))
arrays={}
for f in heads+cpps:
    collect(noc(rd(f)))
    for m in re.finditer(r'using (\w+) = (\w+)\[(\w+)\];',noc(rd(f))): arrays[m[1]]=(m[2],int(const.get(m[3],m[3])))
structs['Vec3']=(None,'float x,y,z;'); structs['Box']=(None,'float v[6];'); structs['Matrix']=(None,'float v[16];'); structs['String']=(None,'')
def split(s):                                        # at top level commas
    o=[];d=0;c=''
    for ch in s:
        if ch in '<([{': d+=1
        if ch in '>)]}': d-=1
        if ch==',' and d==0: o.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return o
memo={}
def clean(t): return re.sub(r'\b(const|struct|game::|script::|volatile)\b|game::|script::','',t).strip()
def lay(ty):                                         # -> (size,[(offset,kind,target)])
    ty=clean(ty)
    if ty in memo: return memo[ty]
    memo[ty]=(0x40,[])
    m=re.match(r'(Ref|Counted)<(.*)>$',ty)
    if ty in SC: r=(SC[ty][1],[(0,SC[ty][0],'')])
    elif ty in arrays:
        s,x=lay(arrays[ty][0]); r=(s*arrays[ty][1],[(i*s+o,k,t) for i in range(arrays[ty][1]) for o,k,t in x])
    elif m: r=(4,[(0,'p',clean(m[2]))])
    elif ty.endswith('*'): r=(4,[(0,'p',clean(ty[:-1]))])
    elif ty=='String': r=(8,[(0,'s','')])
    elif re.match(r'Vector<',ty): r=(16,[(4,'v',clean(ty[7:-1]))])
    elif ty in structs:
        base,b=structs[ty]; fs=[]; size=0
        if base and base in structs: size,x=lay(base); fs+=x
        b2=b; hit=False
        for m in re.finditer(r'\b(FIELD|MORE)\(',b):
            hit=True; e=b.index(');',m.end()) if ');' in b[m.end():] else len(b)
            p=split(b[m.end():e]); off=int(p[0].replace(' ',''),16) if p[0].startswith('0x') else 0
            am=re.match(r'(\w+)(?:\[(\w+)\])?',p[2]); n=const.get(am[2],None) if am[2] and not am[2].isdigit() else int(am[2] or 1)
            s,x=lay(p[1]); name=am[1]
            for i in range(n or 1): fs+=[(off+i*s+o,k,t if t!='' or k in'ps' else '') if False else (off+i*s+o,k+('P' if k=='f' and re.search('Speed$|econds$|Pause$',name) else 'A' if k=='p' and re.search('Class$',name) else 'S' if name=='soundingStep' else 'F' if name=='firesEnd' else 'R' if name in('current','newest') else 'E' if name.endswith('End') and k=='p' else 'N' if re.match('next|previous$',name) and k=='p' else 'C' if re.search('ount$|size$',name) and k=='i' else ''),t) for o,k,t in x]
            size=max(size,off+s*(n or 1))
        if not hit:
            flat=re.sub(r'\([^()]*\)\s*(const)?\s*(:[^{;]*)?\{[^{}]*(\{[^{}]*\}[^{}]*)*\}','',b); flat=re.sub(r'\b(static|using|explicit|template)\b[^;]*;','',flat)
            for st in flat.split(';'):
                st=' '.join(st.split())
                m=re.match(r'((?:const )?(?:struct )?[\w:]+(?:<.*>)?)\s+(\w.*)$',st)
                if not m or '(' in st or '=' in st and False: continue
                s,x=lay(m[1])
                for d in split(m[2]):
                    am=re.match(r'(\w+)(?:\[(\w+)\])?',d)
                    if not am: continue
                    n=int(am[2]) if (am[2] or '1').isdigit() and am[2] else const.get(am[2],1)
                    if s>1 and size%min(s,4): size+=min(s,4)-size%min(s,4)
                    for i in range(n): fs+=[(size+i*s+o,k+('P' if k=='f' and re.search('Speed$|econds$|Pause$',am[1]) else 'F' if am[1]=='firesEnd' else 'R' if am[1] in('current','newest') else 'E' if am[1].endswith('End') and k=='p' else 'N' if re.match('next|previous$',am[1]) and k=='p' else 'C' if re.search('ount$',am[1]) and k=='i' else ''),t) for o,k,t in x]
                    size+=s*n
            size=(size+3)//4*4
        r=(size,fs)
    else: r=(0x40,[])
    memo[ty]=r; return r
# ---- the machine code
store=C+'/obj/asm.json'; asm=json.load(open(store)) if os.path.exists(store) else {}
ctx=None
def context(va):                                     # what "ctx.py VA --asm --full" prints, without a new process for each function
    global ctx
    import io,contextlib
    keep=sys.argv; out=type('Text',(io.StringIO,),{'reconfigure':lambda s,**k:None})()
    try:
        with contextlib.redirect_stdout(out):
            if ctx is None:
                import importlib.util
                sys.argv=['ctx.py']; s=importlib.util.spec_from_file_location('ctx_tool',CTX); ctx=importlib.util.module_from_spec(s); s.loader.exec_module(ctx); out.truncate(0); out.seek(0)
            sys.argv=['ctx.py',va,'--asm','--full']; ctx.main()
    finally: sys.argv=keep
    return out.getvalue()
def need(vas):
    vas=[v for v in vas if v not in asm]
    for v in vas:
        ls=context(v).splitlines(); asm[v]={'abi':next((l for l in ls if l.startswith('ABI')),''),'name':ls[0] if ls else '','body':[re.sub(r'\s+',' ',l[9:]).strip() for l in ls if re.match(r'^[ >][0-9A-F]{6} ',l)]}
    if vas: json.dump(asm,open(store,'w'))
rows=[]
for f in cpps:
    t=noc(rd(f))
    for m in re.finditer(r'\{0x([0-9A-F]+), "(\w+)", "(\w+)", GAME_(\w+)\(+([\w:<>, ]+?)\)+\}',t): rows.append((m[1],m[2],m[3],m[4],m[5],f,t))
need([r[0] for r in rows])
tested={r[0] for r in rows}
real=tested|set('80E490 87B460 80FF80 80FA50 80FFD0 414E10 4155B0 744020 4B52F0 440490 440A30 484620 415510 411EB0 411EE0 B6DB60 C32430 C357D0 42ED50 B64640 419010 93B300 81C940 93BA80 41DD20 B63D50 415690 815440 822460 4C1570 6F1EE0 6F1F00 803510 42AC60 4D4A50 42B2F0 BF701A 4134F0 413920 4142E0 414260 414DB0 427EB0 42D7E0 427A90 42E8A0 BF6713 BF681B BF55BE BF79F0 BF7680 BF65AC BF6989 41DD40 41E870 419CC0 BD1510 BF7FBF 425850 438E10 BF7030 437F30 484540 4837D0 BF6AA0 C0AE60 4845D0 75B430 438B10 6BC0C0 BD2FC0 BD2F10 41DC90 BF8060 4A0E40 6F22B0 6F22F0 82ADA0 82E890 82E850 82ECB0'.split())
callee=set(); floaty=set()
for a in tested:
    b=asm[a]['body']
    for i,l in enumerate(b):
        m=re.match(r'(?:call|jmp) 0x([0-9a-f]+)',l)
        if not m: continue
        v=m[1].upper()
        if l.startswith('jmp') and any(False for _ in ()): continue
        if l.startswith('jmp') and '{' not in l and ';' not in l: continue
        callee.add(v)
        n=next((x for x in b[i+1:i+4] if re.match(r'f\w+',x)),'')
        if l.startswith('call') and i+1<len(b) and re.match(r'(fstp|fcom|fadd|fmul|fsub|fdiv|fst |fxch|fabs|fchs)',b[i+1]): floaty.add(v)
need(sorted(callee))
alltext='\n'.join(noc(rd(f)) for f in calls+cpps); ret={}; args={}
for m in re.finditer(r'\b(thiscall|fastcall|stdcall_|cdecl_)<([^;(]*?), (?:0x([0-9A-F]+)|k\w+|[A-Z]+)>\(',alltext):
    if m[3]: ret[m[3]]=m[2]
def words(v):
    if v in('C48020','C48050','C47F60','C47F90','C47FC0'): return 1
    m=re.match(r'ABI: ret (\d+)',asm.get(v,{}).get('abi','')); return int(m[1])//4 if m else 0
stubs=[]; free2=set(); free=set(re.findall(r'\b(?:cdecl_|stdcall_)<[^;(]*?, 0x([0-9A-F]+)>',alltext))      # ecx means nothing to them
special=set('868420 8687C0 810630 952140 6F2C30 77C2A0 77C7B0 424C40 92D6A0 6BEFF0 72AB10x'.split())
for v in sorted(callee):
    if v in real or v in special: continue
    r=ret.get(v,''); k='kNumber' if r=='float' or (not r and v in floaty) else 'kYesNo' if r=='bool' else 'kAny'
    tgt=''
    m=re.match(r'(?:const )?(\w+)\*$',r)
    if m and m[1] not in('void','char','u8'): k='kObject'; tgt=m[1]
    if re.search(r'Construct(_|$| )',asm[v]['name'].split('   ')[0]): k='kSelf'
    if v=='827B90': k='kYesNo'
    if v in('939CB0','939F40','939F20','749D90','80FE10','761310','7EDEB0','7EDF00'): k='kSelf'
    if v in free: free2.add(v)
    stubs.append((v,words(v),k,tgt,re.sub(r'^== \w+ (BSP_)?|\s+\d+ instr.*','',asm[v]['name'])[:40]))
# ---- arguments of the tested functions
def params(fn,t):
    base=re.sub(r'<.*','',fn.split('::')[-1])
    m=re.search(r'(?:^|\n|\} |static |> )\s*(?:template <[^\n]*?> )?(?:inline |static |const )*([\w:<>]+[\*&]?(?: const)?[\*&]?) '+re.escape(base)+r'\(([^{;]*?)\)(?: const)? \{',t)
    if not m: return None
    return m[1],split(m[2])
def argkind(p):
    p=p.split('=')[0].strip(); nm=re.match(r'(.*?[\*& ])(\w+)$',p); ty=nm[1].strip() if nm and (nm[1].strip() not in('const',)) else p; ty=ty.strip()
    if nm and clean(nm[1])=='' : ty=p
    c=clean(ty)
    if re.match(r'char\s*\*',c): return ('c','')
    if c.replace(' ','') in('String*','String&'): return ('s','')
    if c.endswith('*') or c.endswith('&'): return ('p',clean(c[:-1]))
    if c in SC: return (SC[c][0],'')
    m=re.match(r'(Ref|Counted)<(.*)>',c)
    if m: return ('p',clean(m[2]))
    return ('u','')
cases=[]; skipped=[]
for a,mod,name,conv,fn,f,t in rows:
    p=params(fn,t)
    if not p: skipped.append((a,name)); continue
    ks=[argkind(x) for x in p[1]]; rt=clean(p[0]); rk='v' if rt=='void' else 'p' if rt.endswith('*') or rt.endswith('&') else SC.get(rt,('u',4))[0]
    ks=[('g','') if k[0]=='f' and 'econds' in p[1][i] else k for i,k in enumerate(ks)]
    ks=[('k','') if k[0]=='i' and re.search('category$',p[1][i]) else k for i,k in enumerate(ks)]
    if 'vehiclePart' in (p[1][0] if p[1] else ''): ks[0]=('V','LandingShip' if mod=='ship_landing' else 'Carrier')
    off={'825F20':0x310,'855420':0x310,'953CC0':0x310,'852B90':0x1E4,'758230':0x1188}.get(a,0x310)
    if a in('825F20','855420','953CC0','852B90','758230'): ks[0]=('V',{'825F20':'Submarine','855420':'Submarine','953CC0':'Fort','852B90':'Submarine','758230':'Carrier'}[a])
    cases.append((a,mod,name,conv,ks,rk,words(a),off))
# ---- output
types=['void']; index={'void':0}
def ti(t):
    t=clean(t)
    if t not in index: index[t]=len(types); types.append(t)
    return index[t]
for _,_,_,_,ks,_,_,_ in cases:
    for k,t in ks:
        if k in 'pV': ti(t)
for s in stubs:
    if s[3]: ti(s[3])
for t in('Game','Settings','World','Carrier','Submarine','LandingShip','Player'): ti(t)
fields=[]; i=0; info=[]
while i<len(types):
    size,fs=lay(types[i]); seen=set(); n0=len(fields)
    for o,k,t in sorted(fs,key=lambda x:(x[0],x[1]=='b')):
        if o in seen: continue
        seen.add(o); es=0
        if k[0] in 'pv':
            j=ti(t); es=lay(t)[0]
        else: j=0
        fields.append((o,k,j,es))
    info.append((types[i],size,n0,len(fields))); i+=1
o=['// made by make_cases.py from own/ships and the machine code; do not edit','#pragma once','struct FieldRow { u32 offset; char kind, more; u16 target; u32 elementSize; };','static const FieldRow kFields[] = {']
o+=["{0x%X,'%s','%s',%d,%d},"%(x,k[0],k[1] if len(k)>1 else ' ',j,es) for x,k,j,es in fields]+['};','struct TypeRow { const char* name; u32 size; int first, last; };','static const TypeRow kTypes[] = {']
o+=['{"%s",0x%X,%d,%d},'%x for x in info]+['};','struct CaseRow { u32 address; const char* module; const char* name; int convention; int words; char result; const char* kinds; int part; int types[12]; };','static const CaseRow kCases[] = {']
for a,mod,name,conv,ks,rk,w,off in cases: o.append('{0x%s,"%s","%s",%d,%d,\'%s\',"%s",%d,{%s}},'%(a,mod,name,{'REGISTERS':1,'STDCALL':2}.get(conv,0),w,rk,''.join(k for k,_ in ks),off,','.join(str(ti(t)) if k in'pV' else '0' for k,t in ks) or '0'))
o+=['};','enum : int { '+', '.join('kType%s = %d'%(t,index[t]) for t in types if re.match(r'^\w+$',t))+' };']
lits=sorted({m for f in cpps for m in re.findall(r'"([A-Za-z ]+)"',noc(rd(f))) if 2<len(m)<24}&set('SteeringJam EngineJam Explosion Periscope engine steering RunwayFailure HangarFailure attackmove launchairstrike settarget clearorders cleartarget hull firefighting weapons all spec'.split()))
o+=['static const char* const kWords[] = {'+','.join('"%s"'%x for x in lits)+',"other"};']
o+=['STUB(x%s, %d, %s, %d, 0);   // %s'%(v,w,{'kObject':'kAny','kSelf':'kAny'}.get(k,k),1 if v in free2 else 0,n) for v,w,k,t,n in stubs]
o+=['struct StubRow { u32 address; x32::Fn note; int object; };','static const StubRow kStubs[] = {']+['{0x%s, %s, %d},'%(v,'noteObject<&s_x%s, %d>'%(v,ti(t)) if k=='kObject' else 'noteSelf<&s_x%s>'%v if k=='kSelf' else 'noteSilent<&s_x%s>'%v if v in('852970','470510','8F2260','48E9F0','B6DB70','78CF20','51F460','92E5B0','92BE80','BF7CD1','4254B0','923BE0','7788B0','B67700','B677E0','B66290','B66270') else 'noteAll<&s_x%s>'%v,0) for v,w,k,t,n in stubs]+['};']
open(H+'/cases_gen.h','w',encoding='utf8',newline='\n').write('\n'.join(o)+'\n')
print(len(rows),'rows,',len(cases),'cases,',len(stubs),'note takers,',len(types),'types,',len(fields),'fields; by hand:',' '.join(a+':'+n for a,n in skipped))
