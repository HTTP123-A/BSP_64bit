# peek.py NAME SHOT VA NTH ADDR[:BYTES] ... : memory as a recorded call saw it (its own pieces first, then the snapshot). ADDR may be ecx, edx, aN, *X (what X points to), X+HEX
import sys,struct
n,sh,va,nth=sys.argv[1],int(sys.argv[2]),int(sys.argv[3],16),int(sys.argv[4]); D='D:/BSP_dumps/shadow/'+n; b=open(D+'/calls_%d.bin'%sh,'rb').read(); at=0
while at<len(b):
    r=struct.unpack_from('<12I',b,at)
    if r[3]==va and r[6]==nth: break
    at+=r[1]
else: sys.exit('no such call')
C=struct.unpack_from('<8I',b,at+48); P=[]; o=at+48+248
for _ in range(r[7]): a,k=struct.unpack_from('<2I',b,o); P.append((a,b[o+8:o+8+k])); o+=8+k
f=open(D+'/mem_%d.dmp'%sh,'rb'); f.seek(44); N=struct.unpack('<I',f.read(4))[0]; L=[struct.unpack('<4I',f.read(16)) for _ in range(N)]
def get(a,k):
    for p,d in P:
        if p<=a and a+k<=p+len(d): return d[a-p:a-p+k]
    for p,_,s,q in L:
        if p<=a<p+s: f.seek(q+a-p); return f.read(min(k,p+s-a))
    return b''
def ev(s):
    if s[0]=='*': v=get(ev(s[1:]),4); return struct.unpack('<I',v)[0] if len(v)==4 else 0
    if '+' in s: x,y=s.rsplit('+',1); return ev(x)+int(y,16)
    if s in('eax','ecx','edx','ebx','esp','ebp','esi','edi'): return C[['eax','ecx','edx','ebx','esp','ebp','esi','edi'].index(s)]
    if s[0]=='a' and s[1:].isdigit(): return struct.unpack('<I',get(C[4]+4*int(s[1:]),4))[0]
    return int(s,16)
print('return to %08X wide %d'%(struct.unpack('<I',get(C[4],4))[0],r[9]))
for s in sys.argv[5:]:
    e,_,k=s.partition(':'); a=ev(e); d=get(a,int(k or 64)); print('%s = %08X: %s | %s'%(e,a,' '.join('%08X'%x for x in struct.unpack('<%dI'%(len(d)//4),d[:len(d)//4*4])),''.join(chr(x) if 32<=x<127 else '.' for x in d)))
