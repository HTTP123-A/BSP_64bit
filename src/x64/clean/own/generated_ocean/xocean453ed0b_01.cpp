// xocean453ed0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean453ed0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xocean453ed0b {
namespace {
// 453ED0
// to be polished: plain form, because: plain form asked for
void enter_453ED0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebp);
    ebp = memory<u32>(esp + 0x14);
    ebp -= 1;
    if (s32(ebp) < 0) goto at453F03;
    push(c, ebx);
    ebx = memory<u32>(esp + 0x14);
    push(c, esi);
    esi = memory<u32>(esp + 0x10);
    push(c, edi);
    edi = memory<u32>(esp + 0x18);
    esp = esp;
at453EF0:
    push(c, edi);
    ecx = esi;
    enter(c, esp, memory<u32>(esp + 0x28), game::exe::fn::ocean::vector_copy_constructor_iterator + 0x27);
    esi += ebx;
    edi += ebx;
    ebp -= 1;
    if (s32(ebp) >= 0) goto at453EF0;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
at453F03:
    ebp = pop(c);
    c.esp = esp + 0x18; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::vector_copy_constructor_iterator), "auto_ocean", "_vector_copy_constructor_iterator_", enter_453ED0},
};
const bool installed = install(rows);
}  // namespace
}
