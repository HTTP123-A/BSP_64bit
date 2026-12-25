// helm_law.cpp - see helm_law.h. Called from ship_drive.cpp (drive, 0x9F3F80); no rows of its own.
// Plants ([helm] plant=, for the checks of tools/helm only): 1 = the rudder of the law is cut to a quarter (the turn check must fail),
// 2 = the look ahead does nothing (the island check must count groundings), 3 = the turn side is always the one of the smaller angle,
// 4 = the computer's ships and the followers back and fill in open water as before (the turn check must see them astern), 5 = nobody keeps clear of his own
// formation (the formation check must count hulls that touch).
#include "helm_law.h"
#include "own/shared/mission_end.h"
#include "helm_math.h"
#include "avoid_settings.h"
#include "own/ships/lever_rates.h"
#include "own/ships/yaw_law.h"
#include "own/weapons/clock.h"
#include "own/weapons/director/state/settings.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ultra { int IniInt(const char*, const char*, int); void IniString(const char*, const char*, const char*, char*, unsigned); }
namespace x32 { void glog(const char* fmt, ...); }

namespace game::ai::helm {
namespace {
constexpr s32 kLandscapeChain = 68;                                        // kind and chain of the world's landscapes (planes/plane_control.cpp) (hex 0x44)
constexpr float kNoGround = -1000.0f;
constexpr s32 kTurnLarge = 1;                                               // blockReason of refreshTurnClearance (ship_passing.cpp TurnState)
constexpr float kTwoPi = 2.0f * kPi;

struct Memory {                                                              // per navigation (= per ship brain)
    float lastHeading = 0.0f, yaw = 0.0f, lastTime = -1.0f;                   // measured yaw rate, radians per second, + = the heading grows
    s32 side = 0;                                                            // the chosen side of a long turn: -1 the heading falls, +1 it grows, 0 none
    float lookLeft = 0.0f, holdLook = 0.0f, lookRudder = 0.0f, lookThrottle = 2.0f;   // the look ahead: next look, how long its answer holds
    float backsSince = -1.0f, backPause = -1.0f, backLook = -1.0f;            // backing out of a dead end: since when; not again before; next look
    float watchLeft = 0.0f, traceLeft = 0.0f;
    float roomUntil = -1.0f;                                                 // the answer of hasRoomToTurn holds so long
    u8 hasRoom = 0, clears = 0;
    float clearAt = -1.0f, clearRudder = 0.0f, clearThrottle = 0.0f;         // keepClear: when it looks again, and what it does until then
    u8 grounded = 0, onLand = 0, bowDown = 0;
    u16 id = 0;
    u8 isNew = 0;
    // test=turns: the last move order of a harness ship, given again when the captain's gun fight takes the helm (mode 3)
    Point order{};
    u8 hasOrder = 0;
    float reorderAt = 0.0f, islandLook = 0.0f;
    // the watch of an ordered turn (HELM O)
    enum WatchState : u8 { kNoWatch, kWaits, kTurns, kPointed };            // waits: the order is given, the way may be planned a moment later
    Point watchGoal{};
    u8 hasWatchGoal = 0, watchState = kNoWatch;
    struct Turn {
        float t0 = 0.0f, err0 = 0.0f, v0 = 0.0f, lever = -1.0f, hull = -1.0f, real = -1.0f, point = -1.0f, ideal = -1.0f, over = 0.0f, turned = 0.0f;
        float vmin = 0.0f, maxRudder = 0.0f, blocked = 0.0f, astern = 0.0f, lastHeading = 0.0f, lastTime = 0.0f, hardAngle = 0.0f, nextSample = 0.0f;
        s32 swings = 0, lastSign = 0, firstSign = 0;
        std::vector<std::pair<float, float>> hard;                           // seconds, and how far the class's hard turn would have come at the speeds it had
    } watch;
};
std::mutex g_lock, g_mapLock;
// Never destroyed (memories, courses, lastHits, tested): the workers still steer ships while the game closes; a destroyed map stopped it with a fault (25.12)
std::unordered_map<const void*, Memory>& memories() { static auto& m = *new std::unordered_map<const void*, Memory>; return m; }
Memory& memoryOf(const void* navigation, const Ship* ship) {                 // a node of the map: the reference stays good after more are added
    std::lock_guard<std::mutex> guard(g_mapLock);
    Memory& m = memories()[navigation];
    const u16 id = ship && ship->id ? ship->id : 1;
    if (m.id != id) { m = Memory{}; m.id = id; m.isNew = 1; m.lookLeft = 0.0625f * static_cast<float>(id % 8); }
    return m;
}

// the heading each ship wants, by its number: ships of one formation know each other's orders
struct Course { float heading = 0.0f, at = -100.0f; };
std::unordered_map<u16, Course>& courses() { static auto& m = *new std::unordered_map<u16, Course>; return m; }
std::unordered_map<u32, float>& lastHits() { static auto& m = *new std::unordered_map<u32, float>; return m; }                    // under g_lock
const mission_end::Registered kMissionEnd("helm", nullptr, +[] {
    { std::lock_guard<std::mutex> guard(g_mapLock); memories().clear(); courses().clear(); }
    std::lock_guard<std::mutex> guard(g_lock); lastHits().clear();
});
void tellCourse(const Ship* ship, float heading, float t) { std::lock_guard<std::mutex> guard(g_mapLock); courses()[ship->id] = {heading, t}; }
Course courseOf(const Ship* ship) {
    std::lock_guard<std::mutex> guard(g_mapLock);
    const auto it = courses().find(ship->id);
    return it == courses().end() ? Course{} : it->second;
}

struct Counts { std::atomic<s32> ships{0}, groundings{0}, landContacts{0}, bowDowns{0}, guardTurns{0}, guardStops{0}, lawTurns{0}, otherSide{0}, hits{0}, clears{0}; };
Counts g_counts;
// what keepClear and lookAhead cost: all ships of one frame (= one time of the game clock) together, and one look alone. In HELM STAT
struct Cost {
    std::mutex lock;
    double sum = 0, frame = 0, mostFrame = 0, looks = 0, mostLook = 0;       // milliseconds
    float at = -1.0f;
    s32 frames = 0, looked = 0;
    void add(double ms, float t, bool isLook) {
        const std::lock_guard<std::mutex> hold(lock);
        if (t != at) { at = t; frame = 0; ++frames; }
        sum += ms;
        frame += ms;
        mostFrame = std::max(mostFrame, frame);
        if (isLook) { ++looked; looks += ms; mostLook = std::max(mostLook, ms); }
    }
} g_cost;
struct CostOfCall {
    float t;
    bool isLook = false;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    explicit CostOfCall(float time) : t(time) {}
    ~CostOfCall() { g_cost.add(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count(), t, isLook); }
};
float g_nextStat = 60.0f;
s32 g_lines = 0;

void say(const char* fmt, ...) {
    if (++g_lines > 60000) return;
    char text[512];
    va_list v;
    va_start(v, fmt);
    std::vsnprintf(text, sizeof text, fmt, v);
    va_end(v);
    x32::glog("%s", text);
}
float now() { return ::weapons::gameTime(); }
Ship* shipOf(const Navigation* navigation) { return navigation->ship.get(); }
float hullRudder(const Ship* ship) {
    const u8* controller = static_cast<const u8*>(ship->controller.get());
    return controller ? *reinterpret_cast<const float*>(controller + 128) : 0.0f;   // hex 0x80
}
// heading rate that a rudder gives at the speed it has now (radians per second, + = the heading grows with rudder below 0). A pure question: the
// game's yawRateNow answers for the real rudder instead when the helm happens to be at this very value (yaw_law.h)
// The field ship->halfLength holds the WHOLE length (captain_moves.cpp and neighbour_boxes.cpp halve it). Until 25.12 the boxes here were twice as long as
// the hulls: HELM HIT told of contacts between ships 60 m apart, and keepClear stopped a destroyer for a carrier that would have passed.
float halfOf(const Ship* ship) { return ship->halfLength * 0.5f; }
float headingRateOf(const Ship* ship, float rudder, float speed) { return -::ships::yaw::rateOf(ship, rudder, speed); }
float headingRate(const Ship* ship, float rudder) { return headingRateOf(ship, rudder, speedAhead(ship)); }
float lawRudder(const Ship* ship, float error) { return math::rudder(error, headingRate(ship, -1.0f), ::ships::yaw::realRudder(ship), ::ships::yaw::rudderSeconds(ship)); }
// the keel below the water line, metres: the lower of the two heights of its body (their names were the wrong way round: every ship drew 6 m)
float draftOf(const Navigation* navigation) {
    const float keel = std::min(navigation->leastHeight, navigation->mostHeight);
    return std::clamp(keel < 0.0f ? -keel : 6.0f, 3.0f, 12.0f);
}
Point placeAhead(const Point& place, float heading, float metres) { return place + directionTo(heading) * metres; }
// [helm] test=turns / test=island (tools/helm, test runs only): in a hidden autostart flight every ship is led by the computer (train 1: 'human 0'
// on all HELM T lines), so the player's side of the law (3) and the island driver never ran there. The Lua harness takes its test ships from
// the AI with AddUntouchableUnit (the ship's target info +1D4h, as script::isUnitUntouchable reads it, vtable +140h): with a test key set,
// such a ship counts as one of the player's. Without test= nothing changes (the game: only ships not led by the computer).
bool isTakenByHarness(const Ship* ship) {
    if (!settings().harness || !ship) return false;
    const u8* info = callVirtual<const u8*>(ship, 80);
    return info && info[0x1D4] != 0;
}
bool isLedByPlayer(const Ship* ship) { return !isLedByComputer(ship) || isTakenByHarness(ship); }
bool isFormationFollower(const Ship* ship) {
    const Formation* formation = formationOf(ship);
    return formation && formation->leader.address && formation->leader.address != addressOf(ship);
}
}  // namespace

const Settings& settings() {
    static const Settings s = [] {
        Settings t;
        t.law = ultra::IniInt("helm", "law", 1);
        t.look = ultra::IniInt("helm", "look", 1);
        t.trace = ultra::IniInt("helm", "trace", 0);
        t.stat = ultra::IniInt("helm", "stat", 1);
        char test[32] = "";
        ultra::IniString("helm", "test", "", test, sizeof test);
        t.test = std::strcmp(test, "island") == 0 ? 1 : 0;
        t.harness = test[0] != 0 ? 1 : 0;                                    // test=turns or test=island: ships the Lua harness took count as the player's
        t.plant = ultra::IniInt("helm", "plant", 0);
        x32::glog("helm: law=%d look=%d trace=%d stat=%d test=%s plant=%d", t.law, t.look, t.trace, t.stat, test, t.plant);
        return t;
    }();
    return s;
}

float groundAt(float x, float z) {
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !game->world) return kNoGround;
    for (const Unit* land : game->world->chains[kLandscapeChain]) {
        if (!land || !isKind(land, static_cast<UnitKind>(kLandscapeChain))) continue;
        const float height = callFloat(::game::exe::fn::entity::groundHeight, land, {x, z});
        if (height > kNoGround) return height;
    }
    return kNoGround;
}

