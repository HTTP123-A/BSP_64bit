// xscriptb6d3c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb6d3c0b_calls.h"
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
    edx = 0x108FF30u;
    esi = ecx;
    enter(c, entry - 4, 0xB6C990u, 0xB6D3CDu);  // STL_NativeStringVector_Equal_00b6c990
    if (u8(eax) != 0) goto atB6D3F1;
    enter(c, entry - 4, 0xB6CF90u, 0xB6D3D6u);  // LuaGlobalVectors_ClearOwnedPayloads
    word8 = esi;
    ecx = 0x108FF30u;
    enter(c, entry - 8, 0x506C80u, 0xB6D3E1u);  // StringVector_Assign
    edx = 0x108FF40u;
    ecx = 0x108FF30u;
    esi = word4;
    { leaveTo(c, entry, 0xB6D1B0u); return; }  // LuaScriptCache_BuildCompressed
atB6D3F1:
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xB6D3C0, "auto_script", "LuaGlobals_ResetUnlessLoaded_Provisional", enter_B6D3C0},
};
const bool installed = install(rows);
}  // namespace
}
