// sea_motion_test.cpp - own/ships/sea_motion.h ([heel] sea=1, F1 of docs/proposals/NEW_FEATURES_1222.md) on made-up hulls of the war. No game.
//   Built and run by sea_motion.py: once as it is (must pass), once with /DSEA_PLANT=1 (must fail: the plant feeds every hull the bare wave slope,
//   as WAVEROLL did, so the checks on hull size and heading have to see it).
// Hulls (B, L, roll period by the IMO formula of heel.cpp with its GM/B): Fletcher 12 / 114 / 9.6 s, Baltimore 21.6 / 205 / 12 s, Iowa 33 / 270 / 13.3 s,
// Elco PT 6.3 / 24 / 3.5 s. Bands are what such ships did (destroyers 10-25 deg in heavy weather, battleships a few degrees).
#include "../../own/ships/sea_motion.h"
#include <cstdio>
#include <cmath>

namespace {
using namespace ships::sea;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}
Forcing forcing(const Sea& sea, float beam, float length, float speed, float headingCos) {
#if SEA_PLANT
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
}  // namespace

int main() {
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
    std::printf("sea_motion: %s, %d failed\n", failures ? "FAILED" : "passed", failures);
    return failures ? 1 : 0;
}
