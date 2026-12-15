// xsharedcdb400_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb400_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb400_lc4 {
namespace {
// CDB400
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB400(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE1974Cu);
    if (eax == 0) goto atCDB412;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCDB40Fu);  // _free
atCDB412:
    memory<u32>(0xE1974Cu) = 0;
    memory<u32>(0xE19750u) = 0;
    memory<u32>(0xE19754u) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDB400, "lanec_shared", "sub_CDB400", enter_CDB400},
};
const bool installed = install(rows);
}  // namespace
}
