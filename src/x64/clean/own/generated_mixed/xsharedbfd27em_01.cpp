// xsharedbfd27em_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbfd27em_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedbfd27em {
namespace {
// BFD27E
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_BFD27E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebp = c.ebp;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    eax = memory<u32>(ebp - 0x2C);
    memory<u32>(ebp - 0x1C) = eax;
    if (memory<u32>(ebp - 0x20) != 0) goto atBFD293;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BFBDCC, game::exe::fn::shared::fn_BFD27E + 0x15);
atBFD293:
    enter(c, esp, game::exe::fn::other::fn_BFBDEC, game::exe::fn::shared::fn_BFD27E + 0x1A);
    memory<u32>(ebp - 4) = u32(-2);
    eax = memory<u32>(ebp - 0x1C);
    goto atBFD2B7;
atBFD2B7:
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_BFD27E + 0x3E);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C06DB2
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_C06DB2(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    memory<u32>(ebp - 4) = u32(-2);
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_C06DB2 + 0xF);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BFD27E), "auto_mixed", "sub_BFD27E", enter_BFD27E},
    {s32(game::exe::fn::shared::fn_C06DB2), "auto_mixed", "sub_C06DB2", enter_C06DB2},
};
const bool installed = install(rows);
}  // namespace
}