// ---- 1, 2: the rudder of an ordered turn
namespace {
// metres the ship needs to go round to point the bow at the goal on one side (+1 the heading grows), with the circle of the hard turn
float wayRound(const Point& place, float heading, const Point& goal, float radius, s32 side) {
    const Point ahead = directionTo(heading), right{ahead.y, -ahead.x};       // directionTo(h + pi/2) = the side the heading grows to
    const Point toSide = side > 0 ? right : Point{-right.x, -right.y};   // the centre of a turn to the right lies on the right
    const Point centre = place + toSide * radius;
    const Point way = goal - centre;
    const float d = lengthOf(way);
    if (d < radius * 1.02f) return 1e9f;                                     // inside the circle: not on this side
    const float straight = std::sqrt(std::max(0.0f, d * d - radius * radius));
    // the heading at the tangent point: the bearing from the centre to the goal, turned by the tangent angle
    const float bearing = headingOf(way), tangent = std::atan2(radius, straight);
    const float leave = side > 0 ? bearing + tangent : bearing - tangent;    // the bow points along the tangent there
    float arc = angleBetween(leave, heading);
    if (side > 0 && arc < 0.0f) arc += kTwoPi;
    if (side < 0 && arc > 0.0f) arc -= kTwoPi;
    return std::fabs(arc) * radius + straight;
}
}  // namespace

