// helm_turn_test.cpp - offline proof of the helm law's rudder (own/ai/helm_math.h, helm2 24.12) with the inputs logged in train 3
// (helm_t3_turns_fix: HELM T lines of Gearing cls 308, York cls 21, King George V cls 9; class data of zz_realism_ships.lua).
//   1. the game's rudderFor with the realism turnAngle gives exactly the logged weak rudder (0.39 / 0.17 / 0.16): the root cause;
//   2. every kind of ship from the torpedo boat to the battleship, the carrier and the merchant, at two speeds, 45 / 90 / 180 degrees, simulated
//      with the game's yaw law, the helm lever (1.5/s), the real rudder (T = 0.06 sqrt(tonnes), 1 .. 15 s) that turns the ship, the turn rate's
//      own lag (2 rad/s^2): the law points within 5 % + 1 s of the fastest turn such a rudder can make at all (helm_math fastestTurn), overshoots < 5
//      degrees and does not swing. Ratio to the hard turn with a rudder that is over at once: printed; <= 1.20 wherever the physics allows it;
//   3. the law of train 4 (band = yaw / 0.5 per second) with the rudder of the RUDDER_LAG patch as it was (the quick rudder until it has reached
//      the helm, then the real one) fails the same 5 degree gate with the King George V: 10 degrees beyond here, 16.3 in flight (the simulation keeps the speed, the flight does not); game's band creeps;
//   4. the weight of a big turn far from the goal (refreshTurnClearance's ramp for the player's ships).
//   6. meetings: a follower that lies still or backs, all round a leader that turns and runs on; and the contact seen in flight z_fc.
//   5. formations: a leader turns 45 / 90 / 180 degrees either way with a follower at each of eight places round it (Hornet with a Fletcher, King George V with a
//      York, a transport with a transport): the follower with stationHelm + clearHelm never touches the leader; the hull gap itself on known boxes.
// Plants (argv[1]; each must make the test fail): classic (the law gives the game's rudder), quarter (rudder x 0.25, [helm] plant=1),
// wide (the band 30x wider, as the realism turnAngle), old (the law of train 4), blind (the law thinks the rudder is back in a second),
// jump (the quick rudder turns the ship until it has reached the helm, as before 25.12), weight (the far goal weighs the whole turn),
// noclear (the follower does not keep clear, [helm] plant=5), endless (it takes the leader to turn on past its heading), noback (it never backs), coarse (the arc ahead summed in steps of a ship length), spawnland (the water it is set on counts as land), creeps (no backing out of the basin, [helm] plant=6), wrongway (it backs with the rudder of ahead), slow (a look costs 60 times as much), box (the gap forgets the beams and lengths).
#include "../../own/ai/helm_math.h"
#include <chrono>
#include <cstdio>
#include <cstring>

namespace math = game::ai::helm::math;
static const char* g_plant = "";
static int g_fail = 0;
static bool plant(const char* name) { return std::strcmp(g_plant, name) == 0; }
static void expect(bool ok, const char* what, double a = 0, double b = 0) {
    std::printf("%s %s %.3f %.3f\n", ok ? "ok  " : "FAIL", what, a, b);
    if (!ok) ++g_fail;
}
constexpr float kPi = 3.14159265f, kDeg = kPi / 180.0f;
static float wrap(float a) { while (a > kPi) a -= 2 * kPi; while (a < -kPi) a += 2 * kPi; return a; }

