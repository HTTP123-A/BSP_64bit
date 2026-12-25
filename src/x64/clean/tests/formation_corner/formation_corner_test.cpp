// formation_corner_test.cpp - a leader and two followers sail a path with corners: every corner has to be passed in the time that its length, the
// speed and the turning circle allow. Real code: "point reached" (0x7ADD70, ue_l3_a.h, what walksPath of the director calls), the rudder
// (own/ai/helm_math.h) and the corner rule (own/ai/path_corner.h). Models: the hull as in tests/helm_turn (yaw law of ships/turning.cpp, rudder 1 / rudderSeconds,
// lever 1.5/s, turn 2 rad/s^2), the leader's rudder limit and speed as in own/ai/throttle_ceiling.cpp, the cursor's next index as 0x7ADCC0.
#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wunknown-pragmas"
#endif
#include "own/exe/addresses.h"
#include "ue_unit.h"
#include "ue_l3_a.h"
#include "own/ai/helm_math.h"
#include PATH_CORNER_H                                                       // own/ai/path_corner.h, or a planted copy (run.py)
#include <cstdio>
#include <future>
#include <cstring>
#include <vector>

namespace corner = game::ai::corner;
namespace helm = game::ai::helm::math;
namespace {
constexpr float kPi = 3.14159265f, kStep = 0.1f;
struct Point { float x, z; };
float wrap(float a) { while (a > kPi) a -= 2 * kPi; while (a < -kPi) a += 2 * kPi; return a; }
float distance(Point a, Point b) { return std::hypot(a.x - b.x, a.z - b.z); }
float step(float now, float want, float most) { return now + std::clamp(want - now, -most, most); }
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) { std::printf("%s %s %.2f %.2f\n", ok ? "ok  " : "FAIL", what, a, b); failures += !ok; }

// ---- the path cursor of the game, in a made-up memory for the real follow step
enum Mode : ue::u32 { kOnce = 1, kThereAndBack = 2, kRound = 3 };
struct Cursor {
    static constexpr ue::u32 kAt = 0x1000, kList = 0x1040, kTable = 0x1080, kListTable = 0x10C0, kPlace = 0x1100, kLocals = 0x1200;
    enum Slot : ue::u32 { kPointAt = 0x101, kSetIndex = 0x102, kCount = 0x103 };
    std::vector<Point> points;
    ue::u8 memory[0x400] = {};
    ue::UeHarnessCtx context = {};
    ue::HarnessEnv env{&context};
    Cursor(std::vector<Point> path, Mode mode) : points(std::move(path)) {
        context.reg[0] = {kAt, sizeof memory, memory}; context.nreg = 1;
        context.local_base = context.local_next = kLocals; context.local_size = 0x100;
        context.user = this; context.hook = &answer;
        env.w32(kAt, kTable); env.w32(kAt + 4, kList); env.w32(kAt + 0xC, mode); env.w8(kAt + 0x10, 1);
        env.w32(kTable + 4, kPointAt); env.w32(kTable + 8, kSetIndex); env.w32(kList, kListTable); env.w32(kListTable + 0xC, kCount);
    }
    Cursor(const Cursor&) = delete;
    int count() const { return static_cast<int>(points.size()); }
    int index() { return static_cast<int>(env.r32(kAt + 8)); }
    void set(int i) { env.w32(kAt + 8, static_cast<ue::u32>(i)); }
    Point now() { return points[static_cast<size_t>(index())]; }
    int next() {                                                             // 0x7ADCC0
        const int i = index(), last = count() - 1;
        const ue::u32 mode = env.r32(kAt + 0xC);
        const bool onward = env.r8(kAt + 0x10) != 0;
        if (mode == kRound) return onward ? (i == last ? 0 : i + 1) : (i == 0 ? last : i - 1);
        if (mode == kThereAndBack) {
            if (i == 0) { env.w8(kAt + 0x10, 1); return 1; }
            if (i == last) { env.w8(kAt + 0x10, 0); return i - 1; }
        } else if (mode != kOnce) return i;
        return onward ? i + 1 : i - 1;
    }
    bool isLast() { return env.r32(kAt + 0xC) == kOnce && index() == count() - 1; }
    static ue::u32 answer(void* user, ue::u32 target, ue::u32, const ue::u32* a, int, int, double* number) {
        Cursor& c = *static_cast<Cursor*>(user);
        if (target == kPointAt) {
            const Point p = c.points[static_cast<size_t>(static_cast<int>(a[1]) < 0 ? c.index() : static_cast<int>(a[1]))];
            c.env.wf(a[0], p.x); c.env.wf(a[0] + 4, 0); c.env.wf(a[0] + 8, p.z);
            return a[0];
        }
        if (target == kSetIndex) { c.set(static_cast<int>(a[0])); return 0; }
        if (target == kCount) return static_cast<ue::u32>(c.count());
        if (target == ::game::exe::fn::scene::EntityCommand_PathCursorNextIndex) return static_cast<ue::u32>(c.next());
        if (target == ::game::exe::fn::math::turnBetween) { *number = wrap(ue::fbits(a[0]) - ue::fbits(a[1])); return 0; }
        std::printf("FAIL unknown call %X\n", target); ++failures; return 0;
    }
    bool follow(Point ship, float heading, float reach) {                    // walksPath: true = the path has ended
        env.wf(kPlace, ship.x); env.wf(kPlace + 4, ship.z);
        const bool closed = env.r32(kAt + 0xC) == kRound;
        const bool ended = ue::path_cursor_follow_step_7add70<float>(env, kAt, kPlace, ue::bitsf(reach), closed, ue::bitsf(heading), ue::bitsf(0.5f), 0) != 0;
        if (context.fault) { std::printf("FAIL memory fault %X\n", context.fault_addr); ++failures; context.fault = 0; }
        return ended;
    }
};

