#include "crew_model.h"
// crit5_1219b: GunBot_BallisticAimAndFireTick = shellCrewStep (009030C0, hot row, 17/56 branches made-up): __fastcall(ecx = ShellCrew*) (dt). crew_model.h: the whole crew world; errorYaw +58, errorPitch +5C,
// errorSince +64 (game time of the last error: a new one after the next shot), gun +68.
SETUP(0x009030C0) {
    crew_world(self, 0x68, true);
    set(self + 0x58, 0.02f * crew_f(1.0f)); set(self + 0x5C, 0.02f * crew_f(1.0f)); set(self + 0x64, crew_f(50.0f));
    arg(1) = fb(0.001f * (1 + random(60)));
    const u32 unit = *(u32*)(uintptr_t)(self + 0x50), shot = *(u32*)(uintptr_t)(*(u32*)(uintptr_t)(*(u32*)(uintptr_t)(self + 0x68) + 0x3F8) + 0x34);
    if (random(6) == 0) set(shot + 0x58, 20000.0f);                          // a target nearer than the least range: the crew does not fire (903337)
    if (random(8) == 0) set(unit + 0x1AC, random(8));                        // a unit that a player controls (903133)
    if (random(2)) {                                                         // half of the cases: the gun already stands where this step will order it (+494 wanted, +480 now), so the crew may fire
        const u32 gun = *(u32*)(uintptr_t)(self + 0x68); const float yaw = 0.02f * crew_f(1.0f), pitch = 0.02f * crew_f(1.0f), since = crew_f(50.0f); bool ok = false;
        exe_call(0x9030C0, self, 0, {arg(1)}, &ok);
        if (ok && gun) for (u32 at : {0u, 4u}) set(gun + 0x480 + at, *(u32*)(uintptr_t)(gun + 0x494 + at));
        set(self + 0x58, yaw); set(self + 0x5C, pitch); set(self + 0x64, since);
    }
}