struct Logged { const char* name; float maxRot, changeRatio, loggedErrDeg, loggedRudder; };
// zz_realism_ships.lua V(308 / 21 / 9); one logged HELM T of helm_t3_turns_fix (err, classic rudder)
const Logged kLogged[] = {
    {"DD Gearing", 0.134f, 0.0208f, -86.5f, 0.39f}, {"CA York", 0.1078f, 0.01046f, -60.7f, 0.17f}, {"BB King George V", 0.08987f, 0.005753f, -74.1f, 0.14f},
};
struct Class { const char* name; float maxRot, changeRatio, topSpeed, rudderSeconds; };
// MaxRotAngle and the change ratio from zz_realism_ships.lua; the rudder's seconds of the first three as logged (HELM O rt), the others by their tonnes
const Class kClasses[] = {
    {"PT boat", 1.191f, 1.047f, 20.5f, 1.0f},           {"DD Gearing", 0.134f, 0.0208f, 19.24022f, 2.4f},      {"DD Fletcher", 0.1355f, 0.02271f, 18.8f, 2.7f},
    {"CL Cleveland", 0.105f, 0.009914f, 16.7f, 6.6f},   {"CA York", 0.1078f, 0.01046f, 16.590833f, 6.1f},       {"CV Hornet", 0.08447f, 0.005736f, 16.7f, 9.6f},
    {"BB King George V", 0.08987f, 0.005753f, 14.55878f, 12.7f}, {"BB heaviest", 0.08023f, 0.005288f, 14.0f, 15.0f},
    {"AP transport", 0.09205f, 0.006073f, 8.5f, 7.0f},  {"AO tanker", 0.09073f, 0.005168f, 8.5f, 8.9f},
};
// the game's yaw law (ships/turning.cpp yawRateOf, shipglobals TurnMultipliers 0/0.4, 0.5/1.5, 1/2): heading rate of a rudder, rad/s
static float yawRate(const Class& c, float rudder, float v) {
    const float s = v / c.topSpeed;
    const float f = s <= 0.5f ? 0.4f + (1.5f - 0.4f) * s / 0.5f : 1.5f + (2.0f - 1.5f) * std::min(1.0f, (s - 0.5f) / 0.5f);
    return -c.maxRot / f * s * rudder;                                       // rudder below 0: the heading grows
}
static float step(float now, float want, float most) { return now + std::clamp(want - now, -most, most); }

enum Law { kGame, kTrain4, kNew };
enum Physics { kQuickFirst, kRealRudder };
struct Result { float point = -1, lever = -1, real = -1, ideal = 0, best = 0, over = 0; int swings = 0; };
static float train4(float error, float yaw) { return std::clamp(-error / std::clamp(std::fabs(yaw) / 0.5f * 1.25f, 0.10f, 0.25f), -1.0f, 1.0f); }
static Result turn(const Class& c, float speed, float degrees, Law law, Physics physics) {
    const float dt = 1.0f / 30.0f, hard = std::fabs(yawRate(c, 1.0f, speed));
    float x = 0, z = 0, h = 0, lever = 0, quick = 0, real = 0, spin = 0, turned = 0, t = 0;
    const float bearing = degrees >= 179.0f ? kPi : -degrees * kDeg, away = 8000;                   // the harness: to the left, or behind
    const float gx = away * std::sin(bearing), gz = away * std::cos(bearing);
    float side = 0, lastSign = 0;                                            // the law's side memory of a large turn (helm_law.cpp 2)
    Result r;
    for (; t < 600.0f; t += dt) {
        const float error = wrap(std::atan2(gx - x, gz - z) - h), yaw = yawRate(c, -1.0f, speed);
        float u;
        if (law == kGame || plant("classic")) u = math::classicRudder(error, math::turnAngleOf(c.maxRot, c.changeRatio));
        else {
            u = law == kTrain4 || plant("old") ? train4(error, yaw) : math::rudder(error, yaw, real, plant("blind") ? 1.0f : c.rudderSeconds);
            if (plant("wide")) u = std::clamp(-error / (math::kBand * 30.0f), -1.0f, 1.0f);
            if (std::fabs(error) >= 1.2f && side == 0) side = error > 0 ? 1.0f : -1.0f;
            if (std::fabs(error) < 1.2f) side = 0;
            if (side != 0 && (side > 0) != (error > 0)) u = side > 0 ? -1.0f : 1.0f;
            if (plant("quarter")) u *= 0.25f;
        }
        lever = step(lever, u, 1.5f * dt);
        quick = step(quick, lever, 0.5f * dt);                               // hydro.cpp kRudderSpeed
        real = step(real, lever, dt / c.rudderSeconds);
        const bool isQuick = (physics == kQuickFirst || (law == kNew && plant("jump"))) && quick != lever;
        spin = step(spin, yawRate(c, isQuick ? quick : real, speed), 2.0f * dt);      // heading rate follows at 2 rad/s^2 (hydro.cpp kTurnChange)
        h = wrap(h + spin * dt);
        x += speed * std::sin(h) * dt; z += speed * std::cos(h) * dt;
        if (r.lever < 0 && std::fabs(lever) >= 0.95f) r.lever = t;
        if (r.real < 0 && std::fabs(real) >= 0.95f) r.real = t;
        const float err = wrap(std::atan2(gx - x, gz - z) - h);
        if (r.point < 0) {
            turned += std::fabs(spin * dt);
            if (std::fabs(err) < 5 * kDeg) { r.point = t; r.ideal = turned / hard; r.best = math::fastestTurn(turned + 5 * kDeg, hard, c.rudderSeconds, 5 * kDeg); lastSign = err > 0 ? 1.0f : -1.0f; }
        } else {
            const float sign = err > 0 ? 1.0f : -1.0f;
            if (std::fabs(err) > 2 * kDeg && sign != lastSign) { ++r.swings; lastSign = sign; }
            if (r.swings) r.over = std::max(r.over, std::fabs(err) / kDeg);
            if (t > r.point + 40.0f) break;
        }
    }
    if (r.point < 0) { r.ideal = degrees * kDeg / hard; r.best = r.ideal; }
    return r;
}

