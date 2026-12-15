# table.py -> tests/argcount/argcount.inc: {address, bytes the function takes off the stack} for every function of the exe whose ret is certain; pops 0: {address, 0x8000 | words it reads} is not known here, only 0
import sys,os,re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import exe; os.chdir(exe.G)
F=set()
for k in range(exe.S[0][0]-5):
    if exe.M[0x1000+k]==0xE8:
        t=(0x401000+k+5+int.from_bytes(exe.M[0x1001+k:0x1005+k],'little',signed=True))&0xffffffff
        if exe.text(t) and (exe.M[t-0x400001] in(0xCC,0xC3) or exe.M[t-0x400003]==0xC2 or t%16==0): F.add(t)
for v in exe.vtables():
    k=0
    while exe.text(exe.u32(v+4*k)) and k<300: F.add(exe.u32(v+4*k)); k+=1
R=[]
for t in sorted(F):
    p=exe.pops(t)
    if len(p)==1 and None not in p and max(p)<400: R.append('{0x%X,%d},'%(t,max(p)))
open('tests/argcount/argcount.inc','w',newline='\n').write('// made by tests/argcount/table.py: address, bytes its ret takes off the stack\n'+'\n'.join(''.join(R[i:i+12]) for i in range(0,len(R),12))+'\n'); print(len(F),len(R))
