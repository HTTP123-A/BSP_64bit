// xsharedcdcae0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcae0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcae0_lc4 {
namespace {
// CDCAE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCAE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F80u) = 0xCFB378u;
    if (zero) goto atCDCB10;
    ecx = 0xE08F80u;
atCDCAF8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCB05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCAF8;
    c.esp = entry + 4; return;
atCDCB05:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCB10u);  // TMPL_DList_EraseNode_00522b70
atCDCB10:
    c.esp = entry + 4; return;
}

// CDCB20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCB20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F88u) = 0xCFB378u;
    if (zero) goto atCDCB50;
    ecx = 0xE08F88u;
atCDCB38:
    if (memory<u32>(eax + 8) == ecx) goto atCDCB45;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCB38;
    c.esp = entry + 4; return;
atCDCB45:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCB50u);  // TMPL_DList_EraseNode_00522b70
atCDCB50:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDCAE0, "lanec_shared", "sub_CDCAE0", enter_CDCAE0},
    {0xCDCB20, "lanec_shared", "sub_CDCB20", enter_CDCB20},
};
const bool installed = install(rows);
}  // namespace
}