// the smallest hull gap while the leader makes its turn and the follower keeps its place (own/ai/helm_law.cpp keepStation + keepClear, without the sea)
struct Party { const char* name; Class leader, follower; float leaderSize[2], followerSize[2], spacing; };
static float formationTurn(const Party& p, float degrees, float bearing, float share) {
    const float dt = 0.25f, top = std::min(p.leader.topSpeed, p.follower.topSpeed), cruise = share * top, radius = p.follower.topSpeed / p.follower.maxRot * 2.0f;
    const float px = p.spacing * std::sin(bearing), pz = p.spacing * std::cos(bearing);       // the place: right of and ahead of the leader
    math::Mover a{0, 0, 0, cruise, 0, p.leaderSize[0] / 2, p.leaderSize[1] / 2}, b{px, pz, 0, cruise, 0, p.followerSize[0] / 2, p.followerSize[1] / 2};
    float realA = 0, realB = 0, least = 1e9f, holdUntil = -1;
    math::ClearHelm held{0, 0, false};
    for (float t = 0; t < 300.0f; t += dt) {
        const float turnA = wrap(degrees * kDeg - a.heading), uA = math::rudder(turnA, yawRate(p.leader, -1, a.speed), realA, p.leader.rudderSeconds);
        realA = step(realA, uA, dt / p.leader.rudderSeconds);
        a.yaw = yawRate(p.leader, uA, a.speed);                              // what the follower knows: the rudder that is ordered
        const float sa = std::sin(a.heading), ca = std::cos(a.heading), gx = a.x + ca * px + sa * pz, gz = a.z - sa * px + ca * pz;
        const float along = (gx - b.x) * sa + (gz - b.z) * ca, across = (gx - b.x) * ca - (gz - b.z) * sa;
        const math::StationHelm want = math::stationHelm(along, across, wrap(a.heading - b.heading), a.heading, a.speed, p.follower.topSpeed, radius);
        const float yawHard = yawRate(p.follower, -1, b.speed);
        float u = math::rudder(wrap(want.heading - b.heading), yawHard, realB, p.follower.rudderSeconds), power = want.throttle;
        if (!plant("noclear")) {
            if (t >= holdUntil) {
                if (!plant("endless")) a.turnLeft = math::turnLeftOf(turnA, a.yaw);
                held = math::clearHelm(b, {realB, p.follower.rudderSeconds, yawHard, p.follower.topSpeed, 0.4f}, u, power, &a, 1, !plant("noback"));
                holdUntil = t + (held.isChanged ? 2.0f : 0.5f);
            }
            if (held.isChanged) { u = held.rudder; power = held.throttle; }
        }
        realB = step(realB, u, dt / p.follower.rudderSeconds);
        a.yaw = yawRate(p.leader, realA, a.speed);
        b.yaw = yawRate(p.follower, realB, b.speed);
        a.speed = step(a.speed, cruise * (std::fabs(realA) > 0.5f ? 0.8f : 1.0f), 0.3f * dt);
        b.speed = step(b.speed, power * p.follower.topSpeed, 0.4f * dt);
        for (math::Mover* m : {&a, &b}) { m->heading += m->yaw * dt; m->x += std::sin(m->heading) * m->speed * dt; m->z += std::cos(m->heading) * m->speed * dt; }
        least = std::min(least, math::hullGap(a, b));
    }
    return least;
}
// a follower that wants to lie still or to back, near a leader that turns and then runs on straight: the smallest gap
struct Meeting { float x, z, heading, speed, power, degrees; };              // the follower's place from the leader, its throttle; the leader's turn
struct Fixed { float rudder, power; };                                      // one helm from the start to the end, instead of the law
static float meet(const Party& p, const Meeting& w, const Fixed* fixed = nullptr) {
    const float dt = 0.5f;
    math::Mover a{0, 0, 0, 3.7f, 0, p.leaderSize[0] / 2, p.leaderSize[1] / 2}, b{w.x, w.z, w.heading * kDeg, w.speed, 0, p.followerSize[0] / 2, p.followerSize[1] / 2};
    float realA = w.degrees > 0 ? -1.0f : 1.0f, realB = 0, least = math::hullGap(a, b), holdUntil = -1;
    math::ClearHelm held{0, 0, false};
    for (float t = 0; t < 150.0f; t += dt) {
        const float turnA = wrap(w.degrees * kDeg - a.heading), uA = math::rudder(turnA, yawRate(p.leader, -1, a.speed), realA, p.leader.rudderSeconds);
        realA = step(realA, uA, dt / p.leader.rudderSeconds);
        const float yawHard = yawRate(p.follower, -1, std::max(std::fabs(b.speed), 1.0f));
        float u = fixed ? fixed->rudder : 0, power = fixed ? fixed->power : w.power;
        if (!fixed && !plant("noclear")) {
            if (t >= holdUntil) {
                a.yaw = yawRate(p.leader, uA, a.speed);
                if (!plant("endless")) a.turnLeft = math::turnLeftOf(turnA, a.yaw);
                held = math::clearHelm(b, {realB, p.follower.rudderSeconds, yawHard, p.follower.topSpeed, 0.4f}, u, power, &a, 1, !plant("noback"));
                holdUntil = t + (held.isChanged ? 2.0f : 0.5f);
            }
            if (held.isChanged) { u = held.rudder; power = held.throttle; }
        }
        realB = step(realB, u, dt / p.follower.rudderSeconds);
        a.yaw = yawRate(p.leader, realA, a.speed);
        b.yaw = yawRate(p.follower, realB, std::fabs(b.speed)) * (b.speed < 0 ? -1.0f : 1.0f);
        b.speed = step(b.speed, power * p.follower.topSpeed, 0.4f * dt);
        for (math::Mover* m : {&a, &b}) { m->heading += m->yaw * dt; m->x += std::sin(m->heading) * m->speed * dt; m->z += std::cos(m->heading) * m->speed * dt; }
        least = std::min(least, math::hullGap(a, b));
    }
    return least;
}
static bool canEscape(const Party& p, const Meeting& w) {                    // some helm keeps it off: sailed out, not foretold
    for (const float power : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) for (const float u : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) { const Fixed f{u, power}; if (meet(p, w, &f) > 0.0f) return true; }
    return false;
}
static void meetings(const Party& p) {
    char what[200];
    // the contact of flight z_fc: Hornet at 3.6 m/s from -9 to -44 degrees, the Fletcher lies still 350 m off her port bow
    const float c = std::cos(9 * kDeg), n = std::sin(9 * kDeg), dx = 12915 - 13191, dz = -8357 + 8575;
    const Meeting seen{dx * c + dz * n, dz * c - dx * n, 102, 0, 0, -35};
    const float gap = meet(p, seen);
    std::snprintf(what, sizeof what, "%s: a follower lies still where the leader's turn ends (least gap m)", p.name);
    expect(gap > 0.0f, what, gap, 0);
    for (const float power : {0.0f, -0.5f}) {
        float least = 1e9f; Meeting worst{}; int touched = 0, lost = 0, all = 0;
        for (float bearing = -180; bearing < 180; bearing += 30) for (float distance : {280.0f, 400.0f}) for (float heading = 0; heading < 360; heading += 45) for (float degrees : {-90.0f, -35.0f, 35.0f, 90.0f}) {
            const Meeting w{distance * std::sin(bearing * kDeg), distance * std::cos(bearing * kDeg), heading, power < 0 ? -5.0f : 0.0f, power, degrees};
            const float g = meet(p, w);
            ++all;
            if (g <= 0.0f && !canEscape(p, w)) { ++lost; continue; }
            touched += g <= 0.0f;
            if (g < least) { least = g; worst = w; }
        }
        std::snprintf(what, sizeof what, "%s: a follower that %s is never touched, %d of %d, no helm helps %d (worst at %.0f %.0f heading %.0f, leader turns %.0f; least gap m)", p.name, power < 0 ? "backs" : "lies still", touched, all, lost, worst.x, worst.z, worst.heading, worst.degrees);
        expect(touched == 0 && lost * 100 <= all, what, least, 0);
    }
}
// one look among ten ships close together, every helm tried: milliseconds, the best of five series (a busy machine makes some slower)
static double costOfLook() {
    math::Mover me{0, 0, 0, 8, 0, 57, 6}, others[9];
    for (int i = 0; i < 9; ++i) { const float at = i * kPi * 2 / 9; others[i] = {170 * std::sin(at), 170 * std::cos(at), at + kPi, 6, 0.01f, 57, 6}; }
    double best = 1e9; float all = 0;
    for (int series = 0; series < 5; ++series) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < 40 * (plant("slow") ? 60 : 1); ++i) { me.x = i * 0.1f; all += math::clearHelm(me, {0, 2.5f, 0.045f, 18, 0.4f}, 0.1f, 0.8f, others, 9, true).throttle; }
        best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() / 40);
    }
    return all == 12345.0f ? 1e9 : best;
}
// a plant runs only the part of the test that must see it
static bool runs(const char* part) {
    static const char* const kPartOf[][2] = {{"classic", "law"}, {"quarter", "law"}, {"wide", "law"}, {"old", "law"}, {"blind", "law"}, {"jump", "law"}, {"weight", "law"},
        {"box", "hulls"}, {"endless", "told"}, {"noclear", "meetings"}, {"noback", "meetings"}, {"slow", "cost"}, {"creeps", "basins"}, {"wrongway", "basins"}, {"coarse", "basins"}, {"spawnland", "basins"}};
    for (const auto& row : kPartOf) if (plant(row[0])) return !std::strcmp(row[1], part);
    return true;
}
static void formations() {
    math::Mover a{0, 0, 0, 0, 0, 100, 15}, side{60, 0, 0, 0, 0, 100, 15}, crossing{0, 140, kPi / 2, 0, 0, 100, 15};
    if (plant("box")) a.halfLength = a.halfBeam = side.halfLength = side.halfBeam = crossing.halfLength = crossing.halfBeam = 0;
    if (runs("hulls")) expect(std::fabs(math::hullGap(a, side) - 30) < 0.01f, "hull gap side by side: 60 m apart, 30 m wide", math::hullGap(a, side), 30);
    if (runs("hulls")) expect(std::fabs(math::hullGap(a, crossing) - 25) < 0.01f, "hull gap across the bow", math::hullGap(a, crossing), 25);
    const Party parties[] = {
        {"CV Hornet + DD Fletcher", kClasses[5], kClasses[2], {247, 35}, {115, 12}, 350}, {"BB King George V + CA York", kClasses[6], kClasses[4], {227, 34}, {175, 18}, 350},
        {"AP transport + AP transport", kClasses[8], kClasses[8], {130, 17}, {130, 17}, 300},
    };
    char what[160];
    if (runs("cost")) { const double ms = costOfLook(); expect(ms < 0.3, "cost: one look among ten ships below 0.3 ms", ms, 0.3); }
    if (runs("told")) {   // what is foretold is what happens: a ship that lies still on the straight way behind the leader's turn is run down, one inside the circle is not
        const Party& p = parties[0];
        for (const bool onWay : {true, false}) {
            const Meeting w{onWay ? 251.0f : 250.0f, onWay ? 409.0f : -120.0f, 90, 0, 0, 35};
            const Fixed still{0, 0};
            math::Mover lead{0, 0, 0, 3.7f, yawRate(p.leader, -1, 3.7f), p.leaderSize[0] / 2, p.leaderSize[1] / 2}, me{w.x, w.z, 90 * kDeg, 0, 0, p.followerSize[0] / 2, p.followerSize[1] / 2};
            if (!plant("endless")) lead.turnLeft = math::turnLeftOf(35 * kDeg, lead.yaw);
            const float told = math::leastGap(me, {0, p.follower.rudderSeconds, yawRate(p.follower, -1, 1), p.follower.topSpeed, 0.4f}, 0, 0, lead, 140), sailed = meet(p, w, &still);
            expect((told <= 0.0f) == onWay && (sailed <= 0.0f) == onWay, onWay ? "foretold and sailed: run down after the leader's turn (gap m told, sailed)" : "foretold and sailed: passed by (gap m told, sailed)", told, sailed);
        }
    }
    if (runs("meetings")) for (const Party& p : parties) meetings(p);
    if (runs("turns of formations")) for (const Party& p : parties) for (float share : {0.8f, 0.2f}) for (float degrees : {45.0f, 90.0f, 179.0f, -45.0f, -90.0f, -179.0f}) {
        float least = 1e9f; int worst = 0;
        for (int i = 0; i < 8; ++i) { const float gap = formationTurn(p, degrees, i * kPi / 4, share); if (gap < least) { least = gap; worst = i * 45; } }
        std::snprintf(what, sizeof what, "%s: leader turns %.0f deg at %.1f, no follower touches it (least gap m, place at deg)", p.name, degrees, share);
        expect(least > 0.0f, what, least, worst);
    }
}

