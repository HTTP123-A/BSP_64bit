// bomb_dodge.cpp - what the fall of bombs from a height changes (altitude2, DESIGN.md section 2; rules: weapons/bomb_spread.h, bomb_dodge.h).
// A bomb dropped level from above bomb_spread::kLowest gets its miss when it leaves the rack (weapons/bomb_drop.cpp tells released()): more of the
// push the game scatters it with, from the simulation's number stream like the game's own. The same call tells the ships below: the bombs of one
// plane are one Stick, so nobody searches the world for bombs. [bomb_dodge] in bsp_ultra.ini.
// Goes ROUND one function of the game; no row of its own:
//   9DE5B0 finishHeading (ship_heading.cpp): the last word on the heading of a ship the computer steers. A torpedo's path is left there through
//          Navigation::escape; a ship that dodges bombs gets its way out in the same field for this one call, when no torpedo has set it. So the
//          rules for near ships, shore and forbidden zones come after it, the captain's order stays as it was, and with the last bomb down the
//          ship goes back to its course and its place in the formation by itself.
// Costs: one compare per ship and step while no bomb falls.
#include "../shared/mission_end.h"
#include "../shared/owners.h"
#include "bomb_dodge.h"
#include "driver_state.h"
#include "helm_law.h"
#include "neighbour.h"
#include "ship_navigation.h"
#include "own/planes/planes_types.h"
#include "own/weapons/bomb_spread.h"
#include "own/weapons/bomb_drop.h"
#include "own/weapons/clock.h"
#include "own/weapons/object_kinds.h"
#include "own/weapons/random.h"
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }
namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }

