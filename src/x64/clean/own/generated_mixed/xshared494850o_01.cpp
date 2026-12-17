// xshared494850o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared494850o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared494850o {
namespace {
// 4B7F70
// to be polished: plain form, because: plain form asked for
void enter_4B7F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x200u;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_FormatString512 + 0x19);
    c.esp = entry + 4; return;
}

// 4B8490
// to be polished: plain form, because: plain form asked for
void enter_4B8490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x100u;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_FormatString256 + 0x19);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_FormatString512), "auto_mixed", "FormatString512", enter_4B7F70},
    {s32(game::exe::fn::other::BSP_FormatString256), "auto_mixed", "FormatString256", enter_4B8490},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004B7F70 = &::game::xshared494850o::enter_4B7F70; extern "C" void k3_004B7F70(x32::Cpu& c) { k3a_004B7F70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004B8490 = &::game::xshared494850o::enter_4B8490; extern "C" void k3_004B8490(x32::Cpu& c) { k3a_004B8490(c); }   // K3 direct target (batch 6: adapter of this module)
