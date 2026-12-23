// oil_test.h - [realism] sub_oil: oil slick and bubbles (part of sub_realism_test.cpp).
//   O1 a submerged boat at 61 % health leaves nothing; at 59 % a slick every 20 s (10-11 in 200 s), no bubbles; at 29 % slicks and bubbles at one beat
//   O2 the first slick comes in the step in which a hit brings it below 60 %; at 10 steps a second the beat is the same
//   O3 a surfaced boat leaves none (a dead one too: the caller asks the same), a NaN health none
//   O4 the slick is fresh for the sensors (section 1 slickIsFresh) for 30 s after the last one, and no new one comes while it stays surfaced
//   O5 a new mission (the clock goes back) starts fresh: the first slick at once, not 20 s after a slick of the last mission
// The steps run as stepSubmarine does them (ships/motion.cpp leakOil): leakNow on boatAt, then changeBoat slickAt = now.
#pragma once

namespace oil_test {
struct Run { int slicks = 0, bubbles = 0; float first = -1.0f, last = -1.0f; };
// steps from .. to (seconds of the mission); health(t) = share of the full health, under(t) = alive and below the surface limit
template <class Health, class Under>
Run run(const void* unit, float from, float to, float step, Health health, Under under, const sub_realism::Numbers& n) {
    Run r;
    const int steps = static_cast<int>((to - from) / step + 0.5f);
    for (int i = 0; i < steps; ++i) {
        const float now = from + static_cast<float>(i) * step;
        const bool submerged = planted("surfaced_oil") || under(now);
        const sub_realism::Leak leak = sub_realism::leakNow(sub_realism::boatAt(unit, now), now, health(now), submerged, n);
        if (!leak.oil) continue;
        sub_realism::changeBoat(unit, now, [now](sub_realism::Boat& b) { b.slickAt = now; });
        if (r.slicks++ == 0) r.first = now;
        r.last = now;
        if (leak.bubbles) ++r.bubbles;
    }
    return r;
}
inline std::string row(const char* what, const Run& r) { return what + fmt(": %.0f slicks, %.0f bubbles", r.slicks, r.bubbles) + fmt(", first %.2f s, last %.2f s", r.first, r.last); }
inline bool always(float) { return true; }
}  // namespace oil_test

static void testOil() {
    using namespace oil_test;
    using namespace sub_realism;
    if (!settings().oil) fail("O the [realism] sub_oil key is read", "");
    Numbers n;                                                              // the defaults = ShipGlobals.RealismSub of the staged data
    if (n.oilHp != 0.6f || n.oilEvery != 20.0f || n.bubblesHp != 0.3f || n.oilFresh != 30.0f) fail("O the numbers are those of the staged data", "");
    if (planted("oil_always")) n.oilHp = 2.0f;
    if (planted("no_beat")) n.oilEvery = 0.0f;
    if (planted("no_bubbles")) n.bubblesHp = 0.0f;
    const float step = 1.0f / 30.0f;
    static const int boats[8] = {};                                         // a unit address for each boat
    // O1
    const Run healthy = run(&boats[0], 0.0f, 200.0f, step, [](float) { return 0.61f; }, always, n);
    const Run hurt = run(&boats[1], 0.0f, 200.0f, step, [](float) { return 0.59f; }, always, n);
    const Run wreck = run(&boats[2], 0.0f, 200.0f, step, [](float) { return 0.29f; }, always, n);
    std::printf("  oil %s\n  oil %s\n  oil %s\n", row("61 %", healthy).c_str(), row("59 %", hurt).c_str(), row("29 %", wreck).c_str());
    if (healthy.slicks != 0) fail("O1 61 % leaves nothing", row("61 %", healthy));
    if (hurt.slicks < 10 || hurt.slicks > 11 || hurt.bubbles != 0) fail("O1 59 %: a slick every 20 s, no bubbles", row("59 %", hurt));
    if (wreck.slicks < 10 || wreck.slicks > 11 || wreck.bubbles != wreck.slicks) fail("O1 29 %: slicks and bubbles at one beat", row("29 %", wreck));
    // O2: a depth charge at 37.3 s takes it from 80 % to 55 %; the same boat at 10 steps a second
    const Run hit = run(&boats[3], 0.0f, 200.0f, step, [](float t) { return t < 37.3f ? 0.8f : 0.55f; }, always, n);
    if (!(hit.first >= 37.3f && hit.first < 37.3f + step) || hit.slicks < 8 || hit.slicks > 9) fail("O2 the first slick comes at once", row("hit at 37.3 s", hit));
    const Run slow = run(&boats[4], 0.0f, 200.0f, 0.1f, [](float) { return 0.5f; }, always, n);
    if (slow.slicks < 10 || slow.slicks > 11) fail("O2 the beat at 10 steps a second", row("10 steps a second", slow));
    // O3: surfaced at 29 %; a NaN health
    const Run up = run(&boats[5], 0.0f, 200.0f, step, [](float) { return 0.29f; }, [](float) { return false; }, n);
    const Run nan = run(&boats[5], 200.0f, 300.0f, step, [](float) { return std::nanf(""); }, always, n);
    if (up.slicks != 0) fail("O3 a surfaced boat leaves none", row("surfaced 29 %", up));
    if (nan.slicks != 0) fail("O3 a NaN health starts nothing", row("NaN", nan));
    // O4: submerged at 50 % until 100 s, then surfaced: the last slick near 80 s
    const Run dive = run(&boats[6], 0.0f, 200.0f, step, [](float) { return 0.5f; }, [](float t) { return t < 100.0f; }, n);
    const float last = boatAt(&boats[6], 200.0f).slickAt;
    const bool fresh = slickIsFresh(last + 29.0f, last, n), old = slickIsFresh(last + 31.0f, last, n);
    if (last < 79.0f || last >= 100.0f || !fresh || old) fail("O4 fresh 30 s after the last slick, then not", row("surfaced at 100 s", dive) + fmt(", fresh at +29 s %.0f, at +31 s %.0f", fresh, old));
    // O5: mission one ends at 190 s (last slick near 180 s); mission two starts at 0 s with the same unit address
    run(&boats[7], 0.0f, 190.5f, step, [](float) { return 0.5f; }, always, n);
    const Run next = run(&boats[7], 0.0f, 50.0f, step, [](float) { return 0.5f; }, always, n);
    if (next.first != 0.0f || next.slicks != 3) fail("O5 a new mission starts fresh", row("second mission", next));
}
