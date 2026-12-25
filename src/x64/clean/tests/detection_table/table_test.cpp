// table_test.cpp - who sees whom, end to end (grid.tsv; run.py): the entries of a class go through radar_date, detection::factorsOf / entriesNow and the
// game's own rule (sensor_eval.cpp) as the row "sensor" does it; the map rings, the captain's hold, the torpedo lookouts and the fire by radar are asked for
// the same moment and must tell the same story. The wanted numbers stand in grid.tsv, worked out by hand; no rule is written once more here.
//   table_test <grid.tsv> on|off        exit 0 = all hold        table_test cost        ns for a pair
#include "own/fx/night_light.h"
#include "own/mission/day_clock.h"
#include "own/ships/detection.h"
#include "own/ships/radar_contact.h"
#include "own/ships/radar_date.h"
#include "own/ships/sub_realism.h"
#include "own/weapons/torpedo_sight.h"
#include "bsp_sensor.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {
bool g_on = true;
std::string g_scene;
int g_fail = 0, g_checks = 0;
}  // namespace
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) { return std::strcmp(section, "realism") != 0 || std::strcmp(key, "detection_log") == 0 ? fallback : g_on; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char*, ...) {}
}  // namespace ultra
sub_realism::Hunt sub_realism::huntOf(const void*, const void*, int, float, float) { return {}; }   // no submerged boat in the grid
namespace night_light {                                                     // nor a light
bool active() { return false; }
float reconVision(const Pair&, float) { return 1.0f; }
void reconSeen(const Pair&, unsigned, float) {}
}  // namespace night_light
std::string day_clock::sceneKey() { return g_scene; }

