// xsharedcdca60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdca60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdca60_lc4 {
namespace {
// CDCA60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F70u) = 0xCFB378u;
    if (zero) goto atCDCA90;
    ecx = 0xE08F70u;
atCDCA78:
    if (memory<u32>(eax + 8) == ecx) goto atCDCA85;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCA78;
    c.esp = entry + 4; return;
atCDCA85:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCA90u);  // TMPL_DList_EraseNode_00522b70
atCDCA90:
    c.esp = entry + 4; return;
}

// CDCAA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCAA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(0xE19A70u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(0xE08F78u) = 0xCFB378u;
    if (zero) goto atCDCAD0;
    ecx = 0xE08F78u;
atCDCAB8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCAC5;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCAB8;
    c.esp = entry + 4; return;
atCDCAC5:
    word4 = eax;
    ecx = 0xE19A6Cu;
    enter(c, entry - 4, 0x522B70u, 0xCDCAD0u);  // TMPL_DList_EraseNode_00522b70
atCDCAD0:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCDCA60, "lanec_shared", "sub_CDCA60", enter_CDCA60},
    {0xCDCAA0, "lanec_shared", "sub_CDCAA0", enter_CDCAA0},
};
const bool installed = install(rows);
}  // namespace
}
