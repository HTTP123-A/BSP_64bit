// xscriptb6d3c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb6d3c0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscriptb6d3c0b {
namespace {
// B6D3C0
// to be polished: plain form, because: plain form asked for
void enter_B6D3C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    edx = game::exe::var::data::data_108FF30;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::STL_NativeStringVector_Equal_00b6c990, game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional + 0xD);  // STL_NativeStringVector_Equal_00b6c990
    if (u8(eax) != 0) goto atB6D3F1;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_LuaGlobalVectors_ClearOwnedPayloads, game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional + 0x16);  // LuaGlobalVectors_ClearOwnedPayloads
    word8 = esi;
    ecx = game::exe::var::data::data_108FF30;
    enter(c, entry - 8, game::exe::fn::other::BSP_StringVector_Assign, game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional + 0x21);  // StringVector_Assign
    edx = game::exe::var::data::data_108FF40;
    ecx = game::exe::var::data::data_108FF30;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::script::BSP_LuaScriptCache_BuildCompressed); return; }  // LuaScriptCache_BuildCompressed
atB6D3F1:
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional), "auto_script", "LuaGlobals_ResetUnlessLoaded_Provisional", enter_B6D3C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B6D3C0 = &::game::xscriptb6d3c0b::enter_B6D3C0; extern "C" void k3_00B6D3C0(x32::Cpu& c) { k3a_00B6D3C0(c); }   // K3 direct target (batch 6: adapter of this module)