static void law() {
    char what[160];
    for (const Logged& c : kLogged) {
        const float ta = math::turnAngleOf(c.maxRot, c.changeRatio);
        std::snprintf(what, sizeof what, "%s: game rudder at %.1f deg = logged (turnAngle %.2f, band %.0f deg)", c.name, c.loggedErrDeg, ta, ta * 1.2f / kDeg);
        expect(std::fabs(math::classicRudder(c.loggedErrDeg * kDeg, ta) - c.loggedRudder) < 0.015f, what, math::classicRudder(c.loggedErrDeg * kDeg, ta), c.loggedRudder);
    }
    for (const Class& c : kClasses) for (float share : {0.6f, 0.95f}) {
        const float v = c.topSpeed * share;
        for (float deg : {45.0f, 90.0f, 180.0f}) {
            const Result fix = turn(c, v, deg, kNew, kRealRudder);
            const float ratio = fix.point > 0 ? fix.point / fix.ideal : 99, least = fix.best / fix.ideal;
            std::snprintf(what, sizeof what, "%s %.1f m/s %.0f deg: as fast as its rudder allows (t %.1f s, best %.1f s; ratio, least possible)", c.name, v, deg, fix.point, fix.best);
            expect(fix.point > 0 && fix.point <= fix.best * 1.05f + 1.0f, what, ratio, least);
            if (least <= 1.10f) { std::snprintf(what, sizeof what, "%s %.1f m/s %.0f deg: within 1.2x the hard turn", c.name, v, deg); expect(ratio <= 1.2f, what, ratio); }
            std::snprintf(what, sizeof what, "%s %.1f m/s %.0f deg: overshoot < 5 deg, no swing", c.name, v, deg);
            expect(fix.over < 5.0f && fix.swings == 0, what, fix.over, fix.swings);
            std::snprintf(what, sizeof what, "%s %.1f m/s %.0f deg: lever over within 1 s, rudder after its seconds", c.name, v, deg);
            expect(fix.lever >= 0 && fix.lever <= 1.0f && (deg < 90.0f || (fix.real >= 0 && fix.real <= c.rudderSeconds + 0.5f)), what, fix.lever, fix.real);
        }
        if (c.changeRatio < 0.03f) {
            const Result base = turn(c, v, 90.0f, kGame, kQuickFirst);
            std::snprintf(what, sizeof what, "%s %.1f m/s 90 deg: the game's band creeps (ratio, ideal s)", c.name, v);
            expect(base.point < 0 || base.point / base.ideal > 1.8f, what, base.point > 0 ? base.point / base.ideal : 99, base.ideal);
        }
    }
    const Result bb = turn(kClasses[6], 14.1f, 90.0f, kTrain4, kQuickFirst);
    expect(bb.over >= 5.0f && bb.swings > 0, "BB King George V 90 deg: train 4 fails the 5 degree gate (16.3 in flight)", bb.over, bb.swings);
    const float far = plant("weight") ? 1.0f : math::turnWeight(8000.0f, 500.0f);
    expect(far == 0.0f && math::turnWeight(400.0f, 500.0f) == 1.0f && std::fabs(math::turnWeight(750.0f, 500.0f) - 0.5f) < 1e-4f,
           "turn weight: 0 beyond two radii, 1 within one", far);
}

