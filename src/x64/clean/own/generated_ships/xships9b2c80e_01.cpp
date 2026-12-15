// xships9b2c80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9b2c80e_calls.h"
#include "../auto/plain_support.h"

namespace game::xships9b2c80e {
namespace {
// 9B2C80
// to be polished: plain form, because: plain form asked for
void enter_9B2C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCAEACBu;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = esi;
    esi = ecx;
    word20 = edi;
    word14 = esi;
    ecx = esi + 0x254;
    word4 = 8;
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2CB3u);  // LandSharedState_Destroy
    ecx = esi + 0x228;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2CC3u);  // LandSharedState_Destroy
    ecx = esi + 0x200;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2CD3u);  // LandSharedState_Destroy
    ecx = esi + 0x1E0;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2CE3u);  // LandSharedState_Destroy
    ecx = esi + 0x1C0;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2CF3u);  // LandSharedState_Destroy
    ecx = esi + 0x1A0;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2D03u);  // LandSharedState_Destroy
    edi = esi + 0x108;
    word10 = edi;
    ecx = edi + 0x18;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x20, 0x6CDD70u, 0x9B2D1Au);  // FollowObserverMember_Destroy
    ecx = edi;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x20, 0x7B45F0u, 0x9B2D26u);  // LandSharedState_Destroy
    ecx = esi + 0xCC;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x20, 0x7B65E0u, 0x9B2D36u);  // LandMoveToState_Destroy
    ecx = 0;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ecx));
    if (zero) goto at9B2D46;
    ecx = esi + 0xB8;
at9B2D46:
    enter(c, entry - 0x20, 0x4116D0u, 0x9B2D4Bu);  // BotStateRegistry_Destroy
    ecx = wordC;
    memory<u32>(esi) = 0xD1FDB8u;
    edi = word20;
    esi = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x9B2C80, "auto_ships", "LandingApproach_Destroy", enter_9B2C80},
};
const bool installed = install(rows);
}  // namespace
}
