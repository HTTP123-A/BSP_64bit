// xweapons80acf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons80acf0e_calls.h"
#include "own/weapons/missiles/missile_flight.h"
#include "../auto/plain_support.h"

namespace game::xweapons80acf0e {
namespace {
// 80ACF0
void RocketProjectile_Destruct(RocketProjectile* self) {
    ::weapons::missile::ended(addressOf(self));                            // ours: the list of missiles in flight forgets it
    exe::ObserverLink_DestroyBase(&self->field_468);
    exe::BombProjectile_Destruct(self);
}

// 814420
// to be polished: plain form, because: plain form asked for
void enter_814420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ecx;
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x19CC);
    word8 = ebx;
    ebx = memory<u32>(eax + 0x220);
    eax = memory<u32>(eax + 0x21C);
    wordC = ebp;
    ebp = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word10 = edi;
    edi = ecx;
    if (less || zero) goto at81448C;
    word4 = eax;
    word14 = esi;
    goto at814450;
at814450:
    esi = memory<u32>(ebx + 8);
    edx = memory<u32>(esi + 0x310);
    eax = memory<u32>(edx + 0x38);
    ecx = esi + 0x310;
    enter(c, entry - 0x14, eax, game::exe::fn::weapons::BSP_Ship_CountForeignTorpedoThreats + 0x44);
    if (u8(eax) == 0) goto at814484;
    if (memory<u32>(esi + 0x4F8) == edi) goto at814484;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x1D0);
    word18 = esi;
    ecx = edi;
    enter(c, entry - 0x18, eax, game::exe::fn::weapons::BSP_Ship_CountForeignTorpedoThreats + 0x5D);
    if (u8(eax) == 0) goto at814484;
    ebp += 1;
at814484:
    { const u32 left = word4, right = 1, result = u32(left - right); word4 = result; zero = result == 0; }
    if (!zero) goto at814450;
    esi = word14;
at81448C:
    edi = word10;
    eax = ebp;
    ebp = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_RocketProjectile_Destruct), "auto_weapons", "RocketProjectile_Destruct", GAME_MEMBER(RocketProjectile_Destruct)},
    {s32(game::exe::fn::weapons::BSP_Ship_CountForeignTorpedoThreats), "auto_weapons", "Ship_CountForeignTorpedoThreats", enter_814420},
};
const bool installed = install(rows);
}  // namespace
}
