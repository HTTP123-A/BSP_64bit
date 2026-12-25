// feature_hooks.h - the other half of feature_tables.h: a feature's table is there, but does the game ever come past the place where the feature is asked?
// 25.12.2026: [realism] open_fire stood in the step of the ballistic gun crew (9030C0). No ship of the game has that crew: the big guns belong to the artillery
// crew (6DF520). With its table loaded the feature still did nothing at the guns, and nobody was told.
// Each row: a rule, and the thing in the game that must have asked it. asked() at the rule, happened() at the thing. In the log:
//   hooks: [realism] open_fire is asked                                            at the first question
//   hooks: MISSING [realism] open_fire: 20 shells of the computer's ships at ships, and the rule was never asked
// tools/checks/feature_tables.py --log fails on the second line. Counts since the start of the program; an atomic add each.
#pragma once
#include <atomic>

namespace x32 { void glog(const char* format, ...); }

namespace script::feature_hooks {
enum Hook : int { kOpenFire, kTorpedoSetting, kNightFire, kHooks };
struct Row { const char* rule; const char* thing; };
inline constexpr Row kRows[kHooks] = {{"[realism] open_fire", "shells of the computer's ships at ships"}, {"[realism] torpedo_settings", "torpedoes of the computer's ships"},
                                       {"[realism] night_fire", "shells of the computer's ships at ships at night"}};
inline constexpr int kEnough = 20;
inline std::atomic<int> askedCount[kHooks], thingCount[kHooks];

inline void asked(Hook hook) {
    if (askedCount[hook].load(std::memory_order_relaxed) == 0 && askedCount[hook].fetch_add(1) == 0) x32::glog("hooks: %s is asked", kRows[hook].rule);
}
inline void happened(Hook hook) {
    if (thingCount[hook].load(std::memory_order_relaxed) >= kEnough || thingCount[hook].fetch_add(1) + 1 != kEnough || askedCount[hook].load() != 0) return;
    x32::glog("hooks: MISSING %s: %d %s, and the rule was never asked", kRows[hook].rule, kEnough, kRows[hook].thing);
}
}  // namespace script::feature_hooks
