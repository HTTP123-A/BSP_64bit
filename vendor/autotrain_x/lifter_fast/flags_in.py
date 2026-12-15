# flags_in.py: "functions" of the name list that read flags their jumper set (a name in the middle of a block). They take the flags over in c.fl -> flags_in.txt
import re,os,sys
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H); sys.argv=sys.argv[:1]
import cfg as C,uidis as U,x32insn as I
G_=H+'/../game_core/gen/'
V=sorted({int(x,16) for f in('g_table.cpp','g_900.cpp') for x in re.findall(r'Fn s_(\w{8}) = f_',open(G_+f).read())})
out=[]
for v in V:
    a=v; dead=set(); need=set()
    for _ in range(60):
        i=C.one(a)
        if i is None: break
        m=i.mnemonic
        need|=I.uses(i)-dead; dead|=I.kills(i)
        if dead>=I.ALL or m.startswith('ret') or m in('call','int3','hlt','ud2'): break
        if m=='jmp':
            if i.operands[0].type!=2: break
            a=i.operands[0].imm&0xffffffff; continue
        a+=i.size
    if need: out.append((v,''.join(sorted(need))))
open(H+'/flags_in.txt','w').write(''.join('%08X %s\n'%x for x in out)); print(len(V),'functions,',len(out),'read flags at their start'); print(' '.join('%X:%s'%x for x in out[:200]))
