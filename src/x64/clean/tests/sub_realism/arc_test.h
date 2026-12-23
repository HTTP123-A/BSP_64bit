// arc_test.h - [realism] sonar_arc: the sweep, hold, baffles and blind of a ship's sonar (own/ships/sonar_arc.h; part of sub_realism_test.cpp).
//   A1 the searchlight sweep: +-45 deg in 18 pings of 2.08 s (3.35 s x 0.62) = 37.4 s; a boat in the arc is found within one sweep, ~half on average
//   A2 the call rate does not matter: looked at every 0.1 s or every 2 s, the same times (within a ping)
//   A3 a found boat is held out of the arc (120 deg), lost in the baffles (> 150 deg) and then has to be swept for again
//   A4 blind: periscope depth 12.8 m -> 60 m, 40 m -> 141 m, 80 m -> 200 m (cap); scanning sets 60 m
//   A5 a scanning set (table Dist >= 2000) finds it at the next ping (7.75 s); the deep table counts as its periscope table / 0.66
//   A6 the passive (all-round) entry: instant at any bearing out of the baffles
//   A7 a hunt (escort 12 kn on a Gato creeping 2 kn, 1,500 m): first contact, off vs on, ahead / 30 deg / 60 deg off the bow; run over a deep boat
#pragma once
#include "../../own/ships/sonar_arc.h"

namespace arc_test {
using sonar_arc::kDeg;
constexpr float kWwiiArc = 1229.0f, kWwiiRing = 691.0f, kModernArc = 3839.0f;   // table Dist of zz_realism_x_recon.lua (DD 1942-43, MOD CG)
inline sonar_arc::Look look(float now, float relDeg, float metres, float depth, float arcDeg, float table = kWwiiArc, bool deep = false) {
    sonar_arc::Look l;
    l.now = now; l.rel = relDeg * kDeg; l.metres = metres; l.depth = depth; l.arcHalf = arcDeg * kDeg; l.tableDist = table; l.deep = deep;
    return l;
}
// seconds until a steady boat at this bearing is found, looked at every dt (-1: never in limit)
inline float findTime(float relDeg, float phase, float dt, float table = kWwiiArc, float limit = 200.0f) {
    sonar_arc::Contact c;
    for (float t = 1000.0f; t < 1000.0f + limit; t += dt)
        if (sonar_arc::hear(c, look(t, relDeg, 500.0f, 12.8f, 45.0f, table), phase) != sonar_arc::kDeaf) return t - 1000.0f;
    return -1.0f;
}

// A7: the hunt. Escort at the origin running +z at kn, boat waiting at (x, z), making boatKn of noise (Gato), depth; both entries of a WWII DD
struct Hunt { float time = -1.0f, range = -1.0f; bool byRing = false; };
inline Hunt hunt(bool on, float startRange, float offDeg, float phase, float kn = 12.0f, float boatKn = 2.0f, float depth = 12.8f, float dt = 0.1f) {
    using namespace sub_realism;
    const float sig = 0.651f;
    Numbers n;
    sub_realism::Hunt h;
    h.state = depth > 20.0f ? kBoatUnder : kScopeDown; h.byShip = true; h.observerSpeed = kn * kKnot;
    h.share = shareOf(boatKn * kKnot, 8.75f * kKnot); h.signature = sig * sig;
    const float deepF = h.state == kBoatUnder ? 0.66f : 1.0f;
    float bx = startRange * std::sin(offDeg * kDeg), bz = startRange * std::cos(offDeg * kDeg), ez = 0.0f;
    sonar_arc::Contact c;
    for (float t = 0.0f; t < 600.0f; t += dt) {
        const float dx = bx, dz = bz - ez, metres = std::sqrt(dx * dx + dz * dz);
        h.metresSq = metres * metres;
        const float rel = std::atan2(dx, dz);
        const float x6 = metres * metres / h.signature;
        for (int e = 0; e < 2; ++e) {                                       // the ring first, as the tables list it
            const float table = (e == 0 ? kWwiiRing : kWwiiArc) * deepF;
            const float distSq = boatDistSq(kSound, table * table, h, n);
            if (distSq < 0.0f || x6 > distSq) continue;
            sonar_arc::Heard heard = sonar_arc::kHeard;
            if (on) {
                sonar_arc::Look l = look(t, rel / kDeg, metres, depth, e == 0 ? 0.0f : 45.0f, table, h.state == kBoatUnder);
                heard = sonar_arc::hear(c, l, phase);
                if (heard == sonar_arc::kDeaf) continue;
            }
            if (e == 1 && heard != sonar_arc::kHeld && std::fabs(rel) > 45.0f * kDeg) continue;   // the game's angle
            return {t, metres, e == 0};
        }
        ez += kn * kKnot * dt;
    }
    return {};
}
}  // namespace arc_test

