// arrest_core.h - carrier arresting wires: deck layout, the hook against a wire, and the arresting engine. Pure C++ (no game memory), so the offline
// test (tests/arrest/arrest_test.cpp, tools/checks/arrest_check.py) and the game (own/planes/arrest.h) run the same lines.
// Restart (22.12) of the claude3 attempt of 10-11.12 (src/game/dll/arrestor, a 32-bit DLL beside the exe): there the exe kept stepping the plane and
// the wire model ran next to it (plane taxied on while "in the wires", deck fouled for 54 s, almost every pass waved off). Here the plane step is ours
// (own/planes): the wire's deceleration goes into the flight law itself (motion.cpp, plk::G_ARREST), nothing runs beside it, no wave-off gates.
//
// Frame: the landing frame of the carrier = its Holder (air_base.h): +z toward the bow, +y up (deck surface y = 0), +x starboard; the deck is
// `length` long and centred on z = 0, so the ramp (stern edge of the landing area) is z = -length/2.
// Layout (WWII practice, generic, scaled by deck length; Essex flight deck ~262 m landing area ~ the game's holder length):
//   wires: 4 on short decks (< 180 m: CVE, Hosho, Ryujo), else 5; the first 9 % of the deck from the ramp (14..30 m), then every 3.5 % (6..10 m).
//   Yorktown/Essex had 9-16 pendants with the forward ones for bow landings; the aft group the LSO aimed at sat ~20-60 m from the ramp, as here.
//   barrier: Davis-type crash barrier 8 % of the deck (>= 15 m) past the last wire; it stops a plane whose hook missed every wire (a plane that
//   touches down beyond it meets the forward barriers at once: the same rule).
//   pendants 0.15 m above the deck on bow-spring supports, across 90 % of the landing width (<= 14 m each side).
// Engine: constant run-out (the Mk 4/5 hydraulic engines aimed at a fixed pull-out, whatever the plane): run_min = 35 m; only a plane so fast that
//   35 m would need more than target_g (over ~41 m/s: jets) gets more, up to run_max = 90 m. Each step the valve asks v^2 / 2(R - s) (what still
//   stops the plane at R), never above max_g; the first ramp_in metres the cable stretches and the force grows; in the last metre it asks at least
//   the mean, so the plane stops at R and does not creep on. The deck and the planes are at real size (Essex 262 m), so the run-out is, too.
//   24.12: run_min was 12 m, and the planes of flight CP_ARR_6 rolled 78..99 m: the ask left out the engine's pull. The parking pilot (9B22C0)
//   holds the throttle for ParkVelocity (40 kn) from the touchdown on; with Accel 6 m/s^2 the wire's v^2 / 2(R - s) balanced it at 2.4 m/s and the
//   plane was dragged through the wire to its spot. Now the law adds the pull to the ask (plane_kernel.h GroundRoll).
//   After the stop the wire holds the plane hold_s, lets go, and pays back to its rest line in retract_s (what is drawn).
#pragma once
#include <cmath>
#include <cstdint>
#include "arrest_decks.h"

