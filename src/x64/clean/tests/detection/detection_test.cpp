// detection_test.cpp - who sees whom (own/ships/detection.cpp in front of the game's rule, src/game/units/sensor/src/sensor_eval.cpp), offline.
//   detection_test off <exe_cases.tsv>    every key off: the answers of the original machine code, bit for bit, and the game's own list goes in
//   detection_test on  <exe_cases.tsv>    every key on: pairs that no rule touches still give the machine code's answers; each rule gives its factor
//                                         (checked at the edge of the range it promises); 40,000 random pairs against the rules written once more here
// exit 0 = all hold. run.py builds it, and builds it again with one fault in detection.cpp at a time.
#include "own/ships/detection.h"
#include "own/ships/sub_realism.h"
#include "own/ships/sonar_arc.h"
#include "own/fx/night_light.h"
#include "own/mission/day_clock.h"
#include "bsp_sensor.h"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {
bool g_on = false;
std::vector<std::string> g_log;
sub_realism::Hunt g_hunt;
float g_light = 1.0f, g_lightAsked = -1.0f;
struct Seen { unsigned held = 0; float metres = -1.0f; int calls = 0; } g_seen;
int g_fail = 0, g_checks = 0;
void check(bool ok, const char* what, double got = 0, double want = 0) {
    ++g_checks;
    if (!ok && g_fail++ < 25) std::printf("FAIL %s: %.9g, wanted %.9g\n", what, got, want);
}
}  // namespace

