// xsharedcdb440_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb440_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb440_lc4 {
namespace {
// CDB440
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE1975Cu);
    if (eax == 0) goto atCDB452;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCDB44Fu);  // _free
atCDB452:
    memory<u32>(0xE1975Cu) = 0;
    memory<u32>(0xE19760u) = 0;
    memory<u32>(0xE19764u) = 0;
    c.esp = entry + 4; return;
}

// CDB480
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(0xE196C0u);
    if (ecx == 0) goto atCDB4AE;
    eax = word4;
    edx = memory<u32>(0xE196C4u);
    word8 = eax;
    wordC = 0xE196BCu;
    enter(c, entry - 0xC, 0x432050u, 0xCDB49Fu);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(0xE196C0u);
    word8 = ecx;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB4ABu);  // _free
atCDB4AE:
    memory<u32>(0xE196C0u) = 0;
    memory<u32>(0xE196C4u) = 0;
    memory<u32>(0xE196C8u) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB440, "lanec_shared", "sub_CDB440", enter_CDB440},
    {0xCDB480, "lanec_shared", "sub_CDB480", enter_CDB480},
};
const bool installed = install(rows);
}  // namespace
}
