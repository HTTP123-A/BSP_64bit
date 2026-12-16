// xeffectsbc7b40b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc7b40b_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffectsbc7b40b {
namespace {
// BC7B40
// to be polished: plain form, because: plain form asked for
void enter_BC7B40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    fpu.push(memory<float>(ecx + eax * 4 + 0x20));
    c.esp = entry + 8; return;
}

// BC7B50
// to be polished: plain form, because: plain form asked for
void enter_BC7B50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    fpu.push(memory<float>(ecx + eax * 4 + 0x28));
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_CloudPuff_GetLight), "auto_effects", "CloudPuff_GetLight", enter_BC7B40},
    {s32(game::exe::fn::ocean::BSP_CloudPuff_GetShade), "auto_effects", "CloudPuff_GetShade", enter_BC7B50},
};
const bool installed = install(rows);
}  // namespace
}
