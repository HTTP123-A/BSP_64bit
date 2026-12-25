// arrest_test.cpp - offline test of own/planes/arrest_core.h (carrier arresting wires). Built and run by tools/checks/arrest_check.py; its plants
// change one line of a copy of arrest_core.h and each must fail here with its own text. Prints "FAIL <what>: ..." per fault, exit 1 if any.
//   1. catch: the hook takes a wire only below wire height + tolerance, inside the pendant span, moving forward fast enough and roughly along the deck.
//   2. engine: every carrier plane class (speed over the deck at the catch) stops at the planned run-out (WWII 35 m, a jet up to 90 m) with a peak <= 3.5 g.
//   3. landings: N simulated AI landings (touchdown spread, speed spread, deck lengths 150..270 m) all end stopped on the deck; the new count is not
//      below the count of the game's old wire (ac grows 7.25 x metres rolled, capped 100, lets go under 25 km/h, then the brakes).
//   5. the game's own flight law (shared/entry/plane_kernel.h, mode 1) with the parking pilot of flight CP_ARR_6 on the throttle: Accel 6 m/s^2, wants
//      20.6 m/s from the touchdown on. The plane must stop at the planned run-out, stay held, and roll on when it is let go.
//   6. the picture: the pendants on the drawn deck of the class (24.12: Soryu's lay under her planks).
//   4. the pendant pays back to its rest line after the plane is let go.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "own/exe/addresses.h"
#include "own/planes/arrest_core.h"
#include "shared/entry/plane_kernel.h"

static int g_bad = 0;
#define CHECK(what, cond, ...) do { if (!(cond)) { ++g_bad; std::printf("FAIL %s: ", what); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

using namespace arrest;
static const float kDt = 0.04f;                 // the game's fixed step, 25 Hz
static const float kDecks[3] = {150.0f, 220.0f, 262.0f};
static const float kBrake = 1.5f;               // rolling friction / brakes of the game when no wire pulls (m/s^2)

struct Result { bool stopped; float stopZ, peakG, runout; int wire; bool barrier; };
// one landing roll: the hook touches the deck at z0 (landing frame) at speed v over the deck, x off the centre line; hookUp = it never comes down
static Result rollNew(const Layout& l, const Settings& s, float z0, float v, float x, bool hookUp = false) {
    Run r; Hook before{x, z0 - v * kDt, hookUp ? 2.0f : 0.0f};
    float z = z0; Result out{false, 0, 0, 0, -1, false};
    for (int i = 0; i < 5000; ++i) {
        const Hook now{x, z, hookUp ? 2.0f : 0.0f};
        if (r.phase == Phase::Rolling) {
            const int w = wireCaught(l, s, before, now, v, 1.0f);
            if (w >= 0) engage(r, w, l.z[w], x, v, false, s);
            else if (barrierReached(l, before, now, v, s)) engage(r, l.n, l.barrierZ, x, v, true, s);
        }
        const bool barrier = r.wire == l.n;
        const float a = r.phase == Phase::Rolling ? 0.0f : engineDecel(r, v, z - r.zCatch, kDt, barrier, s);
        const float dv = (a + kBrake) * kDt;
        v = v > dv ? v - dv : 0.0f;
        before = now;
        z += v * kDt;
        if (z > l.endZ) { out.stopZ = z; return out; }                     // over the bow
        if (v <= 0.0f && r.phase != Phase::Engaged && r.phase != Phase::Held) break;
    }
    out.stopped = true; out.stopZ = z; out.peakG = r.peakG; out.runout = r.s; out.wire = r.wire; out.barrier = r.wire == l.n;
    return out;
}
// the game's own wire (plane_kernel.h GroundRoll + plane_steps.cpp attachToSite): seed, then +7.25 x |v| dt, cap 100, released under 6.94 m/s
static Result rollOld(const Layout& l, float z0, float v) {
    const float touchdown = l.rampZ + 10.0f;    // the holder's touchdown point on a carrier (air_traffic.cpp placeTouchdown, kind 9)
    float ac = clampTo(z0 - touchdown - 5.0f, 1.0f, 100.0f) * 0.5f, z = z0, peak = 0.0f;
    for (int i = 0; i < 5000; ++i) {
        if (ac > 0.1f) { if (v > 6.9444446f) { ac = std::fmin(ac + v * kDt * 7.25f, 100.0f); } else ac = 0.0f; }
        peak = std::fmax(peak, ac / kG);
        const float dv = (ac + kBrake) * kDt;
        v = v > dv ? v - dv : 0.0f;
        z += v * kDt;
        if (z > l.endZ) return {false, z, peak, 0, -1, false};
        if (v <= 0.0f) break;
    }
    return {true, z, peak, 0, -1, false};
}

