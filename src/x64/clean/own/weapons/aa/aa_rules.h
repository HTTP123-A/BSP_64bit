// aa_rules.h - anti-aircraft fire that looks like the war and costs little: which rounds are drawn, which flak bursts are drawn, which plane a
// gun takes when many come at once, what a CIWS shoots at, and how rounds can be merged. Pure numbers (no game): the game code feeds them
// (gun_fire.h, shells.h, shots/impact.cpp, generated_ai/xmixed864fe0r_01.cpp, gunners.h; settings from [aa] of bsp_ultra.ini in aa_settings.h);
// tests/weapons/aa_rules_test.cpp checks them. Owner 22/12: "lưới lửa AA nhìn real nhưng chất, đừng xả đạn ồ ạt"; spread the guns over the planes;
// CIWS fully automatic; balance rounds / damage / range.
//
//   What is drawn (visuals=1). Nothing here changes what flies or hits: every round is still a shot of its own with its own hit test.
//     light AA       only every Nth round of a mount gets its tracer (TravelEfx): .50 / 13 mm 1 in 5, 20-28 mm 1 in 4, 37-40 mm 1 in 3 (the belts of
//                    the war: 20 mm Oerlikon about 1 in 4-5 tracers, Bofors clips 1 in 3-4; the film shows only the tracers). Farther than lod_km from
//                    the camera N doubles. The other rounds fly without a trail and leave no splash where they fall into the sea.
//     budget         at most tracers_per_s tracers start in one second over the whole battle (the rest fly unseen), so a wall of 30 ships does not
//                    cost more than a few.
//     muzzle flash   every round near the camera (flash_near_m), else every flash_every-th round; the unit still hears of each shot.
//     heavy AA       one flak puff per mount and salvo: a burst of the same mount within puff_window seconds of its last drawn puff is not drawn
//                    (twin 5"/38: one puff, not two on the same spot); at most puffs_per_s puffs a second. The burst damage is the same for all.
//   Who shoots at which plane (spread=1). The gunnery AI of a unit hands each gun the first target it accepts from a list (best last). Now the
//     AA categories (machine guns, flak, dual purpose) sort that list by danger - time until the plane is over the ship (closer and faster
//     towards it first: a torpedo bomber on its run, a dive bomber in its dive) within the game's own rank of kinds - and a target takes at most
//     `cap` guns of the category: light AA cap = max(spread_min, ceil(guns / targets)) (local control); heavy AA as fire control directors
//     (Mk 37: 1-4 per ship, one target each): cap = ceil(guns / min(directors, targets)), directors = clamp(guns / 2, 1, 4).
//     A gun whose every target is full takes the best one it accepts (no gun stays silent). A CIWS takes the most dangerous, no cap.
//   CIWS (ciws=1): its own fire control, the player's hands never on it: missiles of the enemy first (soonest to arrive), then planes by danger,
//     inside its reach; exact radar aim (no crew error), a short pause when it changes target.
//   Merge (merge=k, 1 = off): one round in k of a light AA mount flies, with k times the damage. Mean damage the same; only if a flight shows
//     that the shots themselves (not their effects) cost the frames. aa_rules_test.cpp: Monte-Carlo of time to kill, k = 1 against k = 2, 3.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace aafire {
struct Settings {
    bool visuals = true;                    // [aa] visuals
    int tracerMg = 5, tracerLight = 4, tracerMedium = 3;   // tracer_mg tracer_light tracer_medium: 1 in N rounds drawn
    float lodKm = 2.5f;                     // lod_km: farther from the camera N doubles
    float tracersPerSecond = 160.0f;        // tracers_per_s, 0 = no budget
    float flashNearM = 800.0f;              // flash_near_m
    int flashEvery = 2;                     // flash_every
    float puffWindow = 0.6f;                // puff_window seconds
    float puffsPerSecond = 40.0f;           // puffs_per_s, 0 = no budget
    bool spread = true;                     // spread
    int spreadMin = 2;                      // spread_min: guns a light AA target may always take
    int mostDirectors = 4;                  // directors: most heavy AA groups of one ship
    bool ciws = true;                       // ciws
    float ciwsSwitch = 0.3f;                // ciws_switch: seconds of no fire after a new target
    float ciwsMissileSpeed = 250.0f;        // ciws_missile_speed m/s, for lead and time to arrive (the list has no speed)
    int merge = 1;                          // merge (1 = off)
    float damageMg = 1.0f, damageLight = 1.0f, damageMedium = 1.0f, damageHeavy = 1.0f;   // damage_mg ... damage_heavy: balance
    float logSeconds = 0.0f;                // log_s: a line of rounds, hits and bursts per band every so many seconds, 0 = none
};