float rudder(Navigation* navigation, float error, float classic) {
    const Settings& s = settings();
    if (!s.law) return classic;
    Ship* ship = shipOf(navigation);
    const float speed = speedAhead(ship);
    Memory& m = memoryOf(navigation, ship);
    float u = classic;
    // 1. hard over until the rudder must come back to end on the heading (helm_math.h; the game's band grew to 220 - 540 degrees with the
    // realism turn data, the rudder stayed at 0.15 - 0.4 in a 90 degree turn)
    if (navigation->gear == kAhead && speed > 1.0f) u = lawRudder(ship, error);
    if (std::fabs(error) < 1.2f || navigation->gear != kAhead || speed < 1.0f) m.side = 0;
    else if (m.side == 0) {
        // 2. which way round for a large turn: the side that points the bow at the next point of the way sooner (the circle of the hard
        // turn at this speed; a point inside the circle of one side cannot be reached on that side)
        const float yaw = std::fabs(headingRate(ship, -1.0f));
        const s32 shorter = error > 0.0f ? 1 : -1;
        m.side = shorter;
        const float ahead = std::clamp(navigation->distanceToPoint, 0.0f, 50000.0f);
        if (yaw > 1e-4f && ahead > 1.0f && s.plant != 3) {
            const float radius = speed / yaw;
            const float heading = headingOf(ship);
            const Point point = placeAhead(navigation->place, navigation->wantedHeading, ahead);
            const float up = wayRound(navigation->place, heading, point, radius, 1), down = wayRound(navigation->place, heading, point, radius, -1);
            const float viaShorter = shorter > 0 ? up : down, viaOther = shorter > 0 ? down : up;
            if (viaShorter > 1.1f * viaOther + 50.0f) m.side = -shorter;
        }
        if (m.side != shorter) ++g_counts.otherSide;
    }
    if (m.side != 0) {
        const bool otherWay = (m.side > 0) != (error > 0.0f);
        if (otherWay) u = m.side > 0 ? -1.0f : 1.0f;                       // rudder below 0 makes the heading grow (rudderFor: -error)
    }
    if (std::fabs(error) > 0.5f) ++g_counts.lawTurns;
    if (s.plant == 1) u *= 0.25f;
    return std::clamp(u, -1.0f, 1.0f);
}

// ---- 3
bool keepsThrottle(const Navigation* navigation) {
    if (!settings().law) return false;
    const Ship* ship = navigation->ship.get();
    return ship && isLedByPlayer(ship) && !isFormationFollower(ship);
}

float sectorRudder(Navigation* navigation, float error, float classic) {
    if (!settings().law) return classic;
    Ship* ship = shipOf(navigation);
    if (!ship || navigation->gear != kAhead || speedAhead(ship) < 1.0f) return classic;
    const float u = lawRudder(ship, error);
    return settings().plant == 1 ? u * 0.25f : u;
}

// ---- test=turns: a harness ship keeps its move order (in a hidden flight it is still the computer's: its gun fight takes the helm)
void keepOrder(Navigation* navigation) {
    const Settings& s = settings();
    if (!s.harness || s.test) return;
    Ship* ship = shipOf(navigation);
    if (!ship || !isTakenByHarness(ship)) return;
    Memory& m = memoryOf(navigation, ship);
    const Steering& steering = steeringOf(navigation);
    const float t = now();
    if (steering.mode == kGoToPoint) { m.order = steering.goal; m.hasOrder = 1; return; }
    if (!m.hasOrder || steering.mode != kGoToPointDirectly || t < m.reorderAt) return;
    m.reorderAt = t + 2.0f;
    const Target target = Target::at({m.order.x, 0.0f, m.order.y});
    call(::game::exe::fn::unit::orderGiven, ship, {::game::exe::var::ai::moveOrder, &target, 1});
    say("HELM KEEP %u cls %d t %.1f goal %.0f %.0f (mode %d took it)", ship->id, ship->type->id, t, m.order.x, m.order.y, steering.mode);
}

// ---- 4: land on the arcs ahead
namespace {
// the highest ground under its hull: bow, middle, stern
float groundUnder(const Navigation* navigation, const Ship* ship) {
    float highest = kNoGround;
    for (const float along : {-1.0f, 0.0f, 1.0f}) {
        const Point p = placeAhead(navigation->place, headingOf(ship), along * halfOf(ship));
        highest = std::max(highest, groundAt(p.x, p.y));
    }
    return highest;
}
// from a stand (atSpeed > 0): as it would turn with that way on
math::ArcShip arcShipOf(const Navigation* navigation, const Ship* ship, float rudderNow, float draft, float atSpeed = 0.0f) {
    const float speed = std::max(std::fabs(speedAhead(ship)), std::max(atSpeed, 2.0f));
    const float yawHard = std::fabs(atSpeed > 0.0f ? ::ships::yaw::rateOf(ship, 1.0f, speed) : headingRate(ship, -1.0f));
    return {navigation->place.x, navigation->place.y, headingOf(ship), rudderNow, speed, yawHard, ::ships::yaw::rudderSeconds(ship), ship->halfLength, ship->beam, draft, groundUnder(navigation, ship)};
}
float freeWay(const Navigation* navigation, const Ship* ship, float rudderNow, float rudder, float reach, float draft, float atSpeed = 0.0f) {
    return math::freeWay(arcShipOf(navigation, ship, rudderNow, draft, atSpeed), rudder, reach, groundAt);
}
bool avoidsLand(const Navigation* navigation) {
    const ShipBrain* brain = reinterpret_cast<const ShipBrain*>(reinterpret_cast<const u8*>(navigation) - offsetof(ShipBrain, navigation));
    const Director* director = brain->director.get();
    if (!director) return true;
    return ::weapons::director::shipSettingsOf(director).avoidsLand != 0;    // NavigatorSetAvoidLandCollision. The old byte in the Director is dead: until 25.12 it read 0 and switched the look ahead off
}
}  // namespace

