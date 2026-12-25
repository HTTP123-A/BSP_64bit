// ciws_rules.h - the fire control of a close-in weapon (Phalanx, AK-630, ...): what it looks at, when it turns, when it fires, when it rests.
// Pure numbers, no game: gunners.h ciwsStep feeds it in the game, tests/weapons/ciws_rules_test.cpp checks it and fights battles with it (ciws_rules.py battle).
// Owner 25.12: "a CIWS is fully automatic: it works out by itself when to turn, when to fire, when to track". One rule for the player's ship and the AI's.
//
//   Looks     all round, `track` times as far as it hits; only at what its free sector lets it fire at (the turret limits of the ship's data).
//   Takes     1. missiles coming at this ship, 2. planes on an attack course by the time they need, 3. others in reach, 4. what is still far off.
//             What flies away is no target. A target a sister mount already has is worth less, so two mounts share a raid. Boats only for the 30 mm guns.
//   Fires     in reach only, in bursts (`burst` seconds, then `pause` to look what became of the target; a dead one is gone from the list: the next).
//   Rests     `hold` seconds after the last target it goes to its rest position and stands still.
//   Magazine  the real one; empty = `reload` seconds without fire. In a lull (`lull` seconds without a target) the crew fills it up again.
// Every time is a time of the game's clock, no step counts and nothing depends on the length of a step.
// The real weapons (read 25.12): Phalanx Mk 15 has its search and its track radar on the mount, 1,550 rounds (Block 1 on), 3,000 or 4,500 rounds a minute, 1,490 m
// effective, tracks from about 9 km, bursts of 60 / 100 or continuous, kills then looks for the next, inbound targets only; surface mode only from Block 1B, 1999
// (navweaps.com WNUS_Phalanx, man.fas.org mk-15). AK-630M: 2,000 rounds, 4,000-5,000 a minute, against small ships too (navweaps.com, roe.ru).
#pragma once
#include "aa_rules.h"

namespace aafire::ciws {
struct Rules {
    float track = 3.0f;                     // looks this many times its reach
    float missileMiss = 150.0f;             // metres: a missile that will pass this close comes at this ship, whatever it was fired at
    float planeMiss = 350.0f, planeSeconds = 40.0f;   // a plane that will pass this close within this time is on an attack course
    float soon = 3.0f;                      // a plane on its way that is in reach within so many seconds goes before one that only passes by in reach
    float look = 0.2f;                      // seconds between two looks at everything
    float burst = 1.5f, pause = 0.35f;      // about 100 rounds, then a look at the result
    float hold = 2.0f;                      // stays on the last bearing this long before it goes to rest
    float lull = 10.0f;                     // seconds without a target before the magazine is filled up again
};
struct Weapon { int magazine; bool boats; };
// by the calibre of its bullet's name: 30 mm (AK-630, H/PJ-11) has the surface mode, 20 mm (Phalanx before Block 1B) and the 40 mm test mount not
inline Weapon weaponOf(const char* shotName) {
    const float mm = calibreOf(shotName);
    return mm >= 29.0f && mm <= 31.0f ? Weapon{2000, true} : Weapon{1550, false};
}

// ---- what it sees
struct Track {
    uint64_t key = 0;                       // the same thing at the next look, never 0
    bool missile = false, boat = false, atUs = false;   // atUs: a missile that was fired at this ship
    bool shared = false;                    // a sister mount has it
    V3 gap{}, velocity{};                   // from the mount, against the ship
    float turn = 0.0f;                      // seconds the mount needs to turn there
};
enum Rank : int { kMissileAtUs = 0, kAttacker = 1, kInReach = 2, kAttackerFar = 3, kFar = 4, kNoTarget = 5 };
struct Danger { int rank = kNoTarget; float cost = 0.0f; };

inline float dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const V3& a) { return std::sqrt(dot(a, a)); }
inline bool fliesAway(const Track& t) {                                      // more than 107 degrees off the way to us
    const float speed = length(t.velocity), d = length(t.gap);
    return speed > 20.0f && d > 1.0f && dot(t.gap, t.velocity) > 0.3f * speed * d;
}
inline Danger dangerOf(const Track& t, const Rules& r, const Weapon& w, float reach) {
    const float d = length(t.gap), speed2 = dot(t.velocity, t.velocity);
    if (d >= reach * r.track || (t.boat && !w.boats) || (!t.boat && fliesAway(t))) return {};
    const float when = speed2 > 25.0f ? -dot(t.gap, t.velocity) / speed2 : -1.0f;        // seconds to the nearest point of its way
    const V3 at{t.gap.x + t.velocity.x * when, t.gap.y + t.velocity.y * when, t.gap.z + t.velocity.z * when};
    const float miss = when > 0.0f ? length(at) : d, burden = t.turn * 0.5f + (t.shared ? 4.0f : 0.0f) + (t.boat ? 100.0f : 0.0f);
    if (t.missile && (t.atUs || miss < r.missileMiss)) return {kMissileAtUs, (when > 0.0f ? when : d * 0.01f) + burden};
    if (!t.missile && !t.boat && when > 0.0f && when < r.planeSeconds && miss < r.planeMiss) {
        const bool soon = d - reach < r.soon * std::sqrt(speed2);
        return {soon ? kAttacker : kAttackerFar, when + burden};
    }
    return {d < reach ? kInReach : kFar, d * 0.01f + burden};
}
inline bool isWorse(const Danger& a, const Danger& b) { return a.rank != b.rank ? a.rank > b.rank : a.cost > b.cost; }

