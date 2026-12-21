// aam_lock.h - the air-to-air lock of the player's jet (owner 17/12: "the AAM flies straight, no lock, no tone").
// An air-to-air missile (AAM) is a Missile shot (missile_kind.h, kind 20, its own RocketClass + vehicle) whose vehicle is a row of kAirToAir below:
// that row is what makes it an AAM everywhere (its lock, its reticle, its tones); ship missiles and air-to-ground missiles have no row.
// While the player aims (Shift) with an AAM in hand, step() looks every HUD frame for an enemy aircraft in a cone in front of the nose and within
// the missile's range: SEARCH (none) -> ACQUIRING (one held, lockSeconds) -> LOCKED (lock tone). A locked target is kept a little beyond the cone /
// range (keepFactor), then the lock is LOST and the search starts again. The HUD colours the reticle by the state and puts a box on the target
// (kLooks); a shot of the player's jet takes the locked target, without a lock it flies straight (kNoLock: the "<name> - NO LOCK" line of the
// release tick, missile_host.h aamLaunchTick). Everything is data here and no game header, so the offline test (clean/tests/aam_lock) runs it as it is.
// Game side: aam_lock.cpp (HUD of the plane, 609BD0) and racks/racks.cpp (the launch).
#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>

namespace weapons::missile::aam {

// ---- the AAMs. range: smartweapons.lua AamLoadouts (AIM-9 2200, R-33 3800) and AamFlights[1029].range (AIM-120C 4500);
// cone and lock time: AamCone 30 deg, AamLockTime 0.3 s (WPNCYCLE5, tuned by the owner 06/12). keepFactor: the hysteresis of a held lock.
struct Spec {
    int32_t vehicle;                                                       // its KamikazePlaneClass (VehicleClass number; SmartAamFlights key)
    const char* name;
    float range;                                                           // m
    float coneDegrees;                                                     // half angle around the nose
    float lockSeconds;                                                     // held this long in the cone: locked
    float keepFactor;                                                      // a locked target is kept up to range * f and cone * f
};
inline constexpr Spec kAirToAir[] = {
    {1010, "AIM-9", 2200.0f, 30.0f, 0.3f, 1.2f},
    {1011, "R-33", 3800.0f, 30.0f, 0.3f, 1.2f},
    {1029, "AIM-120C", 4500.0f, 30.0f, 0.3f, 1.2f},
};
constexpr const Spec* specOf(int32_t vehicle) {
    for (const Spec& s : kAirToAir) if (s.vehicle == vehicle) return &s;
    return nullptr;
}
constexpr bool isAirToAir(int32_t vehicle) { return specOf(vehicle) != nullptr; }

// ---- states and how the HUD shows them
enum class Status : uint8_t { Off, Search, Acquiring, Locked };
struct Colour { float r, g, b, a; };
struct Look {
    Colour reticle;                                                        // the rocket cross while an AAM is in hand
    Colour box;                                                            // the box on the target
    bool boxShown, boxBlinks;
};
inline constexpr Look kLooks[] = {                                         // by Status
    {{1.00f, 1.00f, 1.00f, 1.0f}, {1.00f, 1.00f, 1.00f, 1.0f}, false, false},   // Off: the rocket cross as the game draws it (white)
    {{0.30f, 1.00f, 0.40f, 1.0f}, {0.30f, 1.00f, 0.40f, 1.0f}, false, false},   // Search: green cross, no box
    {{1.00f, 0.85f, 0.20f, 1.0f}, {1.00f, 0.85f, 0.20f, 1.0f}, true, false},    // Acquiring: yellow cross, yellow box
    {{1.00f, 0.18f, 0.12f, 1.0f}, {1.00f, 0.18f, 0.12f, 1.0f}, true, true},     // Locked: red cross, red box blinking
};
static_assert(sizeof(kLooks) / sizeof(*kLooks) == static_cast<int>(Status::Locked) + 1);
constexpr const Look& lookOf(Status s) { return kLooks[static_cast<int>(s)]; }
constexpr const char* kStatusNames[] = {"OFF", "SEARCH", "ACQUIRING", "LOCKED"};

// ---- tones: the AAM's own effects of effects.lua, loaded with every mission by effects/kept_effects.h (kOlderFeatureEffects: no class field may
// name them; the old preloads through the AAM bullets' ExplGroundEfx / ExplUnderWaterArmorEfx go with kept_effects.py --fix). Nothing else plays them.
inline constexpr int32_t kLockToneEffect = 716;                            // AamLockTone: environment_sonar_02.fsb
inline constexpr int32_t kAcquireTickEffect = 714;                         // AamCockpitTick: click_01.fsb
inline constexpr float kTonePeriod = 1.5f;                                 // s: the lock tone again while locked
inline constexpr float kTickPeriod = 0.25f;                                // s: a tick while acquiring
inline constexpr float kBlinkHz = 4.0f;                                    // the locked box: on half of each period
inline bool blinkOn(float now) { return now < 0.0f || std::fmod(now * kBlinkHz, 1.0f) < 0.5f; }

// ---- one frame
struct V3 { float x, y, z; };
struct Eye { V3 place, forward; };                                         // the jet; forward of length 1
struct Contact { uint32_t key; int32_t number; V3 place; };                // an enemy aircraft alive: object address, unit number (Lua), place
struct Lock {
    Status status = Status::Off;
    uint32_t key = 0;                                                      // the target held (0 = none)
    int32_t number = 0;
    V3 place{};
    float distance = 0, since = 0, nextCue = 0;
};
struct Cue { bool lockTone = false, acquireTick = false, locked = false, lost = false; };

// distance and cosine of the angle off the nose
inline void sight(const Eye& eye, const V3& p, float& distance, float& cosine) {
    const float x = p.x - eye.place.x, y = p.y - eye.place.y, z = p.z - eye.place.z;
    distance = std::sqrt(x * x + y * y + z * z);
    cosine = distance > 0.0f ? (x * eye.forward.x + y * eye.forward.y + z * eye.forward.z) / distance : -1.0f;
}
inline bool inside(const Spec& s, float distance, float cosine, float factor) {
    constexpr float kRadians = 3.14159265f / 180.0f, kWidest = 89.0f;
    const float cone = s.coneDegrees * factor < kWidest ? s.coneDegrees * factor : kWidest;
    return distance > 0.5f && distance <= s.range * factor && cosine >= std::cos(cone * kRadians);
}

// active: an AAM in hand and the jet aims; spec: that AAM. contacts: the enemy aircraft alive this frame.
// The held target stays while it is inside (locked: with keepFactor); otherwise the one nearest the nose (then the nearest) is taken anew.
inline Cue step(Lock& lock, const Spec* spec, bool active, const Eye& eye, const Contact* contacts, int count, float now) {
    Cue cue;
    if (!active || !spec || now < lock.since) {                            // put away, or the clock went back (a load): start over
        lock = Lock{};
        if (!active || !spec) return cue;
    }
    if (lock.status == Status::Off) { lock.status = Status::Search; lock.since = lock.nextCue = now; }
    const Contact* held = nullptr;
    float heldDistance = 0;
    for (int i = 0; lock.key && i < count; ++i) {
        if (contacts[i].key != lock.key) continue;
        float d, c;
        sight(eye, contacts[i].place, d, c);
        if (inside(*spec, d, c, lock.status == Status::Locked ? spec->keepFactor : 1.0f)) { held = &contacts[i]; heldDistance = d; }
        break;
    }
    if (!held) {
        cue.lost = lock.status == Status::Locked;
        const Contact* best = nullptr;
        float bestCosine = -2, bestDistance = 0;
        for (int i = 0; i < count; ++i) {
            float d, c;
            sight(eye, contacts[i].place, d, c);
            if (!inside(*spec, d, c, 1.0f)) continue;
            if (!best || c > bestCosine + 1e-6f || (c > bestCosine - 1e-6f && d < bestDistance)) { best = &contacts[i]; bestCosine = c; bestDistance = d; }
        }
        if (best) {
            lock.status = Status::Acquiring;
            lock.key = best->key;
            lock.number = best->number;
            lock.since = lock.nextCue = now;
            held = best;
            heldDistance = bestDistance;
        } else {
            lock.status = Status::Search;
            lock.key = 0;
            lock.number = 0;
            lock.since = now;
        }
    }
    if (held) { lock.place = held->place; lock.distance = heldDistance; }
    if (lock.status == Status::Acquiring && now - lock.since >= spec->lockSeconds) {
        lock.status = Status::Locked;
        cue.locked = cue.lockTone = true;
        lock.nextCue = now + kTonePeriod;
    } else if (lock.status == Status::Locked && now >= lock.nextCue) {
        cue.lockTone = true;
        lock.nextCue = now + kTonePeriod;
    } else if (lock.status == Status::Acquiring && now >= lock.nextCue) {
        cue.acquireTick = true;
        lock.nextCue = now + kTickPeriod;
    }
    return cue;
}

// ---- the launch. The HUD thread publishes every frame which plane the player flies (one that carries an AAM) and the unit number of its locked
// target (0 = no lock); a rack of that plane (racks.cpp, any thread) asks it when it lets an AAM go. A word older than kFresh game seconds is not
// used (the player left that plane: it fires as an AI plane again).
inline constexpr int32_t kNoLock = -1;                                     // the launch's target: the player's AAM without a lock, no other target
inline constexpr float kFresh = 1.0f;
struct Handoff { std::atomic<uint32_t> plane{0}; std::atomic<int32_t> target{0}; std::atomic<float> at{-1.0f}; };
inline Handoff& handoff() { static Handoff h; return h; }
inline void publish(uint32_t plane, int32_t lockedNumber, float now) {
    Handoff& h = handoff();
    h.target.store(lockedNumber, std::memory_order_relaxed);
    h.at.store(now, std::memory_order_relaxed);
    h.plane.store(plane, std::memory_order_release);
}
// true: plane is the player's jet now, target = its locked unit number or kNoLock; false: not the player's (target unchanged)
inline bool playerLaunchTarget(uint32_t plane, float now, int32_t& target) {
    const Handoff& h = handoff();
    if (!plane || h.plane.load(std::memory_order_acquire) != plane) return false;
    const float at = h.at.load(std::memory_order_relaxed);
    if (now < at || now - at > kFresh) return false;
    const int32_t locked = h.target.load(std::memory_order_relaxed);
    target = locked > 0 ? locked : kNoLock;
    return true;
}
}  // namespace weapons::missile::aam
