// xsharedcdc7e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc7e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc7e0_lc4 {
namespace {
// CDC7E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC7E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F20u) = 0xCFB378u;
    if (zero) goto atCDC810;
    ecx = 0xE08F20u;
atCDC7F8:
    if (memory<u32>(eax + 8) == ecx) goto atCDC805;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC7F8;
    c.esp = entry + 4; return;
atCDC805:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDC810u);  // TMPL_DList_EraseNode_00522b70
atCDC810:
    c.esp = entry + 4; return;
}

// CDC820
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC820(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F28u) = 0xCFB378u;
    if (zero) goto atCDC850;
    ecx = 0xE08F28u;
atCDC838:
    if (memory<u32>(eax + 8) == ecx) goto atCDC845;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC838;
    c.esp = entry + 4; return;
atCDC845:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDC850u);  // TMPL_DList_EraseNode_00522b70
atCDC850:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDC7E0, "lanec_shared", "sub_CDC7E0", enter_CDC7E0},
    {0xCDC820, "lanec_shared", "sub_CDC820", enter_CDC820},
};
const bool installed = install(rows);
}  // namespace
}