// one trap in the game's flight law: the plane rolls on the deck toward wire 1 with the parking pilot's throttle, exactly as groundRollStep does it
struct Trap { float runout, seconds, peakG, creep; bool rolledOn; };
static Trap rollLaw(const Settings& s, float v, float accel, float wanted, float dt) {
    static plk::Tuning tuning;
    for (float& g : tuning.g) g = 1.0f;                                   // no divisor is 0; lift, drag and steering stay 0 through the class
    plk::Rec rec; std::memset(&rec, 0, sizeof rec);
    const auto cls = [&](uint32_t o) -> float& { return rec.cls[(o - 0x160) / 4]; };
    cls(0x164) = accel; cls(0x184) = 19.0f; cls(0x188) = 69.0f; cls(0x1E0) = 80.0f; cls(0x1FC) = 1.12f;
    rec.m[0] = rec.m[5] = rec.m[10] = rec.m[15] = 1.0f; rec.a1 = 1.0f; rec.bc4 = 1.0f; rec.ubfc = 1.12f; rec.ucc8 = 1.0f; rec.mod = 1.0f; rec.bomb = 1.0f; rec.dt = dt;
    const uint32_t onGround = 1; std::memcpy(&rec.ctl[0xFC / 4], &onGround, 4);
    rec.ctl[0x20 / 4] = rec.ctl[0x44 / 4] = v;
    const Layout l = layoutFor(260.0f, 30.0f, s);
    Run r; float z = l.z[0]; Trap out{0, 0, 0, 0, false};
    engage(r, 0, z, 0.0f, v, false, s);
    for (int i = 0; i < 4000; ++i) {
        const float speed = std::fmax(rec.ctl[0x44 / 4], 0.0f);
        const float ask = engineDecel(r, speed, z - r.zCatch, dt, false, s);
        if (r.phase == Phase::Held) out.creep = std::fmax(out.creep, r.held > 0.2f ? speed : 0.0f);
        if (r.phase == Phase::Done) { out.rolledOn = out.rolledOn || speed > 3.0f; if (atRest(r)) break; }
        if (r.phase == Phase::Engaged) out.seconds += dt;
        rec.flags = plk::G_ARREST | plk::G_ONSITE; rec.tun518 = ask;
        rec.ubbc = clampTo((wanted - speed) * 0.5f, 0.0f, 1.0f); rec.ubc0 = 0.0f;   // the pilot: more throttle the slower it is
        plk::Compute(rec, tuning);
        z += rec.ctl[0x44 / 4] * dt;
    }
    out.runout = r.s; out.peakG = r.peakG; return out;
}

static uint32_t g_rng = 12345u;
static float rnd() { g_rng = g_rng * 1664525u + 1013904223u; return static_cast<float>(g_rng >> 8) / 16777216.0f; }

