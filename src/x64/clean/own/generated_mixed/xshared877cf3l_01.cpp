// xshared877cf3l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared877cf3l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared877cf3l {
namespace {
// 877CF3
// to be polished: plain form, because: plain form asked for
void enter_877CF3(Cpu& c) {
    using namespace plain;
    u32& esp = c.esp;
    const Fpu fpu{c};
    fpu.push(memory<float>(esp + 8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::fort::setMasterHealth, game::exe::fn::shared::fn_877CF3 + 0xC);  // UnitInstance_SetHealth
    c.esp = esp + 8; return;
}

// 87FBD0
// to be polished: plain form, because: plain form asked for
void enter_87FBD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    esi = memory<u32>(esp + 8);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    push(c, esi);
    enter(c, esp, edx, game::exe::fn::shared::fn_87FBD0 + 0x15);
    eax = esi;
    esi = pop(c);
    c.esp = esp + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_877CF3), "auto_mixed", "sub_877CF3", enter_877CF3},
    {s32(game::exe::fn::shared::fn_87FBD0), "auto_mixed", "sub_87FBD0", enter_87FBD0},
};
const bool installed = install(rows);
}  // namespace
}
