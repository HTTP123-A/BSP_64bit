# uidis.py: annotated capstone listing of every UI/menu function of REMAINING_32BIT.md (read only). usage: python uidis.py
import sys,struct,re,csv,bisect,capstone,os
HERE=os.path.dirname(os.path.abspath(__file__)); NAMES_DIR=MOD=HERE+'/names'   # what the functions of the game are called
EXE=HERE+'/../../out/bsp_guest.exe'   # patches/image.py: bsp_hybrid.exe + everything the 32-bit game changes at run time
b=open(EXE,'rb').read()
pe=struct.unpack_from('<I',b,0x3c)[0];ns=struct.unpack_from('<H',b,pe+6)[0];opt=struct.unpack_from('<H',b,pe+20)[0]
base=struct.unpack_from('<I',b,pe+52)[0];secs=[]
for i in range(ns):
    o=pe+24+opt+40*i;vs,va,rs,ra=struct.unpack_from('<IIII',b,o+8);secs.append((va,max(vs,rs),ra,rs))
def off(v):
    r=v-base
    for va,sz,ra,rs in secs:
        if va<=r<va+rs: return ra+r-va
CODE=((0x401000,0xCE2137),(0x122F000,0x1230000),(0x1251000,0x1255000))   # .text, .ultra, .ultra2 (patches of ours, code + a few data words)
def code(v): return any(a<=v<e for a,e in CODE)
NAMES={}
for r in list(csv.reader(open(NAMES_DIR+'/names_by_subsystem.tsv',encoding='utf-8'),delimiter='\t'))[1:]:
    NAMES[int(r[0],16)]=r[2]
for _l in open(HERE+'/not_functions.txt',encoding='utf-8'):   # L 12/12: blocks inside a function, not functions
    _l=_l.split('#')[0].strip()
    if _l: NAMES.pop(int(_l,16),None)
STARTS=sorted(NAMES)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def sat(v):
    o=off(v)
    if o is None: return None
    e=b.find(b'\0',o); s=b[o:e]
    if 2<len(s)<60 and all(32<=c<127 for c in s): return s.decode()
def listing(v):
    i=bisect.bisect_right(STARTS,v); end=STARTS[i] if i<len(STARTS) else v+0x4000
    end=min(end,v+0x6000); o=off(v); out=[]; far=v
    for ins in md.disasm(b[o:o+end-v],v):
        cm=''
        for t in re.findall(r'0x[0-9a-f]{6,8}',ins.op_str):
            x=int(t,16)
            if x in NAMES and not ins.mnemonic.startswith('j'): cm+=' ; '+NAMES[x]; continue
            if x in NAMES and ins.mnemonic=='jmp': cm+=' ; '+NAMES[x]; continue
            f=off(x)
            if f is None: continue
            if ins.mnemonic.startswith('f') and 'dword ptr [0x' in ins.op_str: cm+=' ; f=%g'%struct.unpack_from('<f',b,f)[0]
            elif 'qword ptr [0x' in ins.op_str: cm+=' ; d=%r'%struct.unpack_from('<d',b,f)[0]
            elif ('ss' in ins.mnemonic or 'ps' in ins.mnemonic) and 'ptr [0x' in ins.op_str: cm+=' ; f=%g'%struct.unpack_from('<f',b,f)[0]
            elif 0xce3000<=x:
                s=sat(x)
                if s: cm+=' ; "%s"'%s
        if ins.mnemonic[0]=='j' or ins.mnemonic=='jmp':
            try:
                t=int(ins.op_str,16)
                if v<=t<end: far=max(far,t)
            except ValueError: pass
        out.append('%08x %-6s %s%s'%(ins.address,ins.mnemonic,ins.op_str,cm))
        if ins.mnemonic in('ret','jmp') and ins.address>=far:
            nx=ins.address+ins.size
            # only stop when followed by padding
            if b[off(nx)]in(0xcc,0x90): break
    return out
if __name__=='__main__':
    if len(sys.argv)>1:
        for a in sys.argv[1:]:
            v=int(a,16); print('==== %08X %s'%(v,NAMES.get(v,''))); print('\n'.join(listing(v)))
        sys.exit()
    inv=[]
    for l in open(MOD+'/native64/REMAINING_32BIT.md',encoding='utf-8'):
        if not l.startswith('| UI/menu | 00'): continue
        p=[x.strip() for x in l.split('|')]; v=int(p[2],16); L=listing(v)
        open('%s/../asm/%s_%s.asm'%(HERE,p[2],re.sub(r'\W','_',p[3])),'w').write('\n'.join(L))
        inv.append((p[2],p[3],p[5],p[6],len(L),sum(x[9:13]=='call' for x in L),p[7]))
    open(HERE+'/../inventory.tsv','w',encoding='utf-8').write('addr\tname\tself\tincl\tinsns\tcalls\tnative\n'+'\n'.join('\t'.join(map(str,r)) for r in inv))
    print(len(inv))
