#pragma once
#include <atomic>
#include <cmath>

namespace air_fx {
struct Settings { bool contrails, vapour; int quality; };
enum Row { Dry = 1160, Wet, FarDry, FarWet, Tip, Sheet };
// the Effects rows of Row by name (kept_effects.h kKeptEffects keeps them loaded; tools/checks/kept_effects.py sees the asks here)
inline constexpr const char* kEffectNames[] = {"ContrailDry", "ContrailWet", "ContrailFarDry", "ContrailFarWet", "WingVortex", "WingMist"};
static_assert(sizeof kEffectNames / sizeof kEffectNames[0] == Sheet - Dry + 1, "one name per Row");

inline int choose(Settings s, float altitude, float metres, float g, bool rain) {
    if (s.quality <= 0 || !(metres <= 15000)) return 0;
    if (s.contrails && altitude > 7500)
        return (metres > 3000 || s.quality == 1 ? FarDry : Dry) + int(rain);
    if (s.vapour && metres <= 3000 && altitude > 0 && altitude < (rain ? 3000 : 1000) && g > 4)
        return Tip;
    return 0;
}

// The turn rate times speed is the acceleration across the flight path.
inline float load(float normalSpeedChange, float seconds) {
    return seconds > 0 && seconds <= 0.5f ? normalSpeedChange / (9.81f * seconds) : 0;
}

struct Pool {
    std::atomic<int> live{0};
    bool take(int quality) {
        int n = live.load();
        while (n < (quality == 1 ? 24 : 64))
            if (live.compare_exchange_weak(n, n + 1)) return true;
        return false;
    }
    void returnSlot() { --live; }
};
}
