// balance_sim.cpp - who sees and who fires first in a mission, by day and by night: many runs of a small plotting table with the game's own rules
// (own/ships/detection.cpp, weapons/realism.h, fx/night_light.h). No game, no damage, no land: groups of ships steam, look, light up and open fire.
//   balance_sim <scenario> <runs>      the scenario is written by run.py (words, one record a line):
//     clock HOUR CUT WEATHER | end SECONDS | look CLASS FACTOR | share TYPE FACTOR | mark GROUP | watch GROUP METRES
//     group ID SIDE ORDER A B START        ORDER: hold; go x z; near (the nearest enemy group); chase GROUP -; scout SPREAD(deg) HEADING(deg);
//                                steady HEADING(deg) SPEED: nobody commands it, it keeps the course and speed of the scene (a hidden flight's player)
//     scene KEY                  the radar of the day of that mission (own/ships/radar_date.h); without it every radar has its table range
//     unit GROUP CLASS X Z SPEED EYE RADAR SIZE GUN TYPE FORCED NAME      TYPE = realism.h ShipType, 4 = no gun; FORCED = the enemy always knows it (script)
//   out: one line a run: first time (s, -1 = never) and range (m) of: J identifies, A identifies, A on radar, J on radar, J fires, A fires, the marked
//   group identified by J, the marked group on J's radar; the watched group identified by J, within METRES of a J unit;
//   then gun time (ship seconds in the 300 s after the first shot) of J and A, and of J until the watched group is that near
#include "own/ships/detection.h"
#include "own/ships/radar_date.h"
#include "own/mission/day_clock.h"
#include "own/ships/sub_realism.h"
#include "own/fx/night_light.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace ultra {
int IniInt(const char* section, const char*, int fallback) { return std::strcmp(section, "realism") == 0 ? 1 : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char*, ...) {}
}  // namespace ultra
sub_realism::Hunt sub_realism::huntOf(const void*, const void*, int, float, float) { return {}; }

namespace { std::string g_scene; }
std::string day_clock::sceneKey() { return g_scene; }

namespace {
constexpr float kDeg = 3.14159265f / 180.0f, kStep = 2.0f;
struct Unit { int group, cls; float x, z, speed, eye, radar, size, gun; int type; bool forced; float fired = -1e9f, shell = -1e9f; std::string name; };
struct Group { int id, side; std::string order; float a, b, start; float x = 0, z = 0, heading = 0, speed = 0; bool plane = false; };
struct Flight { float x, z, at; int side; };
struct World {
    std::vector<Unit> units;
    std::vector<Group> groups;
    realism::DayClock day{12, 4, 8, 18, 22, 0.3f, 1, 1, 2};
    float end = 3600;
    int mark = -1, watch = -1;
    float watchM = 0;
};
night_light::Settings g_lights;
night_light::Sky g_sky;
float g_now = 0;
bool g_night = false;
}  // namespace
namespace night_light {
bool active() { return true; }
float reconVision(const Pair& p, float nowFactor) {
    if (!(nowFactor < 1.0f)) return 1.0f;
    return visionBonus(g_lights, nowFactor, litAt(g_lights, g_sky, p.tx, p.ty, p.tz, g_now), beamUser(g_sky, reinterpret_cast<uintptr_t>(p.target), g_now));
}
void reconSeen(const Pair&, unsigned, float) {}
}  // namespace night_light

