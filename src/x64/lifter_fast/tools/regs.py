# every C++ body installed with set_fn on a guest address: registers of c it reads, against those the summary lets callers write back
import re,glob,pickle,collections
D=pickle.load(open('obj/fast/summ.pkl','rb')); REG=['eax','ecx','edx','ebx','esp','ebp','esi','edi']; n=0; bad=[]
fl=[f for g in('boot','imports','eh','patches','runtime','d3d9','clean') for f in glob.glob(g+'/**/*.cpp',recursive=True) if '/obj' not in f.replace('\\','/')]
for f in fl:
    t=open(f,errors='replace').read()
    for m in re.finditer(r'set_fn\(\s*0x([0-9A-Fa-f]+)\s*,\s*(\w+|\[\]\s*\(Cpu& (\w+)\)\s*\{)',t):
        v=int(m[1],16); b=''
        if m[2][0]=='[': b=t[m.end():m.end()+1500].split('}')[0]; c=m[3]
        else:
            q=re.search(r'\b%s\(Cpu& ?(\w*)\)\s*\{'%m[2],t)
            if not q: continue
            c=q[1]; d=1; i=q.end()
            while d and i<len(t): d+=(t[i]=='{')-(t[i]=='}'); i+=1
            b=t[q.end():i]
        n+=1; r={x for x in REG if re.search(r'\b%s\.%s\b(?!\s*=[^=])'%(c,x),b)}-{'esp','eax'}; R=D['R'].get(v,0xFFFF); miss=[x for x in r if not R>>REG.index(x)&1]
        if miss: bad.append((f,'%08X'%v,miss))
print('bodies looked at',n,'reading a register the exe function does not read:',len(bad)); [print(' ',x) for x in bad[:40]]
