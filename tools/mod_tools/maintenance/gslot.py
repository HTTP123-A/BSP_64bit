# virtual calls on the renderer ([F8D394]): words popped by the table of the judge against the ret N of the function in the slot
import sys,os,glob,struct,re,bisect
sys.path.insert(0,max(glob.glob(r"C:\BSP\Battlestation Pacifics\MOD\agents\sub\autocpp\autocpp_fix_*"))); os.chdir(sys.path[0]); sys.argv=['x']
import lift,capstone
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); b=bytes(lift.U.b)
Q={int(l.split()[1],16):int(l.split()[2]) for l in open('../obj/farm/recipes.txt') if l[:2]=='S '}
V=sorted({int(l.split()[1],16) for l in open('../obj/farm/ora4/dict.txt') if l[:2]=='X '})
def ret(a):
    o=lift.U.off(a); j=set()
    for i in m.disasm(b[o:o+0x3000],a):
        if i.mnemonic=='ret': return int(i.op_str or '0',16)
        if i.mnemonic=='jmp' and i.address==a: return ret(int(i.op_str,16))
T={'f8d394':0xD5F0A8}
n=0; D={}
for k,f in enumerate(V[:-1]):
    o=lift.U.off(f); c=b[o:o+min(V[k+1]-f,0x6000)]
    r={}
    for i in m.disasm(c,f):
        s=i.op_str; w=re.match(r'(e\w\w), (.*)',s)
        if i.mnemonic=='call':
            x=r.get(s) if s[0]=='e' else None
            t=re.match(r'dword ptr \[(e\w\w)(?: \+ (\w+))?\]$',s)
            if t and r.get(t[1]) and r[t[1]][0]=='t': x=('f',r[t[1]][1]+int(t[2] or '0',16),r[t[1]][2])
            if x and x[0]=='f':
                D.setdefault((x[2],x[1]//4),{}).setdefault(Q.get(i.address+i.size),[]).append('%X'%(i.address+i.size)); n+=1
            for g in('eax','ecx','edx'): r.pop(g,None)
        elif i.mnemonic=='mov' and w:
            d,v=w[1],w[2]; new=None
            g=re.match(r'dword ptr \[0x(\w+)\]$',v)
            if g: new=('o',0,g[1])
            elif v in r: new=r[v]
            else:
                t=re.match(r'dword ptr \[(e\w\w)(?: \+ (\w+))?\]$',v)
                if t and t[1] in r:
                    if r[t[1]][0]=='o' and not t[2]: new=('t',0,r[t[1]][2])
                    elif r[t[1]][0]=='t': new=('f',r[t[1]][1]+int(t[2] or '0',16),r[t[1]][2])
            r.pop(d,None)
            if new: r[d]=new
        elif i.mnemonic=='add' and w and w[1] in r and r[w[1]][0]=='t' and re.match(r'0x|\d',w[2]): r[w[1]]=('t',r[w[1]][1]+int(w[2],16),r[w[1]][2])
        elif w and i.mnemonic not in('push','cmp','test'): r.pop(w[1],None)
        if i.mnemonic in('jmp','ret'): r={}
print(n,'checked')

for k,v in sorted(D.items()):
    if len([x for x in v if x is not None])>1: print(k,{a:(len(c),c) for a,c in v.items()})
