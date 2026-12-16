// xsceneaed710b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed710b_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaed710b {
namespace {
// AED710
// to be polished: plain form, because: plain form asked for
void enter_AED710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 0x2C);
    eax *= arg3;
    eax += arg2;
    ecx = memory<u32>(ecx + 0x34);
    edx = arg1;
    fpu.push(memory<float>(ecx + eax * 4));
    memory<float>(edx) = float(fpu.pop());
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ocean::BSP_TerrainFloatLayer_GetAt), "auto_scene", "TerrainFloatLayer_GetAt", enter_AED710},
};
const bool installed = install(rows);
}  // namespace
}