namespace {
bool isBelow(const Ship* ship) { return ship->classId == kSubmarine && static_cast<const Submarine*>(ship)->depthLevel != 0; }
bool isDeepBehind(const Navigation* navigation, const Ship* ship, float most) {   // water to back into, as far as `most` lengths behind its middle
    const float limit = -(draftOf(navigation) + 1.5f), heading = headingOf(ship);
    for (float lengths = 0.75f; lengths <= most; lengths += 0.25f) {
        const Point stern = placeAhead(navigation->place, heading, -lengths * 2.0f * halfOf(ship));
        if (groundAt(stern.x, stern.y) > limit) return false;
    }
    return true;
}
// Land before the bow and no room for a turn ahead: it backs out (math::backsOut). True = it has the helm now
bool backOut(Navigation* navigation, const Ship* ship, Memory& m, float& rudder, float& throttle, bool isAsternBlocked) {
    constexpr float kPause = 10.0f, kBackThrottle = -0.6f, kAtShare = 0.3f;     // share of its top speed for the turn it would sail
    const float t = now(), speed = speedAhead(ship);
    const bool backs = m.backsSince >= 0.0f && t >= m.backsSince;
    if (!math::mayBackOut(navigation->gear, backs, speed, throttle, t < m.backPause)) { m.backsSince = -1.0f; return false; }
    if (t >= m.backLook || m.backLook > t + 5.0f) {
        m.backLook = t + 0.5f;
        const float atSpeed = std::max(navigation->topSpeed * kAtShare, 2.0f), yaw = std::fabs(::ships::yaw::rateOf(ship, 1.0f, atSpeed));
        const float needs = std::min((yaw > 1e-4f ? atSpeed / yaw * 1.6f : 0.0f) + ship->halfLength, 900.0f), reach = needs * math::kBackEnough + ship->halfLength;
        const float real = ::ships::yaw::realRudder(ship), draft = draftOf(navigation);
        float best = 0.0f;
        for (const float u : {0.0f, -1.0f, 1.0f}) if (best < reach) best = std::max(best, freeWay(navigation, ship, real, u, reach, draft, atSpeed));
        const bool goes = math::backsOut(backs, best, needs, backs ? t - m.backsSince : 0.0f, !isAsternBlocked && isDeepBehind(navigation, ship, 1.0f));
        if (goes != backs && settings().trace) x32::glog("HELM B %u cls %d t %.1f %s: ahead %.0f of %.0f, v %.1f", ship->id, ship->type->id, t, goes ? "backs out" : "has room or no way astern", best, needs, speed);
        if (goes && !backs) { m.backsSince = t; ++g_counts.guardStops; }
        if (!goes) { if (backs) m.backPause = t + kPause; m.backsSince = -1.0f; m.holdLook = 0.0f; }
    }
    if (m.backsSince < 0.0f) return false;
    rudder = math::rudderAstern(angleBetween(navigation->wantedHeading, headingOf(ship)), speed);
    throttle = kBackThrottle;
    return true;
}
}  // namespace
void lookAhead(Navigation* navigation, float& rudder, float& throttle, float seconds, bool isAsternBlocked) {
    const Settings& s = settings();
    if (!s.look || s.plant == 2) return;
    Ship* ship = shipOf(navigation);
    if (!ship || navigation->gear == kAstern || !avoidsLand(navigation)) return;
    if (ship->classId == kLandingShip || isBelow(ship)) return;              // landing ships go onto the beach; a submerged boat has its depth
    const float speed = speedAhead(ship);
    CostOfCall cost(now());
    Memory& m = memoryOf(navigation, ship);
    if (s.plant != 6 && backOut(navigation, ship, m, rudder, throttle, isAsternBlocked)) return;
    if (speed < 1.5f) return;
    m.holdLook -= seconds;
    m.lookLeft -= seconds;
    if (m.lookLeft <= 0.0f) {
        cost.isLook = true;
        m.lookLeft = 0.5f;
        const float draft = draftOf(navigation);
        const float braking = std::max(ship->type->braking, 0.2f);
        const float stop = speed * speed / (2.0f * braking);
        const float yaw = std::max(std::fabs(headingRate(ship, -1.0f)), 1e-3f);
        const float radius = speed / yaw;
        const float reach = std::clamp(std::max(stop * 1.2f, radius * 1.2f) + speed * 4.0f + ship->halfLength, 300.0f, 1800.0f);
        const float hull = ::ships::yaw::realRudder(ship);
        const float mine = freeWay(navigation, ship, hull, rudder, reach, draft);
        // on a planned way the ship turns at its next point: land beyond that point is the planner's (path_search.cpp keeps the legs free)
        const Steering& steering = steeringOf(navigation);
        const bool beyondPoint = steering.mode == kGoToPoint && planOf(navigation) && planOf(navigation)->state != kNoPlan
                              && mine > navigation->distanceToPoint + ship->halfLength * 2.0f;
        if (mine >= reach || beyondPoint) {
            if (m.holdLook <= 0.0f) m.lookThrottle = 2.0f;
        } else {
            const auto [best, bestRudder] = math::freestArc(arcShipOf(navigation, ship, hull, draft), rudder, mine, reach, groundAt);
            m.lookRudder = bestRudder;
            m.holdLook = 3.0f;
            const bool stops = best < stop * 1.3f + ship->halfLength;
            m.lookThrottle = stops ? -0.6f : best < reach ? std::clamp(best / reach, 0.35f, 1.0f) : 2.0f;
            if (stops) ++g_counts.guardStops; else ++g_counts.guardTurns;
            if (s.trace && ++g_lines < 60000)
                x32::glog("HELM G %u cls %d t %.1f free %.0f of %.0f (stop %.0f) rudder %.2f -> %.2f thr %.2f", ship->id, ship->type->id, now(), mine, reach, stop, rudder, bestRudder, m.lookThrottle);
        }
    }
    if (m.holdLook > 0.0f) {
        rudder = m.lookRudder;
        if (m.lookThrottle < 1.5f) throttle = std::min(throttle, m.lookThrottle);
    }
}

// ---- 2b, 2c: nobody backs and fills in open water
namespace {
// the hard turn to its heading fits between land: on one side at least. Other ships in the way are another reason (kTurnMeetsMoving, kTurnMeetsStill)
bool hasRoomToTurn(const Navigation* navigation, const Ship* ship, Memory& m, float turn) {
    const float t = now();
    if (t < m.roomUntil && m.roomUntil < t + 10.0f) return m.hasRoom != 0;
    const float speed = std::max(speedAhead(ship), 2.0f), yaw = std::fabs(::ships::yaw::rateOf(ship, 1.0f, speed));
    const float reach = yaw > 1e-4f ? std::min(speed / yaw * std::fabs(turn) + 2.0f * ship->halfLength, 3000.0f) : 1e9f;
    const float real = ::ships::yaw::realRudder(ship), draft = draftOf(navigation), shorter = turn > 0.0f ? -1.0f : 1.0f;
    m.hasRoom = yaw > 1e-4f && (freeWay(navigation, ship, real, shorter, reach, draft) >= reach || freeWay(navigation, ship, real, -shorter, reach, draft) >= reach);
    m.roomUntil = t + 2.0f;
    return m.hasRoom != 0;
}
// it keeps a place in a formation that has way on
bool followsMoving(const Navigation* navigation, const Ship* ship) {
    constexpr float kWay = 0.5f;                                             // metres per second
    if (!isFormationFollower(ship)) return false;
    const Station& station = stationOf(navigation);
    return station.isKept && !station.isFar && station.goesAhead && station.speed > kWay;
}
bool backsAsBefore(const Ship* ship) { return settings().plant == 4 && (!isLedByPlayer(ship) || isFormationFollower(ship)); }
}  // namespace

// The game takes every turn above its limit for one that must be backed and filled (kTurnLarge -> kMustGetFree in drive), and weighs it by the way that
// is left only for the player's ships: the computer's went astern for 32 - 196 s in the open sea. Nobody does that with room for the circle. A goal nearer
// than two turning circles still counts, for all: ahead it would sail round and round it.
void keepWayInTurn(Navigation* navigation) {
    if (!settings().law || navigation->blockReason != kTurnLarge || navigation->gear != kAhead) return;
    const Ship* ship = navigation->ship.get();
    const s32 mode = steeringOf(navigation).mode;
    if (!ship || backsAsBefore(ship) || (mode != kHoldHeading && mode != kGoToPoint && mode != kGoToPointDirectly)) return;
    const float turn = angleBetween(navigation->wantedHeading, headingOf(ship));
    const AvoidSettings& rules = avoidSettings();
    const float limit = navigation->goesAhead ? rules.bigTurn : rules.bigTurnBack;
    const bool hasGoal = mode != kHoldHeading && !followsMoving(navigation, ship);          // a kept place: distanceLeft is 0, and it moves on
    if (hasGoal && std::fabs(turn) * math::turnWeight(navigation->distanceLeft, navigation->fullTurnRadius) > limit) return;
    if (hasRoomToTurn(navigation, ship, memoryOf(navigation, ship), turn)) navigation->blockReason = 0;
}

