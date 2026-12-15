# calls from our readable C++ to exe functions that take an argument in eax / ebx / esi / edi: the plain call helpers (This, call_v, call_i, thiscall<>, ...) pass only ecx / edx.
# python tests/regargs.py   reads fn_tools\ctx.py for the register list
import re,os,sys,subprocess,json
C=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,C); import port
src=set()
for m in port.MOD.values():
    for f in [m.get('src')]+m.get('extra',[]):
        if f: src.add(C+'/gen_src/'+f)
    for i in m['inc']:
        d=C+'/gen_src/'+i
        if os.path.isdir(d) and i.startswith('modules') : src|={d+'/'+f for f in os.listdir(d) if f.endswith(('.h','.cpp','.inc'))}
for d in os.listdir(C+'/gen_src/modules'):
    for s in('src','include','ai','planner',''):
        p=C+'/gen_src/modules/'+d+'/'+s
        if os.path.isdir(p) and d in('lua_cpp','gui','effect','model_anim','camera_input','weapon','b8'): src|={p+'/'+f for f in os.listdir(p) if f.endswith(('.h','.cpp','.inc'))}
pat=re.compile(r'(?:This|Cdecl|Std|Fast|thiscall|fastcall|stdcall|cdecl_|call_v|call_i|call_edx|call_f|GuestFn)\b[^;\n]{0,90}?\b0x0*([4-9A-C][0-9A-F]{5})u?\b',re.I)
K=re.compile(r'constexpr\s+u?\w+\s+(\w+)\s*=\s*0x0*([4-9A-C][0-9A-F]{5})u?\s*[,;]'); hits={}
for f in sorted(src):
    if 'lift' in f or not os.path.isfile(f): continue
    for i,l in enumerate(open(f,encoding='latin1')):
        l=l.split('//')[0]
        for m in pat.finditer(l): hits.setdefault(int(m[1],16),[]).append((f[len(C)+9:],i+1,l.strip()[:130]))
        for m in re.finditer(r'(\w+)\s*=\s*0x0*([4-9A-C][0-9A-F]{5})u?\s*[,;]',l): hits.setdefault(int(m[2],16),[]).append((f[len(C)+9:],i+1,l.strip()[:130]))
print(len(src),'files',len(hits),'called addresses'); json.dump({'%X'%k:v for k,v in hits.items()},open(C+'/obj/t/calls.json','w'))
sys.path.insert(0,C+'/../../fn_tools'); import io,contextlib
sys.argv=['ctx.py','401010']
with contextlib.redirect_stdout(io.StringIO()):
    import ctx
from capstone import *
from capstone.x86 import *
B=open(C+'/../obj/bsp_guest.exe','rb').read(); md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True
FAM={'al':'eax','ah':'eax','ax':'eax','bl':'ebx','bh':'ebx','bx':'ebx','si':'esi','di':'edi','bp':'ebp'}
def real(v,r):                                                           # straight on from the entry: is the register read (not pushed, not cleared) before it is written
    for i in list(md.disasm(B[v-0x400000:v-0x400000+400],v))[:60]:
        rd,wr=i.regs_access(); rd={FAM.get(i.reg_name(x),i.reg_name(x)) for x in rd}; wr={FAM.get(i.reg_name(x),i.reg_name(x)) for x in wr}
        if i.mnemonic=='push' and i.op_str==r: continue
        if (i.mnemonic,i.op_str) in(('lea','%s, [%s]'%(r,r)),('mov','%s, %s'%(r,r))): continue    # padding
        if i.mnemonic=='or' and i.op_str.endswith('0xffffffff'): return ''
        if i.mnemonic in('xor','sub') and i.op_str=='%s, %s'%(r,r): return ''
        if r in rd: return '%X %s %s'%(i.address,i.mnemonic,i.op_str)
        if r in wr or i.mnemonic in('ret','jmp') or (i.mnemonic=='call' and r=='eax'): return ''
    return ''
n=0
for v in sorted(hits):
    try: d=ctx.get(v)
    except Exception: continue
    if not d: continue
    r={x.strip() for x in ctx.inputs(d)}&{'eax','ebx','esi','edi'}
    r={x for x in r if real(v,x)}
    if not r: continue
    u=[h for h in hits[v] if not re.search('Regs|r%s|%s'%('|'.join(r),'|'.join(r)),h[2])]
    if u: n+=1; print('%06X %-40s reads %-12s %d places: %s:%d %s'%(v,(d.get('name') or (ctx.NM.get(v) or [''])[0] or '')[:40],','.join(sorted(r)),len(u),u[0][0],u[0][1],u[0][2][:90]),'|',real(v,sorted(r)[0]))
print(n,'called functions read other registers')

# second part (14/12: four rows, all meant so - 4BCA80 and 57CB60 get 0 from the exe too, 955630 pose 0, CE1C00 keeps all registers): a call helper without ecx (third argument 0, Cdecl, Std) to a function that reads ecx / edx before it sets them
names={}; miss=set()
for f in sorted(src):
    if os.path.isfile(f) and 'lift' not in f:
        t=open(f,encoding='latin1').read()
        for m in re.finditer(r'\b(\w+)\s*=\s*0x0*([4-9A-C][0-9A-F]{5})u?\s*[,;]',t,re.I): names[m[1]]=int(m[2],16)
        for m in re.finditer(r'\b(?:call_[vifd]\w*\(e, (\w+), 0,|(?:Cdecl|Std)(?:<[^>]*>)?\((\w+))',t):
            k=m[1] or m[2]; v=int(k.rstrip('u'),16) if k.startswith('0x') else names.get(k)
            if v and 0x401000<=v<0xCE3000:
                w=[(x,real(v,x)) for x in('ecx','edx') if real(v,x)]
                if w: miss.add((v,f[len(C)+9:],t.count('\n',0,m.start())+1,w[0][0],w[0][1]))
for q in sorted(miss): print('%06X %s:%d %s: %s'%q)
print(len(miss),'calls without ecx / edx to functions that read it')
