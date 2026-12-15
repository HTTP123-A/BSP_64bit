# scan_calls.py : which IDirect3DDevice9 methods the exe calls, from which function (static; device pointer = [x+1A10h]) -> out/d3d9_calls.tsv
# Linear walk of a function; a register is "device" after mov r,[x+1A10h], "vtable" after mov r,[device]; call [vtable+n] = method n/4.
import sys,re,os,capstone,collections
H=os.path.dirname(os.path.abspath(__file__)); G=os.path.dirname(os.path.dirname(H)); M=os.path.dirname(os.path.dirname(os.path.dirname(G)))
exe=open('C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe','rb').read()
pe=int.from_bytes(exe[0x3c:0x40],'little'); n=int.from_bytes(exe[pe+6:pe+8],'little'); o=pe+24+int.from_bytes(exe[pe+20:pe+22],'little')
S=[tuple(int.from_bytes(exe[o+40*i+k:o+40*i+k+4],'little') for k in(12,8,20,16)) for i in range(n)]
def rd(va,l):
    for v,vs,r,rs in S:
        if v<=va-0x400000<v+min(vs,rs): a=va-0x400000-v+r; return exe[a:a+l]
names=re.findall(r'M\((IDirect3D\w+), (\w+)\)',open(G+'/d3d9/d3d9_vtables.inc').read()); dev=[m for i,m in names if i=='IDirect3DDevice9']
fn={}
for l in open(M+'/agents/sub/fn_tools/data/exe_functions.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    try: fn[int(p[0],16)]=p
    except ValueError: pass
starts=sorted(fn)
import bisect
D3D='--d3d' in sys.argv; OFF=0x1990 if D3D else 0x1a10                      # --d3d: IDirect3D9 = [x+1990h]
if D3D: dev=[m for i,m in names if i=='IDirect3D9']
cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
out=[];sites=0
fs=sorted({int(l.split('\t')[1],16) for l in open(M+'/analysis/d3d9_inventory/device_field_sites.tsv').read().splitlines()[1:]})
if '--all' in sys.argv:   # every function of the exe that mentions 1A10h
    fs=[f for k,f in enumerate(starts) if (lambda b:b and (OFF.to_bytes(4,'little') in b or any(b[j]==0xE8 and (f+j+5+int.from_bytes(b[j+1:j+5],'little',signed=True))==0xB1FEF0 for j in range(len(b)-5))))(rd(f,min(0x8000,(starts[k+1] if k+1<len(starts) else f+64)-f)))]
for f in fs:
    k=bisect.bisect_right(starts,f); end=starts[k] if k<len(starts) else f+0x1000
    D,V,slots=set(),{},{}
    code=rd(f,min(end-f,0x8000))
    for i in cs.disasm(code,f):
        t=i.op_str; m=i.mnemonic
        if m=='call':
            q=re.match(r'dword ptr \[(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]$',t); q2=t in V and isinstance(V[t],int)
            if q and V.get(q[1])=='vt': s=int(q[2] or '0',0)//4; out.append((f,i.address,dev[s] if s<len(dev) else '?%d'%s))
            elif q2: out.append((f,i.address,dev[V[t]//4] if V[t]//4<len(dev) else '?'))
            for r in('eax','ecx','edx'): D.discard(r); V.pop(r,None)
            if t=='0xb1fef0' and not D3D: D.add('eax'); sites+=1
            continue
        w=re.match(r'(\w+), dword ptr \[(.+)\]$',t) if m=='mov' else None
        if w:
            r,a=w[1],w[2]; isD=a.endswith('+ 0x%x'%OFF); st=a.startswith(('esp','ebp')) and slots.get(a); b=re.match(r'(\w+)(?: \+ (0x[0-9a-f]+|\d+))?$',a)
            src=b and b[1]; nv='vt' if b and src in D and not b[2] else int(b[2] or '0',0) if b and V.get(src)=='vt' else None
            D.discard(r); V.pop(r,None)
            if isD: D.add(r); sites+=1
            elif nv is not None: V[r]=nv
            elif st: D.add(r)
            continue
        w=re.match(r'(\w+), (\w+)$',t)
        if m=='mov' and w: 
            D.discard(w[1]); 
            if w[2] in D: D.add(w[1])
            if w[2] in V: V[w[1]]=V[w[2]]
            else: V.pop(w[1],None)
            continue
        w=re.match(r'dword ptr \[(e[sb]p[^\]]*)\], (\w+)$',t)
        if m=='mov' and w: slots[w[1]]=w[2] in D; continue
        if m in('lea','xor','pop','add','sub','and','or'): r=t.split(',')[0]; D.discard(r); V.pop(r,None)
c=collections.Counter(x[2] for x in out)
print(len(fs),'functions,',sites,'device reads,',len(out),'method calls,',len(c),'different methods')
print(', '.join('%s %d'%x for x in c.most_common()))
open(G+'/out/d3d9_calls%s.tsv'%('_d3d' if D3D else ''),'w').write('function\tname\tsite\tmethod\n'+'\n'.join('%08X\t%s\t%08X\t%s'%(f,fn.get(f,['','?'])[1],a,m) for f,a,m in out))
got={x[0] for x in out}; print('functions without a found call:',' '.join('%X'%f for f in fs if f not in got))