// A follower whose place lies behind it: the game plans to go astern (throttle_ceiling.cpp limitFollower -> plannedAhead, keepFormation's swing). The place
// comes by itself with the formation: it turns to the formation's heading, slow ahead, and falls back into its line.
void keepStation(Navigation* navigation) {
    constexpr float kBigTurn = 0.5f, kBehind = 80.0f;                        // radians; metres: nearer the game trims the throttle itself
    if (!settings().law || navigation->gear != kAhead) return;
    const Ship* ship = navigation->ship.get();
    if (!ship || backsAsBefore(ship) || !followsMoving(navigation, ship)) return;
    const Station& station = stationOf(navigation);
    const float turn = angleBetween(station.heading, headingOf(ship));
    u8& swings = navigation->unknown388[1];                                  // ShipAi.swinging (ship_avoidance.cpp)
    const Point way = steeringOf(navigation).goal - navigation->place, right{station.ahead.y, -station.ahead.x};
    const float along = dot(way, station.ahead) - station.behind;
    if (along > -kBehind && !navigation->plannedAhead && navigation->goesAhead && !swings && std::fabs(turn) < kBigTurn) return;          // the game keeps the place well
    const math::StationHelm to = math::stationHelm(along, dot(way, right), turn, station.heading, station.speed, navigation->topSpeed, navigation->fullTurnRadius);
    navigation->wantedHeading = angleBetween(to.heading, 0.0f);
    navigation->throttleLimit = to.throttle;
    navigation->plannedAhead = 0;                                            // no wish to change between ahead and astern
    navigation->distanceToPoint = std::max(navigation->distanceToPoint, 1500.0f);
    swings = 0;
}

// ---- 2d: a follower keeps clear of the leader and of the followers before it (by number), as they turn now
namespace {
math::Mover moverOf(const Ship* ship, float t) {                             // with the rudder it has ordered, until it lies on the heading it wants
    constexpr float kFresh = 3.0f;                                           // seconds
    const Point place = mapPoint(positionOf(ship));
    const float speed = speedAhead(ship), heading = headingOf(ship);
    const float yaw = headingRateOf(ship, std::clamp(::ships::yaw::orderedRudder(ship), -1.0f, 1.0f), speed);
    math::Mover mover{place.x, place.y, heading, speed, yaw, halfOf(ship), ship->beam * 0.5f};
    const Course course = courseOf(ship);
    if (std::fabs(t - course.at) < kFresh) mover.turnLeft = math::turnLeftOf(angleBetween(course.heading, heading), yaw);
    return mover;
}
}  // namespace
void keepClear(Navigation* navigation, float& rudder, float& throttle) {
    constexpr float kLookSeconds = 0.5f, kHoldSeconds = 2.0f, kReach = 1200.0f;
    const Settings& s = settings();
    Ship* ship = shipOf(navigation);
    if (!s.law || !ship || !formationOf(ship)) return;
    const float t = now();
    tellCourse(ship, navigation->wantedHeading, t);
    if (s.plant == 5 || navigation->gear == 0 || !isFormationFollower(ship)) return;
    CostOfCall cost(t);
    Memory& m = memoryOf(navigation, ship);
    if (m.clearAt < 0.0f) m.clearAt = t + 0.0625f * static_cast<float>(ship->id % 8);         // the ships look in turn, not all in one frame
    if (t >= m.clearAt || m.clearAt > t + 10.0f) {
        cost.isLook = true;
        const Formation* formation = formationOf(ship);
        const Unit* leader = formation->leader.get();
        const Game* game = owners::game<Ref<Game>>().get();
        if (!game || !game->world) return;
        math::Mover others[math::kMostOthers];
        int count = 0;
        for (const Unit* unit : game->world->chains[kShips]) {
            if (!unit || unit == ship || !unit->isActive() || !isKind(unit, kShip) || formationOf(unit) != formation || (unit != leader && unit->id > ship->id)) continue;
            if (count < math::kMostOthers && squareOf(mapPoint(positionOf(unit)), navigation->place) < kReach * kReach) others[count++] = moverOf(static_cast<const Ship*>(unit), t);
        }
        const math::Mover me = moverOf(ship, t);
        const float yawHard = std::fabs(::ships::yaw::rateOf(ship, 1.0f, std::max(std::fabs(me.speed), 1.0f)));
        const math::Helm helm{::ships::yaw::realRudder(ship), ::ships::yaw::rudderSeconds(ship), yawHard, navigation->topSpeed, std::max(ship->type->braking, 0.1f)};
        const math::ClearHelm to = math::clearHelm(me, helm, rudder, throttle, others, count, isDeepBehind(navigation, ship, 2.5f));
        if (to.isChanged && !m.clears) ++g_counts.clears;
        if (s.trace && to.isChanged && ++g_lines < 60000) {
            float gap = 1e9f, before = 1e9f, after = 1e9f;                   // now, and at least within 45 s with the helm it wanted and the one it takes
            for (int i = 0; i < count; ++i) {
                gap = std::min(gap, math::hullGap(me, others[i]));
                before = std::min(before, math::leastGap(me, helm, rudder, throttle, others[i], 45.0f));
                after = std::min(after, math::leastGap(me, helm, to.rudder, to.throttle, others[i], 45.0f));
            }
            x32::glog("HELM C %u cls %d t %.1f of %d gap %.0f least %.0f -> %.0f v %.1f rudder %.2f -> %.2f thr %.2f -> %.2f", ship->id, ship->type->id, t, count, gap, before, after, me.speed, rudder, to.rudder, throttle, to.throttle);
        }
        m.clears = to.isChanged;
        m.clearRudder = to.rudder;
        m.clearThrottle = to.throttle;
        m.clearAt = t + (to.isChanged ? kHoldSeconds : kLookSeconds);
    }
    if (!m.clears) return;
    rudder = m.clearRudder;
    throttle = m.clearThrottle;
}