// ---- ships
struct Class { const char* name; float length, topSpeed, maxRot, changeRatio, rudderSeconds; };   // rudderSeconds: midships to hard over, ships/yaw_law.h (0.06 x sqrt(tonnes), 1 .. 15)
const Class kClasses[] = {                                                   // vehicleclasses.lua; the realism rows: zz_realism_ships.lua, 22.12
    {"BB Tennessee", 190.27f, 10.8033f, 0.07897f, 0.00449f, 10.9f}, {"CA York", 175, 16.591f, 0.1078f, 0.01046f, 5.4f}, {"DD Fletcher", 110, 18.777f, 0.1355f, 0.02271f, 2.8f}, {"CV Essex", 250, 16.822f, 0.08307f, 0.005641f, 9.9f},
    {"BB Tennessee stock", 190.27f, 10.8033f, 0.05236f, 0.174533f, 10.9f}, {"CA York stock", 175, 16.591f, 0.10472f, 0.523599f, 5.4f}, {"DD Fletcher stock", 110, 18.777f, 0.139626f, 0.698132f, 2.8f},
    {"DD 277", 118, 18.36567f, 0.1124f, 0.01446f, 2.8f}, {"boat 1959", 19, 25.722f, 0.698132f, 2.094395f, 1.0f}, {"cargo 989", 8.5f, 5.1444f, 0.174533f, 2.094395f, 1.0f},    // turn wider than their reach, also alone
};
float classRadius(const Class& c) { return c.topSpeed / c.maxRot * 2.0f; }   // 0x82E850
float yawRate(const Class& c, float rudder, float speed) {                   // ships/turning.cpp yawRateOf; rudder below 0: the heading grows
    const float share = speed / c.topSpeed, factor = share <= 0.5f ? 0.4f + 2.2f * share : 1.5f + std::min(1.0f, share * 2.0f - 1.0f) * 0.5f;
    return -c.maxRot / factor * share * rudder;
}
struct Hull {
    const Class* type;
    Point at{0, 0};
    float heading = 0, speed = 0, lever = 0, rudder = 0, turn = 0;
    void sail(Point goal, float limit, bool classic) {
        const float error = wrap(std::atan2(goal.x - at.x, goal.z - at.z) - heading);
        const float want = classic ? helm::classicRudder(error, helm::turnAngleOf(type->maxRot, type->changeRatio)) : helm::rudder(error, yawRate(*type, 1, speed), rudder, type->rudderSeconds);
        lever = step(lever, std::clamp(want, -limit, limit), 1.5f * kStep);
        rudder = step(rudder, lever, kStep / type->rudderSeconds);          // the real rudder turns her (ships/hydro.cpp yawOfHelm)
        turn = step(turn, yawRate(*type, rudder, speed), 2.0f * kStep);
        heading = wrap(heading + turn * kStep);
        at.x += speed * std::sin(heading) * kStep; at.z += speed * std::cos(heading) * kStep;
    }
};
bool asksRealRudder = false;                                                 // plant: the rate as the game's yawRateNow (811890) answers it
// "what would this rudder give": 811890 answers for the real rudder instead when the helm stands at this very value (ships/yaw_law.h rateOf does not).
// Flights CC and TC of WW2OKIN, 25.12.2026: the helm just hard over, the real rudder near midships, a circle of kilometres: a corner 4 km off was dropped
float askedRate(const Hull& ship, float rudder) { return yawRate(*ship.type, asksRealRudder && ship.lever == rudder ? ship.rudder : rudder, ship.speed); }
float leaderLimit(const Class& leader, const Class& follower) { return std::clamp(classRadius(leader) / (std::max(100.0f, classRadius(follower)) * 1.2f), 0.75f, 1.0f); }   // limitLeader

