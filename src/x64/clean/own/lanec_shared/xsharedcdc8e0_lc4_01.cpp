// xsharedcdc8e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc8e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc8e0_lc4 {
namespace {
// CDC8E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F40u) = 0xCFB378u;
    if (zero) goto atCDC910;
    ecx = 0xE08F40u;
atCDC8F8:
    if (memory<u32>(eax + 8) == ecx) goto atCDC905;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC8F8;
    c.esp = entry + 4; return;
atCDC905:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDC910u);  // TMPL_DList_EraseNode_00522b70
atCDC910:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDC8E0, "lanec_shared", "sub_CDC8E0", enter_CDC8E0},
};
const bool installed = install(rows);
}  // namespace
}
