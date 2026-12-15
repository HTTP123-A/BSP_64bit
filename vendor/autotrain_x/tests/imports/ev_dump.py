# every field of sound\events\planes.fev (read only) as text in obj/at32/fev.txt
import os
import struct,sys
d=open(r'C:\BSP\BSP_Source\out\game\sound\events\planes.fev','rb').read(); p=0
def U():
    global p; r=struct.unpack_from('<I',d,p)[0]; p+=4; return r
def X():
    global p; r=struct.unpack_from('<I',d,p)[0]; f=struct.unpack_from('<f',d,p)[0]; p+=4; return r if r<0x100000 else (-1 if r==0xffffffff else round(f,5))
def H():
    global p; r=struct.unpack_from('<h',d,p)[0]; p+=2; return r
def S():
    global p; n=U(); assert n<200,(hex(p),n); s=d[p:p+n]; p+=n; return s.rstrip(b'\0').decode('latin1')
V='-v' in sys.argv; out=[]
def pr(*a): out.append(' '.join(str(x) for x in a))
p=4; pr('hdr',hex(U()),U(),hex(U())) if 0 else None
p=4; ver=U(); a=U(); b=U() if 0 else None
p=0x10-0
p=0x10; pr('project',S()); nb=U(); pr('banks',nb)
for i in range(nb): pr('  bank',X(),X(),S())
def cat(l): 
    n=S(); v=[X() for _ in range(4)]; k=U(); pr('  '*l+'cat',n,v,k); [cat(l+1) for _ in range(k)]
cat(1)
def props():
    n=U(); r=[]
    for _ in range(n):
        nm=S(); t=U(); r.append((nm,t,S() if t==2 else X()))
    return r
def event(l):
    t=U(); n=S(); at=p; v=[X() for _ in range(32)]; pr('  '*l+'event',t,n,v); nl=U()
    for _ in range(nl):
        h=[H() for _ in range(5)]; pr('  '*l+'  layer',h)
        for _ in range(h[3]): i=H(); pr('  '*l+'    sound',i,[X() for _ in range(14)])
        for _ in range(h[4]):
            e=[X(),S(),X(),X()]; k=U(); pts=[(X(),X(),X()) for _ in range(k)]; pr('  '*l+'    env',e,pts,[X(),X()])
    np=U()
    for _ in range(np): pr('  '*l+'  param',S(),[X() for _ in range(6)],(lambda n:[X() for _ in range(n)])(U()))
    pr('  '*l+'  props',props()); k=U(); pr('  '*l+'  cats',[S() for _ in range(k)])
def group(l):
    n=S(); pp=props(); g=U(); e=U(); pr('  '*l+'group',n,pp,g,e)
    for _ in range(g): group(l+1)
    for _ in range(e): event(l+1)
try:
    ng=U()
    for _ in range(ng): group(1)
    n=U(); pr('sounddef props',n)
    for i in range(n): pr('  sp',i,[X() for _ in range(15)])
    n=U(); pr('sounddefs',n)
    for i in range(n):
        nm=S(); q=U(); k=U(); w=[]
        for _ in range(k):
            t=U()
            if t==0: w.append((U(),S(),S(),U(),U()))
            else: w.append(('TYPE',t,[X() for _ in range(6)]))
        pr('  sd',i,nm,q,w)
except Exception as ex: pr('ERR',repr(ex),hex(p))
pr('end',hex(p),len(d))
open(os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../../obj/at32/fev.txt'),'w').write('\n'.join(out))
