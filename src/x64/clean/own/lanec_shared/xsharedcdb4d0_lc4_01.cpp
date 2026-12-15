// xsharedcdb4d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb4d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb4d0_lc4 {
namespace {
// CDB4D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB4D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE196D0u);
    if (ecx == 0) goto atCDB4FE;
    eax = word4;
    edx = memory<u32>(0xE196D4u);
    word8 = eax;
    wordC = 0xE196CCu;
    enter(c, entry - 0xC, 0x432050u, 0xCDB4EFu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE196D0u);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB4FBu);  // _free
atCDB4FE:
    memory<u32>(0xE196D0u) = 0;
    memory<u32>(0xE196D4u) = 0;
    memory<u32>(0xE196D8u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CDB520
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE196E0u);
    if (ecx == 0) goto atCDB54E;
    eax = word4;
    edx = memory<u32>(0xE196E4u);
    word8 = eax;
    wordC = 0xE196DCu;
    enter(c, entry - 0xC, 0x432050u, 0xCDB53Fu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE196E0u);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB54Bu);  // _free
atCDB54E:
    memory<u32>(0xE196E0u) = 0;
    memory<u32>(0xE196E4u) = 0;
    memory<u32>(0xE196E8u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB4D0, "lanec_shared", "sub_CDB4D0", enter_CDB4D0},
    {0xCDB520, "lanec_shared", "sub_CDB520", enter_CDB520},
};
const bool installed = install(rows);
}  // namespace
}
