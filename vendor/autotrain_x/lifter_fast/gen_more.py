# gen_more.py: functions a run asked for and gen_all.py did not find (lifter/extra_vas.txt) + whatever they call -> game_core/gen/g_900.cpp with its own table. Seconds instead of minutes.
import re,os,sys
H=os.path.dirname(os.path.abspath(__file__)); G_=H+'/../'+os.environ.get('GG','game_fast')+'/gen/'; sys.path.insert(0,H)
import gen_all as G,uidis as U,cfg as C
t=open(G_+'g_table.cpp').read(); have={int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',t,re.M)}
want=[int(l.split()[0],16) for l in open(H+'/extra_vas.txt') if l.strip() and l[0]!='#']
G.init(have|set(want)); seen=set(); todo=sorted(set(want)-have); R=[]
while todo:
    v=todo.pop()
    if v in seen or v in have: continue
    seen.add(v); r=G.lift1(v)
    if not r[1] or r[1].startswith('ERR'): print('%08X'%v,r[1]); continue
    new=[int(x,16) for x in re.findall(r'(?:CALLD|TAILD)\(0x\w+, 0x(\w{8})u',r[1])]; new=[x for x in new if U.code(x) and x not in have and x not in seen]
    for i in C.func(v).ins.values():   # function pointers it pushes or stores
        if i.mnemonic in('push','mov') and i.operands and i.operands[-1].type==2:
            x=i.operands[-1].imm&0xffffffff
            if U.code(x) and x not in have and x not in seen and U.b[U.off(x)] not in(0xcc,0x90,0) and (x%16==0 or U.b[U.off(x)-1] in(0xcc,0x90,0xc3)): new.append(x)
    if new:
        for x in new: U.NAMES.setdefault(x,'e'); G.ALL.add(x); todo.append(x)
        U.STARTS[:]=sorted(U.NAMES)
    R.append(v)
R=[G.lift1(v) for v in sorted(R)]; b=''.join(r[1] for r in R); use=sorted(set(re.findall(r'\bs_(\w{8})\b',b))-{'%08X'%r[0] for r in R})
out='#include "x32fast.h"\nnamespace x32 {\n'+''.join('extern Fn s_%s;\n'%u for u in use)+''.join('void f_%08X(Cpu&); Fn s_%08X = f_%08X;\n'%(r[0],r[0],r[0]) for r in R)+b
out+='extern const Entry more_table[] = {\n'+''.join('{0x%08Xu, f_%08X, &s_%08X},\n'%(r[0],r[0],r[0]) for r in R)+'{0, nullptr, nullptr}};\nextern const u32 more_table_n = %d;\n}\n'%len(R)
print('extra functions',len(R),'changed',G.put(G_+'g_900.cpp',out),'traps',re.findall(r'SV_ x32::trap\(c, (0x\w+)',b)[:20])
