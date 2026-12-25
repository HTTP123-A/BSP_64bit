// under_keel.h - the smart torpedoes of the post-war ships fuzed under the keel (owner 22.12: "the DDG's smart torpedo should blow up right under
// the middle of a surface ship for big damage; against an enemy submarine it hits head on"). No game memory here: the rules, the launcher
// table and the [realism] switches. Used by weapons/bombs.h torpedoStep (the run depth near a ship) and ships/hits.cpp judgeTorpedo (the damage).
//
// What happens (the physics, simplified): a heavyweight torpedo with an influence (magnetic) fuze runs below the hull and fires under the keel.
// The gas bubble lifts the middle of the ship and lets it fall into the hole (hogging, then sagging: the whipping of the hull girder) - a contact
// hit on the side only opens one compartment and a torpedo bulkhead absorbs it, a bubble under the keel bends the whole girder: it does not care
// for a bulkhead, it is worst amidships (the longest lever), and a small, shallow hull breaks its back (destroyers, frigates) while a deep
// battleship hull with a double bottom flexes and takes it far better. So:
//   * the torpedo runs at keel depth (runShare x the draught) once it is close to an enemy surface ship (bombs.h); it then meets the hull low
//     (the hit place is the fuze point); a submarine target is not touched (the torpedo goes for it head on, contact, as before);
//   * a hit deeper than deepShare of the draught from such a torpedo is an under-keel burst: the torpedo bulkhead factor of damage_model is
//     replaced by factor(hull, section, warhead): the middle third of the length most, the rest of the citadel less, the ends least;
//     the leak (flooding) follows the same factor, the failure roll (shock: engines, shafts) is raised;
//   * the warhead: the launcher's torpedo class (as smartweapons.lua SmartTorpByClass): light 324 mm (Mk 46 / Mk 54, Yu-7: 44 kg), heavy 533 mm
//     (53-65K, USET-80, Mk 48: 300 kg), big 650 mm (65-76A: 450 kg); the bubble grows with the charge: the base factor's surplus x the share.
// Without [realism] torpedo_underkeel=1 nothing changes (the depth stays the Lua one, the damage the damage_model one).
#pragma once
#include <cmath>
#include <cstdint>
#include "scale_fire.h"   // ultra::IniInt / IniFloat and their stand-ins for builds without the settings reader

