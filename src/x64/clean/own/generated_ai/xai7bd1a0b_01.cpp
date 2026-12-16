// xai7bd1a0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7bd1a0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xai7bd1a0b {
namespace {
// 7BD1A0
// to be polished: plain form, because: plain form asked for
void enter_7BD1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = memory<u32>(ecx + 0x48);
    if (esi == 0) goto at7BD1E0;
at7BD1A8:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word8 = 0x20u;
    ecx = esi;
    enter(c, entry - 8, edx, game::exe::fn::weapons::BSP_Plane_CreateChildGunAiBots + 0x13);
    if (u8(eax) == 0) goto at7BD1D9;
    eax = memory<u32>(esi + 0x3F4);
    eax = memory<u32>(eax + 0x80);
    if (eax == 1) goto at7BD1D2;
    if (eax == 5) goto at7BD1D2;
    if (eax != 6) goto at7BD1D9;
at7BD1D2:
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::gun::createBots, game::exe::fn::weapons::BSP_Plane_CreateChildGunAiBots + 0x39);  // Gun_CreateAiBots
at7BD1D9:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at7BD1A8;
at7BD1E0:
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_Plane_CreateChildGunAiBots), "auto_ai", "Plane_CreateChildGunAiBots", enter_7BD1A0},
};
const bool installed = install(rows);
}  // namespace
}