// ---- 5: the watch
namespace {
float spinDamping(const Ship* ship) {                                        // controller -> body (+2Ch) -> motion (+4) -> +BCh, per second
    const u8* controller = static_cast<const u8*>(ship->controller.get());
    const u8* body = controller ? x32::gp<const u8>(*reinterpret_cast<const u32*>(controller + 44)) : nullptr;
    const u8* motion = body ? x32::gp<const u8>(*reinterpret_cast<const u32*>(body + 4)) : nullptr;
    return motion ? *reinterpret_cast<const float*>(motion + 188) : 0.0f;
}
void statLine() {
    say("HELM STAT t %.0f ships %d groundings %d land %d bowdown %d guard turns %d stops %d law %d otherside %d hits %d clear %d cost ms frame %.3f most %.2f look %.3f most %.2f of %d", now(), g_counts.ships.load(), g_counts.groundings.load(),
        g_counts.landContacts.load(), g_counts.bowDowns.load(), g_counts.guardTurns.load(), g_counts.guardStops.load(), g_counts.lawTurns.load(), g_counts.otherSide.load(), g_counts.hits.load(), g_counts.clears.load(),
        g_cost.sum / std::max(g_cost.frames, 1), g_cost.mostFrame, g_cost.looks / std::max(g_cost.looked, 1), g_cost.mostLook, g_cost.looked);
}
void islandTest(Navigation* navigation, Memory& m);
// HELM O: every move order (mode 2) that turns a ship by 20 degrees or more, whoever leads it. Measured against the heading its captain wants
// (the next point of the planned way), not against the goal: a way round something leads elsewhere first. Times are seconds since the order:
//   lever / hull / real   the helm lever, the hull's rudder of the game, the real rudder (yaw_law.h) hard over (|u| >= 0.95)
//   point                 the bow within 5 degrees; over: how far beyond the heading, swings: how often across it, in the 25 s after it
//   ideal                 when the class's hard turn, with the rudder over at once and at the speeds it really had, would have turned as far
//   rt                    seconds the real rudder needs from midships to hard over; blocked / astern: seconds so spent
// Lines are written for orders that turn it; STRAIGHT (no turn within 6 s) only for ships of the human side and the harness.
void endWatch(const Ship* ship, Memory& m, const char* how) {
    const Memory::Turn& w = m.watch;
    say("HELM O %u cls %d side %d human %d t0 %.1f err0 %.1f v0 %.1f goal %.0f %.0f lever %.1f hull %.1f real %.1f point %.1f ideal %.1f over %.1f swings %d turned %.1f vmin %.1f maxrud %.2f rt %.1f blocked %.1f astern %.1f %s",
        ship->id, ship->type->id, ship->side, isLedByPlayer(ship) ? 1 : 0, w.t0, w.err0 * 57.2958f, w.v0, m.watchGoal.x, m.watchGoal.y, w.lever, w.hull, w.real, w.point, w.ideal,
        w.over * 57.2958f, w.swings, w.turned * 57.2958f, w.vmin, w.maxRudder, ::ships::yaw::rudderSeconds(ship), w.blocked, w.astern, how);
    m.watchState = Memory::kNoWatch;
    m.watch = Memory::Turn{};
}
void watchOrder(Navigation* navigation, const Ship* ship, Memory& m, float rudderLever, float t, bool isBlocked) {
    constexpr float kTurnLeast = 0.349f, kPointing = 0.0873f, kSwing = 0.0349f;      // 20, 5 and 2 degrees
    constexpr float kPlanSeconds = 6.0f, kAfterSeconds = 25.0f, kMostSeconds = 300.0f, kSampleSeconds = 0.25f;
    const Steering& steering = steeringOf(navigation);
    if (steering.mode == kGoToPoint && (!m.hasWatchGoal || squareOf(steering.goal, m.watchGoal) > 50.0f * 50.0f)) {
        if (m.watchState == Memory::kTurns) endWatch(ship, m, "NEW");
        else if (m.watchState == Memory::kPointed) endWatch(ship, m, "POINTED");
        m.watchGoal = steering.goal;
        m.hasWatchGoal = 1;
        m.watchState = Memory::kWaits;
        m.watch = Memory::Turn{};
        m.watch.t0 = m.watch.lastTime = t;
        m.watch.v0 = m.watch.vmin = speedAhead(ship);
        m.watch.lastHeading = headingOf(ship);
        m.watch.hard.push_back({0.0f, 0.0f});
    }
    if (m.watchState == Memory::kNoWatch) return;
    Memory::Turn& w = m.watch;
    const float since = t - w.t0, dt = std::max(0.0f, t - w.lastTime), speed = speedAhead(ship), heading = headingOf(ship);
    const float error = angleBetween(navigation->wantedHeading, heading);
    const bool isPointed = m.watchState == Memory::kPointed;
    if (!isPointed) {
        w.turned += std::fabs(angleBetween(heading, w.lastHeading));
        w.hardAngle += std::fabs(::ships::yaw::rateOf(ship, 1.0f, speed)) * dt;
        if (since >= w.nextSample) { w.hard.push_back({since, w.hardAngle}); w.nextSample = since + kSampleSeconds; }
        w.vmin = std::min(w.vmin, speed);
        if (isBlocked) w.blocked += dt;
        if (!navigation->goesAhead) w.astern += dt;
        const float hull = std::fabs(hullRudder(ship)), real = std::fabs(::ships::yaw::realRudder(ship));
        w.maxRudder = std::max(w.maxRudder, real);
        if (w.lever < 0.0f && std::fabs(rudderLever) >= 0.95f) w.lever = since;
        if (w.hull < 0.0f && hull >= 0.95f) w.hull = since;
        if (w.real < 0.0f && real >= 0.95f) w.real = since;
    }
    w.lastHeading = heading;
    w.lastTime = t;
    if (m.watchState == Memory::kWaits) {
        if (std::fabs(error) >= kTurnLeast) { w.err0 = error; m.watchState = Memory::kTurns; }
        else if (since > kPlanSeconds) {
            if (isLedByPlayer(ship)) endWatch(ship, m, "STRAIGHT");
            else m.watchState = Memory::kNoWatch;
            return;
        }
    }
    if (m.watchState == Memory::kTurns) {
        if (since < kPlanSeconds && std::fabs(error) > std::fabs(w.err0)) w.err0 = error;
        if (std::fabs(error) < kPointing && w.turned < 0.3f * std::fabs(w.err0)) {      // the plan turned to the bow, not the bow to the plan
            if (isLedByPlayer(ship)) endWatch(ship, m, "STRAIGHT");
            else m.watchState = Memory::kNoWatch;
        } else if (std::fabs(error) < kPointing) {
            w.point = since;
            w.lastSign = w.firstSign = error >= 0.0f ? 1 : -1;
            w.ideal = since;
            for (size_t i = 1; i < w.hard.size(); ++i)
                if (w.hard[i].second >= w.turned) {
                    const auto& a = w.hard[i - 1];
                    const auto& b = w.hard[i];
                    w.ideal = a.first + (b.first - a.first) * (b.second > a.second ? (w.turned - a.second) / (b.second - a.second) : 1.0f);
                    break;
                }
            m.watchState = Memory::kPointed;
        } else if (since > kMostSeconds) endWatch(ship, m, "LATE");
        return;
    }
    if (m.watchState == Memory::kPointed) {
        const s32 sign = error >= 0.0f ? 1 : -1;
        if (std::fabs(error) > kSwing && sign != w.lastSign) { ++w.swings; w.lastSign = sign; }
        if (sign != w.firstSign) w.over = std::max(w.over, std::fabs(error));      // only beyond the heading: the last degrees of the way to it are none
        if (since > w.point + kAfterSeconds) endWatch(ship, m, "POINTED");
    }
}
// HELM HIT: the hulls of two ships touch (their boxes on the map). A pair counts again after 30 s. Boats that land troops lie alongside on
// purpose; a submarine may pass under a keel; ships that lie still beside each other (a harbour) are no collision
bool boxesTouch(const Point& a, const Point& alongA, float lengthA, float beamA, const Point& b, const Point& alongB, float lengthB, float beamB) {
    const Point way = b - a, asideA{alongA.y, -alongA.x}, asideB{alongB.y, -alongB.x};
    for (const Point& axis : {alongA, asideA, alongB, asideB}) {
        const float reachA = std::fabs(dot(axis, alongA)) * lengthA + std::fabs(dot(axis, asideA)) * beamA;
        const float reachB = std::fabs(dot(axis, alongB)) * lengthB + std::fabs(dot(axis, asideB)) * beamB;
        if (std::fabs(dot(axis, way)) > reachA + reachB) return false;
    }
    return true;
}
Point alongOf(const Ship* ship) {
    const float length = std::hypot(ship->nose.x, ship->nose.z);
    return length > 1e-3f ? Point{ship->nose.x / length, ship->nose.z / length} : Point{0.0f, 1.0f};
}
void lookForHits(const Navigation* navigation, const Ship* ship, float t) {
    constexpr float kHullShare = 0.45f;                                      // of the beam to each side: the box is a little fuller than the hull
    constexpr float kLeastSpeed = 1.0f, kUnderKeel = 8.0f, kAgainSeconds = 30.0f;
    auto& hits = lastHits();
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !game->world || ship->classId == kLandingShip || t < 5.0f) return;   // the first seconds: fleets are still being put in their places
    const Point along = alongOf(ship);
    for (const Unit* unit : game->world->chains[kShips]) {
        if (!unit || unit == ship || !unit->isActive() || unit->classId == kLandingShip || !isKind(unit, kShip)) continue;
        const Ship* other = static_cast<const Ship*>(unit);
        const Point place = mapPoint(other->place);
        const float reach = halfOf(ship) + halfOf(other) + ship->beam + other->beam;
        if (squareOf(place, navigation->place) > reach * reach || std::fabs(other->place.y - ship->place.y) > kUnderKeel) continue;
        const Point alongOther = alongOf(other);
        const Point way = along * speedAhead(ship) - alongOther * speedAhead(other);
        const float speed = lengthOf(way);
        if (speed < kLeastSpeed || !boxesTouch(navigation->place, along, halfOf(ship) * 0.95f, ship->beam * kHullShare, place, alongOther, halfOf(other) * 0.95f, other->beam * kHullShare)) continue;
        const u32 low = std::min(ship->id, other->id), high = std::max(ship->id, other->id), pair = low << 16 | high;
        const auto found = hits.find(pair);
        if (found != hits.end() && t >= found->second && t - found->second < kAgainSeconds) continue;
        hits[pair] = t;
        ++g_counts.hits;
        say("HELM HIT %u cls %d %u cls %d t %.1f v %.1f", ship->id, ship->type->id, other->id, other->type->id, t, speed);
    }
}
}  // namespace

