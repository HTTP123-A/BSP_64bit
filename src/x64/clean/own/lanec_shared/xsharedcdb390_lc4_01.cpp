// xsharedcdb390_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb390_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb390_lc4 {
namespace {
// CDB390
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(0xE1972Cu);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xE19724u) = esi;
    if (zero) goto atCDB3AB;
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB3A8u);  // _free
atCDB3AB:
    memory<u32>(0xE1972Cu) = esi;
    memory<u32>(0xE19730u) = esi;
    memory<u32>(0xE19734u) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// CDB3C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB3C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE1973Cu);
    if (eax == 0) goto atCDB3D2;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCDB3CFu);  // _free
atCDB3D2:
    memory<u32>(0xE1973Cu) = 0;
    memory<u32>(0xE19740u) = 0;
    memory<u32>(0xE19744u) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB390, "lanec_shared", "sub_CDB390", enter_CDB390},
    {0xCDB3C0, "lanec_shared", "sub_CDB3C0", enter_CDB3C0},
};
const bool installed = install(rows);
}  // namespace
}
