// xsharedcdb330_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb330_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb330_lc4 {
namespace {
// CDB330
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB330(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(0xE19704u);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xE196FCu) = esi;
    if (zero) goto atCDB34B;
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB348u);  // _free
atCDB34B:
    memory<u32>(0xE19704u) = esi;
    memory<u32>(0xE19708u) = esi;
    memory<u32>(0xE1970Cu) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// CDB360
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(0xE19718u);
    word4 = esi;
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xE19710u) = esi;
    if (zero) goto atCDB37B;
    word8 = eax;
    enter(c, entry - 8, 0xBF65ACu, 0xCDB378u);  // _free
atCDB37B:
    memory<u32>(0xE19718u) = esi;
    memory<u32>(0xE1971Cu) = esi;
    memory<u32>(0xE19720u) = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB330, "lanec_shared", "sub_CDB330", enter_CDB330},
    {0xCDB360, "lanec_shared", "sub_CDB360", enter_CDB360},
};
const bool installed = install(rows);
}  // namespace
}
