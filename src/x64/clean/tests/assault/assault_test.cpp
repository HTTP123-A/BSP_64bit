// assault_test.cpp - offline test of own/ships/assault.h ([assault]): the aim of a landing craft's machine guns and the losses on the run-in.
// assault_test.exe [plant]: exit 0 = every check holds, 1 = a check failed (a plant must give 1). No game.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include "../../own/ships/assault.h"

using namespace assault;
static int failed = 0;
static void check(bool ok, const char* what) { if (!ok) { ++failed; std::printf("FAIL %s\n", what); } }

// the share of craft lost when n guns of health h engage each craft (all deadly-hit craft sink: two deadly hits, checked below)
static double lossShare(const Settings& s, int guns, float health, int craftCount = 20000) {
    int lost = 0;
    for (int c = 0; c < craftCount; ++c) {
        const uint32_t craft = 0x10000000u + static_cast<uint32_t>(c) * 0x2C0u;
        bool dead = false;
        for (int g = 0; g < guns && !dead; ++g) dead = deadly(s, craft, 0x20000000u + static_cast<uint32_t>(g) * 0x1F40u, health);
        lost += dead;
    }
    return static_cast<double>(lost) / craftCount;
}

int main(int argc, char** argv) {
    const char* plant = argc > 1 ? argv[1] : "";
    Settings s;
    if (!std::strcmp(plant, "q_zero")) s.q = 0.0f;
    if (!std::strcmp(plant, "q_high")) s.q = 0.12f;
    if (!std::strcmp(plant, "scratch_full")) s.scratch = 1.0f;
    if (!std::strcmp(plant, "shells_scaled")) s.shellFrom = 1e9f;
    if (!std::strcmp(plant, "plane_any")) s.planeClose = 5000.0f;
    if (!std::strcmp(plant, "deadly_weak")) s.deadlyHit = 60.0f;
    const bool healthBlind = !std::strcmp(plant, "health_blind");
    const float armour = 5.0f, hp = 200.0f;                                 // Higgins / Daihatsu (VehicleClass 40, 90)

    // 1. aim
    check(craftAim(s, {false, true, 900.0f, 2.0f}) == CraftAim::Shore, "shore target taken");
    check(craftAim(s, {true, false, 200.0f, 80.0f}) == CraftAim::Game, "close low plane left to the game");
    check(craftAim(s, {true, false, 600.0f, 80.0f}) == CraftAim::No, "far plane refused");
    check(craftAim(s, {true, false, 250.0f, 600.0f}) == CraftAim::No, "high plane refused");
    check(craftAim(s, {false, false, 600.0f, 0.0f}) == CraftAim::Game, "ship left to the game");
    check(isCraft(s, 40) && isCraft(s, 90) && !isCraft(s, 41) && !isCraft(s, 0), "craft ids 40 90 only");

    // 2. damage of one hit
    const float deadlyMg = craftHullDamage(s, 20.0f, armour, true), scratchMg = craftHullDamage(s, 20.0f, armour, false);
    check(2.0f * (deadlyMg - armour) >= hp, "two deadly .50 hits sink a craft");
    check(2.0f * (craftHullDamage(s, 15.0f, armour, true) - armour) >= hp, "two deadly 7.7 mm hits sink a craft");
    check(200.0f * (scratchMg - armour) < hp, "a craft lives through 200 scratching .50 hits");
    check(craftHullDamage(s, 130.0f, armour, false) == 130.0f, "a 5 in shell keeps the game's damage");
    check(craftHullDamage(s, 4.0f, armour, false) == 4.0f, "a hit below the armour unchanged");
    check(craftHullDamage(s, 0.0f, armour, true) == 0.0f, "no damage stays none");

    // 3. losses on the run-in (Monte-Carlo, 20000 craft): light / medium / strong defence ~10 / 20 / 40 %, bombarded less
    const auto share = [&](int guns, float h) { return lossShare(s, guns, healthBlind ? 1.0f : h); };
    const double none = share(0, 1.0f), light = share(3, 1.0f), medium = share(6, 1.0f), strong = share(12, 1.0f);
    const double bombarded = share(12, 0.3f), halfOut = share(6, 1.0f);
    std::printf("losses: none %.1f %%, light (3 guns) %.1f %%, medium (6) %.1f %%, strong (12) %.1f %%, strong bombarded to 30 %% health %.1f %%, "
                "strong with half knocked out %.1f %%\n", 100 * none, 100 * light, 100 * medium, 100 * strong, 100 * bombarded, 100 * halfOut);
    check(none == 0.0, "no guns: no losses");
    check(light >= 0.08 && light <= 0.15, "light defence 8-15 %");
    check(medium >= 0.17 && medium <= 0.27, "medium defence 17-27 %");
    check(strong >= 0.34 && strong <= 0.45, "strong defence 34-45 %");
    check(bombarded <= 0.5 * strong, "bombarding first at least halves the losses");
    if (failed) { std::printf("assault: %d checks failed\n", failed); return 1; }
    std::printf("assault: all checks hold\n");
    return 0;
}
