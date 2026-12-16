// xshared6e0061m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6e0061m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6e0061m {
namespace {
// 6E0061
// to be polished: plain form, because: stack at ret
void enter_6E0061(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    esi = ecx;
    enter(c, esp, game::exe::fn::ship::leaves, game::exe::fn::shared::fn_6E0061 + 0x7);  // UnitInstance_DetachFromMidWorldLists
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u32>(ecx + 0xB8);
    ecx += 0xB4u;
    if (eax == 0) goto at6E0094;
    goto at6E0080;
at6E0080:
    if (memory<u32>(eax + 8) == esi) goto at6E008E;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at6E0080;
    esi = pop(c);
    c.esp = esp + 4; return;
at6E008E:
    push(c, eax);
    enter(c, esp, game::exe::fn::list::erase, game::exe::fn::shared::fn_6E0061 + 0x33);  // UnitList_EraseNode
at6E0094:
    esi = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6E0061), "auto_mixed", "sub_6E0061", enter_6E0061},
};
const bool installed = install(rows);
}  // namespace
}