// The torpedo boats' basin of BSM03, as measured on its height map: water 150 m from quay to quay, shut in the west, open in the east. The boat (length 42 m
// in the class, hard circle about 20 m at 12 m/s, depth 3 m) is steered by the guard of the game itself (math::freeWay, freestArc, backsOut) to the way out.
struct Basin { float west = -95, south = 1400, north = 1550, mouth = 180;
    float operator()(float x, float z) const { return x < west || (x < mouth && (z < south || z > north)) ? 2.0f : -30.0f; } };
struct Out { float seconds, least; int legs; float circled; };              // least: metres from the hull to the shore; circled: whole circles sailed
static float coarseWay(const math::ArcShip& s, float rudder, float reach, const Basin& ground) {       // until 25.12: one step of 42 m, 107 degrees at once
    const float step = std::clamp(s.length, 20.0f, 60.0f), dt = step / s.speed; float x = s.x, z = s.z, h = s.heading, hull = s.hull;
    for (float way = step; way <= reach; way += step) {
        hull += std::clamp(rudder - hull, -dt / s.rudderSeconds, dt / s.rudderSeconds); h += -hull * s.yawHard * dt; x += std::sin(h) * step; z += std::cos(h) * step;
        if (ground(x + std::sin(h) * s.length, z + std::cos(h) * s.length) > -4.5f) return way;
    }
    return reach;
}
static Out leave(const Basin& ground, float x, float z, float headingDeg, float v) {
    constexpr float kLength = 42, kHalf = 21, kStep = 0.05f, kTop = 20, kRudder = 1.0f, kRadius = 20;
    float heading = headingDeg * kDeg, rudder = 0, look = 0, hold = 0, held = 0, brake = 2, since = -1, pause = -1, turned = 0; Out out{-1, 1e9f, 0, 0};
    const float gx[2] = {87, 356}, gz[2] = {1467, 1500}; int point = 0;
    for (float t = 0; t < 120; t += kStep) {
        if (std::hypot(gx[point] - x, gz[point] - z) < 60) { if (point) { out.seconds = t; break; } ++point; }
        const float error = std::remainder(std::atan2(gx[point] - x, gz[point] - z) - heading, 2 * kPi), yaw = v / kRadius;
        const float wish = std::clamp(-error / 0.3f, -1.0f, 1.0f);
        const auto ship = [&](float at) { const float s = std::max(std::fabs(v), std::max(at, 2.0f)); return math::ArcShip{x, z, heading, rudder, s, s / kRadius, kRudder, kLength, 4, 3}; };
        const auto way = [&](const math::ArcShip& s, float u, float reach) { return plant("coarse") ? coarseWay(s, u, reach, ground) : math::freeWay(s, u, reach, ground); };
        float want = wish, throttle = 1;
        const bool backs = since >= 0;
        if (backs || (v < 1.5f && t >= pause)) {
            const auto s = ship(6); const float needs = kRadius * 1.6f + kLength, reach = needs * math::kBackEnough + kLength;
            const float best = std::max({way(s, 0, reach), way(s, -1, reach), way(s, 1, reach)});
            const bool goes = !plant("creeps") && math::backsOut(backs, best, needs, backs ? t - since : 0, ground(x - std::sin(heading) * kLength, z - std::cos(heading) * kLength) < 0);
            if (goes && !backs) { since = t; ++out.legs; }
            if (!goes) { if (backs) pause = t + 10; since = -1; }
        }
        if (since >= 0) { want = (plant("wrongway") ? -1 : 1) * math::rudderAstern(error, v); throttle = -0.6f; hold = 0; }
        else if (v >= 1.5f) {
            hold -= kStep; look -= kStep;
            if (look <= 0) {
                look = 0.5f;
                const auto s = ship(0); const float mine = way(s, wish, 300);
                if (mine < 300) {
                    math::Arc arc{mine, wish}; float score = mine;
                    if (plant("coarse")) { for (const float u : {-1.0f, 1.0f, -0.5f, 0.5f, 0.0f}) if (const float w = way(s, u, 300), c = w - std::fabs(u - wish) * 30; c > score + 1) { score = c; arc = {w, u}; } }
                    else arc = math::freestArc(s, wish, mine, 300, ground);
                    held = arc.rudder; hold = 3; const float stop = v * v / 6;
                    brake = arc.way < stop * 1.3f + kLength ? -0.6f : arc.way < 300 ? std::clamp(arc.way / 300, 0.35f, 1.0f) : 2.0f;
                } else if (hold <= 0) brake = 2;
            }
            if (hold > 0) { want = held; throttle = std::min(throttle, brake); }
        }
        rudder += std::clamp(want - rudder, -kStep / kRudder, kStep / kRudder);
        v += std::clamp(throttle * kTop - v, -3.0f * kStep, 2.0f * kStep);
        const float turn = -rudder * yaw * kStep; heading += turn; turned += turn;
        x += std::sin(heading) * v * kStep; z += std::cos(heading) * v * kStep;
        for (const float along : {-kHalf, 0.0f, kHalf}) { const float px = x + std::sin(heading) * along, pz = z + std::cos(heading) * along;
            out.least = std::min({out.least, px - ground.west, px < ground.mouth ? std::min(pz - ground.south, ground.north - pz) : 1e9f}); }
        if (out.least < 0) break;
        out.circled = std::max(out.circled, std::fabs(turned) / (2 * kPi));
    }
    return out;
}
static void basins() {
    char what[200];
    const Basin real, narrow{-95, 1400, 1470, 180};
    struct { const char* name; const Basin& basin; float x, z, heading, v; } kStarts[] = {{"113 as in flight", real, 32, 1476, 47, 13.4f}, {"114 as in flight", real, -42, 1430, -108, 0},
        {"bow to the west quay", real, -50, 1475, -90, 0}, {"bow to the north quay", real, 20, 1515, 0, 0}, {"fast at the west quay", real, 10, 1475, -90, 12}, {"bow east", real, -27, 1448, 77, 0},
        {"113 at its pier", real, -27.4f, 1448.2f, 164, 0}, {"114 at its pier", real, 66.3f, 1456.3f, 161, 0},
        {"113 at t 1200", real, -27.4f, 1448.2f, 116, 0}, {"114 at t 1200", real, 66.3f, 1456.3f, 116, 0}, {"narrow, bow to the west", narrow, -52, 1435, -90, 0}, {"narrow, bow aslant", narrow, -40, 1437, -70, 0}};
    for (const auto& s : kStarts) {
        const Out o = leave(s.basin, s.x, s.z, s.heading, s.v);
        std::snprintf(what, sizeof what, "basin, %s: out within 60 s, never ashore, no circling (%d legs astern, %.1f circles; seconds, least m)", s.name, o.legs, o.circled);
        expect(o.seconds > 0 && o.seconds < 60 && o.least > 0 && o.legs <= 2 && o.circled < 1.3f, what, o.seconds, o.least);
    }
    // ESMP10: boats are set on 2.5 m of water with a shoal behind them, deep water ahead; and a shore that rises slowly must still hold a boat
    const auto spawn = [](float, float z) { return z < 0 ? -1.0f : z < 80 ? -2.5f : -30.0f; };
    const auto beach = [](float, float z) { return -6.0f + z * 0.02f; };
    math::ArcShip boat{0, 5, 0, 0, 5, 5.0f / 20, 1, 42, 4, 3, plant("spawnland") ? -1000.0f : -2.5f};
    expect(math::freeWay(boat, 0, 300, spawn) >= 300, "boat set on 2.5 m: its own place is no land, the way to deep water is free", math::freeWay(boat, 0, 300, spawn));
    float z = 0; for (int i = 0; i < 200; ++i) { boat.z = z; boat.under = beach(0, z + 21); const float way = math::freeWay(boat, 0, 300, beach); if (way < 60) break; z += 5; }
    expect(beach(0, z + 21) < -2.0f, "boat before a beach that rises 2 in 100: held over 2 m at least (ground under its bow)", beach(0, z + 21));
    expect(math::landLimit(6, -4) == -5 && math::landLimit(6, -30) == -7.5f, "a cruiser's limit: 7.5 m, never less than 5", math::landLimit(6, -4));
    expect(!math::backsOut(false, 500, 80, 0, true) && !math::backsOut(false, 10, 80, 0, false) && !math::backsOut(true, 10, 80, math::kBackMost + 1, true), "backs out: not with room, not onto something astern, not for ever");
}

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    if (runs("law")) law();
    if (runs("basins")) basins();
    formations();
    std::printf("%s helm_turn%s%s\n", g_fail ? "FAIL" : "PASS", *g_plant ? " plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