namespace {
struct Mark { float t = -1, m = 0; void set(float now, float metres) { if (t < 0) { t = now; m = metres; } } };
bool isWarship(const Unit& u) { return u.type <= realism::kBattleShip; }

void run(const World& given, unsigned seed) {
    World w = given;
    std::mt19937 rng(seed);
    const auto in = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
    g_sky = {}; g_now = 0; g_night = realism::atNight(w.day);
    std::vector<int> lead(w.groups.size(), -1);
    for (size_t g = 0; g != w.groups.size(); ++g) {
        Group& k = w.groups[g];
        const float dx = in(-300, 300), dz = in(-300, 300);
        k.speed = 1e9f;
        for (size_t i = 0; i != w.units.size(); ++i) if (w.units[i].group == k.id) {
            if (lead[g] < 0) lead[g] = int(i);
            w.units[i].x += dx; w.units[i].z += dz;
            if (w.units[i].speed > 0) k.speed = std::min(k.speed, w.units[i].speed);
        }
        k.speed = (k.speed < 1e8f ? k.speed : 0) * in(0.88f, 1.0f);
        k.start *= in(0.9f, 1.1f);
        k.plane = k.order == "scout";
        if (k.plane) k.heading = (k.b + in(-k.a, k.a)) * kDeg;
        if (k.order == "steady") { k.heading = k.a * kDeg; k.speed = k.b; }
    }
    const auto groupOf = [&](int id) { for (size_t g = 0; g != w.groups.size(); ++g) if (w.groups[g].id == id) return int(g); return -1; };
    std::vector<int> home(w.units.size());
    for (size_t i = 0; i != w.units.size(); ++i) home[i] = groupOf(w.units[i].group);
    std::vector<int> level(w.units.size());
    std::vector<Flight> flights;
    Mark seenBy[2], radarBy[2], fires[2], marked, markedRadar, watched, near;
    float gunTime[2] = {0, 0}, before = 0, firstShot = -1;
    for (float now = 0; now < w.end; now += kStep) {
        g_now = now;
        night_light::sweep(g_lights, g_sky, now);
        for (size_t i = 0; i < flights.size();) {
            if (flights[i].at > now) { ++i; continue; }
            night_light::addFlare(g_lights, g_sky, flights[i].x, flights[i].z, flights[i].side, now);
            flights.erase(flights.begin() + long(i));
        }
        const auto here = [&](size_t i) { return w.groups[size_t(home[i])].start <= now; };
        // steam
        for (size_t g = 0; g != w.groups.size(); ++g) {
            Group& k = w.groups[g];
            if (k.start > now || lead[g] < 0 || k.order == "hold") continue;
            Unit& me = w.units[size_t(lead[g])];
            float tx = me.x, tz = me.z, stop = 0;
            if (k.order == "go") { tx = k.a; tz = k.b; stop = 100; }
            else if (k.order == "scout" || k.order == "steady") { tx = me.x + std::sin(k.heading) * 1e4f; tz = me.z + std::cos(k.heading) * 1e4f; }
            else {
                float best = 1e18f;
                for (size_t i = 0; i != w.units.size(); ++i) {
                    const Group& o = w.groups[size_t(home[i])];
                    if (o.side == k.side || o.plane || !here(i) || (k.order == "chase" && o.id != int(k.a))) continue;
                    const float d = std::hypot(w.units[i].x - me.x, w.units[i].z - me.z);
                    if (d < best) { best = d; tx = w.units[i].x; tz = w.units[i].z;
                        stop = level[i] >= 2 ? me.gun * realism::openFireShare(realism::ShipType(me.type)) * realism::holdShareInLight(realism::sightNow(w.day)) * 0.92f : 0; }
                }
                if (best > 1e17f) continue;
            }
            const float dx = tx - me.x, dz = tz - me.z, d = std::hypot(dx, dz);
            if (d <= std::max(stop, 150.0f)) continue;
            const float way = std::min(d, k.speed * kStep), mx = dx / d * way, mz = dz / d * way;
            for (size_t i = 0; i != w.units.size(); ++i) if (size_t(home[i]) == g) { w.units[i].x += mx; w.units[i].z += mz; }
        }
        // look
        std::vector<int> next(w.units.size(), 0);
        for (size_t o = 0; o != w.units.size(); ++o) {
            Unit& me = w.units[o];
            const Group& mine = w.groups[size_t(home[o])];
            if (!here(o)) continue;
            for (size_t t = 0; t != w.units.size(); ++t) {
                const Unit& it = w.units[t];
                const Group& its = w.groups[size_t(home[t])];
                if (its.side == mine.side || its.plane || !here(t)) continue;
                if (it.forced) next[t] = 2;
                const float dx = it.x - me.x, dz = it.z - me.z, sq = dx * dx + dz * dz;
                const float most = std::max(me.eye * 2.6f, me.radar) * it.size;
                if (sq > most * most) continue;
                detection::Pair p;
                p.observer = &me; p.target = &it; p.observerSide = mine.side; p.targetSide = its.side; p.observerClass = me.cls; p.targetClass = it.cls;
                p.ox = me.x; p.oz = me.z; p.tx = it.x; p.tz = it.z;
                p.signature = it.size * it.size; p.day = w.day; p.factors = p.signature * w.day.sensorCut * w.day.sensorCut;
                p.isShip = true; p.lastMainShot = it.fired; p.now = now; p.targetState = 1;
                p.radarMost = radar_date::mostNow(me.cls, me.name.c_str());
                detection::Entry e[2] = {};
                e[0].dist = me.eye; e[0].distSq = me.eye * me.eye; e[0].raw = realism::kVision;
                e[1].dist = me.radar; e[1].distSq = me.radar * me.radar; e[1].raw = realism::kRadar;
                const detection::Factors f = detection::factorsOf(p);
                const detection::Entries list = detection::entriesNow(p, f, e, me.radar > 0 ? 2 : 1, 0xFF);
                bool eye = false, radar = false;
                for (int i = 0; i != list.count; ++i) if (!(sq / p.factors > list.first[i].distSq)) (list.first[i].raw == realism::kVision ? eye : radar) = true;
                const float metres = std::sqrt(sq);
                if (eye) { next[t] = 2; seenBy[mine.side].set(now, metres); if (mine.side == 1 && its.id == w.mark) marked.set(now, metres);
                    if (mine.side == 1 && its.id == w.watch) watched.set(now, metres); }
                if (radar) { next[t] = std::max(next[t], 1); radarBy[mine.side].set(now, metres); if (mine.side == 1 && its.id == w.mark) markedRadar.set(now, metres); }
                if (mine.side == 1 && its.id == w.watch && metres <= w.watchM) near.set(now, metres);
                if (!g_night || mine.plane) continue;
                // the crew's choice, as fx/night_light.cpp reconSeen
                if (!eye && radar && metres <= g_lights.starShellM && night_light::litAt(g_lights, g_sky, it.x, 0, it.z, now) < 0.3f &&
                    night_light::mayFire(g_lights, true, mine.side, now, me.shell)) {
                    float bx, bz;
                    night_light::burstPlace(g_lights, me.x, me.z, it.x, it.z, &bx, &bz);
                    me.shell = now;
                    flights.push_back({bx, bz, now + 2.0f + metres / 800.0f, mine.side});
                }
                if (eye && metres <= g_lights.beamM && isWarship(me) && mine.side == night_light::kJapan) {
                    const float lamp[3] = {me.x, 20, me.z}, aim[3] = {it.x, 8, it.z};
                    night_light::holdBeam(g_sky, reinterpret_cast<uintptr_t>(&me), mine.side, lamp, aim, now);
                }
            }
        }
        level = next;
        // fire
        for (size_t o = 0; o != w.units.size(); ++o) {
            Unit& me = w.units[o];
            const int side = w.groups[size_t(home[o])].side;
            if (!here(o) || !(me.gun > 0) || !isWarship(me)) continue;
            const float reach = me.gun * realism::openFireShare(realism::ShipType(me.type));
            float best = 1e9f;
            for (size_t t = 0; t != w.units.size(); ++t)
                if (level[t] >= 2 && here(t) && w.groups[size_t(home[t])].side != side) best = std::min(best, std::hypot(w.units[t].x - me.x, w.units[t].z - me.z));
            if (best > reach) continue;
            me.fired = now;
            fires[side].set(now, best);
            if (firstShot < 0) firstShot = now;
            if (now <= firstShot + 300) gunTime[side] += kStep;
            if (side == 1 && near.t < 0) before += kStep;
        }
        if (firstShot >= 0 && now > firstShot + 300 && (w.mark < 0 || marked.t >= 0) && (w.watch < 0 || near.t >= 0)) break;
    }
    const auto put = [](const Mark& m) { std::printf("%.0f %.0f ", m.t, m.m); };
    put(seenBy[1]); put(seenBy[0]); put(radarBy[0]); put(radarBy[1]); put(fires[1]); put(fires[0]); put(marked); put(markedRadar); put(watched); put(near);
    std::printf("%.0f %.0f %.0f\n", gunTime[1], gunTime[0], before);
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    std::ifstream file(argv[1]);
    World w;
    realism::Tables& t = realism::tables();
    for (std::string line; std::getline(file, line);) {
        std::istringstream s(line);
        std::string what;
        s >> what;
        if (what == "clock") s >> w.day.hour >> w.day.sensorCut >> w.day.weather;
        else if (what == "end") s >> w.end;
        else if (what == "look") { int id; float f; s >> id >> f; t.lookout[id] = f; }
        else if (what == "share") { int type; float f; s >> type >> f; t.openFire[type] = f; }
        else if (what == "mark") s >> w.mark;
        else if (what == "scene") s >> g_scene;
        else if (what == "watch") s >> w.watch >> w.watchM;
        else if (what == "group") { Group g{}; s >> g.id >> g.side >> g.order >> g.a >> g.b >> g.start; w.groups.push_back(g); }
        else if (what == "unit") { Unit u{}; u.fired = u.shell = -1e9f; s >> u.group >> u.cls >> u.x >> u.z >> u.speed >> u.eye >> u.radar >> u.size >> u.gun >> u.type >> u.forced; if (!s.fail()) { std::getline(s >> std::ws, u.name); s.clear(); } w.units.push_back(u); }
        else if (!what.empty()) { std::fprintf(stderr, "what is %s\n", what.c_str()); return 2; }
        if (s.fail()) { std::fprintf(stderr, "cannot read: %s\n", line.c_str()); return 2; }
    }
    g_lights.starShells = g_lights.searchlights = true;                       // [night] of the shipped bsp_ultra.ini; its numbers are the defaults
    t.loaded = true;
    radar_date::startFromScene();
    for (int i = 0; i != std::atoi(argv[2]); ++i) run(w, 1000u + unsigned(i));
    return 0;
}
