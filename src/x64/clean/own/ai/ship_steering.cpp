// ship_steering.cpp - goal, heading, rudder and throttle of a ship that the computer steers.
#include "../shared/owners.h"
#include "group.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_navigation.h"

namespace game::ai {
namespace {
s32 priceIndex(float throttle, float rounding) { return static_cast<s32>(throttle * kPerUnit + kMiddle + rounding); }

void addPrice(ThrottlePrices* prices, float from, float to, u8 price) {
    const s32 first = std::clamp(priceIndex(from, 0.0f), 0, kPrices - 1), last = std::clamp(priceIndex(to, 0.0f), 0, kPrices - 1);
    if (first > last) return;
    prices->isEmpty = 0;
    for (s32 i = first; i <= last; ++i) prices->price[i] = static_cast<u8>(prices->price[i] + price);
}
struct PriceList { u32 unknown00; ThrottlePrices prices; };                  // ?
void addUnitPrice(PriceList* list, float from, float to) { addPrice(&list->prices, from, to, 1); }

struct Search { s32 at; u8 price; s32 wall; };                               // the cheapest place in one direction; wall: the nearest one in between that is dearer than the start
Search searchFrom(const ThrottlePrices& prices, s32 start, s32 end, s32 step) {
    const u8 begin = prices.price[start];
    Search found{start, begin, end};
    for (s32 i = start; i != end && found.price > 0;) {
        i += step;
        const u8 price = prices.price[i];
        if (price < found.price) found = {i, price, found.wall};
        else if (price > begin && (found.wall - i) * step > 0) found.wall = i;
    }
    return found;
}
s32 cheapest(const ThrottlePrices& prices, s32 start, s32 lowest, s32 highest) {
    const Search down = searchFrom(prices, start, lowest, -1), up = searchFrom(prices, start, highest, 1);
    if (down.price != up.price) return down.price < up.price ? down.at : up.at;
    if (down.price < prices.price[start]) return start - down.at < up.at - start ? down.at : up.at;
    // Nothing is cheaper. Then to the end that is nearer; with walls on the way the game compares them with the ends of the scale
    const bool hasNoWalls = down.wall == lowest && up.wall == highest;
    const bool takesDown = hasNoWalls ? start - down.wall < up.wall - start : down.wall < kPrices - 1 - up.wall;
    return takesDown ? down.wall : up.wall;
}
}  // namespace
void chooseThrottle(const ThrottlePrices* prices, float* throttle, float lowest, float highest) {
    if (!prices->isEmpty) {
        if (lowest >= highest) {
            *throttle = (lowest + highest) * 0.5f;
            return;
        }
        const auto index = [](float value) { return std::clamp(priceIndex(value, 0.5f), 0, kPrices - 1); };
        const s32 least = index(lowest), most = index(highest), now = std::clamp(index(*throttle), least, most);
        if (prices->price[now] == 0) return;
        *throttle = static_cast<float>(cheapest(*prices, now, least, most) - kMiddle) / kPerUnit;
    }
    *throttle = lowest > *throttle ? lowest : std::min(*throttle, highest);
}

// ---- rudder
float rudderFor(const Navigation* navigation, float headingError) {          // -1 .. 1
    constexpr float kStill = 0.4f;                                           // metres per second: below it the rudder does nothing
    const Ship* ship = navigation->ship.get();
    float rudder = std::clamp(-headingError / (ship->type->turnAngle * 1.2f), -1.0f, 1.0f);
    const float speed = speedAhead(ship);
    if (std::fabs(speed) < kStill) return 0.0f;
    rudder *= std::min(std::fabs(speed) - kStill, 1.0f);
    const bool isAstern = navigation->gear == kAstern, stillMovesOtherWay = isAstern ? speed > 0.0f : navigation->gear == kAhead && speed < 0.0f;
    return isAstern != stillMovesOtherWay ? -rudder : rudder;
}

namespace {
// ---- goal
void clearWay(Navigation* navigation) {
    for (PathPlan& plan : navigation->plans) {
        clearPlan(&plan);
        plan.slack = 0;
    }
    navigation->unknown2FC = navigation->isAtGoal = navigation->isAtNode = 0;
}
}  // namespace
void setGoal(Navigation* navigation, const Point* goal, bool keepsPlan, u8 stopsThere) {
    constexpr float kNewGoal = 50.0f, kNewPlan = 80.0f;                      // metres
    Steering& steering = navigation->steering;
    bool needsPlan = false;
    steering.throttleMode = 1;
    steering.unknown08 = 0;
    if (steering.mode == kGoToPoint || steering.mode == kGoToPointDirectly) {
        if (squareOf(*goal, steering.goal) > kNewGoal * kNewGoal) {
            navigation->unknown314 = 0.0f;
            navigation->isAtGoal = navigation->isAtNode = 0;
        }
        needsPlan = squareOf(*goal, steering.plannedGoal) > kNewPlan * kNewPlan;
    } else {
        clearWay(navigation);
        needsPlan = !keepsPlan;
    }
    steering.goal = *goal;
    steering.stopsThere = stopsThere;
    steering.mode = kGoToPoint;
    if (!needsPlan || keepsPlan) return;
    steering.plannedGoal = *goal;
    steering.plannedLength = lengthOf(*goal - navigation->place);
}
bool isStillAtGoal(Navigation* navigation, const Point* goal) {              // it was there, and the goal has not moved
    constexpr float kMoved = 50.0f;
    if (navigation->isAtGoal && squareOf(*goal, navigation->steering.goal) < kMoved * kMoved) return true;
    navigation->isAtGoal = 0;
    return false;
}
namespace {
bool isStillAtNode(Navigation* navigation, const Point* place) {
    constexpr float kMoved = 80.0f;
    const PathPlan* plan = navigation->plan.get();
    if (navigation->isAtNode && plan && squareOf(*place, plan->lastNode) < kMoved * kMoved) return true;
    navigation->isAtNode = 0;
    return false;
}
}  // namespace
float distanceToGoal(const void* task) {
    const ShipBrain* brain = static_cast<const Ref<ShipBrain>*>(task)[1].get();
    const Vec3 place = positionOf(brain->ship.get());                        // 9DB820: x and z only; a square sum of 1e-10 or less counts as 0 (no root taken)
    const float dx = place.x - brain->goal.x, dz = place.z - brain->goal.z, squares = dz * dz + dx * dx;
    return squares > 1e-10 ? std::sqrt(squares) : 0.0f;
}
namespace {
// a command's goal: a fixed place, or a place beside a unit that moves and turns with it
struct CommandGoal { u8 unknown00[0x14]; Ref<Unit> unit; Vec3 place; };
Vec3* commandGoal(const CommandGoal* goal, Vec3* out) {                       // the game reads the answer through the result, too
    const Vec3 place = goal->place;
    const Unit* unit = goal->unit.get();
    if (!unit) {
        *out = place;
        return out;
    }
    const Vec3 origin = positionOf(unit);
    const auto part = [&](const float* across, const float* up, float ahead) { return place.x * *across + place.y * *up + place.z * ahead; };
    out->x = part(&unit->axes[0][0], &unit->axes[1][0], unit->nose.x) + origin.x;
    out->y = part(&unit->axes[0][1], &unit->axes[1][1], unit->nose.y) + origin.y;
    out->z = part(&unit->axes[0][2], &unit->axes[1][2], unit->nose.z) + origin.z;
    return out;
}
}  // namespace
void keepInWorld(Point* place, float margin) {
    const WorldBox& world = owners::game<Ref<Game>>().get()->box;
    const auto limited = [](float value, float least, float most) { return least > value ? least : std::min(value, most); };
    place->x = limited(place->x, world.west + margin, world.east - margin);
    place->y = limited(place->y, world.south + margin, world.north - margin);
}
namespace {

// ---- orders to the helm
}  // namespace
void setThrottle(ShipTask* task, float throttle) {
    Steering& steering = task->brain->navigation.steering;
    steering.throttleMode = steering.unknown08 = 0;
    steering.throttle = std::clamp(throttle, -1.0f, 1.0f);
}
void holdHeadingAndStop(ShipTask* task) {
    ShipBrain* brain = task->brain.get();
    Navigation* navigation = &brain->navigation;
    Steering& steering = navigation->steering;
    const float heading = callVirtualFloat(brain->ship.get(), 20);
    if (steering.mode != kHoldHeading) {
        navigation->reversePause = navigation->unknown360 = 0.0f;
        steering.mode = kHoldHeading;
    }
    clearWay(navigation);
    steering.heading = angleBetween(heading, 0.0f);
    steering.throttleMode = steering.unknown08 = 0;
    steering.throttle = 0.0f;
}
void setStation(Navigation* navigation, const Station* station) {
    std::copy(station->values, station->values + 6, navigation->station.values);
    std::copy(station->flags, station->flags + 3, navigation->station.flags);
}
namespace {
void saveSteering(Navigation* navigation) {
    std::memcpy(&navigation->savedStation, &navigation->station, offsetof(Station, unknown1B));
    Steering& saved = navigation->savedSteering;
    const Steering& current = navigation->steering;
    std::memcpy(&saved, &current, offsetof(Steering, unknown21));
    saved.plannedGoal = current.plannedGoal;
    saved.plannedLength = current.plannedLength;
}
void restoreSteering(Navigation* navigation) {
    // The saved flags are bytes. Leave the padding after them alone.
    std::memcpy(&navigation->station, &navigation->savedStation, offsetof(Station, unknown1B));
    Steering& current = navigation->steering;
    const Steering& saved = navigation->savedSteering;
    std::memcpy(&current, &saved, offsetof(Steering, unknown21));
    current.plannedGoal = saved.plannedGoal;
    current.plannedLength = saved.plannedLength;
}
// the outer ship of a turning formation must go faster, the inner one slower: the part of its speed that is right for the leader
}  // namespace
float turnSpeedShare(float turnRate, float speed, float aside) {
    if (!(std::fabs(turnRate) > 0.0001f) || !(std::fabs(speed) > 1.0f)) return 1.0f;   // exe 9DAD03 / 9DAD2D: fcompi/comiss + jbe, NaN also returns 1
    const float radius = std::fabs(speed / turnRate);
    return (turnRate > 0.0f ? radius - aside : radius + aside) / radius;
}
namespace {

// ---- torpedoes
bool mayAvoidTorpedoes(const Navigation* navigation) {
    constexpr float kDeep = -15.0f;                                          // a submarine down there lets them pass
    const Ship* ship = navigation->ship.get();
    if (!ship || isKind(ship, static_cast<UnitKind>(kTorpedoBoat)) || positionOf(ship).y < kDeep || !navigation->avoidsTorpedoes) return false;
    struct Director { u8 unknown000[0x240]; u8 avoidsTorpedoes; };           // ? the player's setting
    const auto* director = call<const Director*>(::game::exe::fn::unitInstance::weaponDirectorDirect, ship);
    return director && director->avoidsTorpedoes;
}
void tickWarnings(ShipBrain* brain, float seconds) {
    constexpr s32 kCollision = 0x3F1, kTorpedo = 0x3F2;
    if (!(seconds >= brain->warningLeft)) {                                // 9DA8E8 jb: also when one of them is no number
        brain->warningLeft -= seconds;
        return;
    }
    brain->warningLeft += brain->warningInterval - seconds;
    const u8* flags = reinterpret_cast<const u8*>(brain);
    if (flags[kTorpedo]) playWarning(::game::exe::fn::shipAi::torpedoWarning, brain->ship.get());
    if (flags[kCollision]) playWarning(::game::exe::fn::shipAi::collisionWarning, brain->ship.get());
}

// ---- the forbidden zones near the ship. The list is made for a larger box, so that it lasts for some time
struct ZoneSearch { u8 isOn, unknown01[3]; Box box; s32 depth; u8 zones[0xC]; };
struct ZoneQuery { Point centre, half; s32 depth; };
AT(ZoneSearch, depth, 0x14); AT(ZoneSearch, zones, 0x18);
bool isInside(const Box& box, const Point& point) { return point.x >= box.least.x && point.x < box.most.x && point.y >= box.least.y && point.y < box.most.y; }
void refreshZones(ZoneSearch* search, const ZoneQuery* query) {
    constexpr float kLarger = 1.2f, kLeastHalf = 500.0f;
    if (!search->isOn) return;
    Box& box = search->box;
    if (search->depth == query->depth && isInside(box, query->centre + query->half) && isInside(box, query->centre - query->half)) return;
    const Point old = (box.most - box.least) * 0.5f;                         // it never gets smaller
    const Point half{std::max({query->half.x * kLarger, old.x, kLeastHalf}), std::max({query->half.y * kLarger, old.y, kLeastHalf})};
    box = {query->centre - half, query->centre + half};
    search->depth = query->depth;
    callVia<u32>(k3_00419FA0, ::game::exe::fn::avoidZoneSegmentList::setLayerAndClear, search->zones, {query->depth});
    callVia<u32>(k3_004224C0, ::game::exe::fn::avoidZoneSegmentList::refillFromManager, search->zones, {&box});
}
bool crossesZone(const ZoneSearch* search, const void* arc, float from, float to, u32 unknown) { return search->isOn && call(::game::exe::fn::shipAi::refreshZones, search->zones, {arc, from, to, unknown}) != 0; }

x32::Rep rows[] = {
    {0x9D56F0, "ai_ships", "addPrice", GAME_MEMBER(addPrice)},
    {0x9D57E0, "ai_ships", "crossesZone", GAME_MEMBER(crossesZone)},
    {0x9D67F0, "ai_ships", "addUnitPrice", GAME_MEMBER(addUnitPrice)},
    {0x9D6B40, "ai_ships", "chooseThrottle", GAME_MEMBER(chooseThrottle)},
    {0x9D7050, "ai_ships", "refreshZones", GAME_MEMBER(refreshZones)},
    {0x9DA0D0, "ai_ships", "restoreSteering", GAME_MEMBER(restoreSteering)},
    {0x9DA1D0, "ai_ships", "mayAvoidTorpedoes", GAME_MEMBER(mayAvoidTorpedoes)},
    {0x9DA250, "ai_ships", "rudderFor", GAME_MEMBER(rudderFor)},
    {0x9DA3B0, "ai_ships", "setStation", GAME_MEMBER(setStation)},
    {0x9DA4E0, "ai_ships", "clearWay", GAME_MEMBER(clearWay)},
    {0x9DA590, "ai_ships", "isStillAtNode", GAME_MEMBER(isStillAtNode)},
    {0x9DA610, "ai_ships", "isStillAtGoal", GAME_MEMBER(isStillAtGoal)},
    {0x9DA8D0, "ai_ships", "tickWarnings", GAME_MEMBER(tickWarnings)},
    {0x9DACD0, "ai_ships", "turnSpeedShare", GAME_STDCALL(turnSpeedShare)},
    {0x9DB6C0, "ai_ships", "keepInWorld", GAME_STDCALL(keepInWorld)},
    {0x9DB820, "ai_ships", "distanceToGoal", GAME_MEMBER(distanceToGoal)},
    {0x9DBCC0, "ai_ships", "commandGoal", GAME_MEMBER(commandGoal)},
    {0x9DBF90, "ai_ships", "setThrottle", GAME_MEMBER(setThrottle)},
    {0x9DDBC0, "ai_ships", "saveSteering", GAME_MEMBER(saveSteering)},
    {0x9DE050, "ai_ships", "setGoal", GAME_MEMBER(setGoal)},
    {0x9E00A0, "ai_ships", "holdHeadingAndStop", GAME_MEMBER(holdHeadingAndStop)},
};
extern "C" const x32::Fn k3a_009D7050 = GAME_MEMBER(refreshZones); extern "C" void k3_009D7050(x32::Cpu& c) { k3a_009D7050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA4E0 = GAME_MEMBER(clearWay); extern "C" void k3_009DA4E0(x32::Cpu& c) { k3a_009DA4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D67F0 = GAME_MEMBER(addUnitPrice); extern "C" void k3_009D67F0(x32::Cpu& c) { k3a_009D67F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA1D0 = GAME_MEMBER(mayAvoidTorpedoes); extern "C" void k3_009DA1D0(x32::Cpu& c) { k3a_009DA1D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA250 = GAME_MEMBER(rudderFor); extern "C" void k3_009DA250(x32::Cpu& c) { k3a_009DA250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA8D0 = GAME_MEMBER(tickWarnings); extern "C" void k3_009DA8D0(x32::Cpu& c) { k3a_009DA8D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DBCC0 = GAME_MEMBER(commandGoal); extern "C" void k3_009DBCC0(x32::Cpu& c) { k3a_009DBCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D56F0 = GAME_MEMBER(addPrice); extern "C" void k3_009D56F0(x32::Cpu& c) { k3a_009D56F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA0D0 = GAME_MEMBER(restoreSteering); extern "C" void k3_009DA0D0(x32::Cpu& c) { k3a_009DA0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA590 = GAME_MEMBER(isStillAtNode); extern "C" void k3_009DA590(x32::Cpu& c) { k3a_009DA590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DDBC0 = GAME_MEMBER(saveSteering); extern "C" void k3_009DDBC0(x32::Cpu& c) { k3a_009DDBC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
