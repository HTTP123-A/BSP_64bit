// xsharedc06e17m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc06e17m_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedc06e17m {
namespace {
// C06E17
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_C06E17(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    memory<u32>(ebp - 4) = u32(-2);
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_C06E17 + 0xF);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C06E52
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_C06E52(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    memory<u32>(ebp - 4) = u32(-2);
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_C06E52 + 0xF);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C06E17), "auto_mixed", "sub_C06E17", enter_C06E17},
    {s32(game::exe::fn::shared::fn_C06E52), "auto_mixed", "sub_C06E52", enter_C06E52},
};
const bool installed = install(rows);
}  // namespace
}
