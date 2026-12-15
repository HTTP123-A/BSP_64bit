// xsharedcddfa0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcddfa0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcddfa0_lc4 {
namespace {
// CDDFA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDDFA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xF87464u);
    if (eax == 0) goto atCDDFB2;
    word4 = eax;
    enter(c, entry - 4, 0xBF65ACu, 0xCDDFAFu);  // _free
atCDDFB2:
    memory<u32>(0xF87464u) = 0;
    memory<u32>(0xF87468u) = 0;
    memory<u32>(0xF8746Cu) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDDFA0, "lanec_shared", "sub_CDDFA0", enter_CDDFA0},
};
const bool installed = install(rows);
}  // namespace
}
