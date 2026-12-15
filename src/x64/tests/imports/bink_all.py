# every size and track count: n films of each kind against binkw32.dll, all frames.  bink_all.py <films per kind> <max frames>
import os,sys,struct,subprocess,collections
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); X=H+'/obj/bink64/'; R=r'C:\BSP\BSP_Source\out\game\movies'; k=collections.defaultdict(list)
for d,_,f in os.walk(R):
    for x in f:
        if x.lower().endswith('.bik'): p=os.path.join(d,x); h=struct.unpack('<4s10I',open(p,'rb').read(44)); n=h[10]; r=open(p,'rb'); r.seek(44+4*n); k[(h[5],h[6],n,r.read(4)[:2])].append((h[2],p))
n=0
for q,v in sorted(k.items()):
    v.sort(); pick=[v[i*(len(v)-1)//max(1,int(sys.argv[1])-1)] for i in range(min(len(v),int(sys.argv[1])))]
    for c,p in sorted(set(pick)): n+=1; r=subprocess.run([X+'bink_cmp.exe',os.path.normpath(X+'bink_ref.exe'),H+'/imports/films/bink64/bink64.dll',p,'50',sys.argv[2]],capture_output=True,text=True,creationflags=0x40); print(os.path.relpath(p,R),c,r.stdout,r.stderr[-200:],flush=True)
print('films:',n)
