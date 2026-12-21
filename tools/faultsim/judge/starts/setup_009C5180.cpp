#include "ship_parts.h"   // longEnough
// B20 triage 21.12: the glide tick 9C5180 (own/ai/bot_state_dive_bomb_aim_glide_tick.cpp) reads the plane's class since attack_ctl (key attack_ctl=1) and the slow
// pitch rule: plane +538 -> class, its number +70 (vehicleclasses.lua) and PitchSpd +1AC. The exe's tick never reads that word, so the made-up start left a small
// number or a float there and the C++ faulted (crash 594 of 1221 cases in the B20.0 gate, at 00000070..7A and at wild addresses). In the game every plane has its
// class there. Here: self +4 the bot, bot +4 the plane (long enough for the words up to +C70), plane +538 a class of the game.
// The class is never one of attack_ctl_table.h (38 SB2C, 108 SBD, 158 D3A, 159 D4Y) and pitches at 0.2 rad/s or faster: those planes fly our rules on purpose
// (MOD_CHANGES 009C5180 ai_attack_ctl and the slow pitch release, judged by the attack flights, tools/attack_ctl); for every other plane the tick must stay the exe's.
namespace ori {
namespace glideTick {
static bool made(u32 at, u32 bytes) { for (const Obj& o : g_obj) if (at >= o.va && at - o.va + bytes <= o.size) return true; return false; }
static u32 classNumber() { for (;;) { const u32 n = random(300); if (n != 38 && n != 108 && n != 158 && n != 159) return n; } }
}
}
SETUP(0x009C5180) {
    using namespace ori::glideTick;
    if (!made(self + 4, 4)) return;
    const u32 bot = m32(self + 4);
    if (!made(bot + 4, 4)) return;
    u32 plane = m32(bot + 4);
    if (!made(plane, 4)) return;
    if (!made(plane, 0xC74)) { plane = longEnough(plane, 0xD00); set(bot + 4, plane); }
    const u32 cls = object(0x200);
    set(cls + 0x70, classNumber()); set(cls + 0x1AC, 0.2f + 0.002f * (float)random(1000));
    set(plane + 0x538, cls); keep(self + 4, 4); keep(bot + 4, 4); keep(plane + 0x538, 4);
}