// ---- the mount
struct Mount {
    uint64_t target = 0;
    int rank = kNoTarget;
    float since = 0.0f;                     // when it took this target
    float nextLook = 0.0f, burstFrom = -1.0f, pauseUntil = 0.0f, lastTarget = -1.0e9f, last = -1.0f;
    float rounds = 0.0f;
    bool reloading = false;
    V3 seenAt{}, speed{};                   // of a missile: the list has no speed, it is measured
    float seenWhen = -1.0f;
};
inline void start(Mount& m, const Weapon& w, float now) {
    m = Mount{};
    m.rounds = static_cast<float>(w.magazine);
    m.last = now;
}
// first call of a step: the clock and the magazine. spent = the rounds fired since the last step
inline void tick(Mount& m, const Weapon& w, const Rules& r, float reload, float now, int spent) {
    const float dt = now - m.last, full = static_cast<float>(w.magazine);
    if (dt < 0.0f || dt > 60.0f) { start(m, w, now); return; }              // another mission
    m.last = now;
    m.rounds -= static_cast<float>(spent);
    if (m.rounds < 1.0f && !m.reloading) { m.rounds = 0.0f; m.reloading = true; }
    const bool lull = m.target == 0 && now - m.lastTarget > r.lull;
    if ((m.reloading || lull) && m.rounds < full) m.rounds += reload > 0.0f ? dt * full / reload : full;
    if (m.rounds >= full) { m.rounds = full; m.reloading = false; }
}
inline bool isLookDue(const Mount& m, float now) { return now >= m.nextLook; }
// takes the most dangerous track; free(i): may the mount fire there (its line of fire), asked for the best ones only
template <class Free> int choose(Mount& m, const Track* t, int count, const Rules& r, const Weapon& w, float reach, float now, Free free) {
    m.nextLook = now + r.look;
    uint64_t refused[6];
    int refusals = 0, best = -1;
    Danger least;
    for (;;) {
        best = -1;
        least = {};
        for (int i = 0; i < count; ++i) {
            bool isRefused = false;
            for (int k = 0; k < refusals; ++k) isRefused = isRefused || refused[k] == t[i].key;
            if (isRefused) continue;
            Danger d = dangerOf(t[i], r, w, reach);
            if (t[i].key == m.target) d.cost -= 1.0f;                        // no swinging between two of the same danger
            if (d.rank != kNoTarget && (best < 0 || isWorse(least, d))) { best = i; least = d; }
        }
        if (best < 0 || free(best)) break;
        if (refusals == 6) { best = -1; break; }
        refused[refusals++] = t[best].key;
    }
    const uint64_t key = best < 0 ? 0 : t[best].key;
    if (key != m.target) {
        bool held = false;                                                    // in a burst only a missile at this ship takes the mount off a living target
        int at = -1;
        for (int i = 0; i < count; ++i) if (t[i].key == m.target) { at = i; held = m.burstFrom >= 0.0f && dangerOf(t[i], r, w, reach).rank != kNoTarget; }
        for (int k = 0; k < refusals; ++k) held = held && refused[k] != m.target;
        if (held && !(least.rank == kMissileAtUs && m.rank != kMissileAtUs)) return at;
        m.target = key;
        m.since = now;
        m.burstFrom = -1.0f;
        m.seenWhen = -1.0f;
    }
    m.rank = least.rank;
    return best;
}
inline void loseTarget(Mount& m, float now) { m.target = 0; m.rank = kNoTarget; m.burstFrom = -1.0f; m.nextLook = now; }   // it is gone: look at once
// the speed of a missile, from two places at least a tenth of a second apart; until then `guess`
inline V3 speedOf(Mount& m, const V3& place, const V3& guess, float now) {
    if (m.seenWhen < 0.0f || now < m.seenWhen) { m.seenAt = place; m.seenWhen = now; m.speed = guess; return guess; }
    const float dt = now - m.seenWhen;
    if (dt >= 0.1f) {
        m.speed = {(place.x - m.seenAt.x) / dt, (place.y - m.seenAt.y) / dt, (place.z - m.seenAt.z) / dt};
        m.seenAt = place;
        m.seenWhen = now;
    }
    return m.speed;
}
// where a round of `shotSpeed` meets a thing at `gap` with `velocity`, from the mount
inline V3 meeting(const V3& gap, const V3& velocity, float shotSpeed) {
    V3 at = gap;
    for (int i = 0; i < 6 && shotSpeed > 1.0f; ++i) {
        const float t = length(at) / shotSpeed;
        at = {gap.x + velocity.x * t, gap.y + velocity.y * t, gap.z + velocity.z * t};
    }
    return at;
}
// a target is held: does it fire in this step? onTarget: the barrels point at the meeting point, in reach
inline bool fires(Mount& m, const Rules& r, float settle, float now, bool onTarget) {
    m.lastTarget = now;
    if (m.reloading || m.rounds < 1.0f || !onTarget || now - m.since < settle || now < m.pauseUntil) { m.burstFrom = -1.0f; return false; }
    if (m.burstFrom < 0.0f) m.burstFrom = now;
    if (now - m.burstFrom < r.burst) return true;
    m.burstFrom = -1.0f;                                                     // the burst is out: look what became of it
    m.pauseUntil = now + r.pause;
    m.nextLook = now;
    return false;
}
inline bool rests(const Mount& m, const Rules& r, float now) { return m.target == 0 && now - m.lastTarget >= r.hold; }
}  // namespace aafire::ciws