namespace ultra {
int IniInt(const char* section, const char*, int fallback) { return !g_on ? 0 : std::strcmp(section, "realism") == 0 ? 1 : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
void Log(const char* format, ...) {
    char t[600];
    va_list a;
    va_start(a, format);
    std::vsnprintf(t, sizeof t, format, a);
    va_end(a);
    g_log.push_back(t);
}
}  // namespace ultra
sub_realism::Hunt sub_realism::huntOf(const void*, const void*, int state, float metresSq, float signature) {
    Hunt h = g_hunt;
    h.state = state; h.metresSq = metresSq; h.signature = signature;
    return h;
}
namespace night_light {
bool active() { return g_on; }
float reconVision(const Pair&, float nowFactor) { g_lightAsked = nowFactor; return g_light; }
void reconSeen(const Pair&, unsigned passed, float metres) { g_seen = {passed, metres, g_seen.calls + 1}; }
}  // namespace night_light

namespace {
using detection::Entry;
using detection::Pair;
struct Case { BsrIn in{}; int state = 1; float heading = 0.0f; std::vector<BsrEntry> entries; };
struct Answer { int found = 0; float best = 0.0f; unsigned held = 0; bool sameList = false; };

// as the row "sensor" does it (sensorshadow.cpp PairOf, Evaluate); run.py checks that those lines still stand there
float factorsIn(const BsrIn& in) {
    const float env = in.envOn ? in.env : 1.0f, size = in.tgtKind5 ? in.tgtSig : 1.0f;
    float f = env * env * size * (in.w74 * in.w74);
    if (in.tgtKind8 && !in.tgtFlag922) f *= in.w78 * in.w78;
    return f;
}
Answer evaluate(const Case& c, Pair p) {
    Answer a;
    const auto core = [&](const BsrEntry* e, int n) {
        a.found = bsr_plain_exact(&c.in, e, n) ? bsr_evaluate_ex(&c.in, e, n, nullptr, nullptr, nullptr, &a.best, &a.held)
                                               : bsr_evaluate_x87(&c.in, e, n, nullptr, nullptr, nullptr, &a.best, 24, &a.held);
    };
    const int n = static_cast<int>(c.entries.size());
    if (!detection::active()) { core(c.entries.data(), n); a.sameList = true; return a; }
    p.ox = c.in.ox; p.oz = c.in.oz; p.tx = c.in.tx; p.tz = c.in.tz;
    p.signature = c.in.tgtKind5 ? c.in.tgtSig : 1.0f;
    p.factors = factorsIn(c.in);
    p.isBoat = c.in.tgtKind8 != 0;
    p.targetState = c.state;
    p.heading = c.in.obsHeading;
    const detection::Factors f = detection::factorsOf(p);
    const detection::Entries given{reinterpret_cast<const Entry*>(c.entries.data()), n};
    const detection::Entries now = detection::entriesNow(p, f, given.first, n, c.in.mask);
    a.sameList = now.first == given.first && now.count == n;
    core(reinterpret_cast<const BsrEntry*>(now.first), now.count);
    detection::seen(p, f, given, now, a.held);
    return a;
}

realism::DayClock clockAt(float hour, float weather = 1.0f) { return {hour, 4.0f, 8.0f, 18.0f, 22.0f, 0.3f, weather, 1.0f, 2.0f}; }   // globals.lua
Pair dayPair() {
    Pair p;
    static int observer, target;
    p.observer = &observer; p.target = &target;
    p.observerSide = 0; p.targetSide = 1; p.observerClass = 20; p.targetClass = 30;
    p.day = clockAt(12.0f);
    p.now = 1000.0f;
    return p;
}

float bits(const std::string& s) { const auto u = static_cast<std::uint32_t>(std::stoul(s, nullptr, 16)); float f; std::memcpy(&f, &u, 4); return f; }
bool same(float a, float b) { return std::memcmp(&a, &b, 4) == 0; }
void exeCases(const char* path) {
    std::ifstream file(path);
    std::string line;
    int cases = 0, used = 0;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> w;
        std::stringstream s(line);
        for (std::string t; std::getline(s, t, '\t');) w.push_back(t);
        Case c;
        BsrIn& in = c.in;
        in.hasTable = std::stoi(w[0]) != 0; in.tgtKind5 = std::stoi(w[1]) != 0; in.envOn = std::stoi(w[2]) != 0; in.tgtKind8 = std::stoi(w[3]) != 0;
        in.tgtFlag922 = std::stoi(w[4]) != 0; in.mask = static_cast<std::uint32_t>(std::stoul(w[5])); c.state = std::stoi(w[6]);
        float* const to[] = {&in.tgtSig, &in.env, &in.w74, &in.w78, &in.tx, &in.tz, &in.ox, &in.oz, &in.obsHeading, &in.tgtSlot, &in.scale};
        for (int i = 0; i < 11; ++i) *to[i] = bits(w[7 + i]);
        const int found = std::stoi(w[18]);
        const float best = bits(w[19]);
        for (int i = 0; i < std::stoi(w[20]); ++i) {
            std::stringstream e(w[21 + i]);
            std::string v[7];
            for (auto& x : v) e >> x;
            BsrEntry b{};
            b.dist = bits(v[0]); b.rangeSq = bits(v[1]); b.rangeFactor = bits(v[2]); b.cap = bits(v[3]); b.kindBit = std::stoi(v[4]); b.halfArc = bits(v[5]);
            b.hasArc = std::stoi(v[6]) != 0;
            c.entries.push_back(b);
        }
        ++cases;
        if (!in.hasTable) { check(found == 0, "exe: no table", found, 0); continue; }   // the row answers it before our code
        if (g_on && in.tgtKind8) c.state = 1;                               // with the keys on: a boat on the surface
        const Answer a = evaluate(c, dayPair());
        check(a.found == found, "exe case: found", a.found, found);
        check(same(a.best, best), "exe case: level", a.best, best);
        check(a.sameList, "exe case: the game's own list goes in", a.sameList, 1);
        check((a.held != 0) == (found != 0), "exe case: held", a.held, found);
        ++used;
    }
    check(cases == 200, "exe cases read", cases, 200);
    std::printf("%s: %d answers of the original machine code equal, %d without a table\n", g_on ? "on, no rule touches the pair" : "off", used, cases - used);
}

BsrEntry entry(float reach, int raw, float arc = 0.0f) {
    BsrEntry e{};
    e.dist = reach; e.rangeSq = reach * reach; e.rangeFactor = 1.0f; e.cap = 3.0f; e.kindBit = raw; e.halfArc = arc; e.hasArc = arc > 0.0f;
    return e;
}
Case plain(float metres, std::vector<BsrEntry> entries, float size = 1.0f) {
    Case c;
    c.in.hasTable = 1; c.in.tgtKind5 = 1; c.in.tgtSig = size; c.in.w74 = c.in.w78 = 1.0f; c.in.mask = 0xFF; c.in.scale = 1.0f;
    c.in.tx = 3000.0f; c.in.tz = -2000.0f + metres; c.in.ox = 3000.0f; c.in.oz = -2000.0f;   // dead ahead of a watch that heads north
    c.entries = std::move(entries);
    return c;
}
// the pair is held just inside `reach` and lost just outside
void edge(const char* what, const Pair& p, float reach, const BsrEntry& e, float size = 1.0f, int boatState = 0) {
    for (const bool inside : {true, false}) {
        Case c = plain(reach * (inside ? 0.998f : 1.002f), {e}, size);
        if (boatState) { c.in.tgtKind8 = 1; c.state = boatState; }
        const Answer a = evaluate(c, p);
        check(a.found == inside, what, inside ? -reach : reach, a.found);
        check(!a.found || a.held == 1u << e.kindBit, "the sense that holds it", a.held, 1u << e.kindBit);
    }
}
constexpr int kLookout = 54, kSmallOnRadar = 61;                            // classes with a row in the tables here; the second is a boat, half as well seen at night
void rules() {
    using namespace realism;
    const BsrEntry eye = entry(10000, kVision), radar = entry(8000, kRadar), sonar = entry(800, kSonar);
    Pair p = dayPair();
    edge("day", p, 10000, eye); edge("day radar", p, 8000, radar);
    p.day = clockAt(1.0f); edge("night", p, 3000, eye); edge("night radar", p, 8000, radar); edge("night sonar", p, 800, sonar);
    p.day = clockAt(6.0f); edge("dawn", p, 6500, eye);
    p.day = clockAt(21.0f); edge("dusk", p, 4750, eye);
    p.day = clockAt(12.0f, 0.45f); edge("rain", p, 4500, eye); edge("rain radar", p, 8000, radar);
    p.day = clockAt(1.0f, 0.7f); edge("misty night", p, 2100, eye);
    p.day = clockAt(1.0f); edge("night, a big target", p, 3000 * 1.5f, eye, 2.25f);
    // the lookouts of some classes: at full night only
    p.observerClass = kLookout; edge("night lookouts", p, 3750, eye); edge("night lookouts, radar", p, 8000, radar);
    p.day = clockAt(21.0f); edge("lookouts at dusk", p, 4750, eye);
    p.day = clockAt(12.0f); edge("lookouts by day", p, 10000, eye);
    // the flash of the guns
    p = dayPair(); p.isShip = true; p.lastMainShot = p.now - 10.0f; edge("flash by day", p, 10000, eye);
    p.day = clockAt(1.0f); edge("flash at night", p, 6000, eye); edge("flash, radar", p, 8000, radar);
    check(detection::needsFlash(p), "asks for the last shot");
    p.lastMainShot = p.now - 31.0f; edge("flash is over", p, 3000, eye);
    p.lastMainShot = p.now - 10.0f; p.isShip = false; edge("no ship, no flash", p, 3000, eye);
    // a fire on board: as far as the flash, not further with both; and the look without what comes and goes
    p = dayPair(); p.isShip = true; p.lastMainShot = p.now - 31.0f; p.fireSeconds = 5.0f; edge("fire by day", p, 10000, eye); check(!detection::needsFire(p), "does not ask for a fire by day");
    p.day = clockAt(1.0f); check(detection::needsFire(p), "asks for the fire"); edge("fire at night", p, 6000, eye); edge("fire, radar", p, 8000, radar);
    p.lastMainShot = p.now - 1.0f; edge("fire and flash", p, 6000, eye);
    g_light = 2.5f; edge("fire, lit", p, 15000, eye); p.inTheDark = true; edge("in the dark", p, 3000, eye); g_light = 1.0f; p.inTheDark = false;
    p.lastMainShot = p.now - 31.0f; p.fireSeconds = 0.0f; edge("the fire is out", p, 3000, eye);
    {   // the distance alone (sightMetres of the row sensor)
        Entry list[3] = {}; const float reach[] = {100, 900, 300}; for (int i = 0; i < 3; ++i) { list[i].distSq = reach[i] * reach[i]; list[i].raw = i == 1 ? int(realism::kRadar) : int(realism::kVision); }
        p.factors = 0.25f; const float most = detection::reachOf(p, {list, 3}, realism::kVision); check(std::fabs(most - 150.0f) < 0.01f, "the longest entry of this sense, with the factors", most, 150);
    }
    // a boat is small on radar only
    p = dayPair(); p.targetClass = kSmallOnRadar; edge("small on radar", p, 8000 * 0.36f, radar, 0.651f * 0.651f); edge("small by eye", p, 6510, eye, 0.651f * 0.651f);
    // star shells and searchlights
    p = dayPair(); p.day = clockAt(1.0f); g_light = 2.5f; edge("lit at night", p, 7500, eye); edge("lit, radar", p, 8000, radar);
    check(std::fabs(g_lightAsked - 0.3f) < 1e-6f, "the light is asked with the night factor", g_lightAsked, 0.3);
    g_light = 1.0f;
    const int calls = g_seen.calls;
    evaluate(plain(2000, {eye, radar, sonar}), p);
    check(g_seen.calls == calls + 1 && g_seen.held == 3u && std::fabs(g_seen.metres - 2000.0f) < 0.1f, "the crew hears what holds the target", g_seen.held, 3);
}
void boats() {
    using namespace sub_realism;
    Pair p = dayPair();
    const BsrEntry eye = entry(5000, kEyes), radar = entry(3000, kRadio), ring = entry(800, kSound);
    // on the surface: small at night, by eye only; by degrees at dusk; what a light or a shot shows is still as much more
    p.targetClass = kSmallOnRadar;
    edge("surfaced boat by day", p, 5000, eye, 1.0f, kBoatSurfaced);
    p.day = clockAt(1.0f); edge("surfaced boat at night", p, 750, eye, 1.0f, kBoatSurfaced); edge("surfaced boat at night, radar", p, 1080, radar, 1.0f, kBoatSurfaced);
    p.observerClass = kLookout; edge("surfaced boat, night lookouts", p, 937.5f, eye, 1.0f, kBoatSurfaced); p.observerClass = 20;
    g_light = 2.0f; edge("surfaced boat, lit", p, 1500, eye, 1.0f, kBoatSurfaced); check(std::fabs(g_lightAsked - 0.15f) < 1e-6f, "the light is asked with all of the night", g_lightAsked, 0.15); g_light = 1.0f;
    p.day = clockAt(20.0f); edge("surfaced boat at dusk", p, 5000 * 0.65f * 0.75f, eye, 1.0f, kBoatSurfaced);
    p.day = clockAt(12.0f, 0.5f); edge("surfaced boat in rain", p, 2500, eye, 1.0f, kBoatSurfaced);
    p.day = clockAt(1.0f); p.targetClass = 30; edge("a boat without a row", p, 1500, eye, 1.0f, kBoatSurfaced);
    p = dayPair();
    g_hunt = {}; g_hunt.byShip = true; g_hunt.observerSpeed = 5.0f; g_hunt.share = 0.6f;    // noise 0.7 + 0.5 x 0.6 = 1
    edge("boat, listening", p, 800, ring, 1.0f, kScopeDown);
    g_hunt.share = 0.0f; edge("a creeping boat", p, 560, ring, 1.0f, kBoatUnder);
    g_hunt.share = 0.6f; g_hunt.observerSpeed = 12.0f;                      // 23 kn
    check(!evaluate([&] { Case c = plain(300, {ring}); c.in.tgtKind8 = 1; c.state = kBoatUnder; return c; }(), p).found, "a fast ship is deaf");
    edge("a fast ship and a boat on the surface", p, 800, ring, 1.0f, kBoatSurfaced);
    g_hunt.observerSpeed = 5.0f;
    check(!evaluate([&] { Case c = plain(50, {ring}); c.in.tgtKind8 = 1; c.state = kBoatUnder; return c; }(), p).found, "a boat under the keel");
    edge("a periscope", p, 620, eye, 1.0f, kScopeUp);
    edge("a boat's radar entry", p, 3000, radar, 1.0f, kScopeUp);
    p.day = clockAt(1.0f); p.targetClass = kSmallOnRadar; edge("a periscope at night", p, 186, eye, 1.0f, kScopeUp); p.targetClass = 30;
    p.day = clockAt(12.0f); g_hunt.slick = true; edge("a periscope in its oil", p, 930, eye, 1.0f, kScopeUp);
    g_hunt.slick = false;
    // the sweep: a boat 30 deg off the bow is found within one sweep of the arc, then held at any bearing out of the baffles
    static int escort, boat;
    p.observer = &escort; p.target = &boat;
    Case c = plain(600, {entry(800, kSound, 0.785f)});
    c.in.tgtKind8 = 1; c.state = kScopeDown; c.in.obsHeading = 0.5f;        // the entry keeps the arc of the game
    float found = -1.0f;
    for (float t = 0.0f; t < 120.0f && found < 0.0f; t += 0.5f) { p.now = 2000.0f + t; if (evaluate(c, p).found) found = t; }
    check(found >= 0.0f && found <= 2.0f * sonar_arc::sweepSeconds(0.785f), "the sweep finds the boat", found, sonar_arc::sweepSeconds(0.785f));
    c.in.obsHeading = 2.0f; p.now += 0.5f; check(evaluate(c, p).found, "a held boat abeam", 0, 1);
    c.in.obsHeading = 3.1f; c.in.mask = 3; p.now += 0.5f; evaluate(c, p);          // the sonar is not asked: its contact stays as it is
    c.in.obsHeading = 2.0f; c.in.mask = 0xFF; p.now += 0.5f; check(evaluate(c, p).found, "held through a look without sonar", 0, 1);
    c.in.obsHeading = 3.1f; p.now += 0.5f; check(!evaluate(c, p).found, "a boat in the baffles", 1, 0);
    c.in.obsHeading = 2.0f; p.now += 0.5f; check(!evaluate(c, p).found, "lost: out of the arc again", 1, 0);
    c.in.mask = 3; c.in.obsHeading = 0.0f; p.now += 200.0f; check(!evaluate(c, p).found, "sonar is not asked for", 1, 0);
    g_hunt = {};
}
// the rules once more, entry by entry, as they stood in the machine-written body until 24.12.2026
Answer again(const Case& c, const Pair& p, sonar_arc::Contact& contact) {
    Answer a;
    const auto& d = p.day;
    const double h = d.hour, night = 0.3;
    const double light = h >= 8 && h <= 18 ? 1 : h > 4 && h < 8 ? night + (1 - night) * (h - 4) / 4 : h > 18 && h < 22 ? 1 - (1 - night) * (h - 18) / 4 : night;
    const bool dark = h <= 4 || h >= 22;
    const double cut = std::min(1.0, double(c.in.w74));                     // the script's own, in the factors already: the stronger one counts
    double eye = std::min(light * d.weather, cut) / cut * g_light;
    if (dark && p.observerClass == kLookout) eye *= 1.25;
    if (dark && p.isShip && p.now - p.lastMainShot < 30 && p.now >= p.lastMainShot) eye *= 2;
    else if (dark && p.isShip && p.fireSeconds > 0) eye *= 2;
    if (p.targetClass == kSmallOnRadar && c.in.tgtKind8 && c.state == 1) eye *= 1 - 0.5 * (1 - light) / (1 - night);
    const double radar = p.targetClass == kSmallOnRadar && c.in.tgtKind5 ? 0.36 / std::sqrt(double(c.in.tgtSig)) : 1;
    const double dx = double(c.in.tx) - c.in.ox, dz = double(c.in.tz) - c.in.oz, square = dx * dx + dz * dz, way = square / factorsIn(c.in);
    const bool hunted = c.in.tgtKind8 && c.state != 1;
    const float rel = std::remainder(float(std::atan2(dx, dz)) - c.in.obsHeading, 2 * 3.14159265f);
    for (const BsrEntry& e : c.entries) {
        double reachSq = e.rangeSq;
        if (hunted && e.kindBit == 2) {
            if (g_hunt.byShip && (g_hunt.observerSpeed > 18 * 0.514444 || square < 3600)) continue;
            const double noise = 0.7 + 0.5 * g_hunt.share;
            reachSq *= noise * noise;
        }
        if (hunted && e.kindBit == 0) {
            if (c.state == 3) reachSq = std::min(reachSq, 620.0 * 620.0 / (c.in.tgtKind5 ? c.in.tgtSig : 1.0f));
            if (g_hunt.slick) reachSq *= 2.25;
        }
        if (e.kindBit == 0) reachSq *= eye * eye;
        if (e.kindBit == 1) reachSq *= radar * radar;
        if (std::fabs(way / reachSq - 1) < 1e-4) { a.found = -1; return a; }   // too near the edge to compare float with double
        if (way > reachSq || !(c.in.mask & (1u << e.kindBit))) continue;
        bool any = !e.hasArc;
        if (hunted && g_hunt.byShip && e.kindBit == 2) {
            const sonar_arc::Look l{p.now, rel, float(std::sqrt(square)), -p.ty, e.hasArc ? e.halfArc : 0.0f, std::sqrt(e.rangeSq), c.state == 4};
            const float phase = sonar_arc::phaseOf(p.observer, sonar_arc::isScanning(l.tableDist, l.deep) ? sonar_arc::pingSeconds(9144) : sonar_arc::sweepSeconds(std::max(l.arcHalf, sonar_arc::kDeg)));
            const sonar_arc::Heard heard = sonar_arc::hear(contact, l, phase);
            if (heard == sonar_arc::kDeaf) continue;
            any = any || heard == sonar_arc::kHeld;
        }
        if (!any && std::fabs(std::fabs(rel) - e.halfArc) < 1e-4) { a.found = -1; return a; }
        if (!any && std::fabs(rel) > e.halfArc) continue;
        a.found = 1;
        a.held |= 1u << e.kindBit;
        float gain = e.rangeFactor * c.in.scale;
        const float level = c.in.tgtSlot + gain;
        if (level > e.cap) gain -= level - e.cap;
        a.best = std::max(a.best, gain);
    }
    return a;
}
void randomPairs() {
    std::mt19937 rng(1224);
    const auto in = [&](double a, double b) { return static_cast<float>(std::uniform_real_distribution<double>(a, b)(rng)); };
    const auto one = [&](int n) { return static_cast<int>(rng() % unsigned(n)); };
    sonar_arc::Contact contacts[2][2];                                      // few pairs: each is looked at again before its sweep starts anew
    const auto unit = [](int n) { return reinterpret_cast<const void*>(std::uintptr_t(0x10000 + 0x1000 * n)); };   // nobody reads it; the same sweep each run
    int compared = 0, found = 0, hunted = 0, night = 0;
    for (int i = 0; i < 40000; ++i) {
        Case c = plain(0, {});
        const int w = one(2), t = one(2);
        c.in.tgtKind5 = one(8) != 0; c.in.tgtKind8 = one(2); c.state = one(6);
        c.in.tgtFlag922 = c.state == 1; c.in.w78 = in(0.5, 1.5); c.in.w74 = one(2) ? 1.0f : in(0.5, 1.5); c.in.tgtSig = in(0.3, 1.3);
        c.in.envOn = one(4) == 0; c.in.env = in(0.8, 1.4); c.in.mask = one(8) ? 0xFF : unsigned(one(256));
        const float metres = one(2) ? in(0, 1500) : in(0, 12000), way = in(-3.1, 3.1);
        c.in.tx = c.in.ox + metres * std::sin(way); c.in.tz = c.in.oz + metres * std::cos(way);
        c.in.obsHeading = in(-3.1, 3.1); c.in.tgtSlot = in(-1, 4); c.in.scale = in(0.2, 2);
        for (int n = one(6); n > 0; --n) {
            const int raw = one(3);
            c.entries.push_back(entry(raw == 2 ? in(300, 4000) : in(1000, 12000), raw, one(3) == 0 ? in(0.2, 3) : 0.0f));
            c.entries.back().rangeFactor = in(0.1, 5);
        }
        Pair p = dayPair();
        p.observer = unit(w); p.target = unit(8 + t);
        p.observerClass = one(2) ? kLookout : 20; p.targetClass = c.in.tgtKind5 ? (one(3) ? 30 : kSmallOnRadar) : 0;
        p.isShip = c.in.tgtKind5 && one(2); p.day = clockAt(in(0, 24), one(2) ? 1.0f : in(0.3, 1)); p.day.sensorCut = c.in.w74;
        p.now = 5000.0f + 0.25f * float(i); p.lastMainShot = p.now - in(-20, 60); p.ty = in(-100, 0); p.fireSeconds = one(3) ? 0.0f : 4.0f;
        g_light = one(4) ? 1.0f : in(1, 3);
        g_hunt = {}; g_hunt.byShip = one(3) != 0; g_hunt.observerSpeed = in(0, 14); g_hunt.share = in(0, 1); g_hunt.slick = one(4) == 0;
        const sonar_arc::Contact before = contacts[w][t];
        const Answer want = again(c, p, contacts[w][t]), got = evaluate(c, p);
        if (want.found < 0) { contacts[w][t] = before; std::lock_guard g(sonar_arc::contacts().lock); sonar_arc::contacts().of[sonar_arc::pairOf(p.observer, p.target)] = before; continue; }
        ++compared; found += want.found; hunted += c.in.tgtKind8 && c.state != 1; night += p.day.hour <= 4 || p.day.hour >= 22;
        check(got.found == want.found, "random pair: found", got.found, want.found);
        check(got.held == want.held, "random pair: the senses that hold it", got.held, want.held);
        check(std::fabs(got.best - want.best) < 1e-4f, "random pair: level", got.best, want.best);
    }
    g_light = 1.0f; g_hunt = {};
    check(compared > 35000 && found > 8000, "random pairs compared", compared, 35000);
    std::printf("on: %d random pairs as the rules say (%d found, %d submerged boats, %d at night)\n", compared, found, hunted, night);
}
void log() {
    g_log.clear();
    Pair p = dayPair();
    p.now = 20000.0f; p.day = clockAt(1.0f); p.observerClass = 901; p.targetClass = 902;
    const auto lines = [] { return std::count_if(g_log.begin(), g_log.end(), [](const std::string& s) { return s.rfind("detection: t ", 0) == 0; }); };
    const Case c = plain(2500, {entry(10000, 0), entry(6000, 1)});
    for (int i = 0; i < 5; ++i) { evaluate(c, p); p.now += 1.0f; }
    check(lines() == 2, "one line for each sense of a pair", double(lines()), 2);
    check(!g_log.empty() && g_log[0].find("class 901 sees side 1 class 902 by eye at 2500 m; reach 3000 m, day reach 10000 m; hour 1.00") != std::string::npos, "the text of the line");
    if (!g_log.empty()) std::printf("%s\n", g_log[0].c_str());
    p.targetSide = 0; p.targetClass = 903; evaluate(c, p); check(lines() == 2, "a friend is not told", double(lines()), 2);
    p.targetSide = 1; p.targetClass = 902; evaluate(c, p); check(lines() == 2, "the same mission does not tell it again", double(lines()), 2);
    ++day_clock::missionNumber; p.now += 100.0f; evaluate(c, p); check(lines() == 4, "a new mission tells it again, also when it is seen later than in the last one", double(lines()), 4);
    for (int i = 0; i < 900; ++i) { p.targetClass = 1000 + i; p.now += 0.1f; evaluate(c, p); }
    check(lines() == 302, "at most 300 lines a mission", double(lines()), 302);
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    g_on = std::strcmp(argv[1], "on") == 0;
    auto& t = realism::tables();
    t.lookout[kLookout] = 1.25f;
    t.radarSize[kSmallOnRadar] = 0.36f;
    t.nightSize[kSmallOnRadar] = 0.5f;
    t.loaded = true;
    exeCases(argv[2]);
    if (g_on) { rules(); boats(); randomPairs(); log(); }
    else check(!detection::active() && g_log.empty() && g_seen.calls == 0, "off: nothing of ours runs");
    std::printf("detection %s: %d checks, %d failed\n", argv[1], g_checks, g_fail);
    return g_fail != 0;
}
