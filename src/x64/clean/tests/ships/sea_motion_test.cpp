// sea_motion_test.cpp - own/ships/sea_motion.h ([heel] sea=1, F1 of docs/proposals/NEW_FEATURES_1222.md) on made-up hulls of the war. No game.
//   Built and run by sea_motion.py: once as it is (must pass), once with /DSEA_PLANT=1 (must fail: the plant feeds every hull the bare wave slope,
//   as WAVEROLL did, so the checks on hull size and heading have to see it), once with /DSEA_PLANT=2 (must fail: the bow spray of F2 without its
//   heading term, every sea taken as a head sea), once with /DSEA_PLANT=3 (must fail: every plunge as hard as the sine, the regular sea of
//   F1 that sprayed on every wave it met).
// Hulls (B, L, roll period by the IMO formula of heel.cpp with its GM/B): Fletcher 12 / 114 / 9.6 s, Baltimore 21.6 / 205 / 12 s, Iowa 33 / 270 / 13.3 s,
// Elco PT 6.3 / 24 / 3.5 s. Bands are what such ships did (destroyers 10-25 deg in heavy weather, battleships a few degrees).
#include "../../own/ships/sea_motion.h"
#include <cstdio>
#include <cmath>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace {
using namespace ships::sea;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}
Forcing forcing(const Sea& sea, float beam, float length, float speed, float headingCos) {
#if SEA_PLANT == 1
    (void)beam; (void)length; (void)headingCos; (void)speed;
    return {sea.slope, sea.slope, sea.frequency};                           // the planted fault: the same push for every hull and heading
#else
    return forcingOf(sea, beam, length, speed, headingCos, 1.0f);
#endif
}
struct Hull { const char* name; float beam, length, rollSeconds; };
constexpr Hull kFletcher{"Fletcher", 12.0f, 114.0f, 9.6f}, kBaltimore{"Baltimore", 21.6f, 205.0f, 12.0f}, kIowa{"Iowa", 33.0f, 270.0f, 13.3f}, kPt{"PT", 6.3f, 24.0f, 3.5f};
struct Most { float roll, pitch; };
// 10 minutes of game at 20 steps a second; the largest angles of the last 5 minutes, in degrees
Most ride(const Hull& h, const Sea& sea, float speed, float headingCos) {
    const SeaSettings s;
    Oscillator roll{0, 0, 0.3f}, pitch{0, 0, 1.9f};
    Most most{0, 0};
    for (int i = 0; i < 12000; ++i) {
        const Forcing f = forcing(sea, h.beam, h.length, speed, headingCos);
        step(roll, f.roll, kTwoPi / h.rollSeconds, s.rollZeta, f.frequency, 0.05f, s.mostRollDegrees * kDegree);
        step(pitch, f.pitch, kTwoPi / pitchPeriodOf(h.length), s.pitchZeta, f.frequency, 0.05f, s.mostPitchDegrees * kDegree);
        if (i >= 6000) { most.roll = std::fmax(most.roll, std::fabs(roll.angle) / kDegree); most.pitch = std::fmax(most.pitch, std::fabs(pitch.angle) / kDegree); }
    }
    return most;
}
Sea seaOfScene(float waveHeight, float choppiness, bool rain = false) { return seaOf(sizeOf(waveHeight, choppiness, rain), SeaSettings{}); }

// ---- bow spray (F2, [heel] spray=1): the decision of heel.cpp on the pitch that sea::step gives
bool sprays(const Oscillator& pitch, float length, float speed, float headingCos, float sinceLast, float plunge = 1.0f) {
    SpraySettings s;
    s.isOn = true;
#if SEA_PLANT == 3
    plunge = 1.0f;                                                           // the planted fault: every plunge as hard as the sine (a regular sea)
#endif
#if SEA_PLANT == 2
    headingCos = -1.0f;                                                      // the planted fault: no heading term, every sea counts as a head sea
#endif
    return spraysNow(pitch, length, speed, headingCos, sinceLast, s, plunge);
}
struct Sprays { int count; float seconds, fastestBow; };
// as heel2: forcingOf and step every 0.05 s, the time since the last spray on the game clock, a Rayleigh size per plunge from the ship's seed;
// counted after the first 30 s (the pitch builds up)
Sprays sprayRide(const Hull& h, const Sea& sea, float knots, float headingCos, float minutes, unsigned seed = 0x2468ACE0u) {
    const SeaSettings s;
    const float speed = knots * 0.514444f;
    Oscillator pitch{0, 0, 1.9f};
    float since = 0;
    Plunges plunges;
    Sprays out{0, 0, 0};
    const int warm = 600, steps = warm + static_cast<int>(minutes * 60 * 20);
    for (int i = 0; i < steps; ++i) {
        const Forcing f = forcing(sea, h.beam, h.length, speed, headingCos);
        step(pitch, f.pitch, kTwoPi / pitchPeriodOf(h.length), s.pitchZeta, f.frequency, 0.05f, s.mostPitchDegrees * kDegree);
        since += 0.05f;
        const float plunge = plunges.next(bowSpeedOf(pitch, h.length), seed);
        if (sprays(pitch, h.length, speed, headingCos, since, plunge)) { since = 0; if (i >= warm) ++out.count; }
        if (i >= warm) out.fastestBow = std::fmax(out.fastestBow, bowSpeedOf(pitch, h.length));
    }
    out.seconds = minutes * 60;
    return out;
}
constexpr Hull kFletcherSpray{"Fletcher", 12.0f, 114.8f, 9.6f};
}  // namespace

