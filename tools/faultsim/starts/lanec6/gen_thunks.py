# laneC6: the 97 import thunks "jmp dword ptr [IAT]" as one register-preserving C++ body each (plain::leaveTo = the same jump).
import re,glob,os,sys,struct,capstone
S=sys.argv[1]; R='C:/BSP/laneC6_wt/src/x64/clean'
d=open('C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe','rb').read()
pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(ns)]
def off(va):
    r=va-0x400000
    for n,vs,vaa,rs,ro in secs:
        if vaa<=r<vaa+max(vs,rs): return ro+r-vaa
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
A=open(R+'/own/exe/addresses.h',encoding='utf-8').read().split('\n')
# names: walk namespaces
stack=[]; byval={}
for l in A:
    m=re.match(r'\s*namespace (\w+) \{',l)
    if m: stack.append(m.group(1)); continue
    if re.match(r'\s*\}',l) and stack: stack.pop(); continue
    m=re.match(r'\s*inline constexpr uint32_t (\w+) = 0x([0-9A-Fa-f]+);',l)
    if m: byval.setdefault((stack[0] if stack else '',int(m.group(2),16)),'game::exe::'+'::'.join(stack+[m.group(1)]))
rows={}
for f in glob.glob(R+'/own/lanec_*/*.cpp'):
    for m in re.finditer(r'\{EXE_ROW\((fn::\w+::\w+)\), "(lanec_\w+)", "(\w+)"',open(f,encoding='utf-8',errors='replace').read()): rows[m.group(1)]=(m.group(2),m.group(3),os.path.basename(f))
out=[]; tab=[]; ini=[]
for l in open(S+'/thunks.lst'):
    v=int(l,16); i=next(md.disasm(d[off(v):off(v)+16],v))
    assert i.mnemonic=='jmp' and i.op_str.startswith('dword ptr [') and i.size==6, (hex(v),i.op_str)
    iat=int(i.op_str[11:-1],16)
    fn=byval.get(('fn',v)); var=byval.get(('var',iat))
    assert fn and var,(hex(v),fn,var)
    short=fn.split('game::exe::')[1]
    old=rows.get(short,('?','?','?'))
    out.append('// %06X: jmp dword ptr [%06X] (was %s/%s in %s)\nvoid thunk_%06X(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(%s)); }\n'%(v,iat,old[0],old[1],old[2],v,var))
    tab.append('    {EXE_ROW(%s), "lanec_thunks", "thunk_%06X", thunk_%06X},'%(short,v,v))
    ini.append('%08X:lanec_thunks=1'%v)
src='''// import_thunks.cpp - laneC6 17.12: the exe's import thunks (6 bytes: jmp dword ptr [import table slot]).
// The exe jumps with every register and the stack as the caller left them; plain::leaveTo does the same jump, so ecx/edx/eax/st0 and who pops
// the arguments stay the import's own business (the older typed texts in lanec_network/lanec_script/... passed ecx = 0 and popped a guessed count).
// Proof: one instruction each (tools: scratchpad lc6/gen_thunks.py checks the bytes FF 25 <slot> with capstone); the fault sim has no case for
// these because its exe side cannot run an import ("exe calls something without code").
#include "own/auto/plain_support.h"
#include "own/exe/addresses.h"

namespace game::lanec_thunks {
namespace {
using x32::Cpu;
'''+''.join(out)+'''
x32::Rep rows[] = {
'''+'\n'.join(tab)+'''
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanec_thunks
'''
open(R+'/own/lanec_shared/import_thunks.cpp','w',newline='\n').write(src)
open(S+'/thunks_on.txt','w').write('\n'.join(ini)+'\n')
print(len(out),'thunks')
