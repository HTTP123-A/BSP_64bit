# lost_patch.py (run in clean\): places where bsp_guest.exe differs from the original exe INSIDE a function that our C++ replaces. Each one is a repair that our C++ must do itself:
# 008C6990 and 00872790 had lost theirs (14 Dec 2026). Read the list by hand after every merge; it changes nothing.
import re,bisect,glob,capstone,csv
R='C:/BSP/BSP_Source/out/ref/'; a=open(R+'bsp.exe','rb').read(); b=open('../../../guest64/obj/bsp_guest.exe','rb').read(); m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
diff=[i for i in range(0x1000,0x8E1000) if a[i]!=b[i]]; sites=[]
for i in diff:
    if sites and i-sites[-1][1]<=5: sites[-1][1]=i
    else: sites.append([i,i])
fs=[]; nm={}
for l in open('../../../autocpp_names/functions.tsv',encoding='utf-8',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if re.match(r'0x[0-9A-Fa-f]{8}$',p[0]): v=int(p[0],16); nm[v]=p[1]
own={}
for f in glob.glob('own/**/*',recursive=True):
    if f.endswith(('.cpp','.inc')):
        for k in re.finditer(r'(?:\{|\()\s*0x(?:00)?([0-9A-Fa-f]{6})\s*,([^\n]*)',open(f,encoding='utf-8',errors='replace').read()):
            own.setdefault(int(k[1],16),[]).append((f,k[2][:60]))
S=sorted(set(nm)|set(own))
print(len(sites),'sites',len(nm),'names',len(own),'own')
for s,e in sites:
    va=s+0x400000; o=S[bisect.bisect_right(S,va)-1]
    if o not in own: continue
    st=next((x for x in range(s-6,s+1) if any(i.address<=va<i.address+i.size for i in [next(m.disasm(a[x:x+15],x+0x400000),None)] if i)),s)
    fa=lambda d:'; '.join('%s %s'%(i.mnemonic,i.op_str) for i in list(m.disasm(d[s:s+12],va))[:2])
    op=lambda d:next((('%s %s'%(i.mnemonic,i.op_str)) for x in (s-1,s) for i in [next(m.disasm(d[x:x+15],x+0x400000),None)] if i and i.mnemonic in('call','jmp')),fa(d))
    print('%08X in %08X %s | was %s | now %s | %s'%(va,o,nm.get(o,'')[:40],op(a)[:50],op(b)[:50],own[o][0][0]))
