// day_clock_test.cpp - offline test of own/mission/day_clock.h/.cpp ([realism] scene_hour=1). No game, no install. Run by run.py.
//   day_clock_test <rows>          rows: scenes.tsv with a last column, the light the sea table (sea_presets.tsv, reviewed by hand) names for the scene
//   day_clock_test <rows> off      the key is absent: the clock stays the game's
// The game's memory is there in small: the few objects day_clock.cpp reads, below 4 GB, at the places the exe has them.
#include "own/mission/day_clock.h"
#include "own/weapons/torpedo_sight.h"
#include "own/exe/addresses.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <vector>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#endif

static bool g_keyOn = true;
static std::string g_log;
namespace ultra {
int IniInt(const char* section, const char* key, int missing) {
    if (!std::strcmp(section, "realism") && !std::strcmp(key, "scene_hour")) return g_keyOn ? 1 : missing;
    if (!std::strcmp(section, "realism") && (!std::strcmp(key, "sensor_env") || !std::strcmp(key, "night_lookout") || !std::strcmp(key, "gun_flash"))) return 1;
    return missing;
}
float IniFloat(const char*, const char*, float missing) { return missing; }
void Log(const char* format, ...) { char line[600]; va_list a; va_start(a, format); std::vsnprintf(line, sizeof line, format, a); va_end(a); g_log = line; }
}  // namespace ultra

static int g_fail = 0;
static void check(bool ok, const char* what, const std::string& where) {
    if (ok) return;
    if (++g_fail <= 20) std::printf("  FAIL %s: %s\n", what, where.c_str());
}
static bool same(float a, float b) { return std::fabs(a - b) < 1e-3f; }

