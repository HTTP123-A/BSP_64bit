// flinch_test.h - [realism] sub_flinch: a spoiled periscope attack (part of sub_realism_test.cpp).
//   F1 a shaken boat stays shaken for PeriscopeFlinch (15 s): 14 s yes, 16 s no; a time before the last one (a new mission) forgets it
//   F2 a burst within PeriscopeNear (150 m, in space) shakes, 151 m does not; machine-gun rounds, flak, paratroopers never
//   F3 the course is off by up to PeriscopeSpread (4 deg): ~105 m beside the aim at 1,500 m; x 1.5 (6 deg) above 5 kn at periscope depth
//   F4 only a periscope attack: a surfaced boat and the sonar shooters (Type XXI, Kilo, Typhoon, Akula) keep the game's course
#pragma once
#include <initializer_list>

static void testFlinch() {
    using namespace sub_realism;
    Numbers n = numbers();
    if (planted("shake_forever")) n.flinchSeconds = 1e9f;                 // the shake never ends
    if (planted("spread_flat")) n.flinchFast = 1.0f;                       // the speed does not count
    if (!settings().flinch) fail("F1 the [realism] sub_flinch key is read", "");
    // F1: shaken at 100 s of the mission
    static int units[2];                                                    // two boats: only their addresses count
    const void* const boatA = &units[0];
    const void* const boatB = &units[1];
    changeBoat(boatA, 100.0f, [](sub_realism::Boat& b) { b.shakenAt = 100.0f; });
    const sub_realism::Boat later14 = boatAt(boatA, 114.0f), later16 = boatAt(boatA, 116.0f);
    if (!isShaken(later14, 114.0f, n)) fail("F1 shaken 14 s after the hit", fmt("shakenAt %.0f", later14.shakenAt));
    if (isShaken(later16, 116.0f, n)) fail("F1 calm again 16 s after the hit", fmt("shakenAt %.0f", later16.shakenAt));
    if (isShaken(boatAt(boatA, 99.0f), 99.0f, n) || isShaken(boatAt(boatA, 5.0f), 5.0f, n)) fail("F1 a new mission (time runs back) forgets the shake", "");
    if (isShaken(boatAt(boatB, 114.0f), 114.0f, n)) fail("F1 another boat is not shaken", "");
    shake(boatB, 200.0f);                                                   // as hits.cpp takeHit and shakeNear do it
    if (!isShaken(boatB, 210.0f) || isShaken(boatB, 216.0f)) fail("F1 shake() and isShaken(unit, now)", "");
    // F2: the burst 149 m / 151 m away, and in space (a depth charge 100 m aside and 100 m below the boat: 141 m)
    if (!isNear(149.0f, 0.0f, 0.0f, n)) fail("F2 149 m shakes", "");
    if (isNear(151.0f, 0.0f, 0.0f, n)) fail("F2 151 m does not", "");
    if (!isNear(100.0f, -100.0f, 0.0f, n) || isNear(110.0f, -110.0f, 10.0f, n)) fail("F2 the distance is in space", "");
    const bool mgShakes = planted("mg_shakes") ? true : shakes(1) || shakes(2) || shakes(3);   // the plant: every round counts
    if (mgShakes) fail("F2 machine-gun rounds do not shake", "");
    if (shakes(16) || shakes(15) || shakes(17) || shakes(0)) fail("F2 flak, paratroopers, a crashing plane do not shake", "");
    for (const int kind : {4, 5, 6, 7, 9, 10, 11, 13, 18, 20})
        if (!shakes(kind)) fail("F2 shells, bombs, torpedoes, depth charges, rockets, missiles shake", fmt("kind %.0f", kind));
    // F3: a boat at periscope depth, 4 kn and 6 kn; the torpedo meets the target 1,500 m away
    const float slow = spread(n.flinchDegrees, 4.0f * kKnot, true, n), fast = spread(n.flinchDegrees, 6.0f * kKnot, true, n);
    const float missSlow = 1500.0f * std::tan(slow * 0.0174532924f), missFast = 1500.0f * std::tan(fast * 0.0174532924f);
    std::printf("  flinch: %.0f deg at 4 kn = %.0f m beside the aim at 1500 m", slow, missSlow);
    std::printf(", %.0f deg at 6 kn = %.0f m\n", fast, missFast);
    if (std::fabs(slow - 4.0f) > 1e-4f || missSlow < 100.0f || missSlow > 110.0f) fail("F3 4 deg = ~105 m at 1500 m", fmt("%.1f deg, %.0f m", slow, missSlow));
    if (std::fabs(fast - 6.0f) > 1e-4f) fail("F3 6 deg above 5 kn", fmt("%.2f deg", fast));
    if (spread(n.flinchDegrees, 6.0f * kKnot, false, n) != 4.0f) fail("F3 the fast factor only at periscope depth", "");
    if (spread(n.flinchDegrees, 5.0f * kKnot - 0.01f, true, n) != 4.0f) fail("F3 5 kn is not fast", "");
    // F4: where the boat is (periscope depth -12 m), and how it fires
    if (!atPeriscopeDepth(-12.0f, -12.0f) || !atPeriscopeDepth(-10.5f, -12.0f) || !atPeriscopeDepth(-30.0f, -12.0f)) fail("F4 at periscope depth and below", "");
    if (atPeriscopeDepth(-1.0f, -12.0f) || atPeriscopeDepth(-8.0f, -12.0f)) fail("F4 a surfaced or rising boat is not", "");
    if (atPeriscopeDepth(-2.0f, -4.0f)) fail("F4 on the surface even with a shallow periscope depth", "");
    for (const int id : {885, 987, 974, 986}) if (!firesBySonar(id)) fail("F4 the sonar shooters", fmt("id %.0f", id));
    if (firesBySonar(0) || firesBySonar(100)) fail("F4 the other boats attack by periscope", "");
    // the number from the data: a typo keeps the default
    Numbers& live = numbers();
    const float before = live.flinchSeconds;
    for (const NumberKey& key : kNumbers) if (std::strcmp(key.name, "PeriscopeFlinch") == 0) { takeNumber(key, 0.0f); takeNumber(key, 20.0f); }
    if (live.flinchSeconds != 20.0f) fail("F1 PeriscopeFlinch is read, a typo is not", fmt("%.1f", live.flinchSeconds));
    live.flinchSeconds = before;
}
