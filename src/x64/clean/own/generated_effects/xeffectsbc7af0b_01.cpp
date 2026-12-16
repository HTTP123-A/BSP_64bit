// xeffectsbc7af0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc7af0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsbc7af0b {
namespace {
// BC7AF0
// to be polished: plain form, because: plain form asked for
void enter_BC7AF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + eax * 4 + 0x20) = x0.u[0];
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_CloudPuff_SetLight), "auto_effects", "CloudPuff_SetLight", enter_BC7AF0},
};
const bool installed = install(rows);
}  // namespace
}
