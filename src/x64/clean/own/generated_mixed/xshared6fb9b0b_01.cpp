// xshared6fb9b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6fb9b0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6fb9b0b {
namespace {
// 6FD8B0
// to be polished: plain form, because: plain form asked for
void enter_6FD8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    wordC = ebx;
    word10 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x70);
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; }
    word14 = edi;
    if (!zero) goto at6FD997;
    if (memory<u8>(esi + 0xC8) != 0) goto at6FD8D2;
    enter(c, entry - 0x14, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Ship_OnKilledLua + 0x22);  // EntityPose_RefreshWorld
at6FD8D2:
    { const u32 bits = memory<u32>(esi + 0x470); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x100));
    word8 = x0.u[0];
    eax = word8;
    eax &= 0x7FFFFFFFu;
    word8 = eax;
    fpu.push(part<float>(word8, 0));
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6FD997;
    ecx = memory<u32>(esi + 0x314);
    edx = memory<u32>(ecx + 0x2C);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE17BF8u) == 0) goto at6FD997;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word18 = 0;
    word1C = 0;
    if (!zero) goto at6FD92C;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Ship_OnKilledLua + 0x7C);  // EntityPose_RefreshWorld
at6FD92C:
    eax = esi + 0xCC;
    word20 = eax;
    eax = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(eax + 0x19EC);
    eax = memory<u32>(esi + 0x314);
    word24 = ecx;
    eax += 0x2Cu;
    ecx = (entry - 0x24);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = (entry - 0x24);
    if (zero) goto at6FD966;
    memory<u32>(ecx) = eax;
    eax += 4;
    word28 = eax;
    enter(c, entry - 0x28, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_Ship_OnKilledLua + 0xB6);
at6FD966:
    edx = edi;
    ecx = entry - 8;
    enter(c, entry - 0x24, game::exe::fn::effect::startAtMatrix, game::exe::fn::ships::BSP_Ship_OnKilledLua + 0xC1);  // PointEffect_CreateFromMatrix
    edi = memory<u32>(eax);
    eax = word8;
    if (eax == 0) goto at6FD993;
    ebx = eax;
    eax += 4;
    word18 = eax;
    enter(c, entry - 0x18, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_Ship_OnKilledLua + 0xD7);
    if (eax != 0) goto at6FD993;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x14, eax, game::exe::fn::ships::BSP_Ship_OnKilledLua + 0xE3);
at6FD993:
    memory<u8>(edi + 9) = u8(1);
at6FD997:
    ecx = esi;
    edi = word14;
    esi = word10;
    ebx = wordC;
    { leaveTo(c, entry, game::exe::fn::planes::onKilledInScript); return; }  // UnitInstance_OnKilledLua
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_Ship_OnKilledLua), "auto_mixed", "Ship_OnKilledLua", enter_6FD8B0},
};
const bool installed = install(rows);
}  // namespace
}