// ---- the game's objects
constexpr std::uint32_t kPage = 0x1000, kArena = 0x20000000, kGameAt = kArena, kSceneAt = kArena + 0x4000, kClockAt = kArena + 0x8000, kNameAt = kArena + 0x9000;
static void map(std::uint32_t from, std::uint32_t bytes) {
    void* const want = reinterpret_cast<void*>(static_cast<std::uintptr_t>(from));
#if defined(_WIN32)
    const bool ok = VirtualAlloc(want, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
#else
    const bool ok = mmap(want, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == want;
#endif
    if (!ok) { std::printf("cannot map %08X\n", from); std::exit(2); }
}
template <class T> static T& at(std::uint32_t address) { return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(address)); }
static float& hour() { return at<float>(kClockAt + 0x04); }

struct Row { std::string scene, time; day_clock::SceneLight light; float scriptHour, cut; };
// what Game_LoadMissionScene does up to our call: a new clock at 12:00, then the scene's record
static void load(const Row& r, bool linear) {
    const float fresh[] = {12, 4, 8, 18, 22, 0.3f, 2};
    std::memcpy(&hour(), fresh, sizeof fresh);
    at<float>(kClockAt + 0x34) = 1.0f; at<float>(kClockAt + 0x74) = 1.0f;
    const std::string path = "universe/Scenes/" + r.scene + ".scn";
    std::memcpy(&at<char>(kNameAt), path.c_str(), path.size() + 1);
    at<int>(kSceneAt + 0x90C) = static_cast<int>(path.size()); at<std::uint32_t>(kSceneAt + 0x910) = kNameAt;
    const float fog[] = {r.light.red, r.light.green, r.light.blue};
    for (int i = 0; i < 3; ++i) at<float>(kSceneAt + 0xA10 + 4 * i) = linear ? std::pow(fog[i], 2.2f) : fog[i];
    at<int>(kSceneAt + 0x1044) = r.light.hasSun ? 10 : 0;
    at<std::uint8_t>(game::exe::var::data::sceneOption1) = linear;
    g_log.clear();
}

// every user of the clock must give the same answer; night = 1 at full night, 0 by day, -1 between
static void users(const Row& r, int night) {
    realism::DayClock c;
    check(day_clock::now(c), "there is a clock", r.scene);
    const float eye = realism::sensorRangeFactor(realism::kVision, c);
    torpedo_sight::Light l = torpedo_sight::lightOf(c); l.waveHeight = 100;
    const torpedo_sight::Observer lookout{0, 5, 0, 1, torpedo_sight::kDestroyer};
    const float torpedo = torpedo_sight::sightRange(lookout, torpedo_sight::Drive::kSteam, l) / torpedo_sight::sightRange(lookout, torpedo_sight::Drive::kSteam, {1, 1, 100, false});
    if (night < 0) { check(eye > 0.3f && eye < 1.0f && !realism::atNight(c), "between day and night", r.scene); return; }
    const bool dark = night > 0;
    check(realism::atNight(c) == dark, dark ? "star shells, searchlights: night" : "star shells, searchlights: day", r.scene);
    check(same(eye, dark ? 0.3f : 1.0f), "who sees whom", r.scene);
    check(same(realism::lookoutFactor(43, c), dark ? 1.25f : 1.0f), "night lookouts", r.scene);
    check(same(realism::flashFactor(c, 101, 100), dark ? 2.0f : 1.0f), "gun flash", r.scene);
    check(same(realism::visionRing(1, 42, c), dark ? 0.3f : 1.0f), "map ring", r.scene);
    check(same(realism::holdShareInLight(realism::sightNow(c)), dark ? 0.33f : 1.0f), "the captains' gun range", r.scene);
    check(same(torpedo, dark ? 0.39f : 1.0f), "torpedo lookouts", r.scene);
    check(same(realism::sensorRangeFactor(realism::kRadar, c), 1.0f) && same(realism::sensorRangeFactor(realism::kSonar, c), 1.0f), "radar and sonar", r.scene);
}

int main(int argc, char** argv) {
    g_keyOn = argc < 3;
    std::ifstream file(argc > 1 ? argv[1] : "");
    std::vector<Row> rows;
    for (std::string line; std::getline(file, line);) {
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> w; std::stringstream s(line);
        for (std::string t; std::getline(s, t, '\t');) w.push_back(t);
        const auto number = [](const std::string& t, float none) { return t == "-" ? none : std::stof(t); };
        rows.push_back({w.at(0), w.at(7), {number(w[1], 0), number(w[2], 0), number(w[3], 0), w[4] != "-"}, number(w[5], -1), number(w[6], 1)});
    }
    if (rows.size() < 200) { std::printf("only %zu scenes in %s\n", rows.size(), argc > 1 ? argv[1] : "?"); return 2; }
    map(game::exe::var::theGame & ~(kPage - 1), kPage);
    if ((game::exe::var::data::sceneOption1 & ~(kPage - 1)) != (game::exe::var::theGame & ~(kPage - 1))) map(game::exe::var::data::sceneOption1 & ~(kPage - 1), kPage);
    map(kArena, 0x10000);
    realism::DayClock none;
    check(!day_clock::now(none), "no mission, no clock", "-");
    day_clock::startFromScene();                                            // and no crash
    check(day_clock::missionNumber == 1, "every load is counted", "-");
    at<std::uint32_t>(game::exe::var::theGame) = kGameAt; at<std::uint32_t>(kGameAt + 0x5FC) = kSceneAt; at<std::uint32_t>(kGameAt + 0x21C4) = kClockAt;
    auto& t = realism::tables(); t.lookout[43] = 1.25f; t.loaded = true;

    int nights = 0, scripts = 0; float darkest = 1, brightest = 0;
    for (const Row& r : rows) {
        const auto known = [&] { for (const auto& k : day_clock::kKnownHours) if (k.scene == r.scene) return true; return false; }();
        const bool night = r.time == "night" || known;
        for (const bool linear : {false, true}) {
            load(r, linear);
            day_clock::startFromScene();
            if (!g_keyOn) { check(hour() == 12.0f && g_log.empty(), "key absent: the game's clock", r.scene); continue; }
            if (r.scriptHour < 0) users(r, night ? 1 : 0);                  // a script that sets the hour decides, whatever the picture is (Savo: a dusk sky with a sun at 1:00)
            check(g_log.find(r.scene) != std::string::npos, "the log names the scene", r.scene);
            if (r.scriptHour >= 0) {                                        // the script runs after us and wins
                hour() = r.scriptHour;
                users(r, r.scriptHour <= 4 || r.scriptHour >= 22 ? 1 : r.scriptHour >= 8 && r.scriptHour <= 18 ? 0 : -1);
                scripts += linear;
            }
            else if (r.cut < 1 && night) {                                  // the script's own cut and the night: the stronger one, once
                at<float>(kClockAt + 0x74) = r.cut;
                realism::DayClock c; day_clock::now(c);
                check(same(r.cut * realism::sensorRangeFactor(realism::kVision, c), r.cut < 0.3f ? r.cut : 0.3f), "two cuts on one eye", r.scene);
                check(realism::sensorRangeFactor(realism::kRadar, c) == 1.0f, "radar keeps the script's cut alone", r.scene);
            }
        }
        nights += night;
        const float horizon = day_clock::horizonOf(r.light);
        if (r.light.hasSun || r.scriptHour >= 0) continue;                  // the rule's limit only decides where no script does (Normandy: a dim sky at 7:00)
        if (r.time == "night") brightest = std::max(brightest, horizon); else darkest = std::min(darkest, horizon);
    }
    if (g_keyOn) {
        check(brightest + 0.03f < day_clock::kDarkHorizon && day_clock::kDarkHorizon + 0.03f < darkest, "the limit is clear of every scene", std::to_string(brightest) + " / " + std::to_string(darkest));
        for (const auto& k : day_clock::kKnownHours) { bool there = false; for (const Row& r : rows) there |= r.scene == k.scene; check(there, "a known hour of a scene the game has", std::string(k.scene)); }
        check(day_clock::keyOf("universe/Scenes/Realistic/Missions\\USN\\usn_8_cape.SCN ") == "missions/usn/usn_8_cape", "the key of a path", "usn_8_cape");
    }
    std::printf("day_clock%s: %zu scenes, %d at night, %d with an hour of their script; horizons without a sun: night to %.3f, day from %.3f: %s\n", g_keyOn ? "" : " (key absent)", rows.size(), nights,
                scripts, brightest, darkest, g_fail ? "FAIL" : "all hold");
    return g_fail ? 1 : 0;
}
