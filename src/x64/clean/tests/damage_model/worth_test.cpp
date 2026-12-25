// worth_test.cpp - offline test of the AI's choice of shell in hull points (own/ships/damage_model.h slice 6; weapons/shell_fire.h byWorth).
//   worth_test <worth_cases.tsv> [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
// worth_cases.tsv is written by worth.py --cases, which counts the same things a second time in Python.
//   W1 'hits' rows: factor, water and fire of each angle bin (1e-5); their mean factor is expectedFactor
//   W2 'points' rows: hull points of a hit: damage less armour, fire while there is room for one more, water (1e-3)
//   W3 'choice' rows: the kind each gun picks (20.3 cm Japan and USA, 41 cm; cruisers, a battleship, a destroyer; broadside to end on; burning or not)
//   W4 the flown fault (DU0_CB, 25.12): Takao broadside to Baltimore at 16 km of history fires APHE, before the first hit too: a class judged by the rule
//      and then named gets her own armour, not the remembered plates of the rule
//   W5 the fires of a ship burn down with the clock; an earlier clock (a new mission) is no fire; a shell class loaded again is judged again
#include "../../own/ships/damage_model.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace dm = damage_model;
#include "../test_plant.h"
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 20) std::printf("FAIL %s: %s\n", what, row.c_str()); }
static std::vector<std::string> split(const std::string& line, char by) {
    std::vector<std::string> out; std::stringstream ss(line); std::string f;
    while (std::getline(ss, f, by)) out.push_back(f);
    return out;
}
static std::vector<double> numbers(const std::string& list) { std::vector<double> v; for (const std::string& x : split(list, ',')) v.push_back(std::atof(x.c_str())); return v; }
static dm::Scheme schemeFrom(const std::vector<double>& p) { return dm::Scheme{p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]}; }
static double points(const dm::HitShare& h, dm::Punch p, double armour, double burning, const dm::Model& m) {
    if (planted("damage_ignored")) return h.factor;                            // the old rule: the factor alone
    if (planted("armour_ignored")) armour = 0.0;
    if (planted("burning_ignored")) burning = 0.0;
    if (planted("water_ignored")) p.water = 0.0;
    return dm::hullPoints(h, p, armour, burning, dm::Rates{}, 3, m);
}

