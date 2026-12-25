// radar_date_test.cpp - the surface radar of the day of the battle (own/ships/radar_date.h, mission_dates.h) and what detection.cpp makes of it, offline.
//   radar_date_test off|on <folder of missions.tsv, classes.tsv, scene_names.tsv>        [realism] radar_date = 0 | 1; exit 0 = all hold
//   radar_date_test table <classes.tsv folder>         class, day of the mission rows, metres (for the tables of a report)
// run.py builds it, and builds it again with one fault in the sources at a time.
#include "own/ships/radar_date.h"
#include "own/ships/detection.h"
#include "own/ships/sub_realism.h"
#include "own/fx/night_light.h"
#include "own/mission/day_clock.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {
bool g_on = false;
std::string g_scene, g_log;
int g_fail = 0, g_checks = 0;
void check(bool ok, const std::string& what, double got = 0, double want = 0) {
    ++g_checks;
    if (!ok && g_fail++ < 25) std::printf("FAIL %s: %.9g, wanted %.9g\n", what.c_str(), got, want);
}
}  // namespace
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) { return std::strcmp(section, "realism") != 0 ? fallback : std::strcmp(key, "radar_date") == 0 ? g_on : 0; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char* format, ...) { g_log = format; }
}  // namespace ultra
sub_realism::Hunt sub_realism::huntOf(const void*, const void*, int, float, float) { return {}; }
namespace night_light {
bool active() { return false; }
float reconVision(const Pair&, float) { return 1.0f; }
void reconSeen(const Pair&, unsigned, float) {}
}  // namespace night_light
std::string day_clock::sceneKey() { return g_scene; }

