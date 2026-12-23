// under_keel_test.cpp - offline test of own/weapons/under_keel.h (the smart torpedoes fuzed under the keel). No game, no install.
//   under_keel_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   K1 the factors: heavyweight in the middle third of a destroyer 2.0, cruiser 1.7, battleship 1.35; each hull: middle > citadel > ends > 1;
//      the bigger hull takes less everywhere; light (the DDG's 324 mm) < heavy < big; a submarine: 1 (contact, the damage_model rule)
//   K2 bulkhead-independent: under the keel beats the torpedo bulkhead rule of damage_model on every hull amidships (a battleship's 60 mm
//      system x0.65 on the side, x1.35 under the keel), and a destroyer's back breaks (>= 1.6 x the contact hit amidships, heavyweight)
//   K3 the geometry: the run depth (0.75 x the keel, never shallower than 2.5 m, a deeper Lua depth kept) puts the hit under the keel
//      (>= 0.6 of the draught) for destroyer to battleship draughts; the Lua surface run (1.8 m) never does
//   K4 the launchers: the Burke and the other DDGs light, Slava / Kirov heavy, Typhoon big, a WW2 class nothing
//   K5 the sections at the shares 0, 1/3, 0.6, 1 of the half length; the effects: leak = the factor, failure x1.5 / 1.3 / 1.1; a sub none
//   K6 the switches without a settings reader: everything off (the game as before)
#include "../../own/weapons/under_keel.h"
#include "../../own/ships/damage_model.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

