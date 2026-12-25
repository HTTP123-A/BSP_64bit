// sinking_test.cpp - offline numbers of [sinking] physics=1 (own/ships/sinking.h): list, trim, fates, damage control of 9 kinds on 9 hulls.
// No game, no install. The hull units are those of LeakCurve (displacement / 10 of the tonnes); mostWater = floodedShare x displacement with
// floodedShare 0.2 / 0.35 / 0.5 (the game's own value is read from ShipGlobals, so the rules must hold over that range).
//   sinking_test [plant]   exit 0 = every check holds; a plant breaks one rule on purpose (here, in the test's wrappers: sinking.h stays clean)
//   S1 list to the flooded side (right water -> list < 0, left -> list > 0, mirror equal), every kind on every hull      plant flip_side
//   S2 monotone: one side filled zone by zone in random order up to share 1.5 never lessens |list| (alive, dead); bow water never lessens |trim|
//                                                                                                                       plant no_monotone
//   S3 a small flood (share < leastShare, or water <= 5 % of the displacement) never capsizes; alive |list| <= 0.95 capsize   plant small_capsize
//   S4 damage control: |list| falls step by step, never past counterStart to the other side, water within the room, crew 0 = nothing,
//      room 0 = pumps only                                                                                              plants same_side, no_room_cap
//   S5 fates: Yamato port torpedoes -> capsize to port (+), Musashi / Fletcher bow -> bow first, stern -> stern first, small -> even
//                                                                                                                       plant fate_wrong_side
//   S6 speedFactor in [0.3, 1], 1 dry, non-increasing as one side fills, at most 1 - lostSpeed share                     plant speed_gain
//   S7 no NaN / inf: dry, negative / NaN / inf entries (= 0), tiny or zero hull, huge water                              plant bad_scale
//   S8 cost: attitudeOf + damageControl per ship-step below 1000 ns (100 ships x 20 steps/s)                             plant slow
//   S9 fix2010: a dead ship of fate even / afloat keeps |list| below its capsize angle while its water keeps rising (to share 3), every kind and
//      hull; capsize / bow / stern still reach their final pose (poseOf, as hydro.cpp uses it)                         plant even_uses_now
//   S10 sinkfix: a capsizing wreck stood by heel2's push (fb 0, as heel.cpp) on a hull whose own buoyancy fades past 50 deg and turns over past
//      90 deg never goes past 90 deg nor spins, settles within 8 deg of the capsize pose, every kind, both sides, three buoyancy curves;
//      standShare is 1 for every command up to kFarRoll; fullRollOf reads the whole turn                            plant no_stand
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/sinking.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

using namespace sinking;
#include "../test_plant.h"
static int g_fail = 0;
static std::string fmt(const char* f, double a = 0, double b = 0, double c = 0, double d = 0, double e = 0, double g = 0) {
    char t[400]; std::snprintf(t, sizeof t, f, a, b, c, d, e, g); return t;
}
static double deg(float rad) { return rad / kDegree; }
static bool finite(float x) { return std::isfinite(x); }
static bool finite(const Attitude& a) {
    return finite(a.list) && finite(a.trim) && finite(a.share) && finite(a.water) && finite(a.gm) && finite(a.listRatio) && finite(a.trimRatio) && finite(a.speedFactor);
}

struct Check {                                                               // one PASS / FAIL line per check
    const char* name; int bad = 0; long n = 0; std::string first;
    explicit Check(const char* n_) : name(n_) {}
    void operator()(bool ok, const std::string& why) { ++n; if (!ok && !bad++) first = why; }
    void report(const std::string& numbers) {
        std::printf("%s %s: %s", bad ? "FAIL" : "PASS", name, numbers.c_str());
        if (bad) std::printf(" -- %d of %ld bad, first: %s", bad, n, first.c_str());
        std::printf("\n");
        if (bad) ++g_fail;
    }
};

struct Ship { const char* name; Kind kind; float tonnes, length, beam; };
static const Ship kShips[] = {
    {"Fletcher", kDD, 2500.0f, 115.0f, 12.0f},  {"Yamato", kBB, 72000.0f, 263.0f, 38.9f}, {"Essex", kCV, 36000.0f, 266.0f, 28.0f},
    {"Baltimore", kCA, 17000.0f, 205.0f, 21.6f}, {"Cleveland", kCL, 14000.0f, 186.0f, 20.2f}, {"Liberty", kAP, 14000.0f, 135.0f, 17.3f},
    {"LST", kLS, 4000.0f, 100.0f, 15.0f},        {"PT", kPT, 50.0f, 24.0f, 6.3f},           {"Gato", kSS, 2400.0f, 95.0f, 8.3f},
};
constexpr int kZones = 6;
static const float kFloodedShares[] = {0.2f, 0.35f, 0.5f};
static const char* kKindNames[kKinds] = {"BB", "CA", "CL", "DD", "CV", "AP", "LS", "PT", "SS"};
static const Settings kDefault{};                                            // what the rules are checked against (never planted)
static Settings g_s;                                                         // what the code is run with (plants change it)

