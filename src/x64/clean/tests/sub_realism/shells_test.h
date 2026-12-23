// shells_test.h - [realism] sub_shells: shells into the water (part of sub_realism_test.cpp).
//   S1 the damage share by the depth of the hull top: 0 m x1, 3 m x0.75, 5.9 m ~x0.51, 6.1 m and 12 m no hit; above the surface x1; NaN: the game's
//   S2 only ordinary gun shells (ShotClass kind 4-7): not machine-gun rounds, flak, bombs, torpedoes, depth charges, rockets
//   S3 the boats of the data (vehicleclasses.lua Height, PeriscopeDepth): at periscope depth out of reach (the midget Type A, 7 m, is not),
//      on the surface x1, half way down hit with less
//   S4 the way looked along under the water: to ShellDepth below the surface, at most the stopping way of fx/water_rounds.h (15-40 m)
#pragma once
#include "../../own/fx/water_rounds.h"
#include <initializer_list>

static void testShells() {
    using namespace sub_realism;
    Numbers n = numbers();
    if (planted("too_deep_hits")) n.shellDepth = 30.0f;                      // the depth limit gone (the top of the number range)
    if (planted("no_falloff")) n.shellDepthFalloff = 1.0f;                   // the damage does not fall with the depth
    if (!settings().shells) fail("S1 the [realism] sub_shells key is read", "");
    // S1: the share by the depth of the hull top
    struct Row { float depth, share; };
    for (const Row& r : {Row{0.0f, 1.0f}, Row{3.0f, 0.75f}, Row{5.9f, 1.0f - 0.5f * 5.9f / 6.0f}, Row{6.1f, 0.0f}, Row{12.0f, 0.0f}, Row{-2.0f, 1.0f}}) {
        const float share = shellDamageShare(r.depth, n);
        if (std::fabs(share - r.share) > 1e-4f) fail("S1 damage share by depth", fmt("%.1f m: %.4f, wanted %.4f", r.depth, share, r.share));
    }
    const float at59 = shellDamageShare(5.9f, n);
    if (at59 < 0.505f || at59 > 0.515f) fail("S1 5.9 m ~x0.51", fmt("%.4f", at59));
    if (!shellReaches(5.9f, n) || shellReaches(6.1f, n) || shellReaches(12.0f, n) || !shellReaches(0.0f, n)) fail("S1 reaches to 6 m only", "");
    if (shellDamageShare(std::nanf(""), n) != 1.0f) fail("S1 a depth that cannot be worked out: the game's damage", "");
    std::printf("  shells: share 0 m %.2f, 3 m %.2f, 5.9 m %.3f", shellDamageShare(0.0f, n), shellDamageShare(3.0f, n), at59);
    std::printf(", 6.1 m %.2f, 12 m %.2f\n", shellDamageShare(6.1f, n), shellDamageShare(12.0f, n));
    // S2: what counts as a gun shell (ShotClass kind, shots_types.h)
    for (const int kind : {4, 5, 6, 7}) if (!isGunShell(kind)) fail("S2 artillery, light, medium, heavy shells count", fmt("kind %.0f", kind));
    for (const int kind : {0, 1, 2, 3, 9, 10, 11, 13, 15, 16, 17, 18, 20})
        if (isGunShell(kind)) fail("S2 machine-gun rounds, flak, bombs, torpedoes, depth charges, rockets do not", fmt("kind %.0f", kind));
    // S3: the boats of the data: class Height, PeriscopeDepth (the height of the place at that level); a surfaced boat lies about 1 m down
    struct Data { const char* name; float height, periscope; bool safe; };
    for (const Data& d : {Data{"Gato", 4.0f, 12.8f, true}, Data{"Cachalot", 4.0f, 10.2f, true}, Data{"TypeB", 4.0f, 13.0f, true}, Data{"TypeVII", 4.0f, 14.0f, true},
                          Data{"TypeXXI", 4.0f, 14.0f, true}, Data{"I400", 7.0f, 12.8f, true}, Data{"TypeA midget", 4.0f, 7.0f, false}}) {
        const float atScope = hullTopDepth(-d.periscope, d.height), surfaced = hullTopDepth(-1.0f, d.height), halfWay = hullTopDepth(-0.5f * d.periscope, d.height);
        const float shareScope = shellDamageShare(atScope, n), shareHalf = shellDamageShare(halfWay, n);
        const std::string row = std::string(d.name) + fmt(": hull top at periscope depth %.1f m (share %.2f)", atScope, shareScope) + fmt(", half way %.1f m (share %.2f)", halfWay, shareHalf);
        std::printf("  shells: %s\n", row.c_str());
        if (d.safe && (shareScope != 0.0f || shellReaches(atScope, n))) fail("S3 a boat at periscope depth is out of reach", row);
        if (!d.safe && !(shareScope > 0.5f && shareScope < 0.7f)) fail("S3 the midget at its 7 m periscope depth is still hit, with less", row);
        if (shellDamageShare(surfaced, n) != 1.0f) fail("S3 a surfaced boat takes the whole damage", row);
        if (!(shareHalf > 0.5f && shareHalf < 1.0f)) fail("S3 half way down: hit, with less damage", row);
    }
    // S4: the way under the water. The stopping way: 10 m + DamageMax / 20 within 15-40 m (a 20 mm 40, a 5 in 300, a 16 in 3000)
    if (fx::water_rounds::shellStopMetres(40.0f) != 15.0f || fx::water_rounds::shellStopMetres(300.0f) != 25.0f || fx::water_rounds::shellStopMetres(3000.0f) != 40.0f
        || fx::water_rounds::shellStopMetres(std::nanf("")) != 40.0f) fail("S4 the stopping way of water_rounds", fmt("%.1f", fx::water_rounds::shellStopMetres(300.0f)));
    const float stop = fx::water_rounds::shellStopMetres(300.0f);
    const float down = wayBelow(1.0f, stop, n), steep = wayBelow(0.5f, stop, n), flat = wayBelow(0.05f, stop, n);   // straight down, 30 deg, 3 deg
    std::printf("  shells: way under the water straight down %.1f m, at 30 deg %.1f m, at 3 deg %.1f m (stopping way %.0f m)\n", down, steep, flat, stop);
    if (std::fabs(down - 6.0f) > 1e-4f) fail("S4 straight down: 6 m", fmt("%.2f", down));
    if (std::fabs(steep - 12.0f) > 1e-4f) fail("S4 30 deg down: 12 m", fmt("%.2f", steep));
    if (flat != stop) fail("S4 a flat shell: at most the stopping way", fmt("%.2f", flat));
    if (wayBelow(0.0f, stop, n) != 0.0f || wayBelow(-0.3f, stop, n) != 0.0f || wayBelow(std::nanf(""), stop, n) != 0.0f) fail("S4 a way that does not go down", "");
    // the numbers from the data: a typo keeps the default
    Numbers& live = numbers();
    const float before = live.shellDepth, falloff = live.shellDepthFalloff;
    for (const NumberKey& key : kNumbers) {
        if (std::strcmp(key.name, "ShellDepth") == 0) { takeNumber(key, 100.0f); takeNumber(key, 8.0f); }
        if (std::strcmp(key.name, "ShellDepthFalloff") == 0) { takeNumber(key, 2.0f); takeNumber(key, 0.25f); }
    }
    if (live.shellDepth != 8.0f || live.shellDepthFalloff != 0.25f) fail("S1 ShellDepth and ShellDepthFalloff are read, a typo is not", fmt("%.1f %.2f", live.shellDepth, live.shellDepthFalloff));
    live.shellDepth = before;
    live.shellDepthFalloff = falloff;
}
