// gun_crew.h - the men at the guns (owner 22.12: "AA and gun crews at their mounts"): at battle stations a few sailors stand at every AA
// mount (Oerlikon, 25 mm, Bofors, machine guns) and loaders beside the open gun mounts, the game's own sailor figures and their own idle
// animations. Rules only (plain C++, no game header): ships/deck_crew.cpp does the game side, tests/deck_crew/run.py --plant checks them.
// config/game/bsp_ultra.ini [crew]; a missing key = no gun crew (the game as it was):
//   gun_crews=0|1      1: the class of a ship gets one Idle post per crewman of its mounts, made ONCE when the first ship of that class is
//                      set up at mission load (UnitTraffic_Create 0x4A6830, before the game builds the ship's posts from its class). The
//                      posts are the game's own kind (ShipIdleRecord + a 64-byte place in the class, like the "idle" points of the model),
//                      so the game itself makes and ends the figures (ShipIdleActors Update, 300 m / zoom) and deck_crew keeps them like any
//                      post (cull_m, the nearest ships, skip bit). No figure is ever made by us; a class first seen after load gets no crew.
//   gun_most           posts per class at most (and the posts of the class may not pass 128 in all)
//   peace_men          men per mount in peace (watch on deck); at battle stations the whole crew
//   turret_loaders     loaders beside each open / light gun mount (Function light, medium artillery, flak, dual purpose); heavy turrets: 0
// Who: Function AAMACHINEGUN (category 1) by its barrels: 1 barrel (Oerlikon, 25 mm single, MG) 2 men, 2-3 barrels 3 (25 mm triple),
// 4 and more (Bofors quad) 4, the fourth an officer with binoculars (the mount captain / pointer). History: a 20 mm Oerlikon had a gunner,
// a loader and often a trunnion man; a quad Bofors 9-11 (the game shows the ones on the open tub only). The game's sailor meshes
// (matroz_anims) have no kneeling or loading pose: the men stand (stand_idle_matroz / _2), the pointer uses his binoculars.
// Where: ships/crew_places.h: places on the open deck round the mount, from the ship's own model; behind the gun, going round with it. A mount
// without a free place has nobody.
// A mount that is destroyed (gun +3B8h, a wreck +358h, dead or gone) has no crew: its posts get the skip bit, their figures end.
#pragma once
#include <algorithm>
#include <cstdint>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace gun_crew {
constexpr int kMostPostsInClass = 128;                   // deck_crew keeps 128 posts per ship at most (the game's own + ours)
enum class Role : uint8_t { kNone, kSailor, kPointer };

struct Settings {
    bool on = false;
    int most = 48;
    int peaceMen = 1;
    int turretLoaders = 1;
    float loadS = 2.0f;                                  // a ship set up later than this (game s) with the game running = not at load
};
inline Settings readSettings() {
    Settings s;
    s.on = ultra::IniInt("crew", "gun_crews", 0) != 0;
    s.most = std::clamp(ultra::IniInt("crew", "gun_most", s.most), 0, kMostPostsInClass);
    s.peaceMen = std::clamp(ultra::IniInt("crew", "peace_men", s.peaceMen), 0, 4);
    s.turretLoaders = std::clamp(ultra::IniInt("crew", "turret_loaders", s.turretLoaders), 0, 3);
    return s;
}
inline const Settings& settings() { static const Settings s = readSettings(); return s; }

struct Tuning {                                          // one switch per rule, for the offline plants
    bool capMen = true;                                  // AA crews 1..4
    bool trim = true;                                    // gun_most per class
    bool deadHides = true;                               // no crew at a destroyed mount
    bool loadOnly = true;                                // posts only at mission load
    bool peaceFew = true;                                // peace: peace_men per mount
};
inline Tuning& tuning() { static Tuning t; return t; }

// ---- 1. how many men a mount gets. category = GunClass +80h (DeviceClass Function), barrels = its muzzles
inline int menOf(int category, int barrels, const Settings& s) {
    switch (category) {
    case 1: {                                            // AAMACHINEGUN: Oerlikon, 25 mm, Bofors, machine guns
        const int men = barrels <= 1 ? 2 : barrels <= 3 ? 3 : barrels + 0;
        return tuning().capMen ? std::min(men, 4) : men;
    }
    case 2: case 3: case 5: case 6: return s.turretLoaders;   // light / medium artillery, flak, dual purpose
    default: return 0;                                   // heavy turrets (loaders inside), torpedoes, depth charges, racks, catapults
    }
}
inline Role roleOf(int category, int men, int k) {
    if (k < 0 || k >= men) return Role::kNone;
    return category == 1 && men >= 4 && k == 3 ? Role::kPointer : Role::kSailor;
}

// ---- 2. gun_most: first every crew loses men (the biggest first, the first man of a mount stays), then every other mount goes
inline int trim(int* men, int n, int most) {
    int sum = 0;
    for (int j = 0; j < n; ++j) sum += men[j];
    if (!tuning().trim) return sum;
    while (sum > most) {
        int big = -1;
        for (int j = n - 1; j >= 0; --j) if (men[j] > 1 && (big < 0 || men[j] > men[big])) big = j;
        if (big < 0) break;
        --men[big]; --sum;
    }
    if (sum > most) {                                    // one man each and still too many: keep `most` mounts spread over the ship
        int manned = 0;
        for (int j = 0; j < n; ++j) manned += men[j] > 0;
        int kept = 0, seen = 0;
        for (int j = 0; j < n; ++j) {
            if (men[j] == 0) continue;
            const int want = (seen + 1) * most / manned;          // how many should be kept by the end of this one
            ++seen;
            if (kept < want) ++kept; else men[j] = 0;
        }
        sum = kept;
    }
    return sum;
}

// ---- 3. where a man stands: crew_places.h (the free places round the mount, from the model of the ship)
// ---- 4. shown now: the mount is there (not destroyed), peace = the first peace_men, battle stations = all
inline bool postShown(const Settings& s, bool mountAlive, bool alert, int k) {
    if (!s.on) return false;
    if (!mountAlive && tuning().deadHides) return false;
    if (alert) return true;
    return !tuning().peaceFew || k < s.peaceMen;
}

// ---- 5. load-time only: a class gets posts while the mission is being set up, never while it runs (no figure is made mid-mission
// by our hand; the game's own posts of a class first seen later are left as they are)
inline bool atLoad(float gameTime, float wallSinceTick, bool ticked, const Settings& s) {
    if (!tuning().loadOnly) return true;
    return gameTime < s.loadS || !ticked || wallSinceTick > 1.5f;
}
}  // namespace gun_crew
