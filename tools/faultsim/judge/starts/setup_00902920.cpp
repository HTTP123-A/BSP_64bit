#include "crew_model.h"
// crit5_1219b: GunBot_LeadAimTick = bulletCrewStep (00902920, hot row, 17/72 branches made-up and on idle-bot captures): __fastcall(ecx = BulletCrew*) (dt). crew_model.h: the whole crew world; the error
// state {left +60, yaw +64, pitch +68, rates +6C +70} and the bullet skill table [E19998] (rows at +C: ofTargetSize, .., degrees) are here.
SETUP(0x00902920) {
    const u32 tbl = empty(16 + 16 * 8); for (u32 i = 0; i < 8; ++i) { set(tbl + 0xC + 16 * i, random(3) ? 0.3f * random(100) / 100.0f : 0.0f); set(tbl + 0x14 + 16 * i, 0.5f + 0.5f * i); } set(0xE19998, tbl);
    crew_world(self, 0x5C, false);
    set(self + 0x60, crew_f(5.0f)); for (u32 i = 1; i < 5; ++i) set(self + 0x60 + 4 * i, 0.05f * crew_f(1.0f));
    arg(1) = fb(0.001f * (1 + random(60)));
    answer(slot(0x5C), random(2));                                           // "is it a plane" (5), "a submarine" (6): both answers
}
