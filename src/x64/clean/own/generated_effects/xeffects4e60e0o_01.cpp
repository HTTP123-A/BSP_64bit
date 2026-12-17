// xeffects4e60e0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects4e60e0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects4e60e0o {
namespace {
// 4E60E0
// to be polished: plain form, because: plain form asked for
void enter_4E60E0(Cpu& c) {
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
    wordC = 0x40u;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_FormatString64 + 0x16);
    c.esp = entry + 4; return;
}

// 4F9A80
// to be polished: plain form, because: plain form asked for
void enter_4F9A80(Cpu& c) {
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
    wordC = 0x80u;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_FormatString128 + 0x19);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_FormatString64), "auto_effects", "FormatString64", enter_4E60E0},
    {s32(game::exe::fn::other::BSP_FormatString128), "auto_effects", "FormatString128", enter_4F9A80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004E60E0 = &::game::xeffects4e60e0o::enter_4E60E0; extern "C" void k3_004E60E0(x32::Cpu& c) { k3a_004E60E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004F9A80 = &::game::xeffects4e60e0o::enter_4F9A80; extern "C" void k3_004F9A80(x32::Cpu& c) { k3a_004F9A80(c); }   // K3 direct target (batch 6: adapter of this module)