namespace {
using Row = std::vector<std::string>;
std::vector<Row> tsv(const std::string& path) {
    std::ifstream file(path);
    std::vector<Row> out;
    for (std::string line; std::getline(file, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::stringstream s(line);
        Row row;
        for (std::string t; std::getline(s, t, '\t');) row.push_back(t);
        out.push_back(row);
    }
    check(!out.empty(), "rows in " + path);
    return out;
}
float reachOn(const std::map<int, float>& table, int id, int date) { return std::min(table.at(id), radar_date::mostOn(id, date)); }

void tables(const std::string& dir, const std::map<int, float>& table) {
    std::set<std::string_view> scenes;
    for (const auto& row : radar_date::kMissionDates) {
        check(scenes.insert(row.scene).second, "a scene stands twice: " + std::string(row.scene));
        const int y = row.date / 10000, m = row.date / 100 % 100, d = row.date % 100;
        check(row.date == radar_date::kNotDated || (y >= 1939 && y <= 2030 && m >= 1 && m <= 12 && d >= 1 && d <= 31), "a day: " + std::string(row.scene), row.date);
    }
    for (const Row& row : tsv(dir + "missions.tsv")) check(radar_date::dateOf(row[1]) != nullptr, "mission without a date or an explicit kNotDated: " + row[0] + " " + row[1]);
    for (const auto& [id, reach] : table) check(radar_date::rowOf(id) != nullptr, "class with a surface radar and no family", id, reach);
    std::set<int> ids;
    for (const auto& row : radar_date::kClasses) {
        check(table.count(row.id) == 1, "a family for a class without a surface radar", row.id);
        check(ids.insert(row.id).second, "a class stands twice", row.id);
    }
    const radar_date::Step* before = nullptr;
    for (const auto& step : radar_date::kSteps) {
        if (before && before->family == step.family) check(before->from < step.from && before->most < step.most, "the rows of a family stand in order", step.from, before->from);
        else for (const auto& other : radar_date::kSteps) if (&other < &step) check(other.family != step.family, "the rows of a family stand together", step.from);
        before = &step;
    }
    for (int f = 0; f != radar_date::kLater; ++f)
        check(std::any_of(std::begin(radar_date::kSteps), std::end(radar_date::kSteps), [&](const auto& s) { return s.family == f; }), "a family without rows", f);
}

void ranges(const std::map<int, float>& table) {                            // by hand from the history, not from kSteps
    struct Want { int id, date; float metres; const char* what; };
    static const Want kWant[] = {
        {7, 19420317, 4650, "South Dakota, March 1942 (ALT01)"},     {7, 19430911, 8680, "South Dakota, September 1943 (IJN23)"}, {7, 0, 8680, "South Dakota, no date"},
        {18, 19410101, 0, "a US cruiser, January 1941"},             {13, 19420407, 4650, "North Carolina's first SG class, April 1942"},
        {23, 19420515, 3100, "Fletcher, May 1942 (IJN16)"},          {23, 19431102, 7440, "Fletcher, Empress Augusta Bay"},       {11, 19411207, 0, "a US destroyer, Pearl Harbor"},
        {27, 19420407, 0, "PT boat, April 1942 (IJN11)"},            {27, 19441024, 3100, "PT boat, Surigao"},
        {30, 19420604, 0, "Gato, Midway"},                           {30, 19430317, 3720, "Gato, March 1943"},                    {343, 19441129, 13950, "Black Cat, 1944"},
        {69, 19420809, 0, "Takao, Savo Island"},                     {69, 19431102, 3100, "Takao, late 1943"},                    {69, 19441025, 4650, "Takao, Leyte"},
        {21, 19391213, 0, "a British cruiser, River Plate"},         {21, 19410524, 3100, "a British cruiser, May 1941"},         {267, 19420217, 4650, "a British battleship, February 1942"},
        {960, 19430101, 4650, "Vanguard's generation, January 1943"}, {960, 19441025, 6820, "Vanguard's generation, late 1944"},
        {870, 19391213, 4650, "Graf Spee's Seetakt"},                {873, 19410524, 4650, "a German battleship, May 1941"},      {873, 19420301, 6820, "a German battleship, March 1942"},
        {839, 19420217, 0, "an Italian battleship, February 1942"},  {839, 19430911, 4650, "an Italian battleship, 1943"},
        {840, 19500702, 10850, "a cruiser of 1950"},                 {984, 19420604, 12400, "a modern ship, whatever the day"},
    };
    for (const Want& w : kWant) { const float got = reachOn(table, w.id, w.date); check(got == w.metres, w.what, got, w.metres); }
    for (const auto& [id, reach] : table) for (const auto& row : radar_date::kMissionDates) {
        const float got = reachOn(table, id, row.date);
        check(got <= reach && (row.date != radar_date::kNotDated || got == reach), "never more than the class, and the class's own without a date", got, reach);
    }
}

void mission(const std::string& dir, const std::map<int, float>& table) {   // radar_date.cpp: the scene that was read, the named ships
    for (const auto& row : radar_date::kMissionDates) {
        g_scene = row.scene;
        radar_date::startFromScene();
        for (const auto& [id, reach] : table) {
            const float got = radar_date::mostNow(id, nullptr), want = g_on ? radar_date::mostOn(id, row.date) : radar_date::kNoLimit;
            check(got == want, (g_on ? "the radar of this day: " : "key off: ") + g_scene, got, want);
            check(!radar_date::asksName(id) || g_on, "key off: asks for a name");
        }
        check(radar_date::mostNow(20, nullptr) == radar_date::kNoLimit && radar_date::mostNow(-1, nullptr) == radar_date::kNoLimit && radar_date::mostNow(70000, nullptr) == radar_date::kNoLimit, "a class in no list");
        check(g_log.empty() == !g_on, "the log says the day");
    }
    for (const char* scene : {"missions/ijn/alt_coral", "missions/of/nobody"}) { g_scene = scene; radar_date::startFromScene(); }   // the day of the mission before is gone
    check(radar_date::mostNow(7, nullptr) == radar_date::kNoLimit, "a scene that is not in the table keeps the table range");
    size_t rows = 0;
    for (const Row& row : tsv(dir + "scene_names.tsv")) {
        ++rows;
        const std::string what = row[0] + " " + row[1];
        const int id = std::atoi(row[2].c_str());
        const auto* day = radar_date::dateOf(row[0]);
        check(radar_date::hasOwnSet(row[0], row[1]), "a named ship of the snapshot is gone: " + what);
        check(table.count(id) == 1, "the named ship is not in its scene, or its class has no radar: " + what, id);
        if (!table.count(id) || !day) continue;
        check(reachOn(table, id, day->date) < table.at(id), "the row changes nothing: " + what, table.at(id));
        g_scene = row[0];
        radar_date::startFromScene();
        check(radar_date::mostNow(id, row[1].c_str()) == radar_date::kNoLimit, "a named ship has its own set: " + what);
        check(radar_date::asksName(id) == g_on, "the row must ask for the name: " + what);
        if (g_on) check(radar_date::mostNow(id, "Nobody") == radar_date::mostOn(id, day->date), "its sister has not: " + what);
    }
    check(rows == std::size(radar_date::kOwnSets), "every named ship is in the snapshot (dates.py --make)", double(rows), double(std::size(radar_date::kOwnSets)));
}

void detects() {                                                            // detection.cpp: the entries that go into the game's rule
    using detection::Entry;
    const auto entry = [](float dist, int raw) { Entry e{}; e.dist = dist; e.distSq = dist * dist; e.gain = 1; e.mostLevel = 2; e.raw = raw; return e; };
    const Entry list[] = {entry(9000, realism::kVision), entry(8680, realism::kRadar), entry(5000, realism::kSonar)};
    detection::Pair p;
    p.observerClass = 7; p.targetClass = 69; p.targetState = 1; p.tz = 6000;
    const auto now = [&](float most, int state, float radar = 1.0f) {
        p.radarMost = most; p.targetState = state;
        detection::Factors f;
        f.radar = radar;
        return detection::entriesNow(p, f, list, 3, 0xFF);
    };
    check(detection::hasRules() == g_on, "the HUD asks the same rule", detection::hasRules(), g_on);
    check(now(radar_date::kNoLimit, 1).first == list && now(9000, 1).first == list, "no limit, or one beyond the table: the game's own list");
    auto got = now(4650, 1);
    check(got.first != list && got.count == 3 && got.first[1].distSq == 4650.0f * 4650.0f, "radar of 1942", got.count > 1 ? std::sqrt(got.first[1].distSq) : 0, 4650);
    check(got.first[0].distSq == list[0].distSq && got.first[2].distSq == list[2].distSq, "eyes and sonar keep their range");
    check(now(4650, 0).first == list, "air search radar keeps its range");
    got = now(4650, 1, 0.5f);
    check(std::fabs(std::sqrt(got.first[1].distSq) - 2325.0f) < 1, "a small target on top of the day", std::sqrt(got.first[1].distSq), 2325);
    p.tz = 0;
    got = now(0, 1);
    check(got.first != list && got.first[1].distSq < 0, "no radar yet: nothing in range, not even alongside", got.first[1].distSq, -1);
    // the ring on the map: the surface radar's, not the air search radar's
    check(detection::radarRing(8680, list, 3, 4650) == 4650, "ring of 1942", detection::radarRing(8680, list, 3, 4650), 4650);
    check(detection::radarRing(8680, list, 3, 0) == 0, "no ring without a radar", detection::radarRing(8680, list, 3, 0), 0);
    check(detection::radarRing(8680, list, 3, radar_date::kNoLimit) == 8680, "ring as the game's", detection::radarRing(8680, list, 3, radar_date::kNoLimit), 8680);
    check(detection::radarRing(24000, list, 3, 4650) == 24000 && detection::radarRing(24000, nullptr, 0, 0) == 24000, "the ring of the air search radar stays");
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    const std::string mode = argv[1], dir = std::string(argv[2]) + "/";
    g_on = mode != "off";
    std::map<int, float> table;
    for (const Row& row : tsv(dir + "classes.tsv")) table[std::atoi(row[0].c_str())] = float(std::atof(row[2].c_str()));
    if (mode == "table") {
        for (const auto& row : radar_date::kMissionDates) for (const auto& [id, reach] : table) std::printf("%s\t%d\t%.0f\n", std::string(row.scene).c_str(), id, reachOn(table, id, row.date));
        return 0;
    }
    if (g_on) { tables(dir, table); if (!g_fail) ranges(table); }
    if (!g_fail) mission(dir, table);
    detects();
    std::printf("radar_date %s: %d checks, %d failed\n", mode.c_str(), g_checks, g_fail);
    return g_fail ? 1 : 0;
}
