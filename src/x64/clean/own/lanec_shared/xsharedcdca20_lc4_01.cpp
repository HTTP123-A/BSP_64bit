// xsharedcdca20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdca20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdca20_lc4 {
namespace {
// CDCA20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F68u) = 0xCFB378u;
    if (zero) goto atCDCA50;
    ecx = 0xE08F68u;
atCDCA38:
    if (memory<u32>(eax + 8) == ecx) goto atCDCA45;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCA38;
    c.esp = entry + 4; return;
atCDCA45:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCA50u);  // TMPL_DList_EraseNode_00522b70
atCDCA50:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDCA20, "lanec_shared", "sub_CDCA20", enter_CDCA20},
};
const bool installed = install(rows);
}  // namespace
}