static Hull hullOf(const Ship& ship, Kind kind, float floodedShare) {
    const float d = ship.tonnes / 10.0f;
    return Hull{d, floodedShare * d, ship.length, ship.beam, kind};
}
static Hull hullOf(const Ship& ship, float floodedShare = 0.35f) { return hullOf(ship, ship.kind, floodedShare); }
static const Ship& shipNamed(const char* name) { for (const Ship& s : kShips) if (!std::strcmp(s.name, name)) return s; return kShips[0]; }
static unsigned g_seed = 12345u;
static unsigned rnd() { g_seed = g_seed * 1664525u + 1013904223u; return g_seed >> 8; }
static float unit() { return static_cast<float>(rnd() & 0xFFFFFF) / 16777216.0f; }
static float sum(const float* w) { float s = 0.0f; for (int i = 0; i < kZones; ++i) s += w[i]; return s; }

// ---- the wrappers: the game's calls, with the plants
static void layout(const Hull& h, float* side, float* along) {
    layoutOf(kZones, h.length, side, along);
    if (planted("flip_side")) for (int i = 0; i < kZones; ++i) side[i] = -side[i];   // the zones' sides read the wrong way round
}
static Attitude att(const Hull& h, const float* w, bool alive) {
    float side[kZones], along[kZones];
    layout(h, side, along);
    Settings s = g_s;
    if (planted("no_monotone")) {                                            // the free surface taken off the heeling arm too (it belongs to GM only):
        const float share = sum(w) / h.mostWater;                            // the list then falls while the hull fills from 0.8 to 1 share
        const float f = 1.0f - s.kinds[h.kind].freeSurface * clampTo(share, 0.0f, 1.0f);
        s.listScale *= f * f;
    }
    return attitudeOf(h, w, side, along, kZones, s, alive);
}
static Fate fate(const Attitude& a, Kind kind) {
    if (planted("small_capsize"))                                            // leastShare 0 and ratio threshold 0
        return a.listRatio >= a.trimRatio ? kCapsize : (a.trim < 0.0f ? kBowFirst : kSternFirst);
    return fateOf(a, g_s.kinds[kind]);
}
static Pose pose(Fate f, const Attitude& atDeath, float seconds) {
    Attitude d = atDeath;
    if (planted("fate_wrong_side")) d.list = -d.list;                        // rolls over to the side that is up
    return sinkingPose(f, d, seconds, g_s);
}
static Control control(const Hull& h, float* w, float room, float crew, float seconds) {
    float side[kZones], along[kZones];
    layout(h, side, along);
    Control c = damageControl(h, w, side, along, kZones, planted("no_room_cap") ? 1e30f : room, crew, seconds, g_s);
    if (planted("same_side") && c.into >= 0) {                               // the counter-flood goes into the heavy side's zone
        const int same = c.into < kZones / 2 ? c.into + kZones / 2 : c.into - kZones / 2;
        w[c.into] -= c.added;
        w[same] += c.added;
    }
    return c;
}

// ---- S1 the list goes to the flooded side
static void checkSide() {
    Check ck("S1 list to the flooded side");
    const int patterns[4][3] = {{0, -1, -1}, {1, -1, -1}, {2, -1, -1}, {0, 1, 2}};
    float yamatoRight = 0.0f, yamatoLeft = 0.0f;
    for (int k = 0; k < kKinds; ++k)
        for (const Ship& ship : kShips)
            for (float fs : kFloodedShares)
                for (const auto& p : patterns)
                    for (float share : {0.05f, 0.3f, 0.8f, 1.3f})
                        for (bool alive : {true, false}) {
                            const Hull h = hullOf(ship, static_cast<Kind>(k), fs);
                            float right[kZones] = {}, left[kZones] = {};
                            int n = 0;
                            for (int z : p) if (z >= 0) ++n;
                            for (int z : p) if (z >= 0) { right[3 + z] = share * h.mostWater / n; left[z] = share * h.mostWater / n; }
                            const Attitude r = att(h, right, alive), l = att(h, left, alive);
                            const std::string tag = std::string(ship.name) + " as " + kKindNames[k] + fmt(" fs %.2f share %.2f pattern %.0f alive %.0f", fs, share, p[1] < 0 ? p[0] : 9, alive);
                            ck(r.list < 0.0f, tag + fmt(": right water list %.3f deg (want < 0)", deg(r.list)));
                            ck(l.list > 0.0f, tag + fmt(": left water list %.3f deg (want > 0)", deg(l.list)));
                            ck(std::fabs(l.list + r.list) <= 1e-6f + 1e-4f * std::fabs(r.list), tag + fmt(": not mirrored %.4f / %.4f deg", deg(l.list), deg(r.list)));
                            if (ship.kind == kBB && k == kBB && fs == 0.35f && share == 0.3f && p[1] >= 0 && alive) { yamatoRight = r.list; yamatoLeft = l.list; }
                        }
    ck.report(fmt("%.0f cases (9 kinds x 9 hulls); Yamato share 0.3: right %.2f deg, left %.2f deg", static_cast<double>(ck.n) / 3.0, deg(yamatoRight), deg(yamatoLeft)));
}