void watchBefore(Navigation* navigation, float seconds) {
    const Settings& s = settings();
    if (!s.stat && !s.trace && !s.test) return;
    Ship* ship = shipOf(navigation);
    if (!ship || !ship->isActive()) return;
    const std::lock_guard<std::mutex> guard(g_lock);
    Memory& m = memoryOf(navigation, ship);
    const float t = now();
    if (m.isNew) { m.isNew = 0; ++g_counts.ships; }
    const float heading = headingOf(ship);
    if (m.lastTime >= 0.0f && t > m.lastTime + 1e-3f) m.yaw = angleBetween(heading, m.lastHeading) / (t - m.lastTime);
    m.lastHeading = heading;
    m.lastTime = t;
    if (t >= g_nextStat) { g_nextStat = t + 60.0f; if (s.stat) statLine(); }
    if (s.trace >= 2 && navigation->isSteeredByPlayer && t >= m.traceLeft) {
        m.traceLeft = t + 2.0f;
        say("HELM P %u cls %d side %d t %.1f steered by the player: lever rud %.2f thr %.2f hull %.2f v %.1f", ship->id, ship->type->id, ship->side, t,
            ::ships::controlsOf(ship).pending().rudder, ::ships::controlsOf(ship).pending().throttle, hullRudder(ship), speedAhead(ship));
    }
    m.watchLeft -= seconds;
    if (m.watchLeft > 0.0f) { if (s.test) islandTest(navigation, m); return; }
    m.watchLeft = 0.5f;
    const float draft = draftOf(navigation);
    const Point bow = placeAhead(navigation->place, heading, halfOf(ship) * 0.9f);
    const float underBow = groundAt(bow.x, bow.y), under = groundAt(navigation->place.x, navigation->place.y);
    const bool grounded = std::max(underBow, under) > -draft * 0.7f, onLand = std::max(underBow, under) > 0.0f;
    const float noseLength = std::sqrt(ship->nose.x * ship->nose.x + ship->nose.y * ship->nose.y + ship->nose.z * ship->nose.z);
    const float pitch = std::asin(std::clamp(ship->nose.y / std::max(1e-3f, noseLength), -1.0f, 1.0f));
    const bool bowDown = pitch < -0.10f && !ship->dying && !ship->dead;      // 6 degrees nose down
    const float speed = speedAhead(ship);
    if (grounded && !m.grounded) {
        ++g_counts.groundings;
        say("HELM GROUND %u cls %d side %d t %.1f bow %.1f mid %.1f draft %.1f v %.1f pitch %.1f avoid %d", ship->id, ship->type->id, ship->side, t, underBow, under, draft, speed, pitch * 57.2958f, avoidsLand(navigation) ? 1 : 0);
    }
    if (onLand && !m.onLand) ++g_counts.landContacts;
    if (bowDown && !m.bowDown) {
        ++g_counts.bowDowns;
        say("HELM BOWDOWN %u cls %d side %d t %.1f pitch %.1f v %.1f bow ground %.1f mid %.1f gear %d", ship->id, ship->type->id, ship->side, t, pitch * 57.2958f, speed, underBow, under, navigation->gear);
    }
    m.grounded = grounded;
    m.onLand = onLand;
    m.bowDown = bowDown;
    lookForHits(navigation, ship, t);
    if (s.test) islandTest(navigation, m);
}

