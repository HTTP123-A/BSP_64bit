// aam_lock_test.cpp - own/weapons/missiles/aam_lock.h (the AAM lock of the player's jet, as aam_lock.cpp runs it every HUD frame), offline:
// the cone, the range, acquire -> lock time, tones, target switching, lost lock (out of the cone / range, dead), hysteresis, put away,
// the clock going back, the hand-off to the launch (racks.cpp) and the table.
// Build and run: python -B src/x64/clean/tests/aam_lock/run.py
#include "../../own/weapons/missiles/aam_lock.h"
#include "../../own/weapons/missile_kind.h"
#include <cstdio>

namespace aam = weapons::missile::aam;
namespace {
int g_failed = 0, g_passed = 0;
void expect(bool ok, const char* what) {
    if (ok) { ++g_passed; return; }
    ++g_failed;
    std::printf("FAIL %s\n", what);
}
constexpr float kPi = 3.14159265f;
// a contact at distance d, angle a (degrees) off the nose to the right, the jet at the origin looking along +z
aam::Contact at(uint32_t key, int32_t number, float d, float degrees, float up = 0.0f) {
    const float r = degrees * kPi / 180.0f;
    return {key, number, {d * std::sin(r), up, d * std::cos(r)}};
}
const aam::Eye kEye{{0, 0, 0}, {0, 0, 1}};
const aam::Spec& kAim9 = *aam::specOf(1010);

// runs frames of 1/60 s from t0 to t1 with the same contacts; returns the cues seen
struct Seen { int tones = 0, ticks = 0, locked = 0, lost = 0; };
Seen run(aam::Lock& lock, const aam::Spec* spec, bool active, const aam::Contact* c, int n, float t0, float t1) {
    Seen s;
    for (float t = t0; t < t1; t += 1.0f / 60.0f) {
        const aam::Cue cue = aam::step(lock, spec, active, kEye, c, n, t);
        s.tones += cue.lockTone; s.ticks += cue.acquireTick; s.locked += cue.locked; s.lost += cue.lost;
    }
    return s;
}
}  // namespace

