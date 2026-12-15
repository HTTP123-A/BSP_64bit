// xsharedcdb5c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb5c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb5c0_lc4 {
namespace {
// CDB5C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB5C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE1976Cu);
    if (ecx == 0) goto atCDB5EE;
    eax = word4;
    edx = memory<u32>(0xE19770u);
    word8 = eax;
    wordC = 0xE19768u;
    enter(c, entry - 0xC, 0x432050u, 0xCDB5DFu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE1976Cu);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB5EBu);  // _free
atCDB5EE:
    memory<u32>(0xE1976Cu) = 0;
    memory<u32>(0xE19770u) = 0;
    memory<u32>(0xE19774u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CDB610
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE1977Cu);
    if (ecx == 0) goto atCDB63E;
    eax = word4;
    edx = memory<u32>(0xE19780u);
    word8 = eax;
    wordC = 0xE19778u;
    enter(c, entry - 0xC, 0x432050u, 0xCDB62Fu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE1977Cu);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB63Bu);  // _free
atCDB63E:
    memory<u32>(0xE1977Cu) = 0;
    memory<u32>(0xE19780u) = 0;
    memory<u32>(0xE19784u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB5C0, "lanec_shared", "sub_CDB5C0", enter_CDB5C0},
    {0xCDB610, "lanec_shared", "sub_CDB610", enter_CDB610},
};
const bool installed = install(rows);
}  // namespace
}