int main(int argc, char** argv) {
    if (argc < 2) { std::printf("usage: worth_test worth_cases.tsv [plant]\n"); return 2; }
    if (argc > 2) g_plant = argv[2];
    dm::Model m;
    if (planted("margins_off")) m.aiMargin = m.aiMarginHeavy = 1.0;
    std::ifstream in(argv[1]);
    if (!in) { std::printf("no %s\n", argv[1]); return 2; }
    std::string line;
    int hits = 0, sums = 0, choices = 0;
    const auto bin = [](int a) { return planted("angles_mixed") ? dm::kAngles - 1 - a : a; };
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto f = split(line, '\t');
        if (f.size() >= 12 && f[0] == "hits") {
            dm::Shell sh;
            sh.kind = dm::kindNamed(f[1].c_str()), sh.calibre = std::atof(f[2].c_str()), sh.pen0 = std::atof(f[3].c_str()), sh.fuse = std::atof(f[4].c_str()), sh.v0 = std::atof(f[5].c_str());
            const dm::Scheme s = schemeFrom(numbers(f[6]));
            const double beam = std::atof(f[7].c_str()), length = std::atof(f[8].c_str()), v = std::atof(f[9].c_str()), fall = std::atof(f[10].c_str());
            const dm::Expected got = dm::expectedHits(sh, s, beam, length, v, fall, m);
            const auto want = numbers(f[11]);
            double sum = 0;
            for (int a = 0; a < dm::kAngles; ++a) {
                const dm::HitShare& h = got.by[bin(a)];
                sum += h.factor;
                if (std::fabs(h.factor - want[3 * a]) > 1e-5 || std::fabs(h.leak - want[3 * a + 1]) > 1e-5 || std::fabs(h.fire - want[3 * a + 2]) > 1e-5) { fail("W1 grid", line); break; }
            }
            if (std::fabs(sum / dm::kAngles - dm::expectedFactor(sh, s, beam, length, v, fall, m)) > 1e-9) fail("W1 mean", line);
            ++hits;
        } else if (f.size() >= 6 && f[0] == "points") {
            const auto h = numbers(f[1]), p = numbers(f[2]);
            const double got = points({h[0], h[1], h[2]}, {p[0], p[1], p[2], p[3], p[4]}, std::atof(f[3].c_str()), std::atof(f[4].c_str()), m), want = std::atof(f[5].c_str());
            if (std::fabs(got - want) > 1e-3) fail("W2 points", line + " got " + std::to_string(got));
            ++sums;
        } else if (f.size() >= 12 && f[0] == "choice") {
            const dm::Scheme s = schemeFrom(numbers(f[2]));
            const double beam = std::atof(f[3].c_str()), length = std::atof(f[4].c_str()), armour = std::atof(f[5].c_str()), burning = std::atof(f[7].c_str());
            double worth[5] = {};
            for (size_t i = 11; i < f.size(); ++i) {
                const auto word = split(f[i], ','); const auto n = numbers(f[i]);          // kind, calibre, pen, fuse, V0, low, high, water, fire, chance, speed left, fall
                dm::Shell sh; sh.kind = dm::kindNamed(word[0].c_str()), sh.calibre = n[1], sh.pen0 = n[2], sh.fuse = n[3], sh.v0 = n[4];
                worth[sh.kind] = points(dm::expectedHits(sh, s, beam, length, n[10], n[11], m).by[bin(std::atoi(f[6].c_str()))], {n[5], n[6], n[7], n[8], n[9]}, armour, burning, m);
            }
            const int got = dm::bestKind(worth, std::atoi(f[9].c_str()), f[8] == "1" ? m.aiMarginHeavy : m.aiMargin);
            if (got != std::atoi(f[10].c_str())) fail("W3 choice", f[1] + " angle " + f[6] + " burning " + f[7] + ": " + dm::kKindNames[got] + " not " + dm::kKindNames[std::atoi(f[10].c_str())]);
            ++choices;
        }
    }
    if (hits < 50 || sums < 150 || choices < 60) fail("rows missing", std::to_string(hits) + " " + std::to_string(sums) + " " + std::to_string(choices));
    {   // W4 the Japanese 20.3 cm and Baltimore (class 295, 9200 t in the game's table), 5000 m in the engine
        int aphe = 0, he = 0;                                                  // stand for the two bullet classes
        dm::remember(&aphe, {dm::kAPHE, 203, 595, 0.4, 835, 126}), dm::remember(&he, {dm::kHE, 203, 34, 0.0, 843, 123.5});
        const uint32_t baltimore = 0x1234560;
        const auto pick = [&](double* ratio) {
            dm::Expected a, h;
            if (!dm::hitsAgainst(&aphe, baltimore, dm::kCruiser, 9200, 21.6f, 205, 5000, &a) || !dm::hitsAgainst(&he, baltimore, dm::kCruiser, 9200, 21.6f, 205, 5000, &h)) { fail("W4 not known", ""); return 0; }
            double worth[5] = {};
            worth[dm::kAPHE] = points(a.by[bin(0)], {210, 230, 1, 5, 0.20}, 90, 0, m), worth[dm::kHE] = points(h.by[bin(0)], {115, 128, 1, 5, 0.29}, 90, 0, m);
            *ratio = a.by[0].factor;
            return dm::bestKind(worth, dm::kAPHE, m.aiMargin);
        };
        double before = 0, after = 0;
        pick(&before);                                                         // judged by the rule: no name yet
        if (!planted("name_late")) dm::rememberShipClass(baltimore, 295);
        const int named = pick(&after);
        dm::ClassArmour own;
        if (!dm::classArmour(295, &own) || own.hull.belt < 140) fail("W4 Baltimore's row", std::to_string(own.hull.belt));
        if (std::fabs(after - before) < 0.02) fail("W4 her own armour after the name", std::to_string(before) + " " + std::to_string(after));
        if (named != dm::kAPHE) fail("W4 Takao against Baltimore", dm::kKindNames[named]);
        dm::Expected first, second;                                            // W5 the object of the HE shell now holds another shell
        dm::hitsAgainst(&he, baltimore, dm::kCruiser, 9200, 21.6f, 205, 5000, &first);
        dm::remember(&he, {dm::kAPHE, 406, 864, 0.033, 760, 1016});
        dm::hitsAgainst(&he, baltimore, dm::kCruiser, 9200, 21.6f, 205, 5000, &second);
        if (std::fabs(first.by[0].factor - second.by[0].factor) < 0.05) fail("W5 loaded again", std::to_string(second.by[0].factor));
    }
    dm::noteFire(7, 100.0f, 12.0f);
    if (dm::burningOf(7, 104.0f) != 8.0 || dm::burningOf(7, 130.0f) != 0.0 || dm::burningOf(7, 3.0f) != 0.0 || dm::burningOf(8, 104.0f) != 0.0) fail("W5 fires", "");
    if (dm::angleBin(0.0) != 0 || dm::angleBin(0.8) != 1 || dm::angleBin(dm::kPi / 2) != 2) fail("W5 angle", "");
    std::printf("worth: %d grids, %d sums, %d choices, %d failed\n", hits, sums, choices, g_fail);
    return g_fail ? 1 : 0;
}
