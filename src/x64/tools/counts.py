import sys,struct,collections,pickle,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\lifter')
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\migrate\lua\vm64\tools')
import uidis as U
from exevm import PeImage
pe=PeImage(U.EXE); img=pe.image; r32=lambda a:struct.unpack_from('<I',img,a-0x400000)[0]
d=collections.Counter(x[1].lower() for x in pe.imports); print('imports',len(pe.imports),dict(d))
iat={a:(dl,n) for a,dl,n in pe.imports}
names,cov,UU,clo,live,samp,onst,called,hook,body,dataptr=pickle.load(open('../out/cov.pkl','rb'))
use=collections.defaultdict(set)
for o in range(0x1000,0x8E1200-6):
    if img[o]==0xFF and img[o+1] in(0x15,0x25) or (img[o]==0x8B and (img[o+1]&0xC7)==5):
        t=struct.unpack_from('<I',img,o+2)[0]
        if t in iat: use[iat[t]].add(o+0x400000)
print('referenced imports',len(use))
cb=[n for dl,n in use if re.search('Thread|Timer|RegisterClass|Enum|Hook|Callback|Fiber|APC|Wait|Exception|SetWindowLong|DialogBox|Vectored|Unwind|VirtualAlloc|MapView|HeapCreate|Sleep|TlsA|Critical',n)]; print('callback/thread/exception/memory imports',sorted(set(cb)))
for dl in d:
    if dl.lower() not in('kernel32.dll','user32.dll'): print(dl,[n for x,n in sorted(use) if x==dl][:200])
# C++ EH
fi=[];tr=0;cat=0
for a in range(0xCE2000,0xE08000,4):
    if r32(a) in(0x19930520,0x19930521,0x19930522) and 0<=r32(a+4)<5000 and r32(a+12)<200:
        fi.append(a); 
        if r32(a+12): tr+=1; cat+=r32(a+12)
print('C++ EH function infos',len(fi),'with try/catch',tr,'try blocks',cat)
G,tak,insn,feat=pickle.load(open('../out/graph.pkl','rb'))
def callers(t): return [a for a in G if t in G[a]]
for t,n in((0xC034F4,'_setjmp3'),(0xC03570,'longjmp'),(0xBF6885,'_CxxThrowException')): c=callers(t); print(n,'callers',len(c),[names[x] for x in c[:12]])
print('functions with fs:',sum(bool(f['fs']) for f in feat.values()),'with control word',[names[a] for a in feat if feat[a]['cw']][:40],'indirect calls',sum(f['icall'] for f in feat.values()),'lock',sum(bool(f['lock']) for f in feat.values()))
print('total insns named',sum(insn.values()))