struct Voyage {
    bool ended = false, inTime = true, skippedEasy = false;
    int passed = 0, dropped = 0;
    float worst = 0, seconds = 0, circle = 0, lag = 0;                       // worst: time of a leg over its allowance; lag: a follower's distance from its place at the end
};
// the allowance of a leg: its length and one full circle at this speed, and 20 s for the levers
Voyage sail(const Class& lead, const Class& follow, float share, const std::vector<Point>& path, Mode mode, bool isFormation, bool hasRule, bool classic, int passes, float patience = 1.6f) {
    Cursor cursor(path, mode);
    Voyage v;
    Hull ships[3];
    const float limit = isFormation ? leaderLimit(lead, follow) : 1.0f;
    const float speed = share * std::min(lead.topSpeed, isFormation ? follow.topSpeed : lead.topSpeed);
    const float reach = std::min(lead.length * 2.5f, classRadius(lead) * 1.2f);     // walksPath (director_run.cpp)
    for (int i = 0; i < 3; ++i) { ships[i].type = i ? &follow : &lead; ships[i].speed = speed; ships[i].at.z = -400.0f * i; }
    Hull& leader = ships[0];
    const float circle = speed / std::fabs(yawRate(lead, limit, speed));
    v.circle = circle;
    float legStart = 0;
    Point legFrom = leader.at;
    for (float t = 0;; t += kStep) {
        v.seconds = t;
        const Point goal = cursor.now();
        const int before = cursor.index();
        const bool wasLast = cursor.isLast();
        if (hasRule && !wasLast) {                                           // passMissedCorner (captain_moves.cpp)
            const float now = corner::circleOf(leader.speed, askedRate(leader, limit));
            const bool home = corner::isHome(static_cast<int>(cursor.env.r32(Cursor::kAt + 0xC)), before, cursor.env.r8(Cursor::kAt + 0x10) != 0);
            if (corner::goesOn(goal.x - leader.at.x, goal.z - leader.at.z, leader.heading, now, corner::reachOf(lead.length, classRadius(lead)), home)) {
                const float side = wrap(std::atan2(goal.x - leader.at.x, goal.z - leader.at.z) - leader.heading) > 0 ? 1.0f : -1.0f;
                const Point centre{leader.at.x + side * circle * std::cos(leader.heading), leader.at.z - side * circle * std::sin(leader.heading)};
                v.skippedEasy |= !(home && distance(leader.at, goal) < reach) && circle - distance(centre, goal) < reach * 0.94f;      // her circle (the test's own number) comes within reach of it
                ++v.dropped; cursor.set(cursor.next());
            }
        }
        if (cursor.index() == before && cursor.follow(leader.at, leader.heading, reach)) v.ended = true;
        const float allowed = (distance(legFrom, goal) + 2.0f * kPi * circle) / speed + 20.0f;
        const float took = (t - legStart) / allowed;
        v.worst = std::max(v.worst, took);
        if (cursor.index() != before) { ++v.passed; legStart = t; legFrom = leader.at; }
        if (took > 1.0f) v.inTime = false;
        if (v.ended || took > patience || (passes && v.passed >= passes)) break;
        leader.sail(cursor.now(), limit, classic);
        for (int i = 1; isFormation && i < 3; ++i) {                         // a place 400 m behind the ship before; up to a quarter faster (limitFollower)
            const Hull& ahead = ships[i - 1];
            const Point place{ahead.at.x - 400 * std::sin(ahead.heading), ahead.at.z - 400 * std::cos(ahead.heading)};
            const float behind = (place.x - ships[i].at.x) * std::sin(ships[i].heading) + (place.z - ships[i].at.z) * std::cos(ships[i].heading);
            ships[i].speed = step(ships[i].speed, std::clamp(speed + behind * 0.02f, speed * 0.6f, std::min(speed + 6.7f, follow.topSpeed * 1.25f)), 0.1f * kStep);
            ships[i].sail({place.x + 300 * std::sin(ahead.heading), place.z + 300 * std::cos(ahead.heading)}, 1.0f, classic);
        }
    }
    // a model of the station keeping, without the leader's waiting: only for followers that can sail the leader's path (not a battleship behind a boat)
    if (isFormation && classRadius(follow) <= 3 * classRadius(lead)) for (int i = 1; i < 3; ++i) v.lag = std::max(v.lag, std::fabs(distance(ships[i].at, ships[i - 1].at) - 400.0f));
    return v;
}
struct Tally { int voyages = 0, stuck = 0, late = 0, dropped = 0, easy = 0; float worst = 0, lag = 0; char where[120] = ""; };
void add(Tally& t, const Voyage& v, const char* where) {
    ++t.voyages; t.stuck += !v.ended; t.late += !v.inTime; t.dropped += v.dropped; t.easy += v.skippedEasy; t.lag = std::max(t.lag, v.lag);
    if (v.worst > t.worst) { t.worst = v.worst; std::snprintf(t.where, sizeof t.where, "%s", where); }
}
// every corner: 45 .. 170 degrees, wide legs and tight ones, slow and fast, one class and mixed, both hands
Tally corners(bool isFormation, bool hasRule) {
    Tally t;
    for (const Class& lead : kClasses) for (const Class& follow : kClasses) {
        const bool isPair = &follow == &kClasses[1] || &follow == &kClasses[2] || &follow == &kClasses[4];      // agile, usual and wide followers
        if (&lead != &follow && !(isFormation && isPair)) continue;
        for (float share : {0.4f, 0.95f}) for (float degrees : {45.0f, 90.0f, 135.0f, 170.0f}) for (float leg : {0.4f, 0.8f, 1.4f, 5.0f}) for (float hand : {1.0f, -1.0f}) {
            const float run = std::max(8 * classRadius(lead), 3000.0f), size = leg * classRadius(lead), a = hand * degrees * kPi / 180.0f;
            const Point first{0, 5 * classRadius(lead)}, second{first.x + size * std::sin(a), first.z + size * std::cos(a)};
            const Point third{second.x + size * std::sin(2 * a), second.z + size * std::cos(2 * a)};
            const Point last{third.x + run * std::sin(a), third.z + run * std::cos(a)};
            char where[120];
            std::snprintf(where, sizeof where, "%s + %s, speed %.2f, %.0f deg, legs %.0f m", lead.name, follow.name, share, degrees * hand, size);
            add(t, sail(lead, follow, share, {first, second, third, last}, kOnce, isFormation, hasRule, false, 0), where);
        }
    }
    return t;
}
// the next point anywhere round the ship: the ring that the circle never reaches is in here
Tally anywhere(bool isFormation, bool hasRule) {
    Tally t;
    for (const Class& c : kClasses) for (float share : {0.5f, 0.95f}) for (int i = -5; i <= 5; ++i) for (int k = -5; k <= 5; ++k) {
        const float r = classRadius(c);
        char where[120];
        std::snprintf(where, sizeof where, "%s, speed %.2f, point %+.0f %+.0f m", c.name, share, i * 0.55f * r, k * 0.55f * r);
        add(t, sail(c, c, share, {{i * 0.55f * r, k * 0.55f * r}, {5 * r, 9 * r}}, kOnce, isFormation, hasRule, false, 0), where);
    }
    return t;
}
// the next point about the middle of the leader's circle: where the reach may end short of it; a last leg long enough for followers whose rudder needs up to 11 s
Tally middle(bool isFormation, bool hasRule) {
    Tally t;
    for (const Class& lead : kClasses) for (const Class& follow : kClasses) {
        if (!isFormation && &lead != &follow) continue;
        const float r = classRadius(lead), speed = 0.95f * std::min(lead.topSpeed, isFormation ? follow.topSpeed : lead.topSpeed);
        const float circle = speed / std::fabs(yawRate(lead, isFormation ? leaderLimit(lead, follow) : 1.0f, speed));
        for (float hand : {1.0f, -1.0f}) for (int i = -2; i <= 2; ++i) for (int k = -1; k <= 3; ++k) {
            const Point at{hand * circle * (1 + 0.06f * static_cast<float>(i)), circle * 0.06f * static_cast<float>(k)};
            char where[120];
            std::snprintf(where, sizeof where, "%s + %s, point %+.0f %+.0f m", lead.name, follow.name, at.x, at.z);
            add(t, sail(lead, follow, 0.95f, {at, {3 * r, 14 * r}}, kOnce, isFormation, hasRule, false, 0), where);
        }
    }
    return t;
}
void report(const char* name, const Tally& t) { std::printf("     %-34s %5d voyages, %4d never end, %4d late, %5d corners dropped, worst leg %.2f of its time (%s), follower off %.0f m\n", name, t.voyages, t.stuck, t.late, t.dropped, t.worst, t.where, t.lag); }
}  // namespace

