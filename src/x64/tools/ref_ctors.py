# breadth test: the exe's C++ static constructors (the CRT runs them before WinMain), Unicorn vs x64
import sys,struct,time
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\migrate\lua\vm64\tools')
from exevm import ExeLua
H=r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64'; EXE=r'C:\BSP\BSP_Source\out\ref\bsp.exe'
vm=ExeLua('pc24',EXE); r=vm.r32; best=(0,0); a=0xCE2000; run=0
while a<0xE07FF0:
    v=r(a)
    if 0xCC0000<=v<0xCE2000 or 0xBF6000<=v<0xC40000: run+=1
    else:
        if run>best[0]: best=(run,a-4*run)
        run=0
    a+=4
n,t=best; L=[r(t+4*i) for i in range(n)]; print('table %X, %d constructors'%(t,n))
bad=[]
for f in L:
    try: vm.fastcall(f)
    except Exception as e: bad.append(f); last=str(e)[:150]
print('need something the small test Windows lacks:',len(bad), last if bad else '')
good=[f for f in L if f not in bad]
vm=ExeLua('pc24',EXE); cnt=0; late=[]
from unicorn import UC_HOOK_BLOCK
for f in good:
    try: vm.fastcall(f)
    except Exception as e: late.append(f); print('late',hex(f),str(e)[:100])
heap=vm.heap.next-0x10000000
open(H+r'\out\ctors.bin','wb').write(struct.pack('<I',len(good))+b''.join(struct.pack('<I',f) for f in good)+bytes(vm.cpu.mem_read(0xE08000,0x109F800-0xE08000))+bytes(vm.cpu.mem_read(0x10000000,heap)))
print('run',len(good),'late faults',len(late),'heap %X'%heap)
