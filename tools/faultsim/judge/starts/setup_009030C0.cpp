#include "crew_model.h"
// crit5_1219b: GunBot_BallisticAimAndFireTick = shellCrewStep (009030C0, hot row, 17/56 branches made-up): __fastcall(ecx = ShellCrew*) (dt). crew_model.h: the whole crew world; errorYaw +58, errorPitch +5C,
// errorSince +64 (game time of the last error: a new one after the next shot), gun +68.
SETUP(0x009030C0) {
    crew_world(self, 0x68, true);
    set(self + 0x58, 0.02f * crew_f(1.0f)); set(self + 0x5C, 0.02f * crew_f(1.0f)); set(self + 0x64, crew_f(50.0f));
    arg(1) = fb(0.001f * (1 + random(60)));
}
