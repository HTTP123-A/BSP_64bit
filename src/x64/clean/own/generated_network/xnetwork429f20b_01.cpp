// xnetwork429f20b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork429f20b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork429f20b {
namespace {
// 429F20
// to be polished: plain form, because: plain form asked for
void enter_429F20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108), &word10C = memory<u32>(entry - 0x10C);
    u32 &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118);
    word108 = esi;
    word10C = edi;
    word110 = 8;
    eax = entry - 0x101;
    word114 = eax;
    esi = ecx;
    part<u8>(word104, 3) = u8(0);
    enter(c, entry - 0x114, game::exe::fn::other::BSP_BitCursor_ReadBits, game::exe::fn::other::BSP_BitCursor_ReadOwnedString + 0x1B);  // BitCursor_ReadBits
    edi = part<u8>(word104, 3);
    ecx = edi * 8;
    word110 = ecx;
    edx = entry - 0x100;
    word114 = edx;
    ecx = esi;
    enter(c, entry - 0x114, game::exe::fn::other::BSP_BitCursor_ReadBits, game::exe::fn::other::BSP_BitCursor_ReadOwnedString + 0x34);  // BitCursor_ReadBits
    eax = entry - 0x100;
    memory<u8>(entry + edi - 0x100) = u8(0);
    edx = eax + 1;
at429F60:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at429F60;
    esi = arg1;
    eax -= edx;
    word110 = 0;
    word114 = eax;
    ecx = esi;
    enter(c, entry - 0x114, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BitCursor_ReadOwnedString + 0x5C);  // NativeString_Resize
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at429F94;
    ecx = memory<u32>(esi);
    word110 = ecx;
    edx = entry - 0x100;
    word114 = edx;
    word118 = eax;
    enter(c, entry - 0x118, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BitCursor_ReadOwnedString + 0x71);  // _memcpy
at429F94:
    edi = word10C;
    esi = word108;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_BitCursor_ReadOwnedString), "auto_network", "BitCursor_ReadOwnedString", enter_429F20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00429F20 = &::game::xnetwork429f20b::enter_429F20; extern "C" void k3_00429F20(x32::Cpu& c) { k3a_00429F20(c); }   // K3 direct target (batch 6: adapter of this module)
