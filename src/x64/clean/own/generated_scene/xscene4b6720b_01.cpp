// xscene4b6720b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4b6720b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene4b6720b {
namespace {
// 4B6720
// to be polished: plain form, because: plain form asked for
void enter_4B6720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    eax = arg1;
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 8); x0 = {}; x0.u[0] = bits; }
    wordC = x0.u[0];
    { const u32 bits = memory<u32>(edx); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(edx + 8); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = arg2;
    word1C = x0.u[0];
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = entry - 8;
    word2C = eax;
    ecx = entry - 0x28;
    word30 = ecx;
    edx = entry - 0x20;
    word34 = edx;
    edx = entry - 0x18;
    ecx = entry - 0x10;
    word24 = x0.u[0];
    enter(c, entry - 0x34, game::exe::fn::other::BSP_Math_SegmentCrossing2D, game::exe::fn::other::BSP_Math_SegmentCrossing2D_Float3 + 0x7A);  // Math_SegmentCrossing2D
    ecx = arg3;
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx) = x0.u[0];
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 8) = x0.u[0];
    x0 = {};
    memory<u32>(ecx + 4) = x0.u[0];
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Math_SegmentCrossing2D_Float3), "auto_scene", "Math_SegmentCrossing2D_Float3", enter_4B6720},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004B6720 = &::game::xscene4b6720b::enter_4B6720; extern "C" void k3_004B6720(x32::Cpu& c) { k3a_004B6720(c); }   // K3 direct target (batch 6: adapter of this module)