int main(int argc, char** argv) {
    const bool weakHelm = argc > 1 && !std::strcmp(argv[1], "classic");      // plant: the helm of the flights
    asksRealRudder = argc > 1 && !std::strcmp(argv[1], "real");
    const bool quick = argc > 1;                                             // for the plants: without the sweeps of whole paths and any point
    // 1. the flights: a Tennessee formation at 8.1 m/s with the game's own rudder band sails round the point, far outside the reach
    const Class& tennessee = kClasses[0];
    const float share = 8.1f / tennessee.topSpeed;
    const std::vector<Point> flight{{0, 4000}, {-6000, 4000}, {-6000, -4000}};
    const Voyage weak = sail(tennessee, tennessee, share, flight, kOnce, true, false, true, 0), hard = sail(tennessee, tennessee, share, flight, kOnce, true, true, weakHelm, 0);
    expect(!weak.inTime, "flight P1, the game's rudder band: a corner is never reached (share of its time)", weak.worst);
    expect(hard.ended && hard.inTime, "flight P1, helm law and corner rule: ends in time (share, s)", hard.worst, hard.seconds);
    // 2. the game's rule alone, then with the corner rule: any point round the ship, points about the middle of her circle, whole paths
    struct Sweep { const char* name; Tally (*sail)(bool, bool); bool isFormation, hasRule; std::future<Tally> job; Tally result; };
    Sweep sweeps[] = {
        {"game's rule, formation, middle", middle, true, false, {}, {}}, {"game's rule, alone, middle", middle, false, false, {}, {}}, {"game's rule, formation, any point", anywhere, true, false, {}, {}},
        {"corner rule, formation, middle", middle, true, true, {}, {}}, {"corner rule, alone, middle", middle, false, true, {}, {}}, {"corner rule, formation, any point", anywhere, true, true, {}, {}},
        {"corner rule, alone, any point", anywhere, false, true, {}, {}}, {"corner rule, formation, corners", corners, true, true, {}, {}}, {"corner rule, alone, corners", corners, false, true, {}, {}},
    };
    for (Sweep& s : sweeps) if (!quick || s.sail == middle) s.job = std::async(std::launch::async, s.sail, s.isFormation, s.hasRule);
    for (Sweep& s : sweeps) if (s.job.valid()) { s.result = s.job.get(); report(s.name, s.result); }
    expect(sweeps[0].result.stuck > 0, "the game's rule alone leaves formations circling", sweeps[0].result.stuck, sweeps[0].result.voyages);
    expect(sweeps[1].result.stuck > 0, "and single ships that turn wide", sweeps[1].result.stuck, sweeps[1].result.voyages);
    for (const Sweep& s : sweeps) if (s.hasRule && s.result.voyages) {
        const Tally& t = s.result;
        std::printf("   %s\n", s.name);
        expect(t.stuck == 0, "every path ends", t.stuck, t.voyages);
        expect(t.late == 0, "every corner within its time", t.late, t.worst);
        expect(t.easy == 0, "no corner dropped that her circle comes within reach of", t.easy, t.dropped);
        expect(!s.isFormation || t.lag < 400, "the followers are at their places at the end", t.lag);
    }
    // 3. there and back, and round: goes on and on. The game's rule alone never leaves point 0 on the way back, whatever the ship
    int stops = 0, stops2 = 0, easy = 0;
    float worst = 0;
    for (Mode mode : {kThereAndBack, kRound}) for (float size : {0.8f, 1.3f, 6.0f}) for (const Class& c : kClasses) {
        const float r = classRadius(c) * size;
        const std::vector<Point> path{{0, 1500}, {r, 1500}, {r, 1500 - r}, {4 * r, 0}};
        const Voyage v = sail(c, c, 0.95f, path, mode, true, true, false, 24);
        stops += !(v.passed >= 24 && v.inTime); easy += v.skippedEasy; worst = std::max(worst, v.worst);
        if (mode == kThereAndBack && size == 6.0f) stops2 += sail(c, c, 0.95f, path, mode, true, false, false, 24).passed < 24;
    }
    expect(stops2 == static_cast<int>(std::size(kClasses)), "the game's rule alone never leaves point 0 of a path there and back", stops2);
    expect(stops == 0, "paths there and back and round go on (stopped, worst share)", stops, worst);
    expect(easy == 0, "and drop no corner within reach", easy);
    std::printf("%s formation_corner\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
