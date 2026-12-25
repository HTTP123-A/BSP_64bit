// The way a turret takes from one of its sectors to another (own/weapons/sectors.h turnToMake, the production code). Its sectors keep a gun off its own ship
// (tools/scale_release_stage/gunarcs_layer.py), so sectors with a raised least pitch lie on the way and at its ends.
#include "../feature_bounds.h"
#include <cstdint>

constexpr float kPi = 3.14159274f, kTwoPi = 6.28318548f, kDegree = kPi / 180;
struct Angles { float yaw, pitch; };
enum SectorUse : uint32_t { kMayTurn = 1, kMayFire = 2 };
struct Sector { uint32_t allows; float yawMin, yawMax, pitchMin, pitchMax; };
struct Sectors {
    const Sector* first;
    int32_t count;
    int32_t next(int32_t i, bool up) const { return up ? (i + 1 == count ? 0 : i + 1) : (i == 0 ? count : i) - 1; }
};
inline float held(float x, float low, float high) { return x < low ? low : x > high ? high : x; }
inline float wrapped(float a) { return std::remainder(a, kTwoPi); }
inline float turnBetween(float from, float to) { return wrapped(to - from); }
#include "sectors.inc"

// one step after the other as turret.h `step`: the pitch always moves, the yaw only into a sector that allows both
static bool arrives(const Sectors& s, float yaw, float pitch, float toYaw, float toPitch) {
    Angles now{yaw * kDegree, pitch * kDegree};
    const Angles to{toYaw * kDegree, toPitch * kDegree};
    for (int i = 0; i < 1500; ++i) {
        if (std::fabs(wrapped(to.yaw - now.yaw)) < 0.01f && std::fabs(to.pitch - now.pitch) < 0.01f) return true;
        const Angles turn = turnToMake(s, now, to);
        const float y = wrapped(now.yaw + held(turn.yaw, -kDegree, kDegree)), p = now.pitch + held(turn.pitch, -kDegree, kDegree);
        for (int k = 0; k < s.count; ++k) {
            const Sector& at = s.first[k];
            if (holdsYaw(at, y) && isWithin(p, at.pitchMin, at.pitchMax) && (at.allows & kMayTurn) != 0) { now.yaw = y; break; }
        }
        now.pitch = p;
    }
    return false;
}
static Sector part(float from, float to, float low, float high, uint32_t allows = kMayTurn | kMayFire) {
    return {allows, from * kDegree, to * kDegree, low * kDegree, high * kDegree};
}

static void cases() {
    // 310 degrees of arc, closed astern, both ends raised over the superstructure: the way from end to end is the long one, past the bow
    const Sector ends[] = {part(-180, -155, 0, 0, 0), part(-155, -147, 3.5f, 85), part(-147, 147, -3, 85), part(147, 155, 12.5f, 85), part(155, 180, 0, 0, 0)};
    check("from a raised end the long way round", [&](bool plant) {
        // planted: the pitch the game went for (0, of the closed sector) is what a turret gets that is sent to pitch 0 in a sector from 3.5 on
        return arrives({ends, 5}, -151, 13, plant ? -151.0f : 151.0f, plant ? 0.0f : 13.0f) && !plant;
    });
    check("back again", [&](bool plant) { return arrives({ends, 5}, 151, 13, -151, plant ? -80.0f : 4.0f) && !plant; });
    check("the pitch on the long way is the target's", [&](bool plant) {
        const Angles turn = turnToMake({ends, 5}, {-151 * kDegree, 13 * kDegree}, {151 * kDegree, (plant ? 0.0f : 13.0f) * kDegree});
        return turn.yaw > 0 && nearValue(turn.pitch, 0);
    });
    // one plateau on the way: over it and down again; stairs stop the turret (why the layer never makes them)
    check("over a plateau", [&](bool plant) {
        const Sector over[] = {part(-180, -30, -2, 80), part(-30, plant ? -10.0f : 30.0f, plant ? 20.0f : 46.0f, 80), part(plant ? -10.0f : 30.0f, plant ? 30.0f : 180.0f, plant ? 46.0f : -2.0f, 80), part(30, 180, -2, 80)};
        return arrives({over, plant ? 4 : 3}, -60, -2, 60, -2);
    });
    // both ways closed: it goes on as far as it may, no endless loop
    const Sector apart[] = {part(-180, -100, 0, 0, 0), part(-100, -40, -2, 80), part(-40, 40, 0, 0, 0), part(40, 100, -2, 80), part(100, 180, 0, 0, 0)};
    check("two arcs apart", [&](bool plant) { return arrives({apart, 5}, -90, 10, plant ? 70.0f : -50.0f, 10); });
}