namespace {
struct Ship { int id = 0; std::string name; int side = 0; float eye = 0, radar = 0; };
struct Moment { Ship observer; int target = 0; bool isBoat = false; float size = 1; realism::DayClock day{}; float shot = -1; };
constexpr float kNow = 1000.0f;

BsrEntry entry(float reach, int raw) {
    BsrEntry e{};
    e.dist = reach; e.rangeSq = reach * reach; e.rangeFactor = 1.0f; e.cap = 2.0f; e.kindBit = raw;
    return e;
}
// as sensorshadow.cpp PairOf and Evaluate do it (tests/detection/run.py holds those lines)
bool holds(const Moment& m, float metres, int raw) {
    static int observer, target;
    BsrIn in{};
    in.hasTable = 1; in.tgtKind5 = 1; in.tgtSig = m.size * m.size; in.w74 = m.day.sensorCut; in.w78 = 1.0f; in.mask = 1u << raw; in.scale = 1.0f;
    in.tgtKind8 = m.isBoat; in.tgtFlag922 = 1;                              // on the surface
    in.tx = 500.0f; in.tz = metres; in.ox = 500.0f; in.oz = 0.0f;
    const BsrEntry given[] = {entry(m.observer.eye, realism::kVision), entry(m.observer.radar, realism::kRadar)};
    detection::Pair p;
    p.observer = &observer; p.target = &target; p.observerSide = m.observer.side; p.targetSide = 1 - m.observer.side; p.observerClass = m.observer.id; p.targetClass = m.target;
    p.ox = in.ox; p.oz = in.oz; p.tx = in.tx; p.tz = in.tz;
    p.signature = in.tgtSig; p.factors = in.tgtSig * in.w74 * in.w74;
    p.isShip = !m.isBoat; p.isBoat = m.isBoat; p.targetState = 1;           // the column "on the surface"
    p.day = m.day; p.now = kNow; if (m.shot >= 0) p.lastMainShot = kNow - m.shot;
    p.radarMost = radar_date::mostNow(m.observer.id, m.observer.name.c_str());
    const detection::Entries now = detection::entriesNow(p, detection::factorsOf(p), reinterpret_cast<const detection::Entry*>(given), 2, in.mask);
    float best = 0; unsigned held = 0;
    return bsr_evaluate_ex(&in, reinterpret_cast<const BsrEntry*>(now.first), now.count, nullptr, nullptr, nullptr, &best, &held) != 0;
}
float reach(const Moment& m, int raw) {                                     // the edge, found by asking
    if (!holds(m, 1.0f, raw)) return 0.0f;
    float in = 1.0f, out = 60000.0f;
    while (out - in > 0.01f) (holds(m, (in + out) / 2, raw) ? in : out) = (in + out) / 2;
    return in;
}
void check(const std::string& row, const char* what, float got, const std::string& want) {
    if (want == "-") return;
    const float w = std::stof(want);
    ++g_checks;
    if (std::fabs(got - w) <= 1e-4f * w + 1e-4f) return;
    if (g_fail++ < 40) std::printf("FAIL %s: %s %.3f, by hand %.3f\n", row.c_str(), what, got, w);
}
void row(const std::vector<std::string>& w) {
    Moment m;
    g_scene = w[1];
    m.observer = {std::stoi(w[2]), w[3] == "-" ? "" : w[3], std::stoi(w[4]), std::stof(w[5]), std::stof(w[6])};
    m.target = std::stoi(w[7]); m.isBoat = w[8] == "boat"; m.size = std::stof(w[9]);
    m.day = {std::stof(w[10]), 4, 8, 18, 22, 0.3f, 1.0f, std::stof(w[11]), 2.0f};   // globals.lua; the engine's weather is always 1
    if (w[12] != "-") m.shot = std::stof(w[12]);
    radar_date::startFromScene();                                           // the load of the mission
    const std::string name = w[18] + " (" + w[2] + " -> " + w[7] + ")";
    check(name, "eye m", reach(m, realism::kVision), w[13]);
    check(name, "radar m", reach(m, realism::kRadar), w[14]);
    // the rings of the map (generated_menu/h5a9db0_01.cpp): what this ship reaches against a target of size 1 that did not fire
    Moment plain = m;
    plain.target = 69; plain.isBoat = false; plain.size = 1; plain.shot = -1;
    const auto same = [&](const char* what, float ring, float seen) { char t[40]; std::snprintf(t, sizeof t, "%.4f", double(seen)); check(name, what, ring, t); };
    const detection::Entry surface[] = {{m.observer.radar, m.observer.radar * m.observer.radar, 1, 1, realism::kRadar, 0, 0}};
    same("vision ring", realism::visionRing(m.day.sensorCut * m.observer.eye, m.observer.id, m.day), reach(plain, realism::kVision));
    same("radar ring", m.day.sensorCut * detection::radarRing(m.observer.radar, surface, 1, radar_date::mostNow(m.observer.id, m.observer.name.c_str())), reach(plain, realism::kRadar));
    if (!g_on) return;
    check(name, "hold", realism::holdShareInLight(realism::sightNow(m.day)), w[15]);
    torpedo_sight::Light now = torpedo_sight::lightOf(m.day), clear;
    const torpedo_sight::Observer lookout{0, 5, 0, m.observer.side, torpedo_sight::kDestroyer};
    check(name, "wake", torpedo_sight::sightRange(lookout, torpedo_sight::Drive::kSteam, now) / torpedo_sight::sightRange(lookout, torpedo_sight::Drive::kSteam, clear), w[16]);
    if (w[17] != "-") {
        const radar_contact::Contact echo{true, 1, true};
        check(name, "fires by radar", radar_contact::mayFireAt(echo, radar_date::firesByRadarNow(m.observer.id)), w[17] == "yes" ? "1" : "0");
    }
}
void cost() {                                                               // what our rules add to one question
    Moment m;
    m.observer = {17, "Atlanta-class 01", 0, 9970, 6820}; m.target = 69; m.shot = 5;
    for (const char* const scene : {"missions/cotp-usn/prcpus/usn_15_battle_of_surigao_strait", "missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle"}) for (const bool night : {false, true}) {
        g_scene = scene;                                                    // the second has ships with a set of their own: names are asked
        m.day = {night ? 0.0f : 12.0f, 4, 8, 18, 22, 0.3f, 1.0f, 1.0f, 2.0f};
        radar_date::startFromScene();
        constexpr int kAsks = 4000000;
        int held = 0;
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i != kAsks; ++i) held += holds(m, 1000.0f + float(i & 4095), i & 1);
        const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / kAsks;
        std::printf("cost: %s, %s, rules %s: %.0f ns a pair (%d held)\n", scene, night ? "night" : "day", g_on ? "on" : "off", ns, held);
    }
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    g_on = std::strcmp(argv[2], "on") == 0;
    auto& t = realism::tables();                                            // the rows of zz_realism_y_detection.lua and zz_realism_x_sub_night.lua for the classes of the grid
    t.lookout[69] = 1.25f;
    t.radarSize[30] = t.radarSize[93] = 0.36f;
    t.nightSize[30] = t.nightSize[93] = 0.5f;
    t.loaded = true;
    if (std::strcmp(argv[1], "cost") == 0) { cost(); return 0; }
    std::ifstream file(argv[1]);
    int rows = 0;
    for (std::string line; std::getline(file, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> w;
        std::stringstream s(line);
        for (std::string v; std::getline(s, v, '\t');) w.push_back(v);
        if (w.size() != 19) { std::printf("FAIL a row with %zu columns: %s\n", w.size(), line.c_str()); return 1; }
        if (w[0] == argv[2]) { row(w); ++rows; }
    }
    if (rows < 3) { std::printf("FAIL only %d rows\n", rows); return 1; }
    std::printf("detection_table %s: %d rows, %d checks, %d failed\n", argv[2], rows, g_checks, g_fail);
    return g_fail ? 1 : 0;
}