namespace game::ai::bombs {
namespace {
using ::weapons::gameTime;
namespace kinds = ::weapons::kinds;
struct Settings { bool dodge; float spread, aim; bool log; };
const Settings& settings() {
    static const Settings s{ultra::IniInt("bomb_dodge", "dodge", 1) != 0, ultra::IniFloat("bomb_dodge", "spread", 1.0f), ultra::IniFloat("bomb_dodge", "crew_aim", 1.0f),
                            ultra::IniInt("bomb_dodge", "log", 0) != 0};
    return s;
}
template <class... A> void say(const char* format, A... a) {
    static std::atomic<int> lines{0};
    if (settings().log && ++lines < 20000) x32::glog(format, a...);
}

// ---- the bombs in the air
struct FallingStick { bomb_dodge::Stick stick; u32 plane; s32 side; u32 number; float lastDrop; };
constexpr float kSameStick = 4.0f;                                          // seconds: a longer pause between two bombs of a plane begins a new stick
std::mutex g_lock;                                                           // drops and captains need not run on one thread
std::vector<FallingStick>& g_sticks = *new std::vector<FallingStick>;         // this and the two tables are never destroyed: the workers still steer ships while the game closes (as helm_law.cpp)
std::atomic<int> g_falling{0};                                              // how many sticks: read without the lock
u32 g_number = 0;
float g_last = -1.0f;                                                        // the mission clock at the last drop: it goes back with a load or a new mission

struct Aim { bomb_spread::Miss miss; float last; };                          // of the crew of one plane, for its stick
std::unordered_map<u32, Aim>& aims() { static auto& a = *new std::unordered_map<u32, Aim>; return a; }

void forgetOld(float now) {                                                  // under the lock
    if (now < g_last) { g_sticks.clear(); aims().clear(); }
    g_last = now;
    std::erase_if(g_sticks, [now](const FallingStick& s) { return now > s.stick.last + 1.0f; });
    if (aims().size() > 256) std::erase_if(aims(), [now](const auto& a) { return now > a.second.last + kSameStick; });
}
float even() { return ::weapons::randomBetween(0.0f, 1.0f); }
s32 skillOf(const Unit* unit) { return callVirtual<s32>(unit, 75); }         // script/calls.h skill: slot 12Ch
// a mission script made the bombers invulnerable for the attack (Arizona at Pearl Harbor, the B-17 over Luzon): its story needs the hit
bool isStaged(const planes::Plane* plane) {
    constexpr u32 kInvincible = 336;                                       // share of the health that cannot be lost (SetInvincible, script/units.cpp)
    return planes::at<float>(plane, kInvincible) >= 0.95f;
}
bool isDroppedByHand(const planes::Plane* plane) {                          // the player leads: his wingmen drop with him and share his aim
    const planes::Squadron* squadron = plane->squadron.get();
    const planes::Plane* leader = squadron ? squadron->leader() : nullptr;
    if (!leader) leader = plane;
    const s32 player = planes::pilotRoleOwner(leader);
    return player != planes::kNobody && !planes::isComputer(leader, player);
}
}  // namespace

bool released(bomb_drop::Drop& drop) {
    const auto* const plane = static_cast<const planes::Plane*>(drop.plane);
    if (!planes::isKind(plane, kinds::kPlane) || planes::isKind(plane, kinds::kDiveBomber)) return false;
    if (!bomb_spread::isLevelDrop(drop.height, drop.climb, std::sqrt(drop.speedX * drop.speedX + drop.climb * drop.climb + drop.speedZ * drop.speedZ))) return false;
    const float now = gameTime(), seconds = bomb_spread::secondsToFall(drop.height, drop.climb);
    const u32 planeId = plane->id;
    const bool byHand = isDroppedByHand(plane);
    const s32 skill = skillOf(plane);
    constexpr s32 kElite = 5;
    if (!byHand && isStaged(plane)) return false;
    const bool asBefore = !byHand && skill == kElite;                        // the computer's elite crews drop as the game had it (bomb_spread.h crewFactor)

    bomb_spread::Miss miss{}, aim{};
    if (bomb_spread::strength() > 0.0f && !asBefore) {
        const float a = even(), b = even();
        miss = bomb_spread::ofBomb(drop.height, a, b);
    }
    std::lock_guard<std::mutex> guard(g_lock);
    forgetOld(now);
    if (!byHand && !asBefore && settings().aim > 0.0f) {
        const auto known = aims().find(planeId);
        if (known == aims().end() || now > known->second.last + kSameStick) {   // a new stick: the crew has aimed once for all of it
            const float a = even(), b = even();
            aims()[planeId] = {bomb_spread::ofCrew(drop.height, skill, settings().aim, a, b), now};
        }
        aims()[planeId].last = now;
        aim = aims()[planeId].miss;
    }
    const float half = 0.5f * seconds * seconds;
    const bomb_spread::Miss push = bomb_spread::pushFor({miss.x + aim.x, miss.z + aim.z}, seconds), drift{drop.driftX, drop.driftZ};
    drop.driftX += push.x;
    drop.driftZ += push.z;

    const bomb_dodge::Place impact{drop.x + drop.speedX * seconds, drop.z + drop.speedZ * seconds};
    const bomb_dodge::Place hits{impact.x + drop.driftX * half, impact.y + drop.driftZ * half};
    FallingStick* mine = nullptr;
    for (FallingStick& s : g_sticks) if (s.plane == planeId && now - s.lastDrop < kSameStick) mine = &s;
    if (!mine) {
        g_sticks.push_back({{}, planeId, plane->side, ++g_number, now});
        mine = &g_sticks.back();
    }
    mine->lastDrop = now;
    mine->stick.add(hits, now, now + seconds);
    g_falling = static_cast<int>(g_sticks.size());
    say("bomb_spread: t %.2f plane %u stick %u class %d hand %d skill %d height %.0f fall %.1f aimed %.0f,%.0f hits %.0f,%.0f crew %.0f,%.0f drift %.0f,%.0f", now, planeId,
        mine->number, plane->cls ? plane->cls->number : 0, byHand ? 1 : 0, skill, drop.height, seconds, impact.x, impact.y, hits.x, hits.y, aim.x, aim.z,
        drift.x * half, drift.z * half);
    return true;
}

namespace {
// ---- the ships below
struct Helm {                                                                // of one captain
    u16 ship = 0;
    u32 told = 0;                                                            // the stick of the last line in the log
    int side = bomb_dodge::kSteady;
    float until = 0.0f, look = 0.0f, began = 0.0f;
};
std::unordered_map<const void*, Helm>& helms() { static auto& h = *new std::unordered_map<const void*, Helm>; return h; }   // under the lock
void forgetAll() { std::lock_guard<std::mutex> guard(g_lock); g_sticks.clear(); helms().clear(); aims().clear(); g_falling = 0; g_last = -1.0f; }
const mission_end::Registered kMissionEnd("bomb dodge", nullptr, &forgetAll);  // the clock need not go back over RESTART MISSION

constexpr float kLookEvery = 0.5f, kAfterLast = 0.5f;                        // seconds
constexpr float kDraft = 12.0f;                                             // metres of water it wants under a turn, at least
float draftOf(const Navigation* navigation) { return std::max(-navigation->leastHeight + 3.0f, kDraft); }
bool isBusyWithPlanes(Ship* ship) {                                          // it holds its course for the deck
    if (!isKind(ship, kShip)) return false;
    constexpr s32 kBusy = 1;                                                 // air_base.cpp statusOf: one starts, or some wait to land
    struct View { u8 unknown000[0x10]; List<s32> startQueue; u8 unknown01C[0xA4 - 0x1C]; Vector<u8> landings; };   // planes::AirBase (air_base.h)
    static_assert(offsetof(View, startQueue) == 0x10 && offsetof(View, landings) == 0xA4);
    auto* const base = callRegisters<View*>(::game::exe::fn::planes::airBaseOf, ship, 1);
    return base && (call<s32>(::game::exe::fn::airOpsBlock::getStatus, base) == kBusy || base->landings.size() > 0 || !base->startQueue.isEmpty());
}
const char* whyNot(Navigation* navigation, Ship* ship) {                     // null = it may dodge
    if (navigation->isSteeredByPlayer) return "a player steers it";
    if (navigation->gear != kAhead || !navigation->goesAhead) return "it does not go ahead";
    if (ship->classId == kLandingShip || ship->classId == kSubmarine || planes::isKind(ship, kinds::kTorpedoBoat)) return "its class";
    if (!ship->isActive() || speedAhead(ship) < bomb_dodge::kLeastSpeed) return "no way on";
    if (navigation->isNearShore) return "near the shore";
    if (!mayAvoidTorpedoes(navigation)) return "evasion is off";             // the same switch as for torpedoes: scripts and the player use it
    const Director* const director = directorOf(ship);
    if (director && !::weapons::director::shipSettingsOf(director).avoidsLand) return "its way is given";   // NavigatorSetAvoidLandCollision(ship, false): this way and no other
    return isBusyWithPlanes(ship) ? "planes on deck" : nullptr;
}
bomb_dodge::Hull hullOf(const Ship* ship) {
    const Point place = mapPoint(positionOf(ship));
    const float yaw = std::fabs(callFloat(::game::exe::fn::ship::yawRateNow, ship, {-1.0f}));
    return {{place.x, place.y}, headingOf(ship), std::max(speedAhead(ship), 0.0f), yaw, ship->halfLength};
}
bool isFree(const Navigation* navigation, const bomb_dodge::Hull& hull, int side, float seconds) {
    const float limit = -draftOf(navigation);
    const float reach = seconds + (2.0f * hull.halfLength + 200.0f) / hull.speed;
    for (float t = 4.0f; t <= reach; t += 5.0f) {
        const bomb_dodge::Pose at = bomb_dodge::after(hull, side, t);
        if (helm::groundAt(at.place.x, at.place.y) > limit) return false;
    }
    for (const Neighbour* one : neighboursOf(navigation)) {
        const Ship* other = shipOf(*one);
        if (other && other->isActive() && bomb_dodge::meets(hull, side, hullOf(other), seconds + 10.0f)) return false;
    }
    return true;
}
void look(Navigation* navigation, Ship* ship, Helm& helm, float now, const char* no) {   // under the lock
    const s32 skill = skillOf(ship);
    const bomb_dodge::Hull hull = hullOf(ship);
    const FallingStick* worst = nullptr;                                     // the first to fall
    for (const FallingStick& s : g_sticks)
        if (s.side != ship->side && bomb_dodge::isSeen(s.stick, now, skill) && bomb_dodge::threatens(hull, s.stick, now) && (!worst || s.stick.last < worst->stick.last)) worst = &s;
    if (!worst) return;
    const float left = worst->stick.last - now;
    const bool mayLeft = !no && isFree(navigation, hull, bomb_dodge::kLeft, left), mayRight = !no && isFree(navigation, hull, bomb_dodge::kRight, left);
    const int side = bomb_dodge::choose(hull, worst->stick, now, helm.side, mayLeft, mayRight, (ship->id & 1) != 0 ? bomb_dodge::kLeft : bomb_dodge::kRight);
    if (side == bomb_dodge::kSteady) {
        if (helm.side == bomb_dodge::kSteady && helm.told != worst->number)
            say("bomb_dodge: t %.2f ship %u class %d goes on under stick %u, bombs at %.0f m, speed %.1f: %s", now, ship->id, ship->type->id, worst->number,
                bomb_dodge::clearance(hull, bomb_dodge::kSteady, worst->stick, now), hull.speed, no ? no : mayLeft && mayRight ? "a turn gains nothing" : mayLeft || mayRight ? "one side is not free" : "no side is free");
        helm.told = worst->number;
        return;
    }
    if (helm.side != side)
        say("bomb_dodge: t %.2f ship %u class %d turns %s for stick %u, %.1f s after its release, %.1f s before it falls; speed %.1f keel line to bombs %.0f m, turning %.0f m", now,
            ship->id, ship->type->id, side < 0 ? "left" : "right", worst->number, now - worst->stick.released, left, hull.speed,
            bomb_dodge::clearance(hull, bomb_dodge::kSteady, worst->stick, now), bomb_dodge::clearance(hull, side, worst->stick, now));
    if (helm.side == bomb_dodge::kSteady) helm.began = now;
    helm.side = side;
    helm.until = std::max(helm.until, worst->stick.last + kAfterLast);
}
int turnOf(Navigation* navigation) {                                         // the side this ship turns to now
    Ship* const ship = navigation->ship.get();
    if (!ship) return bomb_dodge::kSteady;
    const char* const no = whyNot(navigation, ship);                         // before our lock: the deck of a carrier has one of its own
    std::lock_guard<std::mutex> guard(g_lock);
    const float now = gameTime();
    if (now < g_last - 0.5f) { g_sticks.clear(); helms().clear(); aims().clear(); g_last = now; }
    std::erase_if(g_sticks, [now](const FallingStick& s) { return now > s.stick.last + 1.0f; });
    if (g_sticks.empty()) std::erase_if(helms(), [now](const auto& h) { return now > h.second.until + 5.0f; });
    g_falling = static_cast<int>(g_sticks.size() + helms().size());
    Helm& helm = helms()[navigation];
    if (helm.ship != ship->id) { helm = {}; helm.ship = ship->id; }
    if (now >= helm.look) { helm.look = now + kLookEvery; look(navigation, ship, helm, now, no); }
    if (helm.side != bomb_dodge::kSteady && (no || now > helm.until)) {
        say("bomb_dodge: t %.2f ship %u class %d steady after %.1f s", now, ship->id, ship->type->id, now - helm.began);
        helm.side = bomb_dodge::kSteady;
        helm.until = now;
    }
    return helm.side;
}

// ---- round the last word on the heading
x32::Fn g_headingNext = nullptr;
void aroundHeading(x32::Cpu& c) {                                            // (navigation; seconds)
    if (g_falling.load(std::memory_order_relaxed) == 0 || !c.ecx || !settings().dodge) return g_headingNext(c);
    auto* const navigation = x32::gp<Navigation>(c.ecx);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    const int side = turnOf(navigation);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
    const Point torpedo = navigation->escape;
    const bool dodges = side != bomb_dodge::kSteady && dot(torpedo, torpedo) <= 1e-4f;   // torpedoes go first
    if (dodges) navigation->escape = directionTo(wrapAngle(headingOf(navigation->ship.get()) + static_cast<float>(side) * bomb_dodge::kTurnBy));
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
    g_headingNext(c);
    if (dodges) navigation->escape = torpedo;
}
}  // namespace
}  // namespace game::ai::bombs

bool bomb_drop::released(Drop* drop) { return game::ai::bombs::released(*drop); }

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp)
void bomb_dodge_install() {
    using namespace game::ai::bombs;
    bomb_spread::strength() = std::max(settings().spread, 0.0f);
    const Fn before = wrap_fn(::game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass, &aroundHeading);
    if (before != &aroundHeading) g_headingNext = before;
    const int on = (bomb_drop::install() ? 1 : 0) + (g_headingNext ? 1 : 0);
    glog("bomb_dodge: %d of 2 functions wrapped, dodge %d, spread %.2f, crew aim %.2f", on, settings().dodge ? 1 : 0, settings().spread, settings().aim);
}
}  // namespace x32
extern "C" int x64_keep_bomb_dodge() { return 1; }
