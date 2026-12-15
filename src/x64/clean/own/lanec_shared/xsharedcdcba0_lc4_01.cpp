// xsharedcdcba0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcba0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcba0_lc4 {
namespace {
// CDCBA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCBA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F98u) = 0xCFB378u;
    if (zero) goto atCDCBD0;
    ecx = 0xE08F98u;
atCDCBB8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCBC5;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCBB8;
    c.esp = entry + 4; return;
atCDCBC5:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCBD0u);  // TMPL_DList_EraseNode_00522b70
atCDCBD0:
    c.esp = entry + 4; return;
}

// CDCBE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCBE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08FA0u) = 0xCFB378u;
    if (zero) goto atCDCC10;
    ecx = 0xE08FA0u;
atCDCBF8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCC05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCBF8;
    c.esp = entry + 4; return;
atCDCC05:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCC10u);  // TMPL_DList_EraseNode_00522b70
atCDCC10:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDCBA0, "lanec_shared", "sub_CDCBA0", enter_CDCBA0},
    {0xCDCBE0, "lanec_shared", "sub_CDCBE0", enter_CDCBE0},
};
const bool installed = install(rows);
}  // namespace
}