int main() {
    // ---- the table: the three guided AAMs, each also a switched air missile (a Missile shot of a plane's rack)
    for (const aam::Spec& s : aam::kAirToAir) expect(weapons::missile::isSwitchedAirMissile(s.vehicle), "table: every AAM is a switched air missile (Missile shot)");
    expect(aam::isAirToAir(1010) && aam::isAirToAir(1011) && aam::isAirToAir(1029), "table: AIM-9, R-33, AIM-120C are AAMs");
    expect(!aam::isAirToAir(1000) && !aam::isAirToAir(972) && !aam::isAirToAir(973) && !aam::isAirToAir(1026), "table: AGM-109, Tomahawk, Standard, AIM-54 are not");
    expect(aam::specOf(1010)->range == 2200.0f && aam::specOf(1011)->range == 3800.0f && aam::specOf(1029)->range == 4500.0f, "table: ranges of smartweapons.lua");

    // ---- cone and range
    {
        aam::Lock lock;
        const aam::Contact inside = at(1, 41, 1500, 29), outsideCone = at(2, 42, 1500, 31), outsideRange = at(3, 43, 2300, 0), behind = at(4, 44, 500, 180);
        aam::step(lock, &kAim9, true, kEye, &inside, 1, 0.0f);
        expect(lock.status == aam::Status::Acquiring && lock.key == 1, "cone: 29 deg at 1500 m is taken");
        lock = {}; aam::step(lock, &kAim9, true, kEye, &outsideCone, 1, 0.0f);
        expect(lock.status == aam::Status::Search && lock.key == 0, "cone: 31 deg is not");
        lock = {}; aam::step(lock, &kAim9, true, kEye, &outsideRange, 1, 0.0f);
        expect(lock.status == aam::Status::Search, "range: 2300 m on the nose is beyond the AIM-9");
        lock = {}; aam::step(lock, aam::specOf(1029), true, kEye, &outsideRange, 1, 0.0f);
        expect(lock.status == aam::Status::Acquiring, "range: 2300 m is inside the AIM-120C");
        lock = {}; aam::step(lock, &kAim9, true, kEye, &behind, 1, 0.0f);
        expect(lock.status == aam::Status::Search, "cone: behind the jet is never taken");
        const aam::Contact high = at(5, 45, 1000, 0, 1000.0f * std::tan(25.0f * kPi / 180.0f));   // 25 deg above the nose (distance ~1103 m)
        lock = {}; aam::step(lock, &kAim9, true, kEye, &high, 1, 0.0f);
        expect(lock.status == aam::Status::Acquiring, "cone: also up and down (25 deg above the nose)");
    }
    // ---- acquire -> lock, tones
    {
        aam::Lock lock;
        const aam::Contact c = at(7, 77, 1200, 5);
        Seen s = run(lock, &kAim9, true, &c, 1, 0.0f, 0.25f);
        expect(lock.status == aam::Status::Acquiring && s.locked == 0 && s.ticks >= 1 && s.tones == 0, "lock: acquiring before lockSeconds, a tick, no tone");
        s = run(lock, &kAim9, true, &c, 1, 0.25f, 0.40f);
        expect(lock.status == aam::Status::Locked && s.locked == 1 && s.tones == 1 && lock.number == 77, "lock: locked after 0.3 s, one lock tone, the target's number");
        s = run(lock, &kAim9, true, &c, 1, 0.40f, 3.4f);
        expect(lock.status == aam::Status::Locked && s.tones == 2 && s.locked == 0 && s.ticks == 0, "lock: the tone again every 1.5 s while locked, no ticks");
        expect(lock.distance > 1199.0f && lock.distance < 1201.0f, "lock: distance of the target");
    }
    // ---- target switching: the one nearest the nose is taken; a locked target is kept while another is nearer the nose; when it is gone, the next
    {
        aam::Lock lock;
        aam::Contact c[2] = {at(10, 100, 900, 20), at(11, 110, 1800, 3)};
        run(lock, &kAim9, true, c, 2, 0.0f, 0.5f);
        expect(lock.status == aam::Status::Locked && lock.key == 11, "switch: the contact nearest the nose wins over the nearer one");
        c[0] = at(10, 100, 900, 1);                                       // the other one comes onto the nose
        run(lock, &kAim9, true, c, 2, 0.5f, 1.0f);
        expect(lock.status == aam::Status::Locked && lock.key == 11, "switch: a held lock is not stolen");
        c[1] = at(11, 110, 1800, 60);                                     // the locked one turns away out of the kept cone (36 deg)
        aam::Cue cue = aam::step(lock, &kAim9, true, kEye, c, 2, 1.0f);
        expect(cue.lost && lock.status == aam::Status::Acquiring && lock.key == 10 && lock.number == 100, "switch: lock lost -> the next one is acquired at once");
        Seen s = run(lock, &kAim9, true, c, 2, 1.0f + 1.0f / 60.0f, 1.4f);
        expect(lock.status == aam::Status::Locked && lock.key == 10 && s.locked == 1, "switch: the new one is locked after its own lock time");
    }
    // ---- lost lock: out of the cone with hysteresis, out of range, dead (gone from the list)
    {
        aam::Lock lock;
        aam::Contact c = at(20, 200, 1500, 0);
        run(lock, &kAim9, true, &c, 1, 0.0f, 0.5f);
        c = at(20, 200, 1500, 33);                                        // beyond the cone, inside the kept cone (36 deg)
        aam::Cue cue = aam::step(lock, &kAim9, true, kEye, &c, 1, 0.6f);
        expect(!cue.lost && lock.status == aam::Status::Locked, "lost: 33 deg is still held (hysteresis)");
        c = at(20, 200, 1500, 37);
        cue = aam::step(lock, &kAim9, true, kEye, &c, 1, 0.7f);
        expect(cue.lost && lock.status == aam::Status::Search && lock.key == 0, "lost: 37 deg drops the lock -> search");
        c = at(20, 200, 1500, 0);
        run(lock, &kAim9, true, &c, 1, 0.8f, 1.3f);
        c = at(20, 200, 2500, 0);                                         // 2500 m: within 1.2 x 2200
        cue = aam::step(lock, &kAim9, true, kEye, &c, 1, 1.4f);
        expect(!cue.lost && lock.status == aam::Status::Locked, "lost: 2500 m held (kept range 2640 m)");
        c = at(20, 200, 2700, 0);
        cue = aam::step(lock, &kAim9, true, kEye, &c, 1, 1.5f);
        expect(cue.lost && lock.status == aam::Status::Search, "lost: 2700 m drops it");
        c = at(20, 200, 1000, 0);
        run(lock, &kAim9, true, &c, 1, 1.6f, 2.1f);
        cue = aam::step(lock, &kAim9, true, kEye, nullptr, 0, 2.2f);       // shot down: not in the list any more
        expect(cue.lost && lock.status == aam::Status::Search && lock.number == 0, "lost: a dead target drops the lock");
        // acquiring a target that leaves the cone: back to search, never locked
        lock = {};
        c = at(21, 210, 1000, 10);
        aam::step(lock, &kAim9, true, kEye, &c, 1, 3.0f);
        c = at(21, 210, 1000, 31);                                        // no hysteresis while only acquiring
        cue = aam::step(lock, &kAim9, true, kEye, &c, 1, 3.1f);
        expect(!cue.lost && lock.status == aam::Status::Search, "lost: an acquiring target outside the cone is let go (no lost cue)");
    }
    // ---- put away (Shift released / another weapon) and the clock going back
    {
        aam::Lock lock;
        const aam::Contact c = at(30, 300, 1000, 0);
        run(lock, &kAim9, true, &c, 1, 0.0f, 0.5f);
        aam::step(lock, &kAim9, false, kEye, &c, 1, 0.6f);
        expect(lock.status == aam::Status::Off && lock.key == 0, "off: not aiming resets the lock");
        run(lock, &kAim9, true, &c, 1, 5.0f, 5.5f);
        aam::step(lock, nullptr, true, kEye, &c, 1, 5.6f);
        expect(lock.status == aam::Status::Off, "off: no AAM in hand resets the lock");
        run(lock, &kAim9, true, &c, 1, 10.0f, 10.5f);
        aam::step(lock, &kAim9, true, kEye, &c, 1, 1.0f);                // a load: the clock is earlier
        expect(lock.status == aam::Status::Acquiring && lock.since == 1.0f, "clock back: the lock starts over");
    }
    // ---- looks
    {
        expect(!aam::lookOf(aam::Status::Search).boxShown && aam::lookOf(aam::Status::Acquiring).boxShown && aam::lookOf(aam::Status::Locked).boxBlinks,
               "looks: box while acquiring, blinking when locked");
        expect(aam::lookOf(aam::Status::Locked).reticle.r > 0.9f && aam::lookOf(aam::Status::Locked).reticle.g < 0.3f, "looks: red reticle when locked");
        expect(aam::lookOf(aam::Status::Off).reticle.r == 1.0f && aam::lookOf(aam::Status::Off).reticle.g == 1.0f, "looks: Off gives the game's white back");
        int on = 0;
        for (int i = 0; i < 100; ++i) on += aam::blinkOn(i / 100.0f);
        expect(on >= 48 && on <= 52, "looks: the box is on half of the time (4 Hz)");
    }
    // ---- the hand-off to the launch
    {
        int32_t target = 1234;
        expect(!aam::playerLaunchTarget(0x1000, 0.0f, target) && target == 1234, "launch: nothing published -> not the player's plane");
        aam::publish(0x1000, 77, 10.0f);
        expect(aam::playerLaunchTarget(0x1000, 10.2f, target) && target == 77, "launch: the player's jet with a lock -> its target");
        expect(!aam::playerLaunchTarget(0x2000, 10.2f, target) && target == 77, "launch: another plane (AI wingman) is not touched");
        expect(!aam::playerLaunchTarget(0x1000, 11.5f, target), "launch: an old word (player left the plane) is not used");
        expect(!aam::playerLaunchTarget(0x1000, 9.0f, target), "launch: a word from the future (a load) is not used");
        aam::publish(0x1000, 0, 12.0f);
        expect(aam::playerLaunchTarget(0x1000, 12.0f, target) && target == aam::kNoLock, "launch: the player's jet without a lock -> kNoLock (straight)");
    }
    std::printf("aam_lock: %d passed, %d failed\n", g_passed, g_failed);
    return g_failed ? 1 : 0;
}
