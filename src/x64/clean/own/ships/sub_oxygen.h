// sub_oxygen.h - the air the crew breathes, apart from the battery (owner 22.12: two bars, battery by speed, O2 by the time under water;
// MOD docs/proposals/HUD_PER_VEHICLE_1222.md 4.3d). The game has one store (unit+127Ch "air", the battery bar); this is the second one:
//   under water (the game's own test: hull below the periscope level + 3 m, at most -4 m) it runs down 1 / (factor x AirRunOutTime) a second
//   whatever the speed; on the surface it fills as the game's air does (1 / AirReloadTime). Below `need` (the game's must-surface limit,
//   settings +4BCh, 0.16) the boat must surface (ships/motion.cpp sets the game's needsAir after its air step) until O2 is above `enough`
//   (settings +4C0h, 0.5), as the game does with its air. An unlimited boat (nuclear, unit+1280h) never runs out.
// config/game/bsp_ultra.ini, section [sub_o2]; a missing key = no second store (the game's behaviour):
//   enabled=1    the store runs and the HUD shows its bar
//   factor=3     O2 lasts factor x AirRunOutTime under water (the battery of a creeping boat lasts up to ~6.7 x with [realism] sub_battery)
// Not in a saved game: after loading every boat has full O2. The store forgets a boat not stepped for 5 s of the game (gone, new mission).
// Offline: tests/hud_readouts/run.py --plant (O2 rules).
#pragma once
#include <algorithm>
#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace sub_oxygen {
struct Settings {
    bool on = false;
    float factor = 3.0f;
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.on = ultra::IniInt("sub_o2", "enabled", 0) != 0;
        v.factor = std::clamp(ultra::IniFloat("sub_o2", "factor", v.factor), 0.5f, 50.0f);   // a typo cannot make it run out at once
        return v;
    }();
    return s;
}

struct Boat { float o2 = 1.0f, lastTime = -1.0f; bool mustSurface = false; };
// the game's test of 855250: under water when the hull is at or below max(periscope level + 3, -4)
inline bool underWater(float hullHeight, float periscopeLevel) { return !(hullHeight > std::max(periscopeLevel + 3.0f, -4.0f)); }
// one step of a boat; true = it must surface now
inline bool step(Boat& b, bool under, bool unlimited, float runOut, float reload, float factor, float need, float enough, float seconds) {
    if (unlimited) { b.o2 = 1.0f; b.mustSurface = false; return false; }
    if (under) b.o2 -= seconds / std::max(factor * runOut, 1.0f);
    else b.o2 += seconds / std::max(reload, 0.1f);
    b.o2 = std::clamp(b.o2, 0.0f, 1.0f);
    if (!b.mustSurface && b.o2 < need) b.mustSurface = true;
    else if (b.mustSurface && b.o2 > enough) b.mustSurface = false;
    return b.mustSurface;
}

// ---- the boats of the mission (motion.cpp writes on the job threads, the HUD reads on the game thread)
struct Store {
    std::mutex lock;
    std::unordered_map<uint32_t, Boat> boats;
};
inline Store& store() { static Store s; return s; }
constexpr float kForgetSeconds = 5.0f;
// motion.cpp stepSubmarine: returns must-surface
inline bool stepBoat(uint32_t unit, float now, bool under, bool unlimited, float runOut, float reload, float need, float enough, float seconds) {
    const Settings& s = settings();
    if (!s.on) return false;
    Store& st = store();
    std::lock_guard<std::mutex> g(st.lock);
    Boat& b = st.boats[unit];
    if (b.lastTime >= 0.0f && (now < b.lastTime || now - b.lastTime > kForgetSeconds)) b = Boat{};   // a new boat at an old address
    b.lastTime = now;
    if (st.boats.size() > 256) {                                                                    // boats gone long ago
        for (auto i = st.boats.begin(); i != st.boats.end();) i = now - i->second.lastTime > kForgetSeconds || now < i->second.lastTime ? st.boats.erase(i) : std::next(i);
    }
    return step(b, under, unlimited, runOut, reload, s.factor, need, enough, seconds);
}
// the HUD: false = no store (off, or the boat was not stepped lately)
inline bool read(uint32_t unit, float now, Boat& out) {
    if (!settings().on) return false;
    Store& st = store();
    std::lock_guard<std::mutex> g(st.lock);
    const auto i = st.boats.find(unit);
    if (i == st.boats.end() || now < i->second.lastTime || now - i->second.lastTime > kForgetSeconds) return false;
    out = i->second;
    return true;
}
}  // namespace sub_oxygen