// ---- bands of AA guns, from the shot's name ("20mm/70 Oerlikon AA", "40mm Bofors AA", ".5 cal twin AA mg", "CIWS 30mm")
enum Band : int { kMg = 0, kLight = 1, kMedium = 2, kHeavy = 3, kCiws = 4, kBands = 5 };
inline const char* bandName(int b) {
    static const char* const names[kBands] = {"mg", "light", "medium", "heavy", "ciws"};
    return b >= 0 && b < kBands ? names[b] : "?";
}
inline bool hasText(const char* text, const char* part) {               // without regard to case
    if (text == nullptr) return false;
    const size_t n = std::strlen(part);
    for (const char* t = text; *t; ++t) {
        size_t i = 0;
        while (i < n && t[i] && (t[i] | 0x20) == (part[i] | 0x20)) ++i;
        if (i == n) return true;
    }
    return false;
}
// the calibre in mm: the first number followed by "mm"; ".5" / "cal" = 12.7; 0 = none found
inline float calibreOf(const char* name) {
    if (name == nullptr) return 0.0f;
    for (const char* t = name; *t; ++t) {
        if (*t < '0' || *t > '9') continue;
        float v = 0.0f;
        const char* p = t;
        while (*p >= '0' && *p <= '9') v = v * 10.0f + static_cast<float>(*p++ - '0');
        while (*p == ' ') ++p;
        if ((p[0] | 0x20) == 'm' && (p[1] | 0x20) == 'm') return v;
        t = p - 1;
    }
    return hasText(name, ".5") || hasText(name, "cal") ? 12.7f : 0.0f;
}
inline bool isCiwsName(const char* name) { return hasText(name, "CIWS") || hasText(name, "Phalanx") || hasText(name, "Goalkeeper") || hasText(name, "AK-630"); }
// a bullet (not flak): by its name; unknown = light
inline Band bulletBand(const char* name) {
    if (isCiwsName(name)) return kCiws;
    const float mm = calibreOf(name);
    if (mm <= 0.0f) return kLight;
    if (mm < 19.0f) return kMg;
    if (mm < 35.0f) return kLight;
    return kMedium;
}
inline int tracerEvery(const Settings& s, Band band, float cameraMetres) {
    int n = band == kMg ? s.tracerMg : band == kMedium ? s.tracerMedium : band == kCiws ? s.tracerLight : band == kHeavy ? 1 : s.tracerLight;
    if (n < 1) n = 1;
    if (s.lodKm > 0.0f && cameraMetres > s.lodKm * 1000.0f) n *= 2;
    return n;
}
inline float damageFactor(const Settings& s, Band band) {
    switch (band) {
    case kMg: return s.damageMg;
    case kLight: case kCiws: return s.damageLight;
    case kMedium: return s.damageMedium;
    default: return s.damageHeavy;
    }
}

// ---- counters that many threads may touch: a fixed table by the address of the mount (two mounts on one slot share a count: harmless)
constexpr uint32_t kSlots = 2048;
inline uint32_t slotOf(uint64_t key) { key ^= key >> 17; key *= 0x9E3779B97F4A7C15ull; return static_cast<uint32_t>(key >> 40) & (kSlots - 1); }
// is this round of the mount the one in `every` that is drawn? count = the mount's count before this round (it is then raised by one)
inline bool isDrawn(uint32_t countBefore, int every) { return every <= 1 || countBefore % static_cast<uint32_t>(every) == 0; }

// ---- per second budgets on the game clock: at most `perSecond` in any second (a new second begins the count again)
struct Budget {
    int second = -1, used = 0;
    bool take(float now, float perSecond) {
        if (perSecond <= 0.0f) return true;
        const int s = static_cast<int>(std::floor(now));
        if (s != second) { second = s; used = 0; }
        if (static_cast<float>(used) >= perSecond) return false;
        ++used;
        return true;
    }
};
// one puff per salvo of a mount: drawn when the last drawn puff of the mount is at least `window` seconds old (or from another mission: later)
inline bool puffDue(float lastDrawn, float now, float window) { return !(now >= lastDrawn) || now - lastDrawn >= window || lastDrawn < 0.0f; }

// ---- danger: seconds until the plane is over the ship, from the gap (plane - ship) and its velocity. Not coming closer: 1000 + its distance / 100
struct V3 { float x, y, z; };
inline float timeToArrive(const V3& gap, const V3& velocity) {
    const float d = std::sqrt(gap.x * gap.x + gap.y * gap.y + gap.z * gap.z);
    if (d < 1.0f) return 0.0f;
    const float closing = -(gap.x * velocity.x + gap.y * velocity.y + gap.z * velocity.z) / d;
    if (closing < 5.0f) return 1000.0f + d / 100.0f;
    return d / closing;
}
// ---- guns per target
inline int directorsOf(int guns, int most) { int d = guns / 2; if (d < 1) d = 1; if (d > most) d = most; return d; }
inline int capPerTarget(bool heavy, int guns, int targets, const Settings& s) {
    if (guns <= 0 || targets <= 0) return 1;
    if (heavy) {
        int groups = directorsOf(guns, s.mostDirectors < 1 ? 1 : s.mostDirectors);
        if (groups > targets) groups = targets;
        return (guns + groups - 1) / groups;
    }
    const int even = (guns + targets - 1) / targets;
    return even > s.spreadMin ? even : s.spreadMin;
}
// The choice of one gun: candidates best first (index 0 = best); accepts(i): may the gun shoot at it; engaged[i]: guns already on it.
// Returns the first accepted with room under cap, else the first accepted (full), else -1.
template <class Accepts> int pickTarget(int count, Accepts accepts, const int* engaged, int cap, bool noCap) {
    int fallback = -1;
    for (int i = 0; i < count; ++i) {
        if (!accepts(i)) continue;
        if (noCap || engaged[i] < cap) return i;
        if (fallback < 0) fallback = i;
    }
    return fallback;
}

// ---- CIWS: the most dangerous thing in reach; missiles always before planes
struct Threat { bool missile; float distance, arrive; };
inline bool moreDangerous(const Threat& a, const Threat& b) {
    if (a.missile != b.missile) return a.missile;
    return a.arrive < b.arrive;
}
inline int ciwsPick(const Threat* t, int count, float reach) {
    int best = -1;
    for (int i = 0; i < count; ++i) {
        if (!(t[i].distance < reach)) continue;
        if (best < 0 || moreDangerous(t[i], t[best])) best = i;
    }
    return best;
}

// ---- merge: is this round of the mount one that flies (1 in k), and with what damage factor
inline bool flies(uint32_t countBefore, int k) { return k <= 1 || countBefore % static_cast<uint32_t>(k) == 0; }
}  // namespace aafire