// ---- S2 monotone
static void checkMonotone() {
    Check ck("S2 monotone");
    double worst = 0.0;                                                     // largest drop seen (deg)
    for (const Ship& ship : kShips) {
        const Hull h = hullOf(ship);
        for (float sideSign : {-1.0f, 1.0f})
            for (bool alive : {true, false})
                for (int seq = 0; seq < 4; ++seq) {
                    float w[kZones] = {};
                    float prev = 0.0f;
                    for (int step = 0; step < 75; ++step) {                  // 0.02 share a step, to 1.5
                        const int zone = (sideSign < 0.0f ? 0 : 3) + static_cast<int>(rnd() % 3);
                        w[zone] += 0.02f * h.mostWater;
                        const float now = std::fabs(att(h, w, alive).list);
                        if (prev - now > worst) worst = prev - now;
                        ck(now >= prev - 1e-5f, std::string(ship.name) + fmt(" side %+.0f alive %.0f step %.0f share %.2f: |list| %.3f < %.3f deg", sideSign, alive, step,
                                                                              sum(w) / h.mostWater, deg(now), deg(prev)));
                        prev = now;
                    }
                }
        for (bool alive : {true, false}) {                                   // forward water, either side
            float w[kZones] = {};
            float prev = 0.0f;
            for (int step = 0; step < 75; ++step) {
                w[(rnd() & 1) ? 2 : 5] += 0.02f * h.mostWater;
                const float now = std::fabs(att(h, w, alive).trim);
                ck(now >= prev - 1e-6f, std::string(ship.name) + fmt(" bow water step %.0f: |trim| %.3f < %.3f deg", step, deg(now), deg(prev)));
                prev = now;
            }
        }
    }
    ck.report(fmt("%.0f steps, alive and dead, share to 1.5; largest |list| drop %.5f deg", static_cast<double>(ck.n), worst));
}

// ---- S3 a small flood never capsizes
static void checkSmall() {
    Check ck("S3 no capsize from a small flood");
    double most = 0.0;                                                      // largest list ratio of a small flood (dead attitude)
    double aliveMost = 0.0;
    for (int k = 0; k < kKinds; ++k) {
        const KindData& kd = kDefault.kinds[k];
        const float capsize = kd.capsizeDegrees * kDegree;
        for (const Ship& ship : kShips)
            for (float fs : kFloodedShares) {
                const Hull h = hullOf(ship, static_cast<Kind>(k), fs);
                for (int trial = 0; trial < 120; ++trial) {
                    float w[kZones] = {}, weight = 0.0f;
                    for (float& x : w) { x = (rnd() % 3 == 0) ? 0.0f : unit(); weight += x; }
                    if (!(weight > 0.0f)) { w[rnd() % kZones] = 1.0f; weight = 1.0f; }
                    const bool byShare = trial & 1;                          // share < leastShare, or water <= 5 % of the displacement
                    const float total = byShare ? 0.999f * unit() * kd.leastShare * h.mostWater : unit() * 0.05f * h.displacement;
                    for (float& x : w) x *= total / weight;
                    for (bool alive : {true, false}) {
                        const Attitude a = att(h, w, alive);
                        const Fate f = fate(a, static_cast<Kind>(k));
                        if (a.listRatio > most && !alive) most = a.listRatio;
                        const std::string tag = std::string(ship.name) + " as " + kKindNames[k] +
                                                fmt(" fs %.2f water %.3f D share %.3f alive %.0f", fs, total / h.displacement, a.share, alive);
                        ck(f != kCapsize, tag + fmt(": capsize (list %.1f deg, ratio %.2f)", deg(a.list), a.listRatio));
                        if (alive) ck(std::fabs(a.list) < capsize, tag + fmt(": alive list %.1f deg >= capsize", deg(a.list)));
                    }
                }
                for (float share = 0.0f; share <= 3.0f; share += 0.1f) {    // any flood: an alive ship is held below 0.95 capsize
                    float w[kZones] = {0.0f, share * h.mostWater, 0.0f, 0.0f, 0.0f, 0.0f};
                    const Attitude a = att(h, w, true);
                    if (a.listRatio > aliveMost) aliveMost = a.listRatio;
                    ck(std::fabs(a.list) <= 0.95f * capsize * (1.0f + 1e-6f), std::string(ship.name) + " as " + kKindNames[k] +
                                                                                fmt(" share %.1f: alive list %.2f deg > 0.95 x %.0f", share, deg(a.list), kd.capsizeDegrees));
                }
            }
    }
    ck.report(fmt("%.0f floods; small flood largest dead list ratio %.2f (capsize needs 0.5 and leastShare), alive ratio at most %.3f", static_cast<double>(ck.n), most, aliveMost));
}

