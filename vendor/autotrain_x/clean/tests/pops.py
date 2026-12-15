# pops.py : for every registered C++ function: the bytes its adapter takes from the guest stack against the "ret N" of the exe's function. Run tests/reg.sh first (obj/t/reg/out_fn.txt, obj/t/regtest.exe).
# Read from the x64 code: the last store to Cpu::esp before the end. Prints only what differs; "?" = not readable (hand-written adapters)
import struct,sys,os,re,collections,capstone
from capstone import x86
C=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.dirname(C)
class Img:
    def __init__(s,p):
        s.d=open(p,'rb').read(); pe=struct.unpack_from('<I',s.d,60)[0]; w=struct.unpack_from('<H',s.d,pe+24)[0]==0x20B; s.b=struct.unpack_from('<Q' if w else '<I',s.d,pe+(48 if w else 52))[0]; n=struct.unpack_from('<H',s.d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',s.d,pe+20)[0]; s.s=[struct.unpack_from('<IIII',s.d,o+40*i+8) for i in range(n)]
    def at(s,a,n):
        for vs,va,rs,rp in s.s:
            if s.b+va<=a<s.b+va+rs: return s.d[rp+a-s.b-va:][:min(n,s.b+va+rs-a)]
        return b''
X=Img(C+'/obj/t/regtest.exe'); E=Img(G+'/obj/train1b_freeze/bsp_guest.exe'); m64=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); m64.detail=True; m32=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); m32.detail=True
def flow(md,img,a,limit=6000):      # every instruction reached from a
    seen={}; todo=[a]
    while todo and len(seen)<limit:
        p=todo.pop(); go=True
        while go and p not in seen and len(seen)<limit:
            go=False; n=0
            for i in md.disasm(img.at(p,256),p):
                if i.address in seen: break
                seen[i.address]=i; n+=1
                if i.mnemonic in('ret','int3'): break
                if i.mnemonic[0]=='j':
                    t=i.operands[0]
                    if i.mnemonic=='jmp':
                        if t.type!=x86.X86_OP_IMM: break
                        if md is m32 and abs(t.imm-a)>0x4000: seen['tail']=t.imm; break
                        p=t.imm; go=True; break
                    if t.type==x86.X86_OP_IMM: todo.append(t.imm)
            else:
                if n: p=i.address+i.size; go=True          # end of the window
    return seen
memo={}
def exe(a,deep=0):
    if a in memo: return memo[a]
    memo[a]=set(); f=flow(m32,E,a); r={(i.operands[0].imm if i.operands else 0) for k,i in f.items() if k!='tail' and i.mnemonic=='ret'}
    if 'tail' in f and not r and deep<4: r=exe(f['tail'],deep+1)
    memo[a]=r; return r
REG=lambda i,o:i.reg_name(o)
ESP=int(sys.argv[1],0) if len(sys.argv)>1 else 0x10
def mine(a):                         # last store to [x+ESP]: value = lea r,[y+K] or add r,K; entry esp has 0 -> K-4 bytes
    f=flow(m64,X,a); f.pop('tail',None); R=set()
    for p in [p for p,i in f.items() if i.mnemonic=='ret']:
        back=sorted(k for k in f if k<=p)[-60:]; k=[f[q] for q in back]; val=None
        for j in range(len(k)-1,-1,-1):
            i=k[j]
            if i.mnemonic=='mov' and i.operands[0].type==x86.X86_OP_MEM and i.operands[0].mem.disp==ESP and i.operands[0].size==4 and not i.operands[0].mem.index and i.reg_name(i.operands[0].mem.base) not in('rsp','rbp') and i.operands[1].type==x86.X86_OP_REG:
                r=i.reg_name(i.operands[1].reg); add=0
                for q in range(j-1,-1,-1):
                    z=k[q]
                    if not z.operands or z.operands[0].type!=x86.X86_OP_REG: continue
                    d=z.reg_name(z.operands[0].reg); same=lambda u,v:re.sub(r'^[re]|d$','',u)==re.sub(r'^[re]|d$','',v)
                    if not same(d,r): continue
                    if z.mnemonic=='lea' and z.operands[1].mem.base and not z.operands[1].mem.index: add+=z.operands[1].mem.disp; val=add; r=z.reg_name(z.operands[1].mem.base); continue      # the chain goes on: lua64 adds 4 first, then lea
                    if z.mnemonic=='mov' and z.operands[1].type==x86.X86_OP_REG: r=z.reg_name(z.operands[1].reg); continue
                    if z.mnemonic=='add' and z.operands[1].type==x86.X86_OP_IMM: add+=z.operands[1].imm; val=add; continue
                    break
                break
            if i.mnemonic=='add' and i.operands[0].type==x86.X86_OP_MEM and i.operands[0].mem.disp==ESP and i.operands[1].type==x86.X86_OP_IMM: val=i.operands[1].imm; break
        R.add(val)
    return R
def one(l):
    va,f,w=l; e=exe(int(va,16)); mod=w.split(' ')[0]
    if not e: return 'no ret in the exe',None
    g=mine(int(f,16))
    if None in g or not g: return '? '+mod,None
    return ('equal',None) if {x-4 for x in g}==e else ('different',(va,w,sorted(x-4 for x in g),sorted(e)))
if __name__=='__main__':
    import multiprocessing as M
    p=C+'/obj/t/reg/out_fn.txt'; L=[l.rstrip('\n').split('\t') for l in open(p if os.path.exists(p) else C+'/out_fn.txt')]
    if len(sys.argv)>2: L=[l for l in L if re.search(sys.argv[2],l[2])]          # second word: only these names
    n=collections.Counter(); W=[]
    import threading; w=threading.Timer(600,lambda:(print('TIME LIMIT: stopped after 600 s',flush=True),[p.kill() for p in M.active_children()],os._exit(2))); w.daemon=True; w.start()
    with M.Pool(6) as q:
        for k,x in q.imap(one,L,50): n[k]+=1; x and (W.append(x),print(*x,flush=True))
    print(dict(n)); print('different:',len(W),collections.Counter(x[1].split(' ')[0] for x in W))
