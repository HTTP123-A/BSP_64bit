// xsharedcdcca0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcca0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcca0_lc4 {
namespace {
// CDCCA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCCA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08FB8u) = 0xCFB378u;
    if (zero) goto atCDCCD0;
    ecx = 0xE08FB8u;
atCDCCB8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCCC5;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCCB8;
    c.esp = entry + 4; return;
atCDCCC5:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCCD0u);  // TMPL_DList_EraseNode_00522b70
atCDCCD0:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDCCA0, "lanec_shared", "sub_CDCCA0", enter_CDCCA0},
};
const bool installed = install(rows);
}  // namespace
}
