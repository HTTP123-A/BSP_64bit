# pack.py NAME... : D:/BSP_dumps/shadow/NAME -> obj/shadow/up/NAME: pages.bin (every different page once), mem_N.idx (address, page number), calls, tables
import sys,os,struct,hashlib,shutil,mmap
import numpy as np
D='D:/BSP_dumps/shadow/'; Z=bytes(4096)
for n in sys.argv[1:]:
    O='obj/shadow/up/'+n; os.makedirs(O,exist_ok=True); H={}; o=open(O+'/pages.bin','wb')
    for s in range(1,9):
        f=D+n+'/mem_%d.dmp'%s
        if not os.path.exists(f) or not os.path.exists(D+n+'/calls_%d.bin'%s): continue
        with open(f,'rb') as h: m=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
        k=struct.unpack_from('<I',m,44)[0]; L=[]
        for i in range(k):
            a,hi,z,at=struct.unpack_from('<4I',m,48+16*i); assert hi==0 and a%4096==0,(hex(a),hi)
            for q in range(0,z,4096):
                b=m[at+q:at+min(q+4096,z)]
                if len(b)<4096: b+=bytes(4096-len(b))
                if b==Z:
                    if a+q<0x6000000: L.append((a+q,0xFFFFFFFF))
                    else: L.append((a+q,0xFFFFFFFF))
                    continue
                d=hashlib.blake2b(b,digest_size=12).digest(); p=H.get(d)
                if p is None: p=H[d]=len(H); o.write(b)
                L.append((a+q,p))
        np.array(L,dtype='<u4').tofile(O+'/mem_%d.idx'%s); shutil.copy2(D+n+'/calls_%d.bin'%s,O); print(n,s,len(L),'pages',len(H),'different so far',flush=True)
    o.close(); [shutil.copy2(D+n+'/'+x,O) for x in('functions.tsv','stubs.tsv')]
