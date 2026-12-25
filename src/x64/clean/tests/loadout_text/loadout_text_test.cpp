// loadout_text_test.cpp - own/planes/loadout_text.h over every weapon set of every plane class: argv[1] = the sets that tools/loadout/loadout_lines.py dump wrote
// (rows of shots, then the lines its own twin of the rules makes), and the rules the data does not reach (four weapons, a new weapon, no rounds).
#include "own/planes/loadout_text.h"
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace planes_loadout;
static int wrong = 0;
static void same(const std::string& what, const std::string& got, const std::string& want) {
    if (got != want && ++wrong <= 20) std::printf("FAIL %s\n  got  \"%s\"\n  want \"%s\"\n", what.c_str(), got.c_str(), want.c_str());
}
static std::string line(const std::vector<Weapon>& set, int most = kMostParts) { return text::inEnglish(lineOf(set, most)); }
int main(int argc, char** argv) {
    std::ifstream in(argc > 1 ? argv[1] : "");
    std::vector<Weapon> set;
    int sets = 0;
    for (std::string row; std::getline(in, row);) {
        std::vector<std::string> f;
        std::stringstream s(row);
        for (std::string part; std::getline(s, part, '\t');) f.push_back(part);
        if (f.size() == 5 && f[0] == "w") set.push_back({std::stoi(f[1]), std::stoi(f[2]), f[3], std::stoi(f[4])});
        else if (f.size() == 5 && f[0] == "=") {
            same("class " + f[1] + " set " + f[2], line(set), f[3]);
            same("class " + f[1] + " set " + f[2] + ", one weapon", line(set, 1), f[4]);
            std::vector<Weapon> turned(set.rbegin(), set.rend());
            same("class " + f[1] + " set " + f[2] + ", read backwards", line(turned), f[3]);
            set.clear(); ++sets;
        } else same("a row of the sets", row, "w or = with five fields");
    }
    if (sets < 200) same("number of sets", std::to_string(sets), "200 or more");
    const Weapon aim9{13, 1010, "globals.unitclass_kamikaze", 1}, bomb{9, 0, "US 500 kg bomb", 2}, torpedo{10, 0, "22.4 Mark 13 airplane torpedo", 1}, charge{11, 0, "Depth Charge aerial US", 4};
    same("four weapons", line({bomb, aim9, charge, torpedo, aim9}), "2 x AIM-9 (planes), 1 x Mk 13 torpedo (ships), 2 x 1000 lb bomb (ships, ground), ...");
    same("three weapons, two shown", line({bomb, aim9, torpedo}, 2), "1 x AIM-9 (planes), 1 x Mk 13 torpedo (ships), ...");
    same("two of a use, one shown", line({bomb, {9, 0, "Japan 100 kg bomb", 1}}, 1), "2 x 1000 lb bomb (ships, ground), ...");
    same("three of a use", line({bomb, {9, 0, "Japan 100 kg bomb", 1}, {18, 0, "5'' HVAR", 8}}), "2 x 1000 lb bomb + 1 x 100 kg bomb + 8 x 5in HVAR rocket (ships, ground)");
    same("a weapon of a new mod", line({{20, 983, "P-900 test", 2}}), "2 x P-900 test (ships)");
    same("a weapon without anything", line({{77, 0, "", 1}}), "1 x weapon (other)");
    same("no rounds", line({{9, 0, "US 500 kg bomb", 0}}), "");
    same("an empty set", line({}), "");
    for (int kind = 0; kind <= 32; ++kind) for (const int vehicle : {0, 156, 972, 983, 1010, 4711})
        if (!*useOf({kind, vehicle, "x", 1})) same("use of shot " + std::to_string(kind), "", "a word");
    const auto fit = [](float w, float room, int n) { const Fit f = fitOf(w, room, n); char b[40]; std::snprintf(b, sizeof b, "%.2f %d", f.scale, f.oneLess); return std::string(b); };
    same("a line that fits", fit(400, 427, 3), "1.00 0"); same("a wide line", fit(500, 427, 3), "0.85 0"); same("too wide", fit(700, 427, 3), "0.70 1");
    same("too wide, one weapon", fit(854, 427, 1), "0.50 0"); same("not measured yet", fit(0, 427, 3), "1.00 0");
    std::printf(wrong ? "loadout_text: %d wrong of %d sets\n" : "loadout_text: PASS (%d wrong, %d sets)\n", wrong, sets);
    return wrong ? 1 : 0;
}
