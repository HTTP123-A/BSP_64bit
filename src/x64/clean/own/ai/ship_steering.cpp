// ship_steering.cpp - goal, heading, rudder and throttle of a ship that the computer steers.
#include "own/scene/map_edge.h"
#include "own/ai/driver_state.h"
#include "../shared/owners.h"
#include "own/weapons/director/state/settings.h"
#include "group.h"
#include "../shared/geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_navigation.h"

#include "navigation_finders.h"
#include "own/native64/marshal_warning_clock.h"
#include "own/native64/marshal_crowding.h"
#include "own/native64/marshal_throttle_costs.h"
#include "own/native64/marshal_steering_backup.h"
#include "own/native64/marshal_steering.h"
#include "own/native64/marshal_station.h"

namespace game::ai {
namespace {
struct WarningClockShell { u8 brain[offsetof(ShipBrain, warningInterval)]; float interval, left; };
struct CrowdingShell { u8 navigation[offsetof(ShipBrain, crowding) - offsetof(ShipBrain, navigation)]; float level, rises, falls; };
struct ThrottleCostsShell { std::array<u8, kPrices> price; u8 isEmpty; };
struct SteeringBackupShell {
    u8 navigation[offsetof(Navigation, shellSavedSteering)];
    Steering order;
    u8 between[offsetof(Navigation, shellSavedStation) - offsetof(Navigation, shellSavedSteering) - sizeof(Steering)];
    Station station;
};
struct SteeringBackup { Steering order; Station station; };

// The shells start at the base that the machine code uses, so that field scans see the real displacements.
struct SteeringShell { u8 navigation[offsetof(Navigation, shellSteering)]; Steering order; };
struct StationShell { u8 navigation[offsetof(Navigation, shellStation)]; Station station; };
using native64::Embedded;
using Warnings = Embedded<WarningClockShell, WarningClock, native64::WarningClockMarshal, 0>;
using Traffic = Embedded<CrowdingShell, Crowding, native64::CrowdingMarshal, 0>;
using Costs = Embedded<ThrottleCostsShell, ThrottleCosts, native64::ThrottleCostsMarshal, offsetof(Navigation, prices)>;
using Backup = Embedded<SteeringBackupShell, SteeringBackup, native64::SteeringBackupMarshal, 0>;
using Live = Embedded<SteeringShell, Steering, native64::SteeringMarshal, 0>;
using Place = Embedded<StationShell, Station, native64::StationMarshal, 0>;
const bool driverTwins = installRows<WarningClockShell, WarningClock, native64::WarningClockMarshal, Warnings>("brain")
    && installRows<CrowdingShell, Crowding, native64::CrowdingMarshal, Traffic>("navigation")
    && installRows<ThrottleCostsShell, ThrottleCosts, native64::ThrottleCostsMarshal, Costs>("navigation")
    && installRows<SteeringBackupShell, SteeringBackup, native64::SteeringBackupMarshal, Backup>("navigation")
    && installRows<SteeringShell, Steering, native64::SteeringMarshal, Live>("navigation")
    && installRows<StationShell, Station, native64::StationMarshal, Place>("navigation");
SteeringBackup& backupOf(const Navigation* nav) { return Backup::read(Backup::key(nav)); }
u32 backupKey(void* steering) { return native64::shellAddress(steering) - offsetof(Navigation, shellSteering); }
void seed(Steering& order) {                                                 // the constructor leaves both goals and the planned length untouched
    order.mode = order.throttleMode = order.requestedGear = 0;
    order.throttle = order.rudder = order.heading = 0;
    order.stopsThere = 1;
}
void seed(Station& station) {                                                // and the direction of the formation
    station.heading = station.speed = station.throttle = station.behind = 0.0f;
    station.goesAhead = 1;
    station.isKept = station.isFar = 0;
}
template <class Record> auto& fresh(void* steering) {                        // no owner of an object that lay here before
    Record::owners().drop(backupKey(steering));
    return Record::read(backupKey(steering));
}
}
Steering& steeringOf(const void* nav) { return Live::read(Live::key(nav)); }
Steering& ordersOf(const ShipBrain* brain) { return steeringOf(&brain->navigation); }
Station& stationOf(const void* nav) { return Place::read(Place::key(nav)); }
void startSteering(void* steering) { seed(fresh<Live>(steering)); }
void startStation(void* steering) { seed(fresh<Place>(steering)); }
WarningClock& startWarnings(void* brain, float interval) {
    auto& clock = *Warnings::owners().make(Warnings::key(brain));
    clock.interval = interval;
    return clock;
}
WarningClock& warningsOf(const void* brain) { return Warnings::read(Warnings::key(brain)); }
void endWarnings(void* brain) { Warnings::owners().drop(Warnings::key(brain)); }
void startCrowding(void* nav) { Traffic::owners().make(Traffic::key(nav)); }
Crowding& crowdingOf(const void* nav) { return Traffic::read(Traffic::key(nav)); }
ThrottleCosts& costsOf(const void* shell) { return Costs::read(native64::shellAddress(shell)); }
void startCosts(void* shell) { Costs::owners().make(native64::shellAddress(shell))->isEmpty = 1; }
void clearCosts(void* shell) {
    auto& costs = costsOf(shell);
    if (!costs.isEmpty) {
        costs.isEmpty = 1;
        costs.price.fill(0);
    }
}
void seedBackup(void* steering) { seed(fresh<Backup>(steering).order); }
void seedBackupStation(void* steering) { seed(Backup::read(backupKey(steering)).station); }
void endNavigation(void* nav) {
    Live::owners().drop(Live::key(nav));
    Place::owners().drop(Place::key(nav));
    Backup::owners().drop(Backup::key(nav));
    Costs::owners().drop(Costs::key(nav));
    Traffic::owners().drop(Traffic::key(nav));
}
}
namespace game::ai {
namespace {
s32 priceIndex(float throttle, float rounding) { return static_cast<s32>(throttle * kPerUnit + kMiddle + rounding); }

void addPrice(ThrottlePrices* shell, float from, float to, u8 price) {
    const s32 first = std::clamp(priceIndex(from, 0.0f), 0, kPrices - 1), last = std::clamp(priceIndex(to, 0.0f), 0, kPrices - 1);
    if (first > last) return;
    auto* prices = &costsOf(shell);
    prices->isEmpty = 0;
    for (s32 i = first; i <= last; ++i) prices->price[i] = static_cast<u8>(prices->price[i] + price);
}
struct PriceList { u32 unknown00; ThrottlePrices prices; };                  // ?
void addUnitPrice(PriceList* list, float from, float to) { addPrice(&list->prices, from, to, 1); }

struct Search { s32 at; u8 price; s32 wall; };                               // the cheapest place in one direction; wall: the nearest one in between that is dearer than the start
Search searchFrom(const ThrottleCosts& prices, s32 start, s32 end, s32 step) {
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
s32 cheapest(const ThrottleCosts& prices, s32 start, s32 lowest, s32 highest) {
    const Search down = searchFrom(prices, start, lowest, -1), up = searchFrom(prices, start, highest, 1);
    if (down.price != up.price) return down.price < up.price ? down.at : up.at;
    if (down.price < prices.price[start]) return start - down.at < up.at - start ? down.at : up.at;
    // Nothing is cheaper. Then to the end that is nearer; with walls on the way the game compares them with the ends of the scale
    const bool hasNoWalls = down.wall == lowest && up.wall == highest;
    const bool takesDown = hasNoWalls ? start - down.wall < up.wall - start : down.wall < kPrices - 1 - up.wall;
    return takesDown ? down.wall : up.wall;
}
}  // namespace
void chooseThrottle(const ThrottlePrices* shell, float* throttle, float lowest, float highest) {
    const auto* prices = &costsOf(shell);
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
    for (int i = 0; i < 2; ++i) {
        PathPlan& plan = planOfTwo(navigation, i);
        clearPlan(&plan);
        plan.slack = 0;
    }
    navigation->isReplanning = navigation->isAtGoal = navigation->isAtNode = 0;
}
}  // namespace
void setGoal(Navigation* navigation, const Point* goal, bool keepsPlan, u8 stopsThere) {
    constexpr float kNewGoal = 50.0f, kNewPlan = 80.0f;                      // metres
    Steering& steering = steeringOf(navigation);
    bool needsPlan = false;
    steering.throttleMode = 1;
    steering.requestedGear = 0;
    if (steering.mode == kGoToPoint || steering.mode == kGoToPointDirectly) {
        if (squareOf(*goal, steering.goal) > kNewGoal * kNewGoal) {
            navigation->untilGoalLook = 0.0f;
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
    steering.plannedLength = exactLength(*goal - navigation->place);
}
bool isStillAtGoal(Navigation* navigation, const Point* goal) {              // it was there, and the goal has not moved
    constexpr float kMoved = 50.0f;
    if (navigation->isAtGoal && squareOf(*goal, steeringOf(navigation).goal) < kMoved * kMoved) return true;
    navigation->isAtGoal = 0;
    return false;
}
namespace {
bool isStillAtNode(Navigation* navigation, const Point* place) {
    constexpr float kMoved = 80.0f;
    const PathPlan* plan = planOf(navigation);
    if (navigation->isAtNode && plan && squareOf(*place, plan->goal) < kMoved * kMoved) return true;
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
    const ::map::Edge& world = ::map::edgeOf(owners::game<Ref<Game>>().get());
    const auto limited = [](float value, float least, float most) { return least > value ? least : std::min(value, most); };
    place->x = limited(place->x, world.west + margin, world.east - margin);
    place->y = limited(place->y, world.south + margin, world.north - margin);
}
namespace {

// ---- orders to the helm
}  // namespace
// another way of steering begins: the way to the goal is dropped, the reverse gear may change at once
Steering& steerBy(Navigation* navigation, s32 mode) {
    Steering& steering = steeringOf(navigation);
    if (steering.mode != mode) {
        navigation->reversePause = navigation->unknown360 = 0.0f;
        steering.mode = mode;
    }
    clearWay(navigation);
    return steering;
}
void setThrottle(ShipTask* task, float throttle) {
    Steering& steering = ordersOf(task->brain.get());
    steering.throttleMode = steering.requestedGear = 0;
    steering.throttle = std::clamp(throttle, -1.0f, 1.0f);
}
void turnRudder(ShipBrain* brain, float rudder) { steerBy(&brain->navigation, 0).rudder = std::clamp(rudder, -1.0f, 1.0f); }
void setRudder(ShipTask* task, float rudder) { turnRudder(task->brain.get(), rudder); }
void holdHeadingNow(ShipBrain* brain, float heading) {
    Steering& steering = steerBy(&brain->navigation, kHoldHeading);
    steering.heading = wrapAngle(heading);                                 // 9DFF77: 605070, the remainder; not turn by turn
    steering.requestedGear = 0;
}
void holdHeading(ShipTask* task, float heading) { holdHeadingNow(task->brain.get(), heading); }
void holdHeadingAndStop(ShipTask* task) {
    ShipBrain* brain = task->brain.get();
    holdHeadingNow(brain, headingOf(brain->ship.get()));
    setThrottle(task, 0.0f);
}
void setStation(Navigation* navigation, const Station* station) { std::memcpy(&stationOf(navigation), station, offsetof(Station, unknown1B)); }
namespace {
// The flags are bytes: the padding after them stays alone.
void copyOrders(Steering& to, const Steering& from) {
    std::memcpy(&to, &from, offsetof(Steering, unknown21));
    to.plannedGoal = from.plannedGoal;
    to.plannedLength = from.plannedLength;
}
void saveSteering(Navigation* navigation) {
    SteeringBackup& saved = backupOf(navigation);
    std::memcpy(&saved.station, &stationOf(navigation), offsetof(Station, unknown1B));
    copyOrders(saved.order, steeringOf(navigation));
}
void restoreSteering(Navigation* navigation) {
    const SteeringBackup& saved = backupOf(navigation);
    std::memcpy(&stationOf(navigation), &saved.station, offsetof(Station, unknown1B));
    copyOrders(steeringOf(navigation), saved.order);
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
}  // namespace
bool mayAvoidTorpedoes(const Navigation* navigation) {
    constexpr float kDeep = -15.0f;                                          // a submarine down there lets them pass
    const Ship* ship = navigation->ship.get();
    if (!ship || isKind(ship, static_cast<UnitKind>(kTorpedoBoat)) || positionOf(ship).y < kDeep || !navigation->avoidsTorpedoes) return false;
    const auto* director = call<const void*>(::game::exe::fn::unitInstance::weaponDirectorDirect, ship);
    return director && ::weapons::director::shipSettingsOf(director).avoidsTorpedoes;   // the player's setting
}
namespace {
void tickWarnings(ShipBrain* brain, float seconds) {
    constexpr s32 kCollision = 0x3F1, kTorpedo = 0x3F2;
    auto& warnings = warningsOf(brain);
    if (!(seconds >= warnings.left)) {                                // 9DA8E8 jb: also when one of them is no number
        warnings.left -= seconds;
        return;
    }
    warnings.left += warnings.interval - seconds;
    const u8* flags = reinterpret_cast<const u8*>(brain);
    if (flags[kTorpedo]) playWarning(::game::exe::fn::shipAi::torpedoWarning, brain->ship.get());
    if (flags[kCollision]) playWarning(::game::exe::fn::shipAi::collisionWarning, brain->ship.get());
}

extern "C" const x32::Fn k3a_009DA4E0 = GAME_MEMBER(clearWay); extern "C" void k3_009DA4E0(x32::Cpu& c) { k3a_009DA4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D67F0 = GAME_MEMBER(addUnitPrice); extern "C" void k3_009D67F0(x32::Cpu& c) { k3a_009D67F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA1D0 = GAME_MEMBER(mayAvoidTorpedoes); extern "C" void k3_009DA1D0(x32::Cpu& c) { k3a_009DA1D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA250 = GAME_MEMBER(rudderFor); extern "C" void k3_009DA250(x32::Cpu& c) { k3a_009DA250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA8D0 = GAME_MEMBER(tickWarnings); extern "C" void k3_009DA8D0(x32::Cpu& c) { k3a_009DA8D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DBCC0 = GAME_MEMBER(commandGoal); extern "C" void k3_009DBCC0(x32::Cpu& c) { k3a_009DBCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D56F0 = GAME_MEMBER(addPrice); extern "C" void k3_009D56F0(x32::Cpu& c) { k3a_009D56F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA0D0 = GAME_MEMBER(restoreSteering); extern "C" void k3_009DA0D0(x32::Cpu& c) { k3a_009DA0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA590 = GAME_MEMBER(isStillAtNode); extern "C" void k3_009DA590(x32::Cpu& c) { k3a_009DA590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E0040 = GAME_MEMBER(holdHeading); extern "C" void k3_009E0040(x32::Cpu& c) { k3a_009E0040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DDBC0 = GAME_MEMBER(saveSteering); extern "C" void k3_009DDBC0(x32::Cpu& c) { k3a_009DDBC0(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9D56F0, "ai_ships", "addPrice", k3a_009D56F0},
    {0x9D67F0, "ai_ships", "addUnitPrice", k3a_009D67F0},
    {0x9D6B40, "ai_ships", "chooseThrottle", GAME_MEMBER(chooseThrottle)},
    {0x9DA0D0, "ai_ships", "restoreSteering", k3a_009DA0D0},
    {0x9DA1D0, "ai_ships", "mayAvoidTorpedoes", k3a_009DA1D0},
    {0x9DA250, "ai_ships", "rudderFor", k3a_009DA250},
    {0x9DA3B0, "ai_ships", "setStation", GAME_MEMBER(setStation)},
    {0x9DA4E0, "ai_ships", "clearWay", k3a_009DA4E0},
    {0x9DA590, "ai_ships", "isStillAtNode", k3a_009DA590},
    {0x9DA610, "ai_ships", "isStillAtGoal", GAME_MEMBER(isStillAtGoal)},
    {0x9DA8D0, "ai_ships", "tickWarnings", k3a_009DA8D0},
    {0x9DACD0, "ai_ships", "turnSpeedShare", GAME_STDCALL(turnSpeedShare)},
    {0x9DB6C0, "ai_ships", "keepInWorld", GAME_STDCALL(keepInWorld)},
    {0x9DB820, "ai_ships", "distanceToGoal", GAME_MEMBER(distanceToGoal)},
    {0x9DBCC0, "ai_ships", "commandGoal", k3a_009DBCC0},
    {0x9DBF90, "ai_ships", "setThrottle", GAME_MEMBER(setThrottle)},
    {0x9DDBC0, "ai_ships", "saveSteering", k3a_009DDBC0},
    {0x9DE050, "ai_ships", "setGoal", GAME_MEMBER(setGoal)},
    {0x9DFF40, "ai_ships", "holdHeadingNow", GAME_MEMBER(holdHeadingNow)},
    {0x9DFFB0, "ai_ships", "setRudder", GAME_MEMBER(setRudder)},
    {0x9E0040, "ai_ships", "holdHeading", k3a_009E0040},
    {0x9E00A0, "ai_ships", "holdHeadingAndStop", GAME_MEMBER(holdHeadingAndStop)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