// ---- S4 damage control
static void checkControl() {
    Check ck("S4 counter-flooding");
    const float start = g_s.counterStartDegrees * kDegree;
    std::string numbers;
    for (const char* name : {"Yamato", "Fletcher", "Essex", "Baltimore", "Liberty"})
        for (float sideSign : {1.0f, -1.0f})
            for (float crew : {1.0f, 0.5f})
                for (int roomCase = 0; roomCase < 3; ++roomCase) {           // 0 large, 1 none, 2 small
                    const Ship& ship = shipNamed(name);
                    const Hull h = hullOf(ship);
                    const int base = sideSign > 0.0f ? 3 : 0;
                    float w[kZones] = {};
                    w[base + 1] = 0.18f * h.mostWater;                       // one torpedo amidships, one aft
                    w[base + 0] = 0.12f * h.mostWater;
                    const float w0 = sum(w);
                    const float cap = w0 + (roomCase == 0 ? 10.0f * h.mostWater : roomCase == 1 ? 0.0f : 0.01f * h.mostWater);
                    const Attitude a0 = att(h, w, true);
                    const std::string tag = std::string(name) + fmt(" side %+.0f crew %.1f room ", sideSign, crew) + (roomCase == 0 ? "large" : roomCase == 1 ? "0" : "small");
                    ck(std::fabs(a0.list) > start, tag + fmt(": start list %.2f deg not above counterStart (test case)", deg(a0.list)));
                    float prev = std::fabs(a0.list), added = 0.0f, pumped = 0.0f;
                    int steps = 0;
                    for (; steps < 2400; ++steps) {                          // 120 s at 0.05 s
                        const float before = sum(w);
                        const Control c = control(h, w, roomCase == 1 ? 0.0f : cap - before, crew, 0.05f);   // room 0: the game allows no more water at all
                        const Attitude a = att(h, w, true);
                        const float now = std::fabs(a.list), after = sum(w);
                        added += c.added; pumped += c.pumped;
                        const std::string at = tag + fmt(" t %.2f s", steps * 0.05);
                        ck(c.added >= 0.0f && c.pumped >= 0.0f, at + fmt(": added %.4f pumped %.4f", c.added, c.pumped));
                        ck(now <= prev + 1e-5f, at + fmt(": |list| rose %.3f -> %.3f deg", deg(prev), deg(now)));
                        ck(!(a.list * a0.list < 0.0f && now > start), at + fmt(": flipped to %.2f deg (start %.2f)", deg(a.list), deg(a0.list)));
                        ck(after <= cap * (1.0f + 1e-6f) + 1e-6f, at + fmt(": water %.4f above the room %.4f", after, cap));
                        if (c.into >= 0) ck((c.into < 3) == (sideSign > 0.0f), at + fmt(": counter-flood into zone %.0f, the heavy side", c.into));
                        if (roomCase == 1) ck(c.added == 0.0f && after <= before, at + fmt(": room 0 but %.4f added", c.added));
                        prev = now;
                    }
                    const float end = std::fabs(att(h, w, true).list);
                    ck(end < std::fabs(a0.list), tag + fmt(": list %.2f -> %.2f deg not reduced", deg(a0.list), deg(end)));
                    if (roomCase == 0) ck(end < start + 1e-4f, tag + fmt(": list %.2f deg still above counterStart after 120 s", deg(end)));
                    if (roomCase == 1) ck(added == 0.0f && pumped > 0.0f, tag + fmt(": room 0: added %.4f pumped %.4f", added, pumped));
                    if (roomCase == 0 && !std::strcmp(name, "Yamato") && sideSign > 0.0f)
                        numbers += fmt("Yamato crew %.1f: %.1f -> %.2f deg, +%.2f / -%.2f water; ", crew, deg(a0.list), deg(end), added, pumped);
                }
    {   // no crew: nothing changes
        const Hull h = hullOf(shipNamed("Yamato"));
        float w[kZones] = {0.0f, 0.0f, 0.0f, 0.1f * h.mostWater, 0.2f * h.mostWater, 0.0f}, keep[kZones];
        std::memcpy(keep, w, sizeof w);
        for (int i = 0; i < 200; ++i) {
            const Control c = control(h, w, 10.0f * h.mostWater, 0.0f, 0.05f);
            ck(c.added == 0.0f && c.pumped == 0.0f && c.into < 0 && c.from < 0, fmt("crew 0: added %.4f pumped %.4f", c.added, c.pumped));
        }
        ck(!std::memcmp(keep, w, sizeof w), "crew 0: the water changed");
    }
    ck.report(numbers + fmt("%.0f checks", static_cast<double>(ck.n)));
}

