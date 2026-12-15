// xsharedcdb660_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb660_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb660_lc4 {
namespace {
// CDB660
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB660(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE1978Cu);
    if (ecx == 0) goto atCDB68E;
    eax = word4;
    edx = memory<u32>(0xE19790u);
    word8 = eax;
    wordC = 0xE19788u;
    enter(c, entry - 0xC, 0x432050u, 0xCDB67Fu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE1978Cu);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB68Bu);  // _free
atCDB68E:
    memory<u32>(0xE1978Cu) = 0;
    memory<u32>(0xE19790u) = 0;
    memory<u32>(0xE19794u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CDBBB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDBBB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(0xE1989Cu);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = 0xE19898u;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, 0x684D00u, 0xCDBBD0u);
    ecx = memory<u32>(0xE1989Cu);
    word10 = ecx;
    enter(c, entry - 0x10, 0xBF65ACu, 0xCDBBDCu);  // _free
    eax = 0;
    memory<u32>(0xE1989Cu) = eax;
    memory<u32>(0xE198A0u) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB660, "lanec_shared", "sub_CDB660", enter_CDB660},
    {0xCDBBB0, "lanec_shared", "sub_CDBBB0", enter_CDBBB0},
};
const bool installed = install(rows);
}  // namespace
}
