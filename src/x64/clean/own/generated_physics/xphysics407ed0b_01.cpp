// xphysics407ed0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics407ed0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics407ed0b {
namespace {
// 4290B0
// to be polished: plain form, because: plain form asked for
void enter_4290B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    { const u8 left = part<u8>(arg1, 0), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 1;
    edx = entry + 4;
    setLow(eax, (!zero) ? 1 : 0);
    word8 = edx;
    part<u8>(arg1, 0) = u8(u8(eax));
    enter(c, entry - 8, game::exe::fn::other::BSP_BitCursor_WriteBits, game::exe::fn::other::BSP_BitCursor_WriteBoolean + 0x18);  // BitCursor_WriteBits
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_BitCursor_WriteBoolean), "auto_physics", "BitCursor_WriteBoolean", enter_4290B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004290B0 = &::game::xphysics407ed0b::enter_4290B0; extern "C" void k3_004290B0(x32::Cpu& c) { k3a_004290B0(c); }   // K3 direct target (batch 6: adapter of this module)
