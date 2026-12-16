// xscene8ef6d0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8ef6d0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene8ef6d0b {
namespace {
// 8EF6D0
// to be polished: plain form, because: plain form asked for
void enter_8EF6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    if (ecx != 0) goto at8EF6D7;
    setLow(eax, 0);
    c.esp = entry + 4; return;
at8EF6D7:
    setLow(eax, memory<u8>(ecx));
    word4 = ebx;
    setLow(ebx, 0);
    if (u8(eax) == 0) goto at8EF723;
    setLow(edx, u8(eax));
    setLow(edx, u8(edx) - 0x30u);
    if (u8(edx) > 9) goto at8EF6F0;
    setLow(eax, u8(eax) - 0x30u);
    setLow(ebx, u8(eax));
    goto at8EF712;
at8EF6F0:
    setLow(edx, u8(eax));
    setLow(edx, u8(edx) - 0x61u);
    if (u8(edx) > 5) goto at8EF700;
    setLow(eax, u8(eax) - 0x57u);
    setLow(ebx, u8(eax));
    goto at8EF712;
at8EF700:
    setLow(edx, u8(eax));
    setLow(edx, u8(edx) - 0x41u);
    if (u8(edx) > 5) goto at8EF710;
    setLow(eax, u8(eax) - 0x37u);
    setLow(ebx, u8(eax));
    goto at8EF712;
at8EF710:
    setLow(ebx, 0);
at8EF712:
    setLow(ecx, memory<u8>(ecx + 1));
    if (u8(ecx) == 0) goto at8EF723;
    enter(c, entry - 4, game::exe::fn::other::BSP_HexDigit_Value, game::exe::fn::other::BSP_SceneProperty_ParseHexByte + 0x4E);  // HexDigit_Value
    setLow(ebx, u8(ebx) << 4);
    setLow(ebx, u8(ebx) | u8(eax));
at8EF723:
    setLow(eax, u8(ebx));
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_SceneProperty_ParseHexByte), "auto_scene", "SceneProperty_ParseHexByte", enter_8EF6D0},
};
const bool installed = install(rows);
}  // namespace
}
