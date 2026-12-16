// xmenu5ee520m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5ee520m_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5ee520m {
namespace {
// 600020
// to be polished: plain form, because: stack at ret
void enter_600020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(ecx + 4);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(eax + 4) = ecx;
    memory<u8>(eax + 8) = u8(1);
    memory<u32>(eax) = edx;
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_600020), "auto_menu", "sub_600020", enter_600020},
};
const bool installed = install(rows);
}  // namespace
}