int main() {
    Settings s;
    // ---- 6. picture: the pendants lie on the drawn deck (arrest_decks.h), none hangs behind the stern, the catch does not know of it
    {
        float y = 9.0f;
        const DeckRow* soryu = deckOf(53);
        const Layout l = layoutFor(217.0f, 26.0f, s);
        CHECK("deck row", soryu != nullptr, "Soryu (class 53) has no row");
        for (int i = 0; soryu && i < l.n; ++i)
            CHECK("deck height", deckAt(soryu, l.z[i], y) && y > 0.3f && y < 0.6f, "Soryu wire %d is drawn at %.2f m: under her planks (0.37..0.46 m)", i + 1, y);
        CHECK("deck height", deckAt(nullptr, 0.0f, y) && y == 0.0f, "a class without a row is not drawn on the plane the planes roll on (%.2f)", y);
        const DeckRow row{0, {10, 30}};                                       // the rest 0
        CHECK("deck between", deckAt(&row, kDeckFrom + 0.5f * kDeckStep, y) && std::fabs(y - 0.20f) < 0.001f, "half way from 0.10 to 0.30 m is %.2f", y);
        CHECK("deck ends", deckAt(&row, -9999.0f, y) && std::fabs(y - 0.10f) < 0.001f && deckAt(&row, 9999.0f, y) && y == 0.0f, "beyond the table: %.2f", y);
        DeckRow stern{}; stern.cm[0] = stern.cm[1] = kNoDeck; stern.cm[2] = 7;
        CHECK("deck stern", !deckAt(&stern, kDeckFrom + 0.6f, y) && !deckAt(&stern, kDeckFrom + 1.2f * kDeckStep, y) && deckAt(&stern, kDeckFrom + 1.8f * kDeckStep, y) && std::fabs(y - 0.07f) < 0.001f,
              "the edge of the deck: %.2f", y);
        for (float width : {18.0f, 26.0f, 27.3f, 40.0f}) for (int w = 0; w <= 6; ++w) {   // the strips of a wire: from edge to edge, no gap, none sticks out
            const Layout d = layoutFor(217.0f, width, s);
            Strip out[kMostStrips]; const int n = stripsOf(d, soryu, w, out);
            if (w > d.n) { CHECK("strips none", n == 0, "wire %d of %d gives %d strips", w, d.n, n); continue; }
            float reach = -d.halfSpan;
            for (int k = 0; k < n; ++k) {
                const float a = std::fmin(out[k].x, out[k].x + out[k].along * kStripM), b = a + kStripM;
                CHECK("strips cover", a <= reach + 0.06f, "width %.1f wire %d: a gap of %.2f m at %.2f m", width, w, a - reach, a);
                CHECK("strips inside", a >= -d.halfSpan - 0.01f && b <= d.halfSpan + 0.01f, "width %.1f wire %d: a strip from %.2f to %.2f m, the wire ends at %.2f", width, w, a, b, d.halfSpan);
                CHECK("strips height", out[k].y > (w == d.n ? 1.3f : 0.45f) && out[k].y < (w == d.n ? 1.6f : 0.75f) && out[k].z == (w == d.n ? d.barrierZ : d.z[w]), "wire %d: a strip at %.2f m", w, out[k].y);
                reach = std::fmax(reach, b);
            }
            CHECK("strips cover", reach > d.halfSpan - 0.06f, "width %.1f wire %d: %d strips end at %.2f m of %.2f", width, w, n, reach, d.halfSpan);
        }
        { DeckRow none{}; for (int16_t& c : none.cm) c = kNoDeck; Strip out[kMostStrips]; CHECK("strips none", stripsOf(l, &none, 0, out) == 0, "a wire behind the stern is drawn"); }
        CHECK("catch height", layoutFor(217.0f, 26.0f, s).height == 0.15f, "the catch moved with the picture: %.2f", layoutFor(217.0f, 26.0f, s).height);
    }
    // ---- 1. catch
    {
        const Layout l = layoutFor(250.0f, 26.0f, s);
        const float w = l.z[2];
        const Hook b{0.0f, w - 1.0f, 0.0f}, a{0.0f, w + 0.4f, 0.0f};
        CHECK("catch low hook", wireCaught(l, s, b, a, 30.0f, 1.0f) == 2, "a hook on the deck crossing wire 3 is not caught (%d)", wireCaught(l, s, b, a, 30.0f, 1.0f));
        const Hook bh{0.0f, w - 1.0f, 1.5f}, ah{0.0f, w + 0.4f, 1.5f};
        CHECK("catch high hook", wireCaught(l, s, bh, ah, 30.0f, 1.0f) < 0, "a hook 1.5 m over the deck took wire %d", wireCaught(l, s, bh, ah, 30.0f, 1.0f));
        const Hook bj{0.0f, w - 1.0f, l.height + s.catchAbove + 0.05f}, aj{0.0f, w + 0.4f, l.height + s.catchAbove + 0.05f};
        CHECK("catch high hook", wireCaught(l, s, bj, aj, 30.0f, 1.0f) < 0, "a hook just over the tolerance took a wire");
        const Hook bx{l.halfSpan + 1.0f, w - 1.0f, 0.0f}, ax{l.halfSpan + 1.0f, w + 0.4f, 0.0f};
        CHECK("catch outside the deck", wireCaught(l, s, bx, ax, 30.0f, 1.0f) < 0, "a hook beside the pendant took a wire");
        CHECK("catch taxi", wireCaught(l, s, b, a, 3.0f, 1.0f) < 0, "a plane taxiing over the wire at 3 m/s was caught");
        CHECK("catch backwards", wireCaught(l, s, a, b, 30.0f, 1.0f) < 0, "a plane rolling aft was caught");
        CHECK("catch across", wireCaught(l, s, b, a, 30.0f, 0.5f) < 0, "a plane crossing the deck at 60 deg was caught");
        const Hook b0{0.0f, l.z[0] - 1.0f, 0.0f}, a4{0.0f, l.z[4] + 1.0f, 0.0f};
        CHECK("catch order", wireCaught(l, s, b0, a4, 30.0f, 1.0f) == 0, "the first wire crossed in one step is not the one taken");
    }
    // ---- 2. engine, per class: speed over the deck at the catch
    {
        struct Cls { const char* name; float v; bool jet; } cls[] = {
            {"A6M Zero", 26.0f, false}, {"F4F Wildcat", 28.0f, false}, {"SBD Dauntless", 30.0f, false}, {"F6F Hellcat", 31.0f, false},
            {"D3A Val", 29.0f, false}, {"B5N Kate", 30.0f, false}, {"TBF Avenger", 33.0f, false}, {"F4U Corsair", 34.0f, false},
            {"B7A Grace", 36.0f, false}, {"SB2C Helldiver", 35.0f, false}, {"AD Skyraider", 40.0f, false}, {"jet", 62.0f, true}};
        for (const float L : kDecks) {
            const Layout l = layoutFor(L, 25.0f, s);
            for (const Cls& c : cls) {
                const Result r = rollNew(l, s, l.z[0] - 6.0f, c.v, 0.0f);
                const float want = clampTo(c.v * c.v / (2.0f * s.targetG * kG) + 0.5f * s.rampIn, s.runMin, s.runMax);
                CHECK("engine stop", r.stopped && r.wire == 0, "%s on %.0f m: not stopped by wire 1 (wire %d, z %.1f)", c.name, L, r.wire, r.stopZ);
                CHECK("engine runout", std::fabs(r.runout - want) < 1.5f && r.runout >= 30.0f && r.runout <= s.runMax + 0.5f, "%s on %.0f m: run-out %.1f m, planned %.1f", c.name, L, r.runout, want);
                CHECK("engine peak g", r.peakG <= 3.5f && r.peakG >= 0.9f * c.v * c.v / (2.0f * want * kG), "%s on %.0f m: peak %.2f g", c.name, L, r.peakG);
                if (L == 262.0f) std::printf("  %-15s v %4.1f m/s  run-out %5.1f m  peak %.2f g\n", c.name, c.v, r.runout, r.peakG);
            }
        }
        // the wire force must show: caught at wire 1, the plane stops before the barrier line
        const Layout l = layoutFor(262.0f, 25.0f, s);
        const Result r = rollNew(l, s, l.z[0] - 6.0f, 34.0f, 0.0f);
        CHECK("engine force", r.stopped && r.stopZ < l.barrierZ, "a Corsair caught at wire 1 passed the barrier line (z %.1f, barrier %.1f)", r.stopZ, l.barrierZ);
        // hook missed every wire: the barrier stops it
        const Result m = rollNew(l, s, l.z[0] - 6.0f, 34.0f, 0.0f, true);
        CHECK("barrier", m.stopped && m.barrier && m.peakG <= s.barrierMaxG + 0.01f, "a plane whose hook missed every wire: stopped %d barrier %d peak %.2f g z %.1f", m.stopped, m.barrier, m.peakG, m.stopZ);
    }
    // ---- 3. N simulated landings, new against old
    {
        const int N = 400;
        int okNew = 0, okOld = 0, traps = 0, barriers = 0;
        float worstG = 0.0f;
        for (int i = 0; i < N; ++i) {
            const float L = 150.0f + 120.0f * rnd(), W = 22.0f + 8.0f * rnd();
            const Layout l = layoutFor(L, W, s);
            const float z0 = l.rampZ + 8.0f + 45.0f * rnd();                  // touchdown 8..53 m from the ramp
            const float v = 22.0f + 22.0f * rnd(), x = (rnd() - 0.5f) * 6.0f;
            const Result n = rollNew(l, s, z0, v, x), o = rollOld(l, z0, v);
            okNew += n.stopped; okOld += o.stopped;
            traps += n.stopped && !n.barrier && n.wire >= 0; barriers += n.barrier;
            worstG = std::fmax(worstG, n.peakG);
        }
        std::printf("  %d landings: new %d stopped (%d wire, %d barrier, worst %.2f g), old %d stopped\n", N, okNew, traps, barriers, worstG, okOld);
        CHECK("landings", okNew == N && okNew >= okOld, "new %d / old %d of %d landings stopped on the deck", okNew, okOld, N);
        CHECK("landings g", worstG <= s.barrierMaxG + 0.01f, "worst %.2f g", worstG);
    }
    // ---- 5. the game's law and the parking pilot (CP_ARR_6: caught at 15.1..16.3 m/s, 78..99 m)
    for (const float dt : {0.02f, 0.04f, 0.1f})
        for (const float accel : {6.0f, 7.0f, 14.0f})
            for (const float v : {9.0f, 15.1f, 16.3f, 30.0f, 62.0f}) {
                const Trap p = rollLaw(s, v, accel, 20.6f, dt);
                const float want = clampTo(v * v / (2.0f * s.targetG * kG) + 0.5f * s.rampIn, s.runMin, s.runMax);
                if (dt == 0.04f && accel == 6.0f) std::printf("  law, throttle open: caught at %4.1f m/s  run-out %5.1f m (planned %.1f) in %.1f s, peak %.2f g\n", v, p.runout, want, p.seconds, p.peakG);
                CHECK("law run-out", std::fabs(p.runout - want) < 2.5f, "caught at %.1f m/s, Accel %.0f, step %.2f s: run-out %.1f m, planned %.1f", v, accel, dt, p.runout, want);
                CHECK("law held", p.creep < 0.1f, "caught at %.1f m/s, Accel %.0f: rolls at %.2f m/s while held", v, accel, p.creep);
                CHECK("law let go", p.rolledOn, "caught at %.1f m/s, Accel %.0f: does not taxi on after the wire", v, accel);
            }
    // ---- 4. the pendant pays back
    {
        const Layout l = layoutFor(262.0f, 25.0f, s);
        Run r; engage(r, 1, l.z[1], 0.0f, 30.0f, false, s);
        float v = 30.0f, z = l.z[1];
        for (int i = 0; i < 2000 && r.phase != Phase::Done; ++i) { const float a = engineDecel(r, v, z - r.zCatch, kDt, false, s); v = std::fmax(0.0f, v - (a + kBrake) * kDt); z += v * kDt; }
        const float out = r.s;
        for (int i = 0; i < 200; ++i) engineDecel(r, 0.0f, z - r.zCatch, kDt, false, s);
        CHECK("payout returns", out > 10.0f && atRest(r), "pendant paid out %.1f m, after 8 s still %.2f m out (phase %d)", out, r.payout, static_cast<int>(r.phase));
    }
    std::printf(g_bad ? "arrest_test: %d faults\n" : "arrest_test: ok\n", g_bad);
    return g_bad ? 1 : 0;
}