namespace under_keel {
enum Warhead : int8_t { kNoWarhead = -1, kLight = 0, kHeavy = 1, kBig = 2, kWarheads = 3 };
enum Hull : int8_t { kSmall = 0, kMedium = 1, kLarge = 2, kSub = 3, kHulls = 4 };
enum Section : int8_t { kMiddle = 0, kCitadel = 1, kEnds = 2, kSections = 3 };
constexpr const char* kWarheadNames[kWarheads] = {"light", "heavy", "big"};
constexpr const char* kHullNames[kHulls] = {"small", "medium", "large", "sub"};
constexpr const char* kSectionNames[kSections] = {"middle", "citadel", "ends"};

// the launchers (VehicleClass ids) whose torpedoes steer (smartweapons.lua SmartTorpByClass, 22.12) and their torpedo
struct Launcher { int32_t id; Warhead warhead; };
constexpr Launcher kLaunchers[] = {
    {969, kLight}, {1012, kLight}, {1022, kLight}, {1023, kLight}, {971, kLight}, {978, kLight}, {985, kLight}, {979, kLight},   // Burke, ..., Type 055
    {946, kLight}, {840, kLight},                                                                                               // Adams 1962, Piemonte 1964
    {977, kHeavy}, {982, kHeavy}, {987, kHeavy}, {888, kHeavy}, {948, kHeavy}, {950, kHeavy}, {943, kHeavy},                    // Slava, Kirov, ..., SakojoHime
    {974, kBig}, {986, kBig},                                                                                                   // Typhoon, ...
};
inline Warhead warheadOf(int32_t classId) {
    for (const Launcher& l : kLaunchers) if (l.id == classId) return l.warhead;
    return kNoWarhead;
}

struct Model {
    // x the game's damage (with the armour taken off, as damage_model) by hull and section, for a heavyweight (533 mm) charge
    double base[3][kSections] = {{2.0, 1.5, 1.2},      // small: destroyer, frigate, escort - the back breaks
                                 {1.7, 1.35, 1.15},    // medium: cruiser
                                 {1.35, 1.15, 1.05}};  // large: battleship, carrier - deep hull, double bottom
    double warhead[kWarheads] = {0.6, 1.0, 1.15};      // share of the base surplus by charge
    double middle = 1.0 / 3.0, citadel = 0.6;          // |z| / half length: the middle third, the rest of the citadel (damage_model: 60 %)
    double deepShare = 0.6;                            // a hit below this share of the draught is under the keel
    double runShare = 0.75;                            // the run depth near the target: this share of the keel depth
    double shallowest = 2.5;                           // m: never a run shallower than this (the Lua surface run is 1.8 m)
    double failure[kSections] = {1.5, 1.3, 1.1};       // x the failure roll: the shock jams engines and shafts
    double mediumFrom = 5000.0, largeFrom = 25000.0;   // tonnes, for a ship the game does not call a cruiser / battleship / carrier
};
inline const Model& model() { static const Model m; return m; }

inline Hull hullOf(bool submarine, bool battleship, bool carrier, bool cruiser, double tonnes, const Model& m = model()) {
    if (submarine) return kSub;
    if (battleship || carrier || tonnes >= m.largeFrom) return kLarge;
    if (cruiser || tonnes >= m.mediumFrom) return kMedium;
    return kSmall;
}
inline Section sectionOf(double zShare, const Model& m = model()) {          // |z from the middle| / half length
    const double a = std::fabs(zShare);
    return a <= m.middle ? kMiddle : a <= m.citadel ? kCitadel : kEnds;
}
// hitDepth, keelDepth: metres below the surface (> 0)
inline bool isUnderKeel(double hitDepth, double keelDepth, const Model& m = model()) {
    return keelDepth > 0.5 && hitDepth >= m.deepShare * keelDepth;
}
inline double factor(Hull hull, Section section, Warhead w, const Model& m = model()) {
    if (hull == kSub || w == kNoWarhead) return 1.0;                         // a submarine: contact, the damage_model rule
    return 1.0 + (m.base[hull][section] - 1.0) * m.warhead[w];
}
struct Effects { double failure = 1, leak = 1; };
inline Effects effectsOf(Hull hull, Section section, Warhead w, const Model& m = model()) {
    Effects e;
    if (hull == kSub || w == kNoWarhead) return e;
    e.leak = factor(hull, section, w, m);                                    // the flooding goes with the bubble
    e.failure = m.failure[section];
    return e;
}
// the run depth (world height, < 0) under a ship whose keel lies at keelY (world height, < 0); keeps a deeper Lua depth (own ship avoidance)
inline float runDepth(float current, float keelY, const Model& m = model()) {
    float want = static_cast<float>(m.runShare * keelY);
    if (want > -static_cast<float>(m.shallowest)) want = -static_cast<float>(m.shallowest);
    return current < want ? current : want;
}

// ---- the switches: config/game/bsp_ultra.ini [realism] (shared with the missiles' terrain following, missile_flight.cpp)
struct Settings {
    bool underKeel = false;                    // torpedo_underkeel
    double warhead[kWarheads] = {0.6, 1.0, 1.15};   // torpedo_underkeel_light / _heavy / _big (share of the bubble surplus; 0 = contact only)
    double reach = 150.0;                      // torpedo_underkeel_reach: m beyond the half length of the target where the torpedo goes down
    double runShare = 0.75;                    // torpedo_underkeel_depth
    int log = 20;                              // torpedo_underkeel_log: the first under-keel bursts written to bsp_ultra.log
    bool terrain = false;                      // missile_terrain
    double clearCruise = 30.0, clearSkim = 20.0, lookahead = 3000.0, step = 100.0, climbDeg = 35.0;
    double clearSam = 30.0, climbSam = 75.0;   // missile_terrain_clearance_sam, missile_terrain_climb_sam (msl_terrain.h SamSteer)
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;
        float (*volatile keepFloat)(const char*, const char*, float) = &scale_fire_no_float;
        (void)keepInt; (void)keepFloat;
        auto in = [](const char* key, double def, double lo, double hi) {
            const double x = ultra::IniFloat("realism", key, static_cast<float>(def));
            return x >= lo && x <= hi ? x : def;
        };
        v.underKeel = ultra::IniInt("realism", "torpedo_underkeel", 0) != 0;
        v.warhead[kLight] = in("torpedo_underkeel_light", v.warhead[kLight], 0.0, 2.0);
        v.warhead[kHeavy] = in("torpedo_underkeel_heavy", v.warhead[kHeavy], 0.0, 2.0);
        v.warhead[kBig] = in("torpedo_underkeel_big", v.warhead[kBig], 0.0, 2.0);
        v.reach = in("torpedo_underkeel_reach", v.reach, 20.0, 1000.0);
        v.runShare = in("torpedo_underkeel_depth", v.runShare, 0.5, 1.0);
        v.log = static_cast<int>(in("torpedo_underkeel_log", v.log, 0.0, 100000.0));
        v.terrain = ultra::IniInt("realism", "missile_terrain", 0) != 0;
        v.clearCruise = in("missile_terrain_clearance_cruise", v.clearCruise, 5.0, 300.0);
        v.clearSkim = in("missile_terrain_clearance_skim", v.clearSkim, 5.0, 300.0);
        v.lookahead = in("missile_terrain_lookahead", v.lookahead, 500.0, 10000.0);
        v.step = in("missile_terrain_step", v.step, 20.0, 500.0);
        v.climbDeg = in("missile_terrain_climb", v.climbDeg, 5.0, 60.0);
        v.clearSam = in("missile_terrain_clearance_sam", v.clearSam, 5.0, 300.0);
        v.climbSam = in("missile_terrain_climb_sam", v.climbSam, 20.0, 85.0);
        return v;
    }();
    return s;
}
// the ground rules of a ship SAM (msl::TerrainCfg of msl_terrain.h: in flight and before the launch); false = missile_terrain is off
template <class TerrainCfg> inline bool samTerrain(TerrainCfg& c) {
    const Settings& s = settings();
    c.on = s.terrain, c.clearance = s.clearSam, c.step = s.step, c.climbDeg = s.climbSam;
    return s.terrain;
}
// the model with the switches' numbers
inline const Model& tuned() {
    static const Model m = [] {
        Model t;
        for (int i = 0; i < kWarheads; ++i) t.warhead[i] = settings().warhead[i];
        t.runShare = settings().runShare;
        return t;
    }();
    return m;
}
}  // namespace under_keel