namespace arrest {
constexpr int kMostWires = 6;
constexpr float kG = 9.81f;

struct Settings {
    bool on = true;                     // [carrier] arrest
    int visual = 1;                     // [carrier] wires_visual: 0 none, 1 wires, 2 + the barrier's cable
    float targetG = 2.6f, maxG = 3.4f;  // engine: mean, cap
    float runMin = 35.0f, runMax = 90.0f, rampIn = 3.0f;
    float barrierG = 3.8f, barrierMaxG = 4.5f, barrierMin = 8.0f, barrierMax = 30.0f;
    float stopSpeed = 0.6f, holdSeconds = 1.0f, retractSeconds = 2.5f;
    float wireHeight = 0.15f, catchAbove = 0.35f;   // the hook catches when its tip is at most wireHeight + catchAbove over the deck
    float catchSpeed = 8.0f;            // m/s over the deck: slower is a plane taxiing over the wires, not landing
    float catchAlign = 0.866f;          // cos of the largest angle between the track and the deck axis (30 deg)
};

struct Layout {
    int n = 0;
    float z[kMostWires] = {};           // landing frame
    float halfSpan = 10.0f, height = 0.15f;
    float barrierZ = 0.0f, rampZ = 0.0f, endZ = 0.0f;
};
inline float clampTo(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
inline Layout layoutFor(float length, float width, const Settings& s) {
    Layout l;
    if (!(length > 40.0f)) length = 40.0f;
    if (!(width > 6.0f)) width = 6.0f;
    l.rampZ = -0.5f * length; l.endZ = 0.5f * length;
    l.n = length < 180.0f ? 4 : 5;
    const float first = clampTo(0.09f * length, 14.0f, 30.0f), step = clampTo(0.035f * length, 6.0f, 10.0f);
    for (int i = 0; i < l.n; ++i) l.z[i] = l.rampZ + first + step * static_cast<float>(i);
    l.halfSpan = clampTo(0.45f * width, 4.0f, 14.0f);
    l.height = s.wireHeight;
    l.barrierZ = l.z[l.n - 1] + std::fmax(15.0f, 0.08f * length);
    return l;
}

// The picture only. Planes roll on a flat plane at the height of the model's runwaycenter point (y = 0 here, the catch too); the drawn deck is up to
// 0.5 m over it (Soryu, Akagi 967: the wires lay under the planks) or 2 m under it (Akagi 50: in the air). arrest_decks.h has the deck of every
// class (tools/mod/arrest/deck_heights.py). false = no deck there (behind the stern of a ship shorter than its runway): nothing to draw.
inline const DeckRow* deckOf(int classId) {
    for (const DeckRow& d : kDeckRows) if (d.id == classId) return &d;
    return nullptr;                                                         // a class without a row: drawn on the plane, as before
}
inline bool deckAt(const DeckRow* row, float z, float& y) {
    y = 0.0f;
    if (!row) return true;
    const float f = (z - static_cast<float>(kDeckFrom)) / static_cast<float>(kDeckStep);
    int k = static_cast<int>(std::floor(f));
    k = k < 0 ? 0 : k > kDeckCount - 2 ? kDeckCount - 2 : k;
    const float t = clampTo(f - static_cast<float>(k), 0.0f, 1.0f);
    const int16_t a = row->cm[k], b = row->cm[k + 1];
    if (a == kNoDeck || b == kNoDeck) {
        const int16_t closer = t < 0.5f ? a : b;
        if (closer == kNoDeck) return false;
        y = static_cast<float>(closer) * 0.01f;
        return true;
    }
    y = (static_cast<float>(a) + static_cast<float>(b - a) * t) * 0.01f;
    return true;
}
// a pendant is drawn as a row of strips of one length (arrest_wires.h: the fire hose's), the last one laid from the far end back, so none sticks out
constexpr float kStripM = 2.0f;
constexpr int kMostStrips = 14;                                             // 28 m, the widest span (halfSpan <= 14)
struct Strip { float x, y, z, along; };                                     // from here kStripM along x; along = +1 or -1
// wire 0.. n-1; n = the barrier (its top cable, 1 m over the deck)
inline int stripsOf(const Layout& l, const DeckRow* deck, int wire, Strip* out) {
    const bool barrier = wire == l.n;
    float base = 0.0f;
    const float z = barrier ? l.barrierZ : l.z[wire];
    if (wire < 0 || wire > l.n || !deckAt(deck, z, base)) return 0;
    const float y = base + (barrier ? 1.0f : l.height);
    int n = 0;
    float x = -l.halfSpan;
    for (; x + kStripM <= l.halfSpan + 1e-3f && n < kMostStrips; x += kStripM) out[n++] = {x, y, z, 1.0f};
    if (l.halfSpan - x > 0.05f && n < kMostStrips) out[n++] = {l.halfSpan, y, z, -1.0f};
    return n;
}

// the hook tip in the landing frame: x, z and its height over the deck
struct Hook { float x, z, h; };
// which wire the hook takes between two steps; -1 none. Wires are crossed in order: the first one the hook passes low enough takes it.
inline int wireCaught(const Layout& l, const Settings& s, const Hook& before, const Hook& now, float speed, float align) {
    if (!(now.z > before.z) || speed < s.catchSpeed || align < s.catchAlign) return -1;
    for (int i = 0; i < l.n; ++i) {
        const float w = l.z[i];
        if (!(before.z < w && now.z >= w)) continue;
        const float t = (w - before.z) / (now.z - before.z);
        const float x = before.x + (now.x - before.x) * t, h = before.h + (now.h - before.h) * t;
        if (std::fabs(x) > l.halfSpan) continue;                            // beside the pendant
        if (h > l.height + s.catchAbove) continue;                          // over it (hook bounced, or still in the air)
        return i;
    }
    return -1;
}
inline bool barrierReached(const Layout& l, const Hook& before, const Hook& now, float speed, const Settings& s) {
    return now.z > before.z && now.z >= l.barrierZ && speed > s.stopSpeed + 1.0f && std::fabs(now.x) < l.halfSpan + 2.0f;
}

enum class Phase : uint8_t { Rolling, Engaged, Held, Done };
struct Run {                                    // one landing roll of one plane
    Phase phase = Phase::Rolling;
    int wire = -1;                              // 0.. wire, layout n = the barrier
    float zCatch = 0.0f, v0 = 0.0f, R = 0.0f, s = 0.0f, peakG = 0.0f, held = 0.0f, payout = 0.0f, retract = 0.0f, decel = 0.0f;
    float catchX = 0.0f;
};
inline void engage(Run& r, int wire, float z, float x, float speed, bool barrier, const Settings& s) {
    const float g = barrier ? s.barrierG : s.targetG, lo = barrier ? s.barrierMin : s.runMin, hi = barrier ? s.barrierMax : s.runMax;
    r.phase = Phase::Engaged; r.wire = wire; r.zCatch = z; r.catchX = x; r.v0 = speed; r.s = 0.0f; r.peakG = 0.0f;
    r.R = clampTo(speed * speed / (2.0f * g * kG) + 0.5f * s.rampIn, lo, hi);
}
// deceleration (m/s^2, >= 0) for this step; speed = forward speed over the deck, s = metres paid out. barrier = the run is on the barrier.
inline float engineDecel(Run& r, float speed, float s, float dt, bool barrier, const Settings& st) {
    if (r.phase == Phase::Engaged) {
        r.s = s > r.s ? s : r.s;
        if (speed <= st.stopSpeed) { r.phase = Phase::Held; r.held = 0.0f; }
        else {
            const float rem = std::fmax(r.R - r.s, 0.5f);
            const float cap = (barrier ? st.barrierMaxG : st.maxG) * kG;
            const float ramp = std::fmin(1.0f, 0.25f + 0.75f * r.s / st.rampIn);
            const float least = r.s > r.R - 1.0f ? r.v0 * r.v0 / (2.0f * r.R) : 0.0f;   // the last metre: no creeping
            r.decel = std::fmin(std::fmax(speed * speed / (2.0f * rem), least), cap) * ramp;
            r.peakG = std::fmax(r.peakG, r.decel / kG);
        }
    }
    if (r.phase == Phase::Held) {
        r.held += dt;
        r.decel = 3.0f;                         // holds it against the idling engine
        if (r.held >= st.holdSeconds) { r.phase = Phase::Done; r.retract = 0.0f; r.decel = 0.0f; }
    }
    if (r.phase == Phase::Done) {               // the engine pulls the pendant back to its rest line
        r.decel = 0.0f;
        r.retract = std::fmin(r.retract + dt, st.retractSeconds);
    }
    r.payout = r.phase == Phase::Done ? r.s * (1.0f - r.retract / st.retractSeconds) : r.s;
    return r.decel;
}
inline bool atRest(const Run& r) { return r.phase == Phase::Done && r.payout <= 0.0f; }

// what the plane's step tells the flight law it calls next, on the same thread (plane_steps.cpp groundRollStep -> 7DCCF0 -> 7DB680 = motion.cpp
// plane()): the controller (guest address of Plane::flight) whose ground roll the wire decides, and the deceleration. ctl 0 = none.
struct LawHand { uint32_t ctl = 0; float decel = 0.0f; };
inline LawHand& lawHand() { thread_local LawHand h; return h; }
}  // namespace arrest