// ---- S5 fates
static void checkFates() {
    Check ck("S5 fates");
    std::string numbers;
    struct Case { const char* ship; const char* what; float zones[kZones]; float share; Fate want; };
    const Case cases[] = {
        {"Yamato", "port torpedoes", {0.2f, 0.5f, 0.3f, 0.0f, 0.0f, 0.0f}, 0.45f, kCapsize},
        {"Yamato", "starboard torpedoes", {0.0f, 0.0f, 0.0f, 0.2f, 0.5f, 0.3f}, 0.45f, kCapsize},
        {"Yamato", "bow (Musashi)", {0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.5f}, 0.9f, kBowFirst},
        {"Fletcher", "bow both sides", {0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.5f}, 0.8f, kBowFirst},
        {"Fletcher", "stern both sides", {0.5f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f}, 0.8f, kSternFirst},
        {"Baltimore", "bow (Indianapolis)", {0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.5f}, 0.8f, kBowFirst},
        {"Fletcher", "small even flood", {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0.1f, kEven},
        {"Yamato", "small even flood", {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0.1f, kEven},
    };
    const float fs = g_s.fateSeconds, capsizeFinal = kDefault.capsizeFinalDegrees * kDegree, plungeFinal = kDefault.plungeFinalDegrees * kDegree;
    for (const Case& c : cases) {
        const Ship& ship = shipNamed(c.ship);
        const Hull h = hullOf(ship);
        float w[kZones], weight = 0.0f;
        for (int i = 0; i < kZones; ++i) weight += c.zones[i];
        for (int i = 0; i < kZones; ++i) w[i] = c.zones[i] / weight * c.share * h.mostWater;
        const std::string tag = std::string(c.ship) + " " + c.what;
        for (bool alive : {true, false}) {                                   // the attitude at death: the last alive one, or the free one
            const Attitude a = att(h, w, alive);
            const Fate f = fate(a, ship.kind);
            ck(f == c.want, tag + fmt(" alive %.0f: ", alive) + kFateNames[f] + " (want " + kFateNames[c.want] + ")" +
                                fmt(", list %.1f trim %.2f deg, ratios %.2f / %.2f", deg(a.list), deg(a.trim), a.listRatio, a.trimRatio));
            if (alive) numbers += std::string(c.ship) + " " + c.what + ": " + kFateNames[f] + fmt(" (list %.1f, trim %.1f); ", deg(a.list), deg(a.trim));
            if (f != c.want) continue;
            const float goal = c.want == kCapsize ? (w[0] + w[1] + w[2] > w[3] + w[4] + w[5] ? capsizeFinal : -capsizeFinal)
                             : c.want == kBowFirst ? -plungeFinal : c.want == kSternFirst ? plungeFinal : 0.0f;
            if (c.want == kCapsize) ck((goal > 0.0f) == (a.list > 0.0f), tag + fmt(": list %.1f deg at death not to the flooded side", deg(a.list)));
            float prevMove = 0.0f;
            for (float t = 0.0f; t <= 1.5f * fs; t += 0.25f) {
                const Pose p = pose(f, a, t);
                const float value = c.want == kCapsize ? p.list : p.trim, from = c.want == kCapsize ? a.list : a.trim;
                const float other = c.want == kCapsize ? p.trim - a.trim : p.list - a.list;
                const std::string at = tag + fmt(" t %.2f s", t);
                ck(finite(p.list) && finite(p.trim), at + ": pose not a number");
                if (c.want == kEven) { ck(p.list == a.list && p.trim == a.trim, at + fmt(": even pose moved to %.2f / %.2f deg", deg(p.list), deg(p.trim))); continue; }
                const float move = (value - from) * (goal > from ? 1.0f : -1.0f);   // how far towards the goal
                ck(other == 0.0f, at + fmt(": the other angle moved by %.3f deg", deg(other)));
                ck(move >= prevMove - 1e-6f, at + fmt(": went back (%.2f deg)", deg(value)));
                if (t == 0.0f) ck(std::fabs(value - from) < 1e-6f, at + fmt(": starts at %.2f not %.2f deg", deg(value), deg(from)));
                if (t < fs - 0.5f) ck(std::fabs(value - goal) > 1e-4f, at + fmt(": already at %.2f deg before fateSeconds", deg(value)));
                if (t >= fs) ck(std::fabs(value - goal) < 1e-5f, at + fmt(": %.2f deg, want %.2f", deg(value), deg(goal)));
                prevMove = move;
            }
        }
    }
    ck.report(numbers + fmt("fateSeconds %.0f", fs));
}

// ---- S6 speed
static void checkSpeed() {
    Check ck("S6 speed");
    float lowest = 1.0f;
    for (int k = 0; k < kKinds; ++k)
        for (const Ship& ship : kShips) {
            const Hull h = hullOf(ship, static_cast<Kind>(k), 0.35f);
            const float dry[kZones] = {};
            ck(att(h, dry, true).speedFactor == 1.0f, std::string(ship.name) + fmt(": dry speed %.4f", att(h, dry, true).speedFactor));
            for (int pattern = 0; pattern < 2; ++pattern) {                  // one side evenly, or its bow zone only
                float w[kZones] = {}, prev = 1.0f;
                for (float share = 0.02f; share <= 1.5f; share += 0.02f) {
                    if (pattern == 0) w[3] = w[4] = w[5] = share * h.mostWater / 3.0f;
                    else w[5] = share * h.mostWater;
                    const Attitude a = att(h, w, true);
                    const float most = 1.0f - kDefault.kinds[k].lostSpeed * clampTo(share, 0.0f, 1.0f);
                    const std::string tag = std::string(ship.name) + " as " + kKindNames[k] + fmt(" pattern %.0f share %.2f", pattern, share);
                    ck(a.speedFactor >= 0.3f && a.speedFactor <= 1.0f, tag + fmt(": speed %.4f outside [0.3, 1]", a.speedFactor));
                    ck(a.speedFactor <= prev + 1e-6f, tag + fmt(": speed rose %.4f -> %.4f", prev, a.speedFactor));
                    ck(a.speedFactor <= most + 1e-5f, tag + fmt(": speed %.4f above 1 - lostSpeed share = %.4f", a.speedFactor, most));
                    if (a.speedFactor < lowest) lowest = a.speedFactor;
                    prev = a.speedFactor;
                }
            }
        }
    const Hull y = hullOf(shipNamed("Yamato"));
    const float half[kZones] = {0.0f, 0.0f, 0.0f, 0.1f * y.mostWater, 0.2f * y.mostWater, 0.0f};
    ck.report(fmt("%.0f cases; lowest %.2f; Yamato share 0.3 one side %.3f", static_cast<double>(ck.n), lowest, att(y, half, true).speedFactor));
}

// ---- S7 numbers
static void checkNumbers() {
    Check ck("S7 numbers sane");
    const float nan = std::nanf(""), inf = INFINITY;
    for (int k = 0; k < kKinds; ++k) {
        const Hull h = hullOf(kShips[k]);
        const float dry[kZones] = {};
        for (bool alive : {true, false}) {
            const Attitude a = att(h, dry, alive);
            ck(finite(a) && a.list == 0.0f && a.trim == 0.0f && a.speedFactor == 1.0f && fate(a, h.kind) == kEven, std::string(kShips[k].name) + fmt(": dry list %.3f trim %.3f speed %.3f", a.list, a.trim, a.speedFactor));
            const float bad[kZones] = {-5.0f, nan, 0.0f, 0.2f * h.mostWater, -inf, inf}, clean[kZones] = {0.0f, 0.0f, 0.0f, 0.2f * h.mostWater, 0.0f, 0.0f};
            const Attitude b = att(h, bad, alive), c = att(h, clean, alive);
            ck(finite(b) && b.list == c.list && b.trim == c.trim && b.share == c.share && b.speedFactor == c.speedFactor,
               std::string(kShips[k].name) + fmt(": negative / NaN / inf entries: list %.3f vs %.3f deg, trim %.3f vs %.3f", deg(b.list), deg(c.list), deg(b.trim), deg(c.trim)));
            const float flood[kZones] = {0.1f * h.mostWater, 0.0f, 0.3f * h.mostWater, 0.0f, 0.0f, 0.05f * h.mostWater};
            ck(finite(att(h, flood, alive)), std::string(kShips[k].name) + ": a plain flood not a number");
            const float huge[kZones] = {1e30f, 0.0f, 3e29f, 0.0f, 1e30f, 2e30f};
            const Attitude g = att(h, huge, alive);
            ck(finite(g), std::string(kShips[k].name) + fmt(": huge water list %.3f trim %.3f speed %.3f", deg(g.list), deg(g.trim), g.speedFactor));
            for (float size : {0.0f, 1e-6f, -3.0f}) {                        // a hull with no size, beam, length, displacement or room
                const Hull t{size, size, size, size, h.kind}, u{h.displacement, h.mostWater, size, size, h.kind}, v{size, size, h.length, h.beam, h.kind},
                           n{nan, nan, h.length, nan, h.kind};   // NaN displacement, room, beam (a NaN length would make layoutOf's along NaN)
                for (const Hull* x : {&t, &u, &v, &n}) {
                    const Attitude r = att(*x, flood, alive), q = att(*x, dry, alive);
                    ck(finite(r) && finite(q), std::string(kShips[k].name) + fmt(": hull size %g: list %.3f trim %.3f", size, r.list, r.trim));
                    const Pose p = pose(fate(r, h.kind), r, 10.0f);
                    ck(finite(p.list) && finite(p.trim), std::string(kShips[k].name) + fmt(": hull size %g: pose not a number", size));
                }
            }
        }
        float w[kZones] = {nan, -3.0f, 0.0f, 0.3f * h.mostWater, 0.1f * h.mostWater, inf};   // damage control on bad entries
        const Control c = control(h, w, 10.0f * h.mostWater, 1.0f, 0.05f);
        ck(finite(c.added) && finite(c.pumped) && c.added >= 0.0f && c.pumped >= 0.0f && finite(w[3]) && finite(w[4]),
           std::string(kShips[k].name) + fmt(": damage control on bad entries: added %.4f pumped %.4f", c.added, c.pumped));
        for (float x : {nan, -1.0f, 0.0f}) {                                 // no crew time, no seconds
            float z[kZones] = {0.0f, 0.0f, 0.0f, 0.3f * h.mostWater, 0.0f, 0.0f};
            const Control d = control(h, z, 10.0f * h.mostWater, x, 0.05f), e = control(h, z, 10.0f * h.mostWater, 1.0f, x);
            ck(d.added == 0.0f && d.pumped == 0.0f && e.added == 0.0f && e.pumped == 0.0f, std::string(kShips[k].name) + fmt(": crew / seconds %g changed water", x));
        }
    }
    ck.report(fmt("%.0f checks: dry, negative / NaN / inf entries, hulls of size 0 / 1e-6 / -3 / NaN, 1e30 water", static_cast<double>(ck.n)));
}

// ---- S8 cost
static void checkCost() {
    Check ck("S8 cpu cost");
    const Hull h = hullOf(shipNamed("Yamato"));
    float side[kZones], along[kZones];
    layoutOf(kZones, h.length, side, along);
    const int repeat = planted("slow") ? 200 : 1;                            // each step done 200 times: a rule 200 x dearer
    const int steps = 1000000 / repeat;
    float w[kZones];
    volatile float sink = 0.0f;
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < steps; ++i) {
        if (i % 1000 == 0) { w[0] = 0.0f; w[1] = 0.0f; w[2] = 0.0f; w[3] = 0.1f * h.mostWater; w[4] = 0.2f * h.mostWater + static_cast<float>(i & 0xFF); w[5] = 0.0f; }
        for (int r = 0; r < repeat; ++r) {
            const Attitude a = attitudeOf(h, w, side, along, kZones, g_s, (i & 1) != 0);
            const Control c = damageControl(h, w, side, along, kZones, 10.0f * h.mostWater, 1.0f, 0.05f, g_s);
            sink = sink + a.list + a.speedFactor + c.added;
        }
    }
    const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / steps;
    ck(ns < 1000.0, fmt("%.0f ns per ship-step", ns));
    ck.report(fmt("%.0f ns per ship-step (attitudeOf + damageControl, %.0f steps); budget 1000 ns; 100 ships x 20 steps/s = %.3f ms per game second",
                  ns, steps, ns * 2000.0 / 1e6) + (sink == 12345.0f ? " " : ""));
}

// ---- S9 dead pose (fix2010)
static Pose deadPoseW(Fate fate, const Attitude& now, const Attitude& atDeath, float t) {
    if (planted("even_uses_now") && (fate == kEven || fate == kAfloat)) return Pose{now.list, now.trim};   // the B20.10 hydro.cpp rule
    return poseOf(true, fate, now, atDeath, t, g_s);
}
static void s9() {
    Check ck("S9 dead pose");
    float side[kZones], along[kZones], worst = 0.0f;
    int evens = 0;
    for (const Ship& sh : kShips)
        for (float flooded : {0.2f, 0.35f, 0.5f}) {
            const float d = sh.tonnes / 10.0f;
            layoutOf(kZones, sh.length, side, along);
            const Hull h{d, flooded * d, sh.length, sh.beam, sh.kind};
            float w[kZones] = {};
            w[kZones - 1] = 0.01f * d;                                   // a small flood, right side, bow third: even at death
            const Attitude atDeath = attitudeOf(h, w, side, along, kZones, g_s, true);
            const Fate fate = fateOf(atDeath, kDefault.kinds[sh.kind]);
            if (fate != kEven) continue;
            ++evens;
            const float capsize = kDefault.kinds[sh.kind].capsizeDegrees * kDegree;
            for (int step = 1; step <= 60; ++step) {                     // the water rises on (leaks.cpp lifts the cap of the dead) to share 3
                w[kZones - 1] = 0.01f * d + static_cast<float>(step) * 3.0f * flooded * d / 60.0f;
                const Attitude now = attitudeOf(h, w, side, along, kZones, g_s, false);
                const Pose p = deadPoseW(fate, now, atDeath, static_cast<float>(step) * 0.5f);
                worst = std::fmax(worst, std::fabs(p.list) / capsize);
                ck(std::fabs(p.list) < capsize && finite(p.list) && finite(p.trim),
                   fmt("flooded share %.2f step %.0f: dead even list %.1f deg, capsize %.1f", flooded, step, deg(p.list), deg(capsize)) + " " + sh.name);
            }
        }
    Attitude a{}; a.list = 0.1f; a.trim = -0.05f;
    const Pose c = deadPoseW(kCapsize, a, a, 1e6f), bw = deadPoseW(kBowFirst, a, a, 1e6f), al = poseOf(false, kCapsize, a, Attitude{}, 5.0f, g_s);
    ck(std::fabs(std::fabs(c.list) - kDefault.capsizeFinalDegrees * kDegree) < 1e-3f, fmt("capsize ends at %.1f deg", deg(c.list)));
    ck(std::fabs(bw.trim + kDefault.plungeFinalDegrees * kDegree) < 1e-3f, fmt("bow first ends at trim %.1f deg", deg(bw.trim)));
    ck(al.list == a.list && al.trim == a.trim, "alive: the attitude now");
    ck(evens >= 6, fmt("only %.0f hulls with an even fate", evens));
    ck.report(fmt("%.0f even sinkers x 60 steps, worst |list| %.2f of capsize", evens, worst));
}

// ---- S10 the wreck is not pushed past its capsize pose (sinkfix)
static float standW(float roll, float commanded) { return planted("no_stand") ? 1.0f : standShare(roll, commanded); }   // the B20.11 heel2 push
static void s10() {
    Check ck("S10 capsize stands");
    for (float c = -kFarRoll; c <= kFarRoll; c += 0.05f)
        for (float r = -3.1f; r <= 3.1f; r += 0.1f) ck(standW(r, c) == 1.0f, fmt("command %.2f roll %.2f: share %.2f, not 1", c, r, standW(r, c)));
    for (float a = -3.1f; a <= 3.1f; a += 0.01f) ck(std::fabs(fullRollOf(std::sin(a), std::cos(a)) - a) < 1e-4f, fmt("fullRollOf(%.2f) = %.4f", a, fullRollOf(std::sin(a), std::cos(a))));
    float worst = 0.0f, worstEnd = 0.0f; int runs = 0;
    for (int k = 0; k < kKinds; ++k)
        for (float sideSign : {-1.0f, 1.0f})
            for (float vanish : {75.0f, 90.0f, 110.0f}) {                // where the hull's own righting is gone (deg); beyond it the hull rolls on
                const KindData& kd = kDefault.kinds[k];
                Attitude atDeath{}; atDeath.list = sideSign * 0.6f * kd.capsizeDegrees * kDegree;
                const float own = 1.0f, inertia = 1.0f, damping = 2.0f * 0.1f * std::sqrt(own * inertia);   // heel.cpp: zeta_body 0.1, fb 0
                const float slew = 4.0f * kDegree;                       // heel.cpp kFloodSlew
                float roll = atDeath.list, rate = 0.0f, flood = atDeath.list, most = 0.0f, dt = 0.02f;
                const float last = sideSign * kDefault.capsizeFinalDegrees * kDegree;
                for (int i = 0; i < 6000; ++i) {                             // 120 s
                    const float t = static_cast<float>(i) * dt;
                    const float wanted = sinkingPose(kCapsize, atDeath, t, kDefault).list;
                    flood = clampTo(wanted, flood - slew * dt, flood + slew * dt);
                    const float limit = clampTo(std::fabs(flood) + 0.3f, 1.2f, 1.5f);
                    const float commanded = clampTo(flood, -limit, limit);
                    const float x = std::fabs(roll) / kDegree;           // the hull's own righting: sin, fading from 50 deg to 0 at vanish, then -0.3
                    const float f = x <= 50.0f ? 1.0f : x <= vanish ? 1.0f - (x - 50.0f) / (vanish - 50.0f) : -0.3f * std::fmin(1.0f, (x - vanish) / 20.0f);
                    const float own_ = -own * std::sin(roll) * f;
                    const float push = own * std::sin(commanded) * standW(fullRollOf(std::sin(roll), std::cos(roll)), commanded) - damping * rate;
                    rate += (own_ + push) / inertia * dt;
                    roll += rate * dt;
                    most = std::fmax(most, std::fabs(roll));
                }
                ++runs;
                worst = std::fmax(worst, most);
                worstEnd = std::fmax(worstEnd, std::fabs(roll - last));
                ck(most < 0.5f * kPi && std::fabs(roll - last) < 8.0f * kDegree && finite(roll),
                   fmt("kind %.0f side %.0f vanish %.0f: most %.1f deg, after 120 s %.1f deg (pose %.1f)", k, sideSign, vanish, deg(most), deg(roll), deg(last)));
            }
    ck.report(fmt("%.0f wrecks, most roll %.1f deg, worst end off the pose %.1f deg", runs, deg(worst), deg(worstEnd)));
}

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    g_s.isOn = true;
    if (planted("speed_gain")) for (KindData& k : g_s.kinds) k.lostSpeed = -0.4f;   // water would speed a ship up
    if (planted("bad_scale")) g_s.trimScale = std::nanf("");                         // an ini number that is not one
    checkSide();
    checkMonotone();
    checkSmall();
    checkControl();
    checkFates();
    checkSpeed();
    checkNumbers();
    checkCost();
    s9();
    s10();
    std::printf("sinking%s%s: %d checks failed\n", *g_plant ? " plant " : "", g_plant, g_fail);
    return g_fail ? 1 : 0;
}
