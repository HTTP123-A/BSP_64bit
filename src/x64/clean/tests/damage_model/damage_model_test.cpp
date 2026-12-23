// damage_model_test.cpp - offline test of own/ships/damage_model.h (what a shell does where it hits). No game, no install.
//   damage_model_test <cases.tsv> [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
// cases.tsv is written by MOD/docs/proposals/scale_ranges/damage_sim.py --cases (the Python simulator with the table checks C1-C13):
//   D1 every case row: the same outcome and factor (1e-3) as the simulator (3000 rows; at most 3 may differ, on a rounding edge)
//   D2 the armour rule of a class without its own row: the simulator's numbers
//   D3 the flight table (speed left, fall angle) at 5 / 15 / 25 km: the simulator's within 0.5 %
//   D4 the place on the hull: waterline amidships = belt, high = superstructure, bow = ends, a plunging shell on top = deck, the
//      underwater mesh part = below the belt; the mesh parts 5..8, 11, 12 = engine, fuel, steering, magazine, hangar
//   D5 the hull damage handed to the game: factor 1 changes nothing, a hit the armour stops stays, the game's (damage - armour) is scaled
//   D7 the class rows (damage_armour.py via the 'row' lines): the header table equals the python table; rule when a class has no row
//   D6 the two rolls of a hit lie in [0, 1) and spread (mean 0.5 +- 0.03 over 20,000 places)
//   D8 slice 3 effects (the 'eff' lines: failure / leak / fire by outcome, face, compartment) and torpedoes (the 'torp' lines) = damage_sim.py
//   D9 slice 3 zones: over a turret band the deck is the barbette, the low superstructure the turret; the bridge band the conning tower; a
//      class without the plate keeps the face
//   D10 the class id link: the id is read at class + 70h (964790 writes it there), the registry must hold the class at that place
//   D11 slice 4 gun mounts (the 'mount' lines: face and plate by mount and class) and the magazine flash share (the 4th 'eff' column)
//   D12 slice 4 fire cap (the 'fire' lines) and a salvo at one moment: the pool never holds more than cap fires
//   D13 slice 4 the AI's worth: expectedFactor on the 'exp' lines (1e-6) and bestKind on the 'best' lines = damage_sim.py
//   D15 the mount rows (classes the share rule gets far wrong, e.g. Yamato's 25 mm 15.5 cm turrets): the same table as damage_sim.py
//   D16 slice 5 torpedo warheads (the 'warh' lines: bullet, kg, factor) = damage_sim.py, the long setting 1100 + N, unknown = 1
//   D14 slice 4 the magazine of a flash: the nearest section of the magazine part along the hull, none without one; gun kinds -> mounts
#include "../../own/ships/damage_model.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace dm = damage_model;
static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 20) std::printf("FAIL %s: %s\n", what, row.c_str()); }

template <class E, int N> static int indexOf(const char* const (&names)[N], const std::string& s) {
    for (int i = 0; i < N; ++i) if (s == names[i]) return i;
    return -1;
}
static std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> out; std::stringstream ss(line); std::string f;
    while (std::getline(ss, f, '\t')) out.push_back(f);
    return out;
}

