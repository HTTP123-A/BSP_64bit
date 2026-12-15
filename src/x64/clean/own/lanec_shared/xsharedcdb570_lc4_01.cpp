// xsharedcdb570_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb570_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb570_lc4 {
namespace {
// CDB570
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB570(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE196F0u);
    if (ecx == 0) goto atCDB59E;
    eax = word4;
    edx = memory<u32>(0xE196F4u);
    word8 = eax;
    wordC = 0xE196ECu;
    enter(c, entry - 0xC, 0x432050u, 0xCDB58Fu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE196F0u);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB59Bu);  // _free
atCDB59E:
    memory<u32>(0xE196F0u) = 0;
    memory<u32>(0xE196F4u) = 0;
    memory<u32>(0xE196F8u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB570, "lanec_shared", "sub_CDB570", enter_CDB570},
};
const bool installed = install(rows);
}  // namespace
}
