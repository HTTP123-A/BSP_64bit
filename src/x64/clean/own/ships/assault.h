// assault.h - ours ([assault], owner 22.12): a landing from the sea. Landing craft (LCVP, Daihatsu) and the guns on the beach.
//   1. craft_mg: the machine guns of a landing craft fire at the shore (forts, gun pits, the headquarters, coast guns) first; at a plane only
//      when it is close and low (inside plane_close m, under plane_low m: one that swoops on the craft). The game gives every AA machine gun
//      (Function AAMACHINEGUN, category 1) planes, torpedo boats, landing ships, cargo and submarines only (rank table 0xE092C8): a craft never
//      fired at the beach. Used by 863990 (ai/gunnery_rules.cpp isInReach).
//   2. losses: machine-gun fire from the shore at a landing craft. Each gun on the shore (the unit that fired) is, for each craft it hits,
//      either deadly (probability q x its health 0..1) or not; a deadly one's hits take at least deadly_hit (two hits sink a 200 HP craft),
//      the others' hits only scratch (x scratch of the damage through the armour). The share of craft lost on the run-in is then
//      1 - prod(1 - q h_i) over the guns that engage it: q 0.04 gives 3 guns 11 %, 6 guns 22 %, 12 guns 39 % (history: Tarawa
//      D-day ~1/3 of the LVTs, Saipan/Iwo ~10-20 %); a gun that the ships knocked out does not fire, a damaged one is less deadly (x health),
//      so bombarding the beach first is what saves boats. Shells (raw damage >= shell_from) keep the game's damage: a hit sinks a boat.
//      Used by ships/hits.cpp takeHit. Nothing is kept: the verdict is a hash of (craft, gun), the same every hit.
// Design and numbers: MOD/agents/sub/wave_2012/scale_release_stage/README.md "Lop 11 assault" (layer 11). Offline test: tests/assault/run.py --plant.
#pragma once
#include <cstdint>
#include "../weapons/scale_fire.h"   // ultra::IniInt / IniFloat and their stand-ins for builds without the settings reader

namespace assault {
constexpr int32_t kMostCraft = 8;
struct Settings {
    bool craftMg = false, losses = false;
    int32_t craft[kMostCraft] = {40, 90, 0, 0, 0, 0, 0, 0};                  // VehicleClass ids of the landing craft (Higgins LCVP, Daihatsu)
    float planeClose = 300.0f, planeLow = 150.0f;                           // m: a plane the craft's guns may take
    float q = 0.04f;                                                        // deadly share of one healthy shore gun, per craft it hits
    float deadlyHit = 110.0f, deadlyMul = 3.0f;                             // hull damage of a deadly hit: at least this, else x mul
    float scratch = 0.05f;                                                  // x the damage through the armour of a not deadly hit
    float shellFrom = 60.0f;                                                // raw damage from which a hit is a shell: the game's damage
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;
        float (*volatile keepFloat)(const char*, const char*, float) = &scale_fire_no_float;
        (void)keepInt; (void)keepFloat;
        const bool on = ultra::IniInt("assault", "enabled", 0) != 0;
        v.craftMg = on && ultra::IniInt("assault", "craft_mg", 1) != 0;
        v.losses = on && ultra::IniInt("assault", "losses", 1) != 0;
        const int a = ultra::IniInt("assault", "craft_a", v.craft[0]), b = ultra::IniInt("assault", "craft_b", v.craft[1]);
        if (a > 0) v.craft[0] = a;
        if (b > 0) v.craft[1] = b;
        const auto in = [](float x, float lo, float hi, float d) { return x >= lo && x <= hi ? x : d; };
        v.planeClose = in(ultra::IniFloat("assault", "plane_close", v.planeClose), 0.0f, 2000.0f, v.planeClose);
        v.planeLow = in(ultra::IniFloat("assault", "plane_low", v.planeLow), 0.0f, 2000.0f, v.planeLow);
        v.q = in(ultra::IniFloat("assault", "q", v.q), 0.0f, 1.0f, v.q);
        v.deadlyHit = in(ultra::IniFloat("assault", "deadly_hit", v.deadlyHit), 0.0f, 10000.0f, v.deadlyHit);
        v.deadlyMul = in(ultra::IniFloat("assault", "deadly_mul", v.deadlyMul), 1.0f, 100.0f, v.deadlyMul);
        v.scratch = in(ultra::IniFloat("assault", "scratch", v.scratch), 0.0f, 1.0f, v.scratch);
        v.shellFrom = in(ultra::IniFloat("assault", "shell_from", v.shellFrom), 1.0f, 10000.0f, v.shellFrom);
        return v;
    }();
    return s;
}
inline bool isCraft(const Settings& s, int32_t classId) {
    if (classId <= 0) return false;
    for (int32_t id : s.craft) if (id == classId) return true;
    return false;
}

// ---- 1. the machine guns of a craft (UnitGunneryAi category 1). isKind numbers as ai/units.h
enum : int32_t { kPlane = 15, kKamikaze = 23, kSquadron = 24, kFort = 27, kHeadquarters = 28, kCoastGun = 69, kAirfield = 70 };
enum class CraftAim : int8_t { Game, Shore, No };                           // Game: the game's own rules decide
struct TargetFacts { bool plane, shore; float distance, height; };
inline CraftAim craftAim(const Settings& s, const TargetFacts& t) {
    if (t.shore) return CraftAim::Shore;
    if (t.plane) return t.distance <= s.planeClose && t.height <= s.planeLow ? CraftAim::Game : CraftAim::No;
    return CraftAim::Game;
}

// ---- 2. losses on the run-in
inline uint64_t mix(uint64_t x) {                                           // splitmix64
    constexpr uint64_t kGoldenStep = 11400714819323198485ull;               // 2^64 / the golden ratio
    x += kGoldenStep;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}
inline double verdictRoll(uint32_t craft, uint32_t gun) { return static_cast<double>(mix((uint64_t{craft} << 32) | gun) >> 11) * (1.0 / 9007199254740992.0); }
inline bool deadly(const Settings& s, uint32_t craft, uint32_t gun, float health) {
    const double h = health < 0.0f ? 0.0 : health > 1.0f ? 1.0 : health;
    return verdictRoll(craft, gun) < s.q * h;
}
// the hull damage of one hit by a gun on the shore on a craft (raw = the game's, armour = the craft's)
inline float craftHullDamage(const Settings& s, float raw, float armour, bool isDeadly) {
    if (!(raw > 0.0f) || raw >= s.shellFrom) return raw;
    if (isDeadly) return raw * s.deadlyMul > s.deadlyHit ? raw * s.deadlyMul : s.deadlyHit;
    if (!(raw > armour)) return raw;
    return armour + (raw - armour) * s.scratch;
}
}  // namespace assault
