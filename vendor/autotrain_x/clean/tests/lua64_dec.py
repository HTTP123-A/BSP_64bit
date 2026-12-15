# the records in which lua_exe.tr and lua_ours.tr (written by lua64test at the first difference) differ; numbers as bits and value
import struct
def dec(b):
    i=0; out=[]; r=[]
    while i<len(b):
        c=b[i:i+1]; i+=1
        if c==b'\n': out.append(r); r=[]
        elif c==b'n': r.append(b[i:i+8]); i+=8
        elif c==b's': n=struct.unpack('<I',b[i:i+4])[0]; r.append(b[i+4:i+4+n]); i+=4+n
        elif c==b'b': r.append(b[i]); i+=1
        else: r.append(c)
    return out
f=lambda u:'%s=%r'%(u[::-1].hex(),struct.unpack('<d',u)[0]) if isinstance(u,bytes) and len(u)==8 else repr(u)
a,b=[dec(open('clean/obj/t/lua_%s.tr'%n,'rb').read()) for n in('exe','ours')]; k=0
for q,(x,y) in enumerate(zip(a,b)):
    if x!=y: k+=1; k<9 and print(q,len(x),[(i,f(u),f(w)) for i,(u,w) in enumerate(zip(x,y)) if u!=w][:4],'first:',f(x[0]),[f(u) for u in a[q-1][:1]])
print(k,'of',len(a),'records differ')