int main() {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);            // a crash ends the test, no dialog waits on the build machine
#endif
    // ---- the numbers below everything
    double worst = 0;
    for (int i = -100000; i <= 100000; ++i) { const float x = kPi * i / 100000.0f; worst = std::fmax(worst, std::fabs(sineOf(x) - std::sin(static_cast<double>(x)))); }
    expect(worst < 5e-6, "sineOf against sin over [-pi, pi]", worst);
    float phase = 0;
    for (int i = 0; i < 1000000; ++i) phase = wrapPhase(phase + 0.0731f);
    expect(std::fabs(phase) <= kPi, "phase stays in [-pi, pi] after 1e6 steps", phase);
    expect(wrapPhase(NAN) == 0 && wrapPhase(INFINITY) == 0, "broken phase starts again");

    // ---- the sea of the scenes (WaveHeight, choppiness of universe/scenes/missions)
    const Sea calm = seaOfScene(50, 1.3f), usual = seaOfScene(150, 2.0f), rough = seaOfScene(250, 3.0f), storm = seaOfScene(500, 3.8f, true);
    expect(calm.hs > 0.1f && calm.hs < 0.6f, "WaveHeight 50 / 1.3: Hs 0.1..0.6 m", calm.hs);
    expect(usual.hs > 0.6f && usual.hs < 1.6f, "WaveHeight 150 / 2.0: Hs 0.6..1.6 m (Beaufort 3-4)", usual.hs);
    expect(rough.hs > 1.5f && rough.hs < 3.0f, "WaveHeight 250 / 3.0: Hs 1.5..3 m", rough.hs);
    expect(storm.hs > 5.0f && storm.hs < 9.0f, "WaveHeight 500 / 3.8 in rain: Hs 5..9 m (Beaufort 7-8)", storm.hs);
    expect(usual.period > 4.0f && usual.period < 7.0f && storm.period > 11.0f && storm.period < 16.0f, "Pierson-Moskowitz periods", usual.period, storm.period);
    const Sea flat = seaOfScene(0, 2.0f);
    expect(flat.hs == 0 && forcingOf(flat, 12, 114, 10, 0, 1).roll == 0, "flat sea: no push");

    // ---- hulls in the same beam sea: the small one rolls most, the battleship least; in bands of the war
    const Sea heavy = seaOf(4.0f / SeaSettings{}.hsPerSize, SeaSettings{});  // Hs 4 m, Tp ~10 s (Beaufort 6)
    const Most dd = ride(kFletcher, heavy, 8, 0), ca = ride(kBaltimore, heavy, 8, 0), bb = ride(kIowa, heavy, 8, 0);
    std::printf("Hs 4 m beam sea, roll / pitch deg: Fletcher %.1f / %.1f, Baltimore %.1f / %.1f, Iowa %.1f / %.1f\n", dd.roll, dd.pitch, ca.roll, ca.pitch, bb.roll, bb.pitch);
    expect(dd.roll > 5 && dd.roll < 20, "Fletcher rolls 5..20 deg in a Beaufort 6 beam sea", dd.roll);
    expect(bb.roll < 0.6f * dd.roll, "Iowa rolls well under the Fletcher", bb.roll, dd.roll);
    expect(ca.roll < dd.roll, "Baltimore under the Fletcher", ca.roll, dd.roll);
    // ---- heading: beam sea rolls, head sea pitches
    const Most ddHead = ride(kFletcher, heavy, 8, -1);
    std::printf("Fletcher head sea: roll %.1f pitch %.1f\n", ddHead.roll, ddHead.pitch);
    expect(ddHead.roll < 0.6f * dd.roll, "head sea rolls less than beam sea", ddHead.roll, dd.roll);
    expect(ddHead.pitch > 1.5f * dd.pitch, "head sea pitches more than beam sea", ddHead.pitch, dd.pitch);
    expect(ddHead.pitch > 1 && ddHead.pitch <= 6.0001f, "Fletcher pitches 1..6 deg in a head sea", ddHead.pitch);
    // ---- a long hull hardly pitches in the short waves of a usual sea; a PT boat does
    const Most ptUsual = ride(kPt, usual, 10, -1), bbUsual = ride(kIowa, usual, 10, -1);
    std::printf("usual sea head on: PT pitch %.2f, Iowa pitch %.2f\n", ptUsual.pitch, bbUsual.pitch);
    expect(bbUsual.pitch < 0.25f * ptUsual.pitch, "Iowa pitches far less than a PT boat in short waves", bbUsual.pitch, ptUsual.pitch);
    // ---- encounter: into the waves they come faster than running with them
    const Forcing into = forcingOf(heavy, 12, 114, 15, -1, 1), with = forcingOf(heavy, 12, 114, 15, 1, 1);
    expect(into.frequency > heavy.frequency && with.frequency < heavy.frequency, "encounter frequency: head sea faster, following slower", into.frequency, with.frequency);
    // ---- steady roll against the analytic answer: amplitude = forcing / sqrt((1 - r^2)^2 + (2 zeta r)^2), r = we / wn
    {
        const float wn = kTwoPi / 9.6f, we = 1.2f * wn, zeta = 0.15f, amp = 0.05f;
        Oscillator o{0, 0, 0};
        float most = 0;
        for (int i = 0; i < 20000; ++i) { step(o, amp, wn, zeta, we, 0.05f, 1.0f); if (i > 14000) most = std::fmax(most, std::fabs(o.angle)); }
        const float r = we / wn, rao = 1.0f / std::sqrt((1 - r * r) * (1 - r * r) + (2 * zeta * r) * (2 * zeta * r));
        expect(std::fabs(most / (amp * rao) - 1) < 0.08f, "steady amplitude within 8 % of the analytic RAO", most / (amp * rao));
    }
    // ---- broken inputs and long steps: finite, inside the caps
    {
        Oscillator o{0, 0, 0};
        const Forcing f = forcingOf(storm, NAN, 0, INFINITY, NAN, 1);
        for (int i = 0; i < 200; ++i) step(o, f.roll, kTwoPi / 2.0f, 0.15f, f.frequency, i % 3 ? 2.0f : 0.0f, 20 * kDegree);
        expect(std::isfinite(o.angle) && std::fabs(o.angle) <= 20 * kDegree + 1e-6f, "broken inputs and 2 s steps stay finite and capped", o.angle);
        step(o, 0.1f, 1.0f, 0.15f, 1.0f, NAN, 0.3f);
        expect(std::isfinite(o.angle), "a NaN step is skipped");
    }
    // ---- bow spray (docs/proposals/sea_state_f2.md step 5): a destroyer at full speed into Hs 3 m sprays every 5-15 s, a battleship rarely, a beam sea never
    {
        const Sea hs3 = seaOf(3.0f / SeaSettings{}.hsPerSize, SeaSettings{});
        const Sprays dd = sprayRide(kFletcherSpray, hs3, 30, -1, 5), bb = sprayRide(kIowa, hs3, 25, -1, 5), beam = sprayRide(kFletcherSpray, hs3, 30, 0, 5);
        const Sea hs6 = seaOf(6.0f / SeaSettings{}.hsPerSize, SeaSettings{});
        const Sprays beamHeavy = sprayRide(kFletcherSpray, hs6, 30, 0, 5);
        const float ddEvery = dd.count ? dd.seconds / dd.count : INFINITY;
        std::printf("spray, Hs 3 m head sea: Fletcher 30 kn %d in %.0f s (every %.1f s, bow down at most %.2f m/s), Iowa 25 kn %d (bow %.2f m/s)\n",
                    dd.count, dd.seconds, ddEvery, dd.fastestBow, bb.count, bb.fastestBow);
        std::printf("spray, beam sea Fletcher 30 kn: Hs 3 m %d (bow %.2f m/s), Hs 6 m %d (bow %.2f m/s)\n", beam.count, beam.fastestBow, beamHeavy.count, beamHeavy.fastestBow);
        expect(ddEvery >= 5 && ddEvery <= 15, "Fletcher 30 kn into Hs 3 m sprays every 5..15 s", ddEvery, dd.count);
        // other ships (seeds) of the same class: each within the band too, not one lucky seed
        float fewest = INFINITY, most = 0;
        for (unsigned seed = 1; seed <= 8; ++seed) {
            const Sprays other = sprayRide(kFletcherSpray, hs3, 30, -1, 5, seed * 0x10001u);
            const float every = other.count ? other.seconds / other.count : INFINITY;
            fewest = std::fmin(fewest, every); most = std::fmax(most, every);
        }
        std::printf("spray, 8 more Fletchers: every %.1f .. %.1f s\n", fewest, most);
        expect(fewest >= 5 && most <= 15, "8 more Fletchers at 30 kn into Hs 3 m: each sprays every 5..15 s", fewest, most);
        // the plunge sizes: Rayleigh of mean square 1, P(r > 1) = exp(-1), P(r > 2) = exp(-4); the same numbers for the same seed and count
        int over1 = 0, over2 = 0;
        double squares = 0;
        for (unsigned i = 0; i < 200000; ++i) { const float r = rayleighOf(unitOf(77u, i)); over1 += r > 1.0f; over2 += r > 2.0f; squares += r * r; }
        expect(std::fabs(over1 / 200000.0 - 0.3679) < 0.006 && std::fabs(over2 / 200000.0 - 0.0183) < 0.002 && std::fabs(squares / 200000.0 - 1.0) < 0.02,
               "plunge sizes: Rayleigh, P(r > 1) = 0.37, P(r > 2) = 0.018, mean square 1", over1 / 200000.0, over2 / 200000.0);
        expect(unitOf(5u, 9u) == unitOf(5u, 9u) && unitOf(5u, 9u) != unitOf(5u, 10u) && unitOf(5u, 9u) != unitOf(6u, 9u), "plunge sizes: one seed and count, one number");
        Plunges p;
        const float first = p.next(1.0f, 3u), held = p.next(2.0f, 3u);
        p.next(-1.0f, 3u);
        const float second = p.next(0.5f, 3u);
        expect(first == held && p.count == 2 && second != first, "a new plunge size only when the bow starts down again", first, second);
        expect(bb.count <= bb.seconds / 60, "Iowa 25 kn into Hs 3 m: at most one spray a minute", bb.count, bb.seconds);
        expect(beam.count == 0 && beamHeavy.count == 0, "a beam sea never sprays (Hs 3 m and 6 m)", beam.count, beamHeavy.count);
        // the heading term itself: in a steady beam sea the pitch never gets the bow that fast, so a plunging bow is made here
        const Oscillator plunging{0, -3.0f / (0.5f * kFletcherSpray.length), 0};   // 3 m/s down
        expect(sprays(plunging, kFletcherSpray.length, 15, -1, 3), "a bow down at 3 m/s at 15 m/s in a head sea sprays");
        expect(!sprays(plunging, kFletcherSpray.length, 15, 0, 3) && !sprays(plunging, kFletcherSpray.length, 15, -0.25f, 3),
               "the same bow in a beam sea or 15 deg forward of it does not");
        expect(!sprays(plunging, kFletcherSpray.length, 7, -1, 3) && !sprays(plunging, kFletcherSpray.length, 15, -1, 1.9f) &&
               !sprays(Oscillator{0, 3.0f / (0.5f * kFletcherSpray.length), 0}, kFletcherSpray.length, 15, -1, 3) &&
               !sprays(Oscillator{0, NAN, 0}, kFletcherSpray.length, 15, -1, 3), "no spray slow, within 2 s, with the bow rising or a broken rate");
        // at most 16 alive: the 17th within 2.5 s waits, a place is free again once the oldest is 2.5 s old, a clock that went back frees all
        SprayRoom room;
        int taken = 0;
        for (int i = 0; i < 20; ++i) taken += room.take(10.0f + 0.1f * i, 2.5f);
        expect(taken == kMostSprays && room.alive(12.0f, 2.5f) == kMostSprays, "16 sprays alive at most", taken, room.alive(12.0f, 2.5f));
        expect(room.take(12.55f, 2.5f) && !room.take(12.55f, 2.5f), "the oldest one frees one place after 2.5 s");
        expect(room.take(1.0f, 2.5f) && room.alive(1.0f, 2.5f) == 1, "a new mission (the clock went back) frees the room", room.alive(1.0f, 2.5f));
    }
    std::printf("sea_motion: %s, %d failed\n", failures ? "FAILED" : "passed", failures);
    return failures ? 1 : 0;
}
