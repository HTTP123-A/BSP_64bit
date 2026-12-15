// xsharedcdc920_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc920_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc920_lc4 {
namespace {
// CDC920
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F48u) = 0xCFB378u;
    if (zero) goto atCDC950;
    ecx = 0xE08F48u;
atCDC938:
    if (memory<u32>(eax + 8) == ecx) goto atCDC945;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC938;
    c.esp = entry + 4; return;
atCDC945:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDC950u);  // TMPL_DList_EraseNode_00522b70
atCDC950:
    c.esp = entry + 4; return;
}

// CDC960
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F50u) = 0xCFB378u;
    if (zero) goto atCDC990;
    ecx = 0xE08F50u;
atCDC978:
    if (memory<u32>(eax + 8) == ecx) goto atCDC985;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC978;
    c.esp = entry + 4; return;
atCDC985:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDC990u);  // TMPL_DList_EraseNode_00522b70
atCDC990:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDC920, "lanec_shared", "sub_CDC920", enter_CDC920},
    {0xCDC960, "lanec_shared", "sub_CDC960", enter_CDC960},
};
const bool installed = install(rows);
}  // namespace
}
