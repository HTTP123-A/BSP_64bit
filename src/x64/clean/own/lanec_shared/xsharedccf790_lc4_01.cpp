// xsharedccf790_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccf790_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccf790_lc4 {
namespace {
// CCF790
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF790(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    if (memory<u8>(0xE19B52u) != 0) goto atCCF7DE;
    ecx = 0x1090210u;
    memory<u8>(0xE19B52u) = u8(1);
    memory<u32>(0xE19B80u) = 0xCFD8A8u;  // "MZoneDesc"
    enter(c, entry, 0xB869C0u, 0xCCF7B4u);  // InitializeSceneResource_00b869c0
    eax = memory<u32>(0x1090210u);
    ecx = memory<u32>(0x1090214u);
    memory<u32>(0xE19B78u) = eax;
    memory<u32>(0xE19B7Cu) = ecx;
    enter(c, entry, 0x6FAC20u, 0xCCF7CFu);  // TypeId_GetCounterSingleton
    ecx = memory<u32>(eax + 4);
    edx = ecx + 1;
    memory<u32>(eax + 4) = edx;
    memory<u32>(0xE19B74u) = ecx;
atCCF7DE:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCCF790, "lanec_shared", "sub_CCF790", enter_CCF790},
};
const bool installed = install(rows);
}  // namespace
}