static void testArc() {
    using namespace arc_test;
    using namespace sonar_arc;
    if (!settings().on || settings().time != 1.0f) fail("A the [realism] sonar_arc keys are read", "");
    Tuning& tu = tuning();
    if (planted("sweep_off")) tu.stepDeg = 90.0f;                          // the whole arc in one ping
    if (planted("hold_off")) tu.hold = false;
    if (planted("baffle_off")) tu.baffleDeg = 0.0f;
    if (planted("blind_flat")) tu.vertHalfDeg = 89.0f;
    if (planted("scan_as_qc")) tu.scanDist = 1e9f;
    // A1 the sweep
    const float sweep = sweepSeconds(45.0f * kDeg);
    std::printf("  arc sweep +-45 deg: %.1f s (ping %.2f s), scanning ping %.2f s\n", sweep, pingSeconds(tu.searchScale), pingSeconds(tu.scanScale));
    if (std::fabs(sweep - 37.4f) > 0.5f) fail("A1 the sweep of +-45 deg is 37.4 s", fmt("%.1f s", sweep));
    for (const float rel : {0.0f, 30.0f, -44.0f}) {
        float sum = 0.0f, most = 0.0f; int count = 0;
        for (int p = 0; p < 40; ++p) {
            const float f = findTime(rel, p * 2.0f * 37.4f / 40.0f, 0.1f);
            if (f < 0.0f) { most = 1e9f; break; }
            sum += f; most = std::max(most, f); ++count;
        }
        const std::string row = fmt("bearing %.0f: mean %.1f s, longest %.1f s", rel, count ? sum / count : -1.0f, most);
        std::printf("  arc find %s\n", row.c_str());
        if (most > 2.0f * 37.4f || most < 20.0f) fail("A1 found within one sweep each way (longest 20-75 s)", row);
        if (count && (sum / count < 8.0f || sum / count > 38.0f)) fail("A1 found after 8-38 s on average (the edges once a cycle)", row);
    }
    // A2 call rate
    for (int p = 0; p < 10; ++p) {
        const float phase = p * 7.3f, fine = findTime(20.0f, phase, 0.1f), coarse = findTime(20.0f, phase, 2.0f);
        if (fine < 0.0f || coarse < 0.0f || coarse < fine - 0.2f || coarse > fine + 2.1f) fail("A2 the call rate does not matter", fmt("fine %.1f, coarse %.1f", fine, coarse));
    }
    // A3 hold, baffles, search again
    {
        Contact c;
        float t = 0.0f;
        while (hear(c, look(t, 10.0f, 500.0f, 12.8f, 45.0f), 3.0f) == kDeaf && t < 100.0f) t += 0.5f;
        if (hear(c, look(t + 0.5f, 120.0f, 500.0f, 12.8f, 45.0f), 3.0f) != kHeld) fail("A3 a found boat is held at 120 deg", "");
        if (hear(c, look(t + 1.0f, 160.0f, 500.0f, 12.8f, 45.0f), 3.0f) != kDeaf) fail("A3 the baffles (160 deg) are deaf", "");
        if (hear(c, look(t + 1.5f, 120.0f, 500.0f, 12.8f, 45.0f), 3.0f) == kHeld) fail("A3 lost in the baffles: not held again at 120 deg", "");
        Contact old = c;                                                   // another mission (time back to 0) forgets it
        if (hear(old, look(0.0f, 120.0f, 500.0f, 12.8f, 45.0f), 3.0f) != kDeaf) fail("A3 another mission forgets the contact", "");
    }
    // A4 blind
    struct Blind { float depth, metres; bool scanning; };
    for (const Blind& b : {Blind{12.8f, 60.0f, false}, Blind{40.0f, 140.7f, false}, Blind{80.0f, 200.0f, false}, Blind{40.0f, 60.0f, true}}) {
        const float m = blindMetres(b.depth, b.scanning);
        if (std::fabs(m - b.metres) > 1.0f) fail("A4 blind range", fmt("depth %.1f: %.1f m (want %.1f)", b.depth, m, b.metres));
    }
    {
        Contact c;
        if (hear(c, look(0.0f, 0.0f, 120.0f, 40.0f, 0.0f), 0.0f) != kDeaf) fail("A4 a boat 40 m down, 120 m off: blind (passive too)", "");
        if (hear(c, look(0.1f, 0.0f, 150.0f, 40.0f, 0.0f), 0.0f) != kHeard) fail("A4 a boat 40 m down, 150 m off: heard", "");
    }
    // A5 scanning
    const float scanPing = pingSeconds(tu.scanScale);
    float scanMost = 0.0f;
    for (int p = 0; p < 20; ++p) scanMost = std::max(scanMost, findTime(40.0f, p * 0.41f, 0.1f, kModernArc));
    std::printf("  arc scanning set: longest find %.1f s\n", scanMost);
    if (scanMost > scanPing + 0.2f) fail("A5 a scanning set finds it at the next ping", fmt("%.1f s", scanMost));
    if (!isScanning(2380.0f * 0.66f, true) || isScanning(1671.0f, false) || isScanning(1671.0f * 0.66f, true)) fail("A5 which sets scan", "");
    // A6 passive
    {
        Contact c;
        if (hear(c, look(0.0f, 100.0f, 300.0f, 12.8f, 0.0f), 0.0f) != kHeard) fail("A6 the listening watch hears at 100 deg at once", "");
        if (hear(c, look(0.1f, 170.0f, 300.0f, 12.8f, 0.0f), 0.0f) != kDeaf) fail("A6 the listening watch is deaf astern", "");
    }
    // A7 the hunt table
    struct Case { const char* name; float range, off; };
    for (const Case& k : {Case{"ahead 1500 m", 1500.0f, 0.0f}, Case{"10 deg 1500 m", 1500.0f, 10.0f}, Case{"17 deg 1000 m (300 m abeam)", 1044.0f, 16.7f}}) {
        const Hunt off = hunt(false, k.range, k.off, 0.0f);
        float sum = 0.0f, late = 0.0f, nearest = 1e9f; int ring = 0;
        for (int p = 0; p < 20; ++p) {
            const Hunt on = hunt(true, k.range, k.off, p * 3.7f);
            if (on.time < 0.0f) { late = 1e9f; break; }
            sum += on.time; late = std::max(late, on.time); nearest = std::min(nearest, on.range); ring += on.byRing;
        }
        const std::string row = std::string(k.name) + fmt(": off %.1f s at %.0f m", off.time, off.range) + fmt(", on mean %.1f s, latest %.1f s, nearest %.0f m", sum / 20.0f, late, nearest) + fmt(", by the listening watch %.0f/20", ring);
        std::printf("  arc hunt %s\n", row.c_str());
        if (off.time < 0.0f || late > 1e8f) fail("A7 the escort finds the boat", row);
        if (k.off < 45.0f && (sum / 20.0f < off.time + 3.0f || sum / 20.0f > off.time + 40.0f)) fail("A7 the sweep costs 3-40 s on average", row);
        if (nearest < 280.0f) fail("A7 found before ~280 m (the listening watch: ~366 m off the beam)", row);
    }
    // a boat 410 m off the track (20 deg at 1200 m): the arc has it only from 39 to 45 deg, the listening watch never: some sweeps miss it (shown only)
    {
        int missed = 0;
        for (int p = 0; p < 20; ++p) missed += hunt(true, 1200.0f, 20.0f, p * 3.7f).time < 0.0f;
        std::printf("  arc hunt 20 deg 1200 m (410 m off the track): off found at %.0f m, on missed %d/20 (the window 39-45 deg is ~9 s)\n", hunt(false, 1200.0f, 20.0f, 0.0f).range, missed);
    }
    // run over a deep boat (45 m): held contact lost before 160 m, the 60 m of sub_sensors alone would keep it to 60 m
    {
        Contact c;
        float lostAt = -1.0f;
        bool held = false;
        for (float m = 600.0f; m > 0.0f; m -= 2.0f) {
            const Heard r = hear(c, look(1000.0f - m / 6.0f, 0.0f, m, 45.0f, 45.0f, kWwiiArc * 0.66f, true), 0.0f);
            if (r == kHeld) held = true;
            if (held && r == kDeaf) { lostAt = m; break; }
        }
        std::printf("  arc run over a boat 45 m down: lost at %.0f m\n", lostAt);
        if (!held || lostAt < 140.0f || lostAt > 170.0f) fail("A7 contact lost at ~158 m over a boat 45 m down", fmt("%.0f m", lostAt));
    }
}
