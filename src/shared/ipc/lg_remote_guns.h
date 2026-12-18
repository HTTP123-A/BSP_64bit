// lg_remote_guns.h - REMOTE64 kernels of guns-cpp B5 (read-only use of migrate\guns\src, logic-64 09/12/2026).
// One dispatch for both sides: the worker runs it with RemoteEnv, the DLL's local fallback with guns::Game32Env, the
// offline test with guns::HarnessEnv. fn ids = guns32_sites[] of guns_game32.cpp (tier B, thiscall(float dt) RET 4).
#pragma once
#include <cstdint>
#include "guns_fire.h"   // includes guns_aa.h -> guns_core.h -> guns_env.h
#include "lg_remote.h"

namespace lg {

struct RxGunsFn { uint32_t fn; const char* name; };
constexpr RxGunsFn kRxGuns[] = {{4, "AgePending"}, {5, "FixedStep"}, {6, "TurnFixedStep"}, {9, "MSTGunTick"},
                                {10, "StepAim"},    {11, "TurnUpdate"}, {33, "LeadAimTick"}, {40, "FlakTick"}};
inline bool RxGunsKnown(uint32_t fn) {
    for (const auto& f : kRxGuns) if (f.fn == fn) return true;
    return false;
}
inline const char* RxGunsName(uint32_t fn) {
    for (const auto& f : kRxGuns) if (f.fn == fn) return f.name;
    return "?";
}
// a[0] = dt bits. Returns EAX of the exe function (0 for the void ones).
template <class E>
inline uint32_t RxRunGuns(E& e, uint32_t fn, uint32_t self, const uint32_t* a, uint32_t* flags) {
    using namespace guns;
    const float dt = fbits(a[0]);
    switch (fn) {
    case 4: gun_age_pending_timers_72ad40(e, self, dt); return 0;
    case 5: gun_fixed_step_tick_72d130(e, self, dt); return 0;
    case 6: turning_gun_fixed_step_84c5b0(e, self, dt); return 0;
    case 9: mstgun_tick_6fe0d0(e, self, dt); return 0;
    case 10: turning_gun_step_aim_85ad80(e, self, dt); return 0;
    case 11: turning_gun_update_85a270(e, self, dt); return 0;
    case 33: return lead_aim_tick_902920(e, self, dt);
    case 40: flak_tick_70c370(e, self, dt); return 0;
    default: break;
    }
    if (flags) *flags |= RXF_BAD_FN;
    return 0;
}

}  // namespace lg
