// night_fire_test.cpp - from how far a computer ship opens fire at night (own/weapons/night_fire.h), offline.
//   night_fire_test off|on < rows       [realism] night_fire = 0 | 1; the rows of tools/sub/fx/zz_realism_z_night_fire.lua as run.py read them:
//                                       "Sight <share>", "Most <metres>", then "<navy> <type or -> <from> <metres>"; exit 0 = all hold
#include "own/weapons/night_fire.h"
#include "own/weapons/approach.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

namespace {
bool g_on = false;
int g_fail = 0, g_checks = 0, g_day = 0;
float g_sight = 0.0f, g_dark = 0.0f;                                         // what the recon rule would answer
int g_holds = 0;
unsigned g_asked = 0;                                                        // the senses that holds() was asked for
constexpr float kKm = 310.0f;                                                // metres of the game in a kilometre of history
void check(bool ok, const char* what, double got = 0, double want = 0) { ++g_checks; if (!ok) { ++g_fail; std::printf("FAIL %s: %.9g, wanted %.9g\n", what, got, want); } }
void about(float got, float want, const char* what) { check(got > want - 0.5f && got < want + 0.5f, what, got, want); }
}  // namespace
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) { return !std::strcmp(section, "realism") && !std::strcmp(key, "night_fire") ? g_on : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char*, ...) {}
}  // namespace ultra
float detection::sightMetres(const void*, const void*, bool inTheDark) { return inTheDark ? g_dark : g_sight; }
int detection::holds(const void*, const void*, std::uint32_t senses) { g_asked = senses; return g_holds; }
int radar_date::dayNow() { return g_day; }

