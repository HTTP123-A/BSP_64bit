# noret.py : the registered functions whose exe body has no "ret" (it ends in an indirect jump to another function, or never comes back): pops.py cannot compare their stack bytes. Read these by hand: every argument must be handed on
import threading,os as _o; _t=threading.Timer(900,lambda:(print('TIME LIMIT: 15 minutes, stopped',flush=True),_o._exit(3))); _t.daemon=True; _t.start()
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.argv=sys.argv[:1]; import pops
for l in open(pops.C+'/obj/t/reg/out_fn.txt'):
    va,f,w=l.rstrip('\n').split('\t'); a=int(va,16)
    if pops.exe(a): continue
    fl=pops.flow(pops.m32,pops.E,a); g=pops.mine(int(f,16)); print(va,w,'| ours takes',sorted(x-4 for x in g if x is not None) or '?','| ends:',' ; '.join('%s %s'%(i.mnemonic,i.op_str) for k,i in sorted((k,i) for k,i in fl.items() if k!='tail') if i.mnemonic=='jmp' and (i.operands[0].type!=2) or i.mnemonic=='int3')[:90], 'tail %X'%fl['tail'] if 'tail' in fl else '')
