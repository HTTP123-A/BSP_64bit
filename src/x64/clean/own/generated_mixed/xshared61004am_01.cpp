// xshared61004am_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared61004am_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared61004am {
namespace {
// 61004A
// to be polished: plain form, because: stack at ret
void enter_61004A(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebx);
    push(c, esi);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::STL_HudScoreRowVector_Insert, game::exe::fn::shared::fn_61004A + 0xE);  // STL_HudScoreRowVector_Insert
    ebx = pop(c);
    edi = pop(c);
    esi = pop(c);
    esp += 8;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_61004A), "auto_mixed", "sub_61004A", enter_61004A},
};
const bool installed = install(rows);
}  // namespace
}