namespace {
using namespace night_fire;
using realism::kBattleShip; using realism::kHeavyCruiser; using realism::kDestroyer; using realism::kOtherType;
constexpr int kUsCruiser = 15, kWashington = 7, kFletcher = 23, kPtBoat = 27, kJapanese = 69, kGermanShip = 243, kModern = 547, kNoRadar = 20;

bool readTable(Table& t) {
    std::string navy, type; float from = 0, metres = 0;
    if (!(std::cin >> navy >> t.sight) || navy != "Sight" || !(std::cin >> navy >> t.most) || navy != "Most") return false;
    while (std::cin >> navy >> type >> from >> metres) if (!add(t, navy.c_str(), type == "-" ? nullptr : type.c_str(), from, metres)) return false;
    return t.rows > 0;
}
// ---- the reader's guard
void words() {
    Table t;
    check(add(t, "Japanese", nullptr, 440901, 1860), "a row"); check(t.rows == 1 && t.row[0].type == kOtherType && t.row[0].navy == radar_date::kJapanese, "a row of every type"); check(t.row[0].from == 19440901, "the day", t.row[0].from, 19440901);
    check(!add(t, "Japan", nullptr, 440901, 1860), "a navy that does not exist"); check(!add(t, "UsShip", "Battleship", 440901, 1860), "a type that does not exist");
    check(!add(t, "UsShip", nullptr, 19440901, 1860), "a day of eight digits"); check(!add(t, "UsShip", nullptr, 440901, 0), "no metres"); check(!add(t, nullptr, nullptr, 440901, 1860), "no navy");
    for (int i = 0; i < 2 * kMostRows; ++i) add(t, "UsShip", nullptr, 440901, 1860);
    check(t.rows == kMostRows, "no more rows than there is room", t.rows, kMostRows);
    Table early; add(early, "UsShip", nullptr, 420101, 2480);
    check(radarMetres(early, kUsCruiser, kHeavyCruiser, 19420809) == 0, "a row before the day of radar_date.h gives nobody a radar");
    check(!isShare(0) && !isShare(1.5f) && isShare(0.6f), "the share of the sight"); check(isLimit(3720) && !isLimit(0) && !isLimit(12), "the limit is in metres");
}
// ---- the table against history (km), not against itself
void battles() {
    struct Want { int id, type, date; float least, most; const char* what; };
    static constexpr Want kWant[] = {
        {kUsCruiser, kHeavyCruiser, 19420809, 0, 0, "Savo: US cruisers by sight"},           {kUsCruiser, kHeavyCruiser, 19421011, 4, 9, "Cape Esperance"},
        {kUsCruiser, kHeavyCruiser, 19431102, 13, 17, "Empress Augusta Bay"},                {kWashington, kBattleShip, 19421114, 15, 18, "Washington"},
        {kWashington, kBattleShip, 19441025, 18, 21, "the battle line at Surigao"},          {kFletcher, kDestroyer, 19421113, 0, 0, "destroyers at Guadalcanal"},
        {kFletcher, kDestroyer, 19430806, 5, 9, "Vella Gulf"},                               {kPtBoat, kOtherType, 19441025, 0, 0, "PT boats"},
        {kJapanese, kDestroyer, 19421130, 0, 0, "Tassafaronga: Japan by sight"},             {kJapanese, kHeavyCruiser, 19441025, 4, 9, "Japan at Surigao"},
        {kGermanShip, kBattleShip, 19431226, 0, 0, "Germany by sight"},                      {kNoRadar, kHeavyCruiser, 19441025, 0, 0, "a class without a radar"},
        {3, kBattleShip, 19431226, 9, 12, "the North Cape"},
    };
    for (const Want& w : kWant) { const float km = radarMetres(table(), w.id, w.type, w.date) / kKm; check(km >= w.least && km <= w.most, w.what, km, w.most); }
    check(radarMetres(table(), kModern, kHeavyCruiser, 19900101) == kAnyMetres, "a modern ship has no limit of ours");
    check(radarMetres(table(), kWashington, kBattleShip, 0) / kKm > 18, "a mission without a day: the newest sets");
    // no row before its navy may fire by radar at all, and none of a navy that never may: such a row would say something that does not happen
    for (int i = 0; i < table().rows; ++i) {
        int first = 0; for (const auto& set : radar_date::kFireControls) if (set.family == table().row[i].navy) first = set.from;
        check(first != 0 && table().row[i].from >= first, "a row before the fire control of radar_date.h", table().row[i].from, first);
    }
    for (const auto& set : radar_date::kFireControls) {
        bool has = false; for (int i = 0; i < table().rows; ++i) has = has || (table().row[i].navy == set.family && table().row[i].from == set.from && table().row[i].type == kOtherType);
        check(has, "a navy with fire control and no row from its first day (it would never use it)", set.family, set.from);
    }
}
// ---- the rule
void opening() {
    int ship = 0, target = 0;
    const float share = table().sight;
    g_day = 19421011; g_sight = 5400; g_dark = 2700; g_holds = 1;
    Opening o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false);
    about(o.sight, 5400 * share, "a target that fires: from farther"); about(o.radar, 2480, "by its own radar"); about(o.most(), std::max(o.sight, o.radar), "the farther of the two");
    check(g_asked == 1u << realism::kRadar, "asks the radar, not the eyes", g_asked);
    g_holds = 0; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false); check(o.radar == 0, "a target that only another ship holds", o.radar);
    g_sight = 12000; o = openingOf(&ship, kWashington, kBattleShip, &target, false); check(o.sight / kKm > 10 && o.sight / kKm < 13, "lit by star shells and firing: as far as the North Cape, km", o.sight / kKm, 12);
    g_sight = 5400; g_holds = -1; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false); check(o.radar > 0, "the row cannot say: no gun falls silent");
    g_holds = 0; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, true); about(o.sight, 2700 * share, "the captain reckons with the dark"); about(o.radar, 2480, "and with his radar");
    g_holds = 1; g_day = 19420809; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false); check(o.radar == 0, "Savo: no fire control yet", o.radar);
    g_sight = 0; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false); check(o.most() == 0, "nothing seen, no radar: silent");
    g_sight = -1; o = openingOf(&ship, kUsCruiser, kHeavyCruiser, &target, false); check(o.sight == kAnyMetres, "the row cannot say the sight: the game");
    about(held(3000, Opening{1600, 0}), 1600, "the captain closes to where he may fire"); about(held(1200, Opening{1600, 0}), 1200, "a captain who wants to be nearer stays nearer");
    // what the table makes of a night: the distances of the head of the data file (day sight about 9087 m, night x 0.3, a flash x 2)
    const float dark = 9087 * 0.3f * share / kKm;
    check(dark > 4 && dark < 7, "a dark ship, km", dark); check(dark * 2 < 13, "a ship that fires, km", dark * 2);
}
void look() {
    Look l; check(!l.holds(0, 0), "nothing kept yet");
    l = {7, 10.0f, {100, 0}};
    check(l.holds(7, 10.1f) && !l.holds(8, 10.1f), "kept for this target"); check(!l.holds(7, 10.3f), "and not for long"); check(!l.holds(7, 9.0f), "a new mission starts its clock again");
}
// a target that the script named: a column that steams at it holds its fire until it sees it; a ship that does not come nearer fires after one look
float firstShot(float from, float speed, float opening) {
    realism::Approach a; float d = from;
    for (float t = 0; t < 900; t += 0.5f, d -= speed * 0.5f) if (d < opening || !a.isWorthWaiting(7, t, d, opening, realism::Approach::kAtNight)) return d;
    return -1;
}
void named() {
    check(firstShot(8200, 17.5f, 2300) <= 2300, "Cape Esperance: the Japanese column closes in the dark and is silent", firstShot(8200, 17.5f, 2300), 2300);
    about(firstShot(6000, 0, 2300), 6000, "a ship that may not move fires at the target it was given"); check(firstShot(6000, 3, 2300) > 5800, "as slow as this it never arrives: fires", firstShot(6000, 3, 2300));
}
void fire() {                                                                // realism.h fireFactor
    realism::DayClock night{}; night.morningStart = 5; night.morningEnd = 7; night.eveningStart = 18; night.eveningEnd = 20; night.hour = 1.0f; night.night = 0.3f; night.flashMost = 2.0f; realism::DayClock day = night; day.hour = 12.0f;
    if (!realism::atNight(night) || realism::atNight(day)) { check(false, "the clock of this test"); return; }
    check(realism::fireFactor(night, 5) == (g_on ? 2.0f : 1.0f), "a burning ship at night"); check(realism::fireFactor(night, 0) == 1.0f, "the fire is out"); check(realism::fireFactor(day, 5) == 1.0f, "by day");
}
}  // namespace
int main(int argc, char** argv) {
    g_on = argc > 1 && !std::strcmp(argv[1], "on");
    if (!readTable(table())) { std::printf("FAIL the table of the data file does not read\n"); return 1; }
    check(!isOn(), "no table loaded: the game"); table().loaded = true; check(isOn() == g_on, "the key");
    words(); battles(); opening(); look(); named(); fire();
    std::printf("night_fire %s: %d checks, %d failed\n", g_on ? "on" : "off", g_checks, g_fail);
    return g_fail != 0;
}
