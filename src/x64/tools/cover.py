# coverage: which exe functions have no C++ (read only). Output ../out/uncovered.tsv + summary
import struct,re,os,bisect,collections,glob,csv,sys,pickle
import capstone
from capstone.x86 import *
MOD=r'C:\BSP\Battlestation Pacifics\MOD'; SRC=os.path.join(os.environ.get('BSP_SRC32',r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\src32'),'src')
raw=open(MOD+r'\..\_backup_KK_original\battlestationspacific.exe.orig','rb').read()
pe=struct.unpack_from('<I',raw,0x3c)[0]; ns=struct.unpack_from('<H',raw,pe+6)[0]; osz=struct.unpack_from('<H',raw,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+osz+40*i; n=raw[o:o+8].rstrip(b'\0').decode(); vs,va,rs,rp=struct.unpack_from('<4I',raw,o+8); secs.append((n,0x400000+va,vs,rs,rp))
print(secs)
def sec(n): return next(s for s in secs if s[0]==n)
t=sec('.text'); T0=t[1]; text=raw[t[4]:t[4]+min(t[2],t[3])]; T1=T0+len(text)
names={}
for l in open(MOD+r'\migrate\bsp_names.tsv',encoding='utf-8',errors='replace'):
    p=l.rstrip('\n').split('\t'); a=int(p[0],16)
    if T0<=a<T1: names[a]=p[1]
S=sorted(names)
def fn(a):
    k=bisect.bisect_right(S,a)-1
    return S[k] if k>=0 else None
# covered
hook=set(); called=collections.Counter(); mods={}
for f in glob.glob(MOD+r'\analysis\campaign_matrix\*\cases\hook_calls.tsv'):
    for r in csv.DictReader(open(f,encoding='utf-8-sig',errors='replace'),delimiter='\t'):
        try:a=int(r['va'],16)
        except: continue
        hook.add(a); mods.setdefault(a,r['module'])
        if (r['calls'] or '0').isdigit(): called[a]+=int(r['calls'])
body=set()
rx=re.compile(r'(?:CallRet|void|u32|double|float|int|bool|auto)\s+(?:x32::)?[A-Za-z]*_?[lf]_0*([0-9a-fA-F]{6,8})\s*\(')
rx2=re.compile(r'\{\s*0x0*([0-9a-fA-F]{6,8})u?\s*,\s*[&\w:]+')
for dp,dn,fs in os.walk(SRC):
    for f in fs:
        if f.endswith(('.h','.cpp','.inc')):
            s=open(os.path.join(dp,f),errors='replace').read()
            for m in rx.finditer(s): body.add(int(m[1],16))
            if re.search('table|sites|hooks|_game32|dcall_rows',f):
                for m in rx2.finditer(s): body.add(int(m[1],16))
cov={a for a in hook|body if a in names}
print('names',len(S),'hook',len(hook),'hook at fn start',len(hook&set(S)),'body',len(body&set(S)),'covered',len(cov), 'called>0',sum(1 for a in called if called[a]))
# call graph
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=False
pk='../out/graph.pkl'
if os.path.exists(pk): G,tak,insn,feat=pickle.load(open(pk,'rb'))
else:
    G={};tak={};insn={};feat={}
    for i,a in enumerate(S):
        e=S[i+1] if i+1<len(S) else T1
        c=set();k=set();n=0;ft=collections.Counter()
        for (ad,sz,mn,op) in md.disasm_lite(text[a-T0:e-T0],a):
            n+=1
            if mn=='call' or mn[0]=='j':
                if op.startswith('0x'):
                    x=int(op,16)
                    if not(a<=x<e): c.add(x)
                elif mn=='call': ft['icall']+=1
            elif '0x' in op:
                for h in re.findall(r'0x([0-9a-f]{6})\b',op):
                    x=int(h,16)
                    if x in names and 'ptr' not in op: k.add(x)
            if 'fs:' in op: ft['fs']+=1
            if mn in('fldcw','fnstcw','fstcw'): ft['cw']+=1
            if mn.startswith('lock') : ft['lock']+=1
        G[a]=c;tak[a]=k;insn[a]=n;feat[a]=ft
    pickle.dump((G,tak,insn,feat),open(pk,'wb'))
# vtable / data pointers
dataptr=set()
for n in('.rdata','.data'):
    s=sec(n);b=raw[s[4]:s[4]+min(s[2],s[3])]
    for o in range(0,len(b)-3,4):
        v=struct.unpack_from('<I',b,o)[0]
        if v in names: dataptr.add(v)
def closure(roots,blocked,taken=False):
    seen=set();st=list(roots)
    while st:
        a=st.pop()
        for x in G.get(a,())|(tak.get(a,set()) if taken else set()):
            f=fn(x)
            if f is None or f in seen or f in blocked: continue
            seen.add(f);st.append(f)
    return seen
roots={a for a in called if called[a] and a in names}
front={fn(x) for a in roots for x in G[a] if T0<=x<T1}-cov
clo=closure(roots,cov)
clo2=closure(cov,cov)
# dynamic evidence
live={}
for r in csv.reader((l for l in open(MOD+r'\native64\coverage\exe_live_functions.tsv',encoding='utf-8') if l[0]!='#'),delimiter='\t'):
    if r[0]!='address': live[int(r[0],16)]=(int(r[6]),int(r[7]))
samp=collections.Counter();onst=collections.Counter()
def iscall(r):
    o=r-T0
    if text[o-5]==0xE8: return True
    for l,m in((2,0xD0),(3,0x50),(6,0x90)):
        if text[o-l]==0xFF and (text[o-l+1]&0x38)==0x10: return True
    return text[o-6]==0xFF and text[o-5]==0x15
for p in glob.glob(MOD+r'\pipeline\reports\sampler_P*\*.bin'):
    b=open(p,'rb').read()
    for o in range(0,len(b)//48*48,48):
        r=struct.unpack_from('<12I',b,o)
        if T0<=r[2]<T1: samp[fn(r[2])]+=1
        for x in r[3:]:
            if T0+8<=x<T1 and iscall(x): onst[fn(x)]+=1
def rep(t,s):
    u=s-cov; print(t,'total',len(s),'uncovered',len(u),'insns',sum(insn[a] for a in u))
rep('09/12 sampled on stack',{a for a in live if a in names})
rep('09/12 sampled self',{a for a in live if a in names and live[a][0]})
rep('12/12 sampler EIP',set(samp)); rep('12/12 sampler EIP or real return addr',set(samp)|set(onst))
print('frontier (direct callee of functions called in flights):',len(front),' closure:',len(clo),'insns',sum(insn[a] for a in clo),' closure from all covered',len(clo2),'insns',sum(insn[a] for a in clo2))
vt={a for a in dataptr if a not in cov}; print('in data/vtables uncovered',len(vt),'covered',len(dataptr&cov))
def cat(a):
    n=names[a]
    if n.startswith(('Unwind@','Catch@')) : return 'eh_funclet'
    if re.match(r'(?i)(lua[A-Z_]?|BSP_Lua51|BSP_lua)',n): return 'lua?'
    return 'lib' if a>=0xBF6000 else 'game'
# link-order bands
U=clo|{a for a in live if a in names and a not in cov}|((set(samp)|set(onst))-cov)
with open('../out/uncovered.tsv','w') as f:
    f.write('va\tname\tinsns\tin_static_closure\tlive0912_self\tlive0912_seen\tsampler1212_self\tsampler1212_stack\tcov_callers\tindirect_calls\tfs\tcw\tvtable\n')
    cc=collections.Counter()
    for a in cov:
        for x in G[a]: cc[x]+=1
    for a in sorted(U): f.write('%08X\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n'%(a,names[a],insn[a],a in clo,*live.get(a,(0,0)),samp[a],onst[a],cc[a],feat[a]['icall'],feat[a]['fs'],feat[a]['cw'],a in dataptr))
h=collections.Counter()
for a in U: h[a>>16]+=1
print('U',len(U),'insns',sum(insn[a] for a in U)); print(' '.join('%02X:%d'%(k,v) for k,v in sorted(h.items())))
pickle.dump((names,cov,U,clo,live,samp,onst,called,hook,body,dataptr),open('../out/cov.pkl','wb'))