void watchAfter(Navigation* navigation, float error, float classic, float rudder, float throttle, float rudderLever, float throttleLever, int blocked) {
    const Settings& s = settings();
    if (!s.trace) return;
    Ship* ship = shipOf(navigation);
    if (!ship) return;
    Memory& m = memoryOf(navigation, ship);
    const float t = now();
    watchOrder(navigation, ship, m, rudderLever, t, blocked >= 0);
    if (t < m.traceLeft) return;
    const Steering& steering = steeringOf(navigation);
    const bool turning = std::fabs(error) > 0.17f || std::fabs(rudderLever) > 0.3f;
    if (!turning && s.trace < 2) return;
    m.traceLeft = t + (s.trace >= 2 ? 1.0f : 2.0f);
    const PathPlan* plan = planOf(navigation);
    const ShipBrain* brain = reinterpret_cast<const ShipBrain*>(reinterpret_cast<const u8*>(navigation) - offsetof(ShipBrain, navigation));
    if (++g_lines > 60000) return;
    x32::glog("HELM T %u cls %d side %d t %.1f mode %d/%d gear %d/%d err %.1f want %.1f hdg %.1f goal %.0f %.0f at %.0f %.0f next %.0f rud %.2f/%.2f lever %.2f hull %.2f thr %.2f lever %.2f v %.1f yaw %.2f lim %.2f/%.2f/%.2f plan %d crowd %.2f block %.1f/%.1f sect %d shore %d u300 %.2f b38 %d human %d follower %d real %.2f law %.2f damp %.3f",
              ship->id, ship->type->id, ship->side, t, steering.mode, steering.throttleMode, navigation->gear, navigation->goesAhead, error * 57.2958f, navigation->wantedHeading * 57.2958f,
              headingOf(ship) * 57.2958f, steering.goal.x, steering.goal.y, navigation->place.x, navigation->place.y, navigation->distanceToPoint, classic, rudder, rudderLever,
              hullRudder(ship), throttle, throttleLever, speedAhead(ship), m.yaw * 57.2958f, navigation->unknown33C, navigation->throttleLimit, navigation->rudderLimit,
              plan ? plan->state : -1, crowdingOf(navigation).level, navigation->blockedSeconds, navigation->blockage, blocked, navigation->isNearShore, navigation->unknown300,
              brain->unknownB38, isLedByPlayer(ship) ? 1 : 0, isFormationFollower(ship) ? 1 : 0,
              ::ships::yaw::realRudder(ship), headingRate(ship, ::ships::yaw::realRudder(ship)) * 57.2958f, spinDamping(ship));
}

// ---- the island test ([helm] test=island): ships of the human side that have land ahead within 6 km get a point beyond it, as the
// player gives one on the map (an order "move to"). Each such ship is followed for 300 s: HELM ISLAND lines (tools/helm/judge.py).
namespace {
struct Tested { float start; Point goal; float best; u8 done; u16 id; s32 cls; s32 groundsAtStart; };
std::unordered_map<const void*, Tested>& tested() { static auto& t = *new std::unordered_map<const void*, Tested>; return t; }
float g_nextRound = 30.0f;
int g_roundOrders = 0;
const mission_end::Registered kTestEnd("helm test", nullptr, +[] {
    tested().clear();
    g_nextRound = 30.0f; g_roundOrders = 0; g_nextStat = 60.0f;
});
void islandTest(Navigation* navigation, Memory& m) {
    Ship* ship = shipOf(navigation);
    const float t = now();
    auto& all = tested();
    if (auto it = all.find(navigation); it != all.end()) {
        Tested& x = it->second;
        if (x.done) return;
        const float left = lengthOf(x.goal - navigation->place);
        x.best = std::min(x.best, left);
        const bool arrived = left < std::max(300.0f, ship->halfLength * 3.0f);
        if (arrived || t - x.start > 300.0f || !ship->isActive()) {
            x.done = 1;
            say("HELM ISLAND %u cls %d %s after %.0f s, nearest %.0f m, grounded %d", x.id, x.cls, arrived ? "ARRIVED" : ship->isActive() ? "LATE" : "GONE", t - x.start, x.best, m.grounded);
        }
        return;
    }
    // each ship is looked at every 2 s (train 3: the round gate 't < next round && no orders yet' let only the first ship that opened a
    // round be looked at; with no land ahead of it no other ship was, for 120 s: no HELM ISLAND line in island_base / island_fix)
    if (t < 30.0f || t < m.islandLook) return;
    m.islandLook = t + 2.0f;
    if (t >= g_nextRound) { g_nextRound = t + 120.0f; g_roundOrders = 0; }
    if (g_roundOrders >= 6 || !isLedByPlayer(ship) || isFormationFollower(ship)) return;
    if (ship->classId == kLandingShip || ship->classId == kSubmarine || speedAhead(ship) < 2.0f) return;
    // land ahead: the first ground above the sea within 6 km, then 400 m of deep water beyond it
    const float heading = headingOf(ship);
    float landAt = -1.0f, waterAt = -1.0f, deepRun = 0.0f;
    for (float d = 300.0f; d <= 9000.0f; d += 50.0f) {
        const Point p = placeAhead(navigation->place, heading, d);
        const float g = groundAt(p.x, p.y);
        if (landAt < 0.0f) { if (d > 6000.0f) return; if (g > 0.0f) landAt = d; continue; }
        deepRun = g < -25.0f ? deepRun + 50.0f : 0.0f;
        if (deepRun >= 400.0f) { waterAt = d; break; }
    }
    if (landAt < 0.0f || waterAt < 0.0f) return;
    const Point goal = placeAhead(navigation->place, heading, waterAt + 300.0f);
    Point keep = goal;
    keepInWorld(&keep, 500.0f);
    if (squareOf(keep, goal) > 1.0f) return;
    const Target target = Target::at({goal.x, 0.0f, goal.y});              // as a move order of the player on the map (script NavigatorMoveToPos: Unit_OrderGiven)
    call(::game::exe::fn::unit::orderGiven, ship, {::game::exe::var::ai::moveOrder, &target, 1});
    ++g_roundOrders;
    all[navigation] = {t, goal, 1e9f, 0, ship->id, ship->type->id, g_counts.groundings.load()};
    say("HELM ISLAND %u cls %d ORDER t %.0f land at %.0f m, water at %.0f m, goal %.0f %.0f", ship->id, ship->type->id, t, landAt, waterAt, goal.x, goal.y);
}
}  // namespace
}  // namespace game::ai::helm
