# count.py LIST : instruction counts per function. LIST = file with addresses (first column, hex). Writes obj/prof/cnt/hooks.cpp = boot/hooks.cpp + copies of these translated
# functions that count exe instructions (per label block: number of exe instructions there x how often it runs), installed over the real ones.
# With a second word 'time': host ticks (rdtsc, callees included) instead of instructions, the real functions run.
# Every 5 s lines "CNT seconds VA calls instructions" go to prof_cnt.tsv in the current folder. Build: link.py obj/prof/cnt obj/prof/cnt/hooks.cpp
import sys,os,re,glob,struct
D='obj/prof/tim' if 'time' in sys.argv else 'obj/prof/cnt'; H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/../..'); V=[l.split()[0].upper().zfill(8) for l in open(sys.argv[1]) if l.strip()]
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
pe=open('obj/bsp_guest.exe','rb').read(); h=struct.unpack_from('<I',pe,60)[0]; n=struct.unpack_from('<H',pe,h+6)[0]; tab=h+24+struct.unpack_from('<H',pe,h+20)[0]
S=[struct.unpack_from('<IIII',pe,tab+40*i+8) for i in range(n)]; md=Cs(CS_ARCH_X86,CS_MODE_32)
def code(va,ln):
    for vs,a,rs,ra in S:
        if a<=va-0x400000<a+rs: o=va-0x400000-a+ra; return pe[o:o+ln]
def count(a,ends):      # exe instructions from a, cut after every conditional jump, up to the next label or the end of the block
    r=[0]
    for i in md.disasm(code(a,4000),a):
        if i.address!=a and i.address in ends: break
        r[-1]+=1
        if i.mnemonic in('ret','jmp'): break
        if i.mnemonic[0] in 'jl' and (i.mnemonic[0]=='j' or i.mnemonic.startswith('loop')): r.append(0)
    return r
odd=0
def body(k,b,start,E):
    global odd; o=[]; seg=count(start,E)[:]; cur=start
    for n,l in enumerate(b.split('\n')):
        m=re.match(r'L_([0-9A-F]{8}):',l)
        if m:
            if len(seg)>1: odd+=1
            seg=count(int(m[1],16),E)[:]; o.append(l+' N(%d,%d)'%(k,seg.pop(0)))
        elif n==0: o.append(l+' ++g_calls[%d]; N(%d,%d)'%(k,k,seg.pop(0)))
        else:
            o.append(l)
            if re.match(r'\s*if \(.*\) goto L_',l) and seg and seg[0]: o.append('N(%d,%d)'%(k,seg.pop(0)))
            elif re.match(r'\s*if \(.*\) goto L_',l) and seg: seg.pop(0)
    return '\n'.join(o)
src={}
for g in sorted(glob.glob('game_core/gen/g_*.cpp')):
    t=open(g,encoding='utf-8').read()
    for v in V:
        m=re.search(r'^(?:static )?void f_%s\(Cpu& c\) \{\n.*?^\}\n'%v,t,re.M|re.S)
        if m and v not in src: src[v]=m[0]
out=[];use=set();ins=[]
for k,v in enumerate(V):
    if v not in src: print('no body',v); continue
    b=src[v].replace('void f_%s('%v,'void cnt_%s('%v); lab=[int(x,16) for x in re.findall(r'^L_([0-9A-F]{8}):',b,re.M)]; E=set(lab); use|=set(re.findall(r'\bs_[0-9A-F]{8}\b',b))|set(re.findall(r'\bf_[0-9A-F]{8}\b',b))
    b=body(k,b,int(v,16),E); out.append(b); ins.append('set_fn(0x%su, Tm<0x%su,%d>::fn, "time");'%(v,v,k) if 'time' in sys.argv else 'set_fn(0x%su, cnt_%s, "count");'%(v,v))
pre='\n'.join('extern Fn %s;'%u if u[0]=='s' else 'void %s(Cpu&);'%u for u in sorted(use))
os.makedirs(D,exist_ok=True); hk=open('boot/hooks.cpp',encoding='utf-8').read().replace('../eh/','../../../eh/').replace('void boot_hooks() {','void cnt_install(); void boot_hooks() { cnt_install();',1)
open(D+'/hooks.cpp','w',encoding='utf-8').write('''#include "x32lift.h"
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <cstdio>
namespace x32 { %s
static long long g_n[256], g_calls[256];      // plain adds: two threads in one function can lose a few counts
#define N(k,n) g_n[k] += n;
%s
static const u32 g_va[] = {%s};
bool set_fn(u32, Fn, const char*); Fn core_fn(u32);
static DWORD WINAPI cnt_out(void*) { const ULONGLONG t0 = GetTickCount64(); FILE* f = fopen("prof_cnt.tsv", "w"); for (;;) { Sleep(5000); for (u32 k = 0; k < %d; ++k) fprintf(f, "CNT %%.2f %%08X %%lld %%lld\\n", (GetTickCount64() - t0) / 1e3, g_va[k], g_calls[k], g_n[k]); fflush(f); } }
template <u32 V, int K> struct Tm { static void fn(Cpu& c) { static const Fn f = core_fn(V); const unsigned long long t = __rdtsc(); ++g_calls[K]; f(c); g_n[K] += __rdtsc() - t; } };   // mode time: ticks with everything called
void cnt_install() { %s CloseHandle(CreateThread(nullptr, 0, cnt_out, nullptr, 0, nullptr)); }
}
#undef N
'''%(pre,'\n'.join(out),','.join('0x%su'%v for v in V),len(V),' '.join(ins))+hk); print(len(out),'functions, blocks that do not fit:',odd)