namespace uk = under_keel;
static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0, g_checks = 0;
static void check(bool ok, const char* what, const std::string& detail = "") {
    ++g_checks;
    if (!ok && g_fail++ < 30) std::printf("FAIL %s %s\n", what, detail.c_str());
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    uk::Model m;
    if (planted("flat")) for (auto& row : m.base) for (double& v : row) v = 1.0;
    if (planted("ends_full")) for (auto& row : m.base) row[uk::kEnds] = row[uk::kMiddle];
    if (planted("battleship_breaks")) for (int s = 0; s < uk::kSections; ++s) m.base[uk::kLarge][s] = m.base[uk::kSmall][s];
    if (planted("shallow_run")) m.runShare = 0.3;
    if (planted("light_heavy")) m.warhead[uk::kLight] = 1.0;
    // K1
    check(near(uk::factor(uk::kSmall, uk::kMiddle, uk::kHeavy, m), 2.0), "K1 destroyer middle", std::to_string(uk::factor(uk::kSmall, uk::kMiddle, uk::kHeavy, m)));
    check(near(uk::factor(uk::kMedium, uk::kMiddle, uk::kHeavy, m), 1.7), "K1 cruiser middle");
    check(near(uk::factor(uk::kLarge, uk::kMiddle, uk::kHeavy, m), 1.35), "K1 battleship middle");
    check(near(uk::factor(uk::kSmall, uk::kMiddle, uk::kLight, m), 1.6), "K1 the DDG's light torpedo under a destroyer");
    for (int h = uk::kSmall; h <= uk::kLarge; ++h)
        for (int w = uk::kLight; w <= uk::kBig; ++w) {
            const double a = uk::factor(uk::Hull(h), uk::kMiddle, uk::Warhead(w), m), b = uk::factor(uk::Hull(h), uk::kCitadel, uk::Warhead(w), m),
                         c = uk::factor(uk::Hull(h), uk::kEnds, uk::Warhead(w), m);
            check(a > b && b > c && c > 1.0, "K1 middle > citadel > ends > 1", std::string(uk::kHullNames[h]) + " " + uk::kWarheadNames[w]);
            if (h < uk::kLarge)
                for (int s = 0; s < uk::kSections; ++s)
                    check(uk::factor(uk::Hull(h), uk::Section(s), uk::Warhead(w), m) > uk::factor(uk::Hull(h + 1), uk::Section(s), uk::Warhead(w), m),
                          "K1 the bigger hull takes less", std::string(uk::kHullNames[h]) + " " + uk::kSectionNames[s]);
            if (w < uk::kBig) check(a < uk::factor(uk::Hull(h), uk::kMiddle, uk::Warhead(w + 1), m), "K1 the bigger charge does more", uk::kWarheadNames[w]);
        }
    for (int s = 0; s < uk::kSections; ++s) check(uk::factor(uk::kSub, uk::Section(s), uk::kHeavy, m) == 1.0, "K1 submarine: contact");
    // K2 against the torpedo bulkhead of damage_model (bulkhead mm by hull: destroyer none, cruiser 30, battleship 60)
    const double tds[3] = {0.0, 30.0, 60.0};
    for (int h = uk::kSmall; h <= uk::kLarge; ++h) {
        const double side = damage_model::torpedoFactor(tds[h], true);
        check(uk::factor(uk::Hull(h), uk::kMiddle, uk::kLight, m) > side, "K2 under the keel beats the bulkhead rule", uk::kHullNames[h]);
    }
    check(uk::factor(uk::kSmall, uk::kMiddle, uk::kHeavy, m) >= 1.6 * damage_model::torpedoFactor(0.0, true), "K2 the destroyer's back breaks");
    // K3 geometry: keel depths of a destroyer 3.5 m (WW2) to a battleship 11 m; hits where the torpedo runs
    for (double keel : {3.5, 5.0, 6.5, 9.4, 11.0}) {
        const float run = uk::runDepth(-1.8f, static_cast<float>(-keel), m);
        check(uk::isUnderKeel(-run, keel, m) && -run < keel, "K3 the run depth is under the keel and inside the hull", std::to_string(keel) + " -> " + std::to_string(run));
        check(!uk::isUnderKeel(1.8, keel, m), "K3 the Lua surface run is a side hit", std::to_string(keel));
        check(uk::runDepth(-14.0f, static_cast<float>(-keel), m) == -14.0f, "K3 a deeper Lua depth is kept");
    }
    check(uk::runDepth(-1.8f, -2.0f, m) == -2.5f, "K3 never shallower than 2.5 m");
    // K4
    check(uk::warheadOf(969) == uk::kLight && uk::warheadOf(971) == uk::kLight && uk::warheadOf(979) == uk::kLight, "K4 DDG light");
    check(uk::warheadOf(977) == uk::kHeavy && uk::warheadOf(982) == uk::kHeavy, "K4 Slava / Kirov heavy");
    check(uk::warheadOf(974) == uk::kBig, "K4 Typhoon big");
    check(uk::warheadOf(500) == uk::kNoWarhead && uk::warheadOf(0) == uk::kNoWarhead, "K4 WW2 nothing");
    // K5
    check(uk::sectionOf(0.0, m) == uk::kMiddle && uk::sectionOf(-0.33, m) == uk::kMiddle && uk::sectionOf(0.34, m) == uk::kCitadel &&
          uk::sectionOf(-0.6, m) == uk::kCitadel && uk::sectionOf(0.61, m) == uk::kEnds && uk::sectionOf(1.0, m) == uk::kEnds, "K5 sections");
    const uk::Effects e = uk::effectsOf(uk::kSmall, uk::kMiddle, uk::kHeavy, m), es = uk::effectsOf(uk::kSub, uk::kMiddle, uk::kHeavy, m);
    check(near(e.leak, uk::factor(uk::kSmall, uk::kMiddle, uk::kHeavy, m)) && near(e.failure, 1.5), "K5 effects");
    check(near(uk::effectsOf(uk::kMedium, uk::kEnds, uk::kHeavy, m).failure, 1.1), "K5 effects at the ends");
    check(es.leak == 1.0 && es.failure == 1.0, "K5 submarine effects");
    check(uk::hullOf(false, false, false, false, 2500) == uk::kSmall && uk::hullOf(false, false, false, true, 2500) == uk::kMedium &&
          uk::hullOf(false, true, false, false, 2500) == uk::kLarge && uk::hullOf(false, false, false, false, 9000) == uk::kMedium &&
          uk::hullOf(true, true, false, false, 60000) == uk::kSub, "K5 hulls");
    // K6
    const uk::Settings& s = uk::settings();
    check(!s.underKeel && !s.terrain, "K6 off without the settings reader");
    std::printf("under_keel: %d checks; destroyer x%.2f / cruiser x%.2f / battleship x%.2f amidships (heavy), DDG light x%.2f; %d failed%s%s\n", g_checks,
                uk::factor(uk::kSmall, uk::kMiddle, uk::kHeavy, m), uk::factor(uk::kMedium, uk::kMiddle, uk::kHeavy, m), uk::factor(uk::kLarge, uk::kMiddle, uk::kHeavy, m),
                uk::factor(uk::kSmall, uk::kMiddle, uk::kLight, m), g_fail, *g_plant ? ", plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