int main(int argc, char** argv) {
    if (argc < 2) { std::printf("usage: damage_model_test cases.tsv [plant]\n"); return 2; }
    if (argc > 2) g_plant = argv[2];
    dm::Model m;                                                               // plants change a copy of the numbers
    if (planted("no_arming")) m.armAPHE = m.armSAP = 0.0;
    if (planted("no_ricochet")) m.ricochetAP = m.ricochetSAP = 90.0;
    if (planted("he_full")) m.out[dm::kShatter] = m.out[dm::kHeDeck] = m.out[dm::kHeBurst];
    if (planted("magazine_mild")) m.comp[dm::kMagazine] = 1.0;
    if (planted("torpedo_flat")) for (auto& r : m.torpedo) r.amidships = r.ends = 1.0;
    if (planted("leak_flat")) for (double& v : m.leak) v = 1.0;
    if (planted("fuel_cold")) m.fuelFire = 1.0;
    if (planted("zones_off")) m.turretHalf = m.conningTo = -1.0;
    if (planted("barbette_mild")) m.face[dm::kBarbette] = 1.0;
    if (planted("flash_off")) for (double& v : m.flash) v = 0.0;
    if (planted("mount_thick")) m.mountShare = 1.0, m.mountHigh = 1000.0;
    if (planted("fire_uncapped")) m.fireCap = 0;
    if (planted("worth_flat")) m.out[dm::kOverpen] = m.out[dm::kPenBurst];
    if (planted("ai_margin_off")) m.aiMargin = 1.0;
    if (planted("warhead_flat")) m.warheadPower = 0.0;
    std::ifstream in(argv[1]);
    if (!in) { std::printf("no %s\n", argv[1]); return 2; }
    std::string line; std::getline(in, line);
    int rows = 0, differ = 0, rules = 0, flights = 0, classRows = 0, effects = 0, torpedoes = 0, mounts = 0, fires = 0, worths = 0, picks = 0, warheads = 0;
    const auto numbers = [](const std::string& list) { std::vector<double> v; std::stringstream ss(list); std::string x; while (std::getline(ss, x, ',')) v.push_back(std::atof(x.c_str())); return v; };
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto f = split(line);
        if (f.size() >= 12 && f[0] == "rule") {                                    // D2 (+ turret, barbette, conning tower, torpedo bulkhead)
            const dm::ShipType t = f[1] == "BB" ? dm::kBattleship : f[1] == "CA" ? dm::kCruiser : f[1] == "CV" ? dm::kCarrier : f[1] == "SS" ? dm::kSubmarine : dm::kOtherShip;
            dm::Scheme s = dm::ruleArmour(t, std::atof(f[2].c_str()));
            if (planted("rule_thin")) s.belt *= 0.5;
            const double got[9] = {s.belt, s.deck, s.upper, s.superstructure, s.ends, s.turret, s.barbette, s.conning, s.tds};
            for (int i = 0; i < 9; ++i) if (std::fabs(std::atof(f[3 + i].c_str()) - got[i]) > 0.01) { fail("D2 armour rule", line); break; }
            ++rules;
            continue;
        }
        if (f.size() >= 8 && f[0] == "eff") {                                      // D8 effects (+ D11 the flash share)
            const int o = indexOf<dm::Outcome>(dm::kOutcomeNames, f[1]), face = indexOf<dm::Face>(dm::kFaceNames, f[2]), comp = indexOf<dm::Comp>(dm::kCompNames, f[3]);
            if (o < 0 || face < 0 || comp < 0) { fail("D8 row not read", line); continue; }
            const dm::Effects e = dm::effectsOf(static_cast<dm::Outcome>(o), static_cast<dm::Face>(face), static_cast<dm::Comp>(comp), m);
            const double got[4] = {e.failure, e.leak, e.fire, e.flash};
            for (int i = 0; i < 4; ++i) if (std::fabs(std::atof(f[4 + i].c_str()) - got[i]) > 1e-3) { fail(i == 3 ? "D11 flash" : "D8 effects", line); break; }
            ++effects;
            continue;
        }
        if (f.size() >= 4 && f[0] == "warh") {                                     // D16 bullet (-1: kg only), kg, factor
            const int bullet = std::atoi(f[1].c_str());
            const double kg = bullet >= 0 ? dm::warheadKgOf(planted("warheads_shifted") ? bullet + 1 : bullet) : std::atof(f[2].c_str());
            if (std::fabs(kg - std::atof(f[2].c_str())) > 0.01 || std::fabs(dm::warheadFactor(kg, m) - std::atof(f[3].c_str())) > 1e-5) fail("D16 warhead", line);
            ++warheads;
            continue;
        }
        if (f.size() >= 2 && f[0] == "mountrows") {                                // D15 the mount rows: as many as damage_sim.py MOUNT_HISTORY
            if (std::atoi(f[1].c_str()) != static_cast<int>(std::size(dm::kMountRows))) fail("D15 mount rows", line);
            continue;
        }
        if (f.size() >= 6 && f[0] == "mount") {                                    // D11 mounts: kind, class turret face, scheme -> face, plate (D15 rows)
            const int mount = indexOf<dm::Mount>(dm::kMountNames, f[1]);
            dm::Scheme s{};
            s.turret = std::atof(f[2].c_str());
            const dm::MountZone z = dm::mountZone(static_cast<dm::Mount>(mount), s, m, planted("mount_rows_off") ? nullptr : f[5].c_str());
            if (mount < 0 || dm::kFaceNames[z.face] != f[3] || std::fabs(z.plate - std::atof(f[4].c_str())) > 0.01) fail("D11 mount", line + " got " + dm::kFaceNames[z.face] + " " + std::to_string(z.plate));
            ++mounts;
            continue;
        }
        if (f.size() >= 5 && f[0] == "fire") {                                     // D12 fire cap: left, one, cap -> seconds added
            const int cap = planted("fire_uncapped") ? 0 : std::atoi(f[3].c_str());
            if (std::fabs(dm::fireToAdd(std::atof(f[1].c_str()), std::atof(f[2].c_str()), cap) - std::atof(f[4].c_str())) > 1e-3) fail("D12 fire cap", line);
            ++fires;
            continue;
        }
        if (f.size() >= 12 && f[0] == "exp") {                                     // D13 the worth of a shell against a scheme
            dm::Shell sh;
            sh.kind = dm::kindNamed(f[1].c_str()); sh.calibre = std::atof(f[2].c_str()); sh.pen0 = std::atof(f[3].c_str());
            sh.fuse = std::atof(f[4].c_str()); sh.v0 = std::atof(f[5].c_str());
            const auto p = numbers(f[6]);
            if (p.size() != 9) { fail("D13 row not read", line); continue; }
            const dm::Scheme s{p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]};
            const double got = dm::expectedFactor(sh, s, std::atof(f[7].c_str()), std::atof(f[8].c_str()), std::atof(f[9].c_str()), std::atof(f[10].c_str()), m);
            const double want = std::atof(f[11].c_str());
            if (std::fabs(got - want) > 1e-5 * std::max(1.0, want)) fail("D13 worth", line + " got " + std::to_string(got));
            ++worths;
            continue;
        }
        if (f.size() >= 4 && f[0] == "best") {                                     // D13 the AI's pick: worth AP..HE, historical -> chosen
            const auto w = numbers(f[1]);
            if (w.size() != 4) { fail("D13 row not read", line); continue; }
            const double worth[5] = {0, w[0], w[1], w[2], w[3]};
            if (dm::bestKind(worth, std::atoi(f[2].c_str()), m.aiMargin) != std::atoi(f[3].c_str())) fail("D13 best kind", line);
            ++picks;
            continue;
        }
        if (f.size() >= 4 && f[0] == "torp") {                                     // D8 torpedoes
            if (std::fabs(dm::torpedoFactor(std::atof(f[1].c_str()), f[2] == "1", m) - std::atof(f[3].c_str())) > 1e-3) fail("D8 torpedo", line);
            ++torpedoes;
            continue;
        }
        if (f.size() >= 11 && f[0] == "row") {                                     // D7 the class rows
            dm::ClassArmour a;
            const int id = std::atoi(f[1].c_str()) + (planted("rows_shifted") ? 1 : 0);
            if (!dm::classArmour(id, &a)) { fail("D7 class row missing", line); continue; }
            const double got[9] = {a.hull.belt, a.hull.upper, a.hull.deck, a.hull.superstructure, a.hull.ends, a.turret, a.barbette, a.conning, a.tds};
            for (int i = 0; i < 9; ++i) if (std::fabs(std::atof(f[2 + i].c_str()) - got[i]) > 0.01) { fail("D7 class row", line); break; }
            ++classRows;
            continue;
        }
        if (f.size() >= 7 && f[0] == "fly") {                                      // D3
            dm::RangeTable t;
            t.build(std::atof(f[1].c_str()) * (planted("no_drag") ? 1e6 : 1.0), std::atof(f[2].c_str()), std::atof(f[3].c_str()));
            const dm::Flight got = t.at(std::atof(f[4].c_str()));
            const double v = std::atof(f[5].c_str()), fall = std::atof(f[6].c_str());
            if (std::fabs(got.vRatio - v) > 0.005 * v + 1e-4 || std::fabs(got.fall - fall) > 0.005 * fall + 1e-4) fail("D3 flight", line + " got " + std::to_string(got.vRatio) + " " + std::to_string(got.fall));
            ++flights;
            continue;
        }
        if (f.size() < 17) continue;                                               // D1
        dm::Shell sh;
        sh.kind = dm::kindNamed(f[0].c_str()); sh.calibre = std::atof(f[1].c_str()); sh.pen0 = std::atof(f[2].c_str());
        sh.fuse = std::atof(f[3].c_str()); sh.v0 = std::atof(f[4].c_str());
        const int face = indexOf<dm::Face>(dm::kFaceNames, f[6]), comp = indexOf<dm::Comp>(dm::kCompNames, f[7]);
        if (face < 0 || comp < 0 || sh.kind == dm::kNoShell) { fail("D1 row not read", line); continue; }
        double fall = std::atof(f[9].c_str()), side = std::atof(f[10].c_str());
        if (planted("no_obliquity")) fall = side = 0.0;
        const dm::Result r = dm::resolve(sh, std::atof(f[5].c_str()), static_cast<dm::Face>(face), static_cast<dm::Comp>(comp), std::atof(f[8].c_str()),
                                         fall, side, std::atof(f[11].c_str()), std::atof(f[12].c_str()), std::atof(f[13].c_str()), std::atof(f[14].c_str()), m);
        ++rows;
        if (f[15] != dm::kOutcomeNames[r.outcome] || std::fabs(r.factor - std::atof(f[16].c_str())) > 1e-3) {
            if (++differ <= 5) std::printf("  differs: %s -> %s %.4f\n", line.c_str(), dm::kOutcomeNames[r.outcome], r.factor);
        }
    }
    if (rows < 1000 || differ > 3) fail("D1 cases differ from damage_sim.py", std::to_string(differ) + " of " + std::to_string(rows));
    if (classRows < 150) fail("D7 class rows missing", std::to_string(classRows));
    {   // D7 a class without a row (id 0, 4 = minisub) takes the rule; one with a row takes it; rows off = the rule
        dm::ClassArmour a;
        if (dm::classArmour(0, &a) || dm::classArmour(4, &a)) fail("D7 a class without a row has one", "");
        dm::rememberShipClass(0x1000, 59);                                     // Yamato
        dm::rememberShipClass(0x2000, 4);
        const dm::Scheme y = dm::schemeOf(0x1000, dm::kBattleship, 71500), none = dm::schemeOf(0x2000, dm::kOtherShip, 200), off = dm::schemeOf(0x1000, dm::kBattleship, 71500, false);
        if (std::fabs(y.belt - (planted("rows_ignored") ? 0 : 410)) > 0.01) fail("D7 Yamato belt from its row", std::to_string(y.belt));
        if (std::fabs(none.belt - 6) > 0.01 || std::fabs(off.belt - dm::ruleArmour(dm::kBattleship, 71500).belt) > 0.01) fail("D7 rule fallback", std::to_string(none.belt));
    }
    if (rules < 5 || flights < 6) fail("D2/D3 rows missing", std::to_string(rules) + " " + std::to_string(flights));
    if (effects < 8 * dm::kFaces * dm::kComps || torpedoes < 18) fail("D8 rows missing", std::to_string(effects) + " " + std::to_string(torpedoes));
    if (warheads < 20) fail("D16 warhead rows missing", std::to_string(warheads));
    if (mounts < 20 || fires < 30 || worths < 100 || picks < 50) fail("D11-D13 rows missing", std::to_string(mounts) + " " + std::to_string(fires) + " " + std::to_string(worths) + " " + std::to_string(picks));
    {   // D12 a salvo of nine fires at one moment (hits.cpp cappedFire sums what this moment added): the pool stops at cap fires
        double pool = 0;
        for (int i = 0; i < 9; ++i) pool += dm::fireToAdd(pool, 30.0, m.fireCap);
        if (std::fabs(pool - 90.0) > 1e-9) fail("D12 salvo pool", std::to_string(pool));
    }
    {   // D14 the magazine of a flash, the gun kinds
        struct Place { double x, y, z; };
        struct Section { int32_t part, section; Place place; };
        const Section sections[] = {{9, 0, {0, 0, 0}}, {8, 1, {0, 0, 60}}, {8, 2, {0, 0, -55}}, {5, 3, {0, 0, 5}}, {8, 4, {0, 0, 20}}};
        const int fore = dm::nearestSection(sections, 5, planted("magazine_any") ? 9 : dm::kMagazinePart, 2.0, 50.0);
        const int aft = dm::nearestSection(sections, 5, dm::kMagazinePart, 2.0, -40.0);
        if (fore != 1 || aft != 2 || dm::nearestSection(sections, 1, dm::kMagazinePart, 0, 0) != -1) fail("D14 magazine section", std::to_string(fore) + " " + std::to_string(aft));
        const dm::Mount want[10] = {dm::kNoMount, dm::kLightMount, dm::kLightMount, dm::kMediumMount, dm::kHeavyMount, dm::kLightMount, dm::kDualMount, dm::kNoMount, dm::kNoMount, dm::kNoMount};
        if (dm::mountZone(dm::kMediumMount, dm::Scheme{410, 200, 25, 20, 30, 650, 560, 500, 80}, m, planted("mount_rows_off") ? nullptr : "Yamato").plate != 25.0)
            fail("D15 Yamato 15.5 cm turret", "");
        for (int k = 0; k < 10; ++k)
            if (dm::mountOfGunKind(planted("mounts_shifted") ? k + 1 : k) != want[k]) { fail("D14 gun kind -> mount", std::to_string(k)); break; }
        dm::relayed() = {sections, nullptr};
        if (dm::relayed().gun != sections) fail("D14 relay mark", "");
        dm::relayed() = {};
    }
    {   // D13 the worth orders the kinds as the AI should: 46 cm APHE into a battleship belt beats its HE, into a destroyer the HE wins
        dm::Shell ap{dm::kAPHE, 460, 864, 0.4, 780, 1458}, he{dm::kHE, 460, 77, 0.0, 809, 1355.9};
        dm::ClassArmour iowa, fletcher;
        dm::classArmour(15, &iowa), dm::classArmour(11, &fletcher);
        const double bbAp = dm::expectedFactor(ap, iowa.hull, 33, 270, 0.85, 0.15, m), bbHe = dm::expectedFactor(he, iowa.hull, 33, 270, 0.85, 0.15, m);
        const double ddAp = dm::expectedFactor(ap, fletcher.hull, 12, 115, 0.85, 0.15, m), ddHe = dm::expectedFactor(he, fletcher.hull, 12, 115, 0.85, 0.15, m);
        if (!(ddHe > m.aiMargin * ddAp) || !(bbAp * m.aiMarginHeavy > bbHe)) fail("D13 worth order", std::to_string(bbAp) + " " + std::to_string(bbHe) + " " + std::to_string(ddAp) + " " + std::to_string(ddHe));
    }

    // D4 the place on the hull (a 250 m x 36 m battleship, fall 30 degrees unless said)
    const double fall30 = 30.0 * dm::kPi / 180.0, halfB = 18.0, halfL = 125.0;
    const auto face = [&](int part, double x, double z, double h, double fall) {
        return dm::faceOf(part, x, planted("ends_lost") ? 0.0 : z, h, halfB, halfL, planted("deck_flat") ? 0.0 : fall);
    };
    struct Spot { int part; double x, z, h, fall; dm::Face want; const char* what; };
    const Spot spots[] = {{9, 18, 10, 1.0, 0.05, dm::kBelt, "waterline amidships"}, {9, 18, 10, 6.0, 0.05, dm::kUpperSide, "upper side"},
                          {9, 5, 10, 20.0, fall30, dm::kSuperstructure, "bridge"}, {9, 18, 110, 1.0, 0.05, dm::kEnds, "bow"},
                          {9, 6, 20, 9.5, fall30, dm::kDeck, "deck from above"}, {4, 18, 10, -1.0, 0.05, dm::kBelowBelt, "underwater part"},
                          {9, 18, 10, -3.0, 0.05, dm::kBelowBelt, "below the belt"}};
    for (const Spot& s : spots) if (face(s.part, s.x, s.z, s.h, s.fall) != s.want) fail("D4 place", std::string(s.what) + " -> " + dm::kFaceNames[face(s.part, s.x, s.z, s.h, s.fall)]);
    const std::pair<int, dm::Comp> parts[] = {{5, dm::kEngine}, {6, dm::kFuel}, {7, dm::kSteering}, {8, dm::kMagazine}, {11, dm::kHangar}, {12, dm::kHangar}, {9, dm::kNoComp}, {13, dm::kNoComp}};
    for (const auto& [part, want] : parts) {
        const dm::Comp got = dm::compOf(planted("parts_shifted") ? part + 1 : part);
        if (got != want) fail("D4 mesh part", std::to_string(part) + " -> " + dm::kCompNames[got]);
    }
    // D9 zones (the same 250 m x 36 m battleship: freeboard 10 m; Iowa plates; a carrier without turrets keeps the face)
    {
        dm::ClassArmour iowa;
        if (!dm::classArmour(15, &iowa)) fail("D9 no Iowa row", "");
        const dm::Scheme cv = dm::ruleArmour(dm::kCarrier, 30000);
        struct Zone { dm::Face base; double x, z, h; const dm::Scheme* s; dm::Face want; const char* what; };
        const Zone zones[] = {{dm::kDeck, 3, 56, 10, &iowa.hull, dm::kBarbette, "deck over turret 2"}, {dm::kDeck, 3, -60, 10, &iowa.hull, dm::kBarbette, "deck over turret 3"},
                              {dm::kSuperstructure, 2, 56, 13, &iowa.hull, dm::kTurret, "turret 2"}, {dm::kSuperstructure, 2, 56, 18, &iowa.hull, dm::kSuperstructure, "above the turret"},
                              {dm::kSuperstructure, 2, 28, 14, &iowa.hull, dm::kConning, "conning tower"}, {dm::kSuperstructure, 2, 5, 14, &iowa.hull, dm::kSuperstructure, "funnel"},
                              {dm::kDeck, 14, 56, 10, &iowa.hull, dm::kDeck, "deck edge by turret 2"}, {dm::kDeck, 3, 56, 10, &cv, dm::kDeck, "carrier deck (no barbette)"},
                              {dm::kBelt, 18, 56, 1, &iowa.hull, dm::kBelt, "belt by turret 2"}};
        for (const Zone& z : zones) {
            const dm::Face got = dm::zoneOf(z.base, z.x, z.z, z.h, halfB, halfL, *z.s, m);
            if (got != z.want) fail("D9 zone", std::string(z.what) + " -> " + dm::kFaceNames[got]);
        }
        if (dm::plateOf(iowa.hull, dm::kTurret) != 432.0 || dm::plateOf(iowa.hull, dm::kBarbette) != 439.0 || dm::plateOf(iowa.hull, dm::kConning) != 439.0 || iowa.hull.tds != 40.0)
            fail("D9 Iowa turret / barbette / conning / tds plates", "");
    }
    // D10 the class id link: a ship class object with its id at +70h, the registry list holding it at that place
    {
        alignas(4) uint8_t cls[0x100] = {};
        const int32_t id = 15;                                                  // Iowa
        std::memcpy(cls + 0x70, &id, 4);
        const int32_t junk = 999;
        std::memcpy(cls + 0x74, &junk, 4);
        const uint32_t address = 0x1F00000, other = 0x1F01000;
        uint32_t slots[64] = {};
        slots[15] = address, slots[16] = other;
        const int32_t read = planted("id_offset") ? [&] { int32_t v; std::memcpy(&v, cls + 0x74, 4); return v; }() : dm::classIdIn(cls);
        const auto holds = [&](int32_t n, uint32_t a) { return planted("registry_blind") ? n > 0 && n < 64 : dm::registryHolds(slots, 64, n, a); };
        if (read != 15 || !holds(read, address)) fail("D10 class id at +70h held by the registry", std::to_string(read));
        if (holds(16, address) || holds(0, 0) || holds(64, address) || dm::registryHolds(nullptr, 64, 15, address)) fail("D10 a wrong place is held", "");
        dm::rememberShipClass(address, holds(read, address) ? read : 0);
        dm::rememberShipClass(other, 0);
        const char* name = "";
        const dm::Scheme a = dm::schemeOf(address, dm::kBattleship, 44650, true, &name), b = dm::schemeOf(other, dm::kBattleship, 44650, true, &name);
        if (std::fabs(a.belt - 307) > 0.01 || std::fabs(b.belt - dm::ruleArmour(dm::kBattleship, 44650).belt) > 0.01 || std::strcmp(name, "rule") != 0) fail("D10 scheme by the remembered id", std::to_string(a.belt));
        dm::schemeOf(address, dm::kBattleship, 44650, true, &name);
        if (std::strcmp(name, "Iowa") != 0) fail("D10 scheme name", name);
    }
    // D5 the hull damage handed to the game
    const auto scaled = [](float old, float armour, double factor) { return planted("scale_all") ? static_cast<float>(old * factor) : dm::scaledHullDamage(old, armour, factor); };
    if (scaled(300, 130, 1.0) != 300.0f) fail("D5 factor 1 changes the damage", "");
    if (scaled(100, 130, 2.0) != 100.0f) fail("D5 a stopped hit changes", "");
    if (std::fabs((scaled(300, 130, 2.0) - 130.0f) - 340.0f) > 0.01f) fail("D5 (damage - armour) x factor", std::to_string(scaled(300, 130, 2.0)));
    // D6 the rolls
    double sum1 = 0, sum2 = 0; int n = 0;
    for (int i = 0; i < 200; ++i)
        for (int j = 0; j < 100; ++j) {
            double u1, u2;
            dm::rollsOf(13.7f * i - 1000.0f, planted("rolls_fixed") ? 0.0f : 0.37f * j, 7.1f * j, &u1, &u2);
            if (planted("rolls_fixed")) u1 = u2 = 0.9;
            if (!(u1 >= 0 && u1 < 1 && u2 >= 0 && u2 < 1)) { fail("D6 roll outside [0, 1)", ""); i = 200; break; }
            sum1 += u1, sum2 += u2, ++n;
        }
    if (std::fabs(sum1 / n - 0.5) > 0.03 || std::fabs(sum2 / n - 0.5) > 0.03) fail("D6 rolls do not spread", std::to_string(sum1 / n) + " " + std::to_string(sum2 / n));

    std::printf("damage_model: %d case rows (%d differ), %d armour rules, %d flights, %d class rows, %d effects, %d torpedo rows, %d mounts, %d fire, %d worth, %d picks; %d failed%s%s\n",
                rows, differ, rules, flights, classRows, effects, torpedoes, mounts, fires, worths, picks, g_fail,
                *g_plant ? ", plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
