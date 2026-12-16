// xsceneaed2e2b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed2e2b_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaed2e2b {
namespace {
// AED6F0
// to be polished: plain form, because: plain form asked for
void enter_AED6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 0x2C);
    eax *= arg3;
    eax += arg2;
    ecx = memory<u32>(ecx + 0x34);
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + eax * 4) = x0.u[0];
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::BSP_TerrainFloatLayer_Set_00aed6f0), "auto_scene", "TerrainFloatLayer_Set", enter_AED6F0},
};
const bool installed = install(rows);
}  // namespace
}
