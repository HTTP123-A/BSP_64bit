// captain_moves.cpp - what the computer's captain does in the states that are not an attack: cruise, stop, follow, go to a place or along a path.
#include "own/ships/depth_speed.h"
#include "own/ships/lever_rates.h"
#include "../shared/owners.h"
#include "ship_navigation.h"
#include "path_corner.h"
#include "own/ships/yaw_law.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
bool hasReached(CaptainState* state, const Point* goal) { return callVirtual<bool>(state, 11, {goal}); }
void avoid(ShipBrain* brain, AvoidSide whom, bool torpedoes) {
    brain->navigation.avoidsShips = whom != kAvoidNobody;
    brain->navigation.avoids = whom;
    brain->navigation.avoidsTorpedoes = torpedoes;
}

// ---- cruise: as the player or an order says. In a player's hands the captain only keeps ready to take over
struct CruiseState : CaptainState { float throttle, rudder; };               // what the ship did when the captain took over; below -10 = not known yet
constexpr float kNotKnown = -99.0f;
bool keepsItsWay(const Ship* ship) { return ship->unknown184 != 0; }         // ? the player sits at a gun
void copyPlayer(CruiseState* state) {
    ShipBrain* brain = state->task.brain.get();
    Ship* ship = brain->ship.get();
    avoid(brain, kAvoidNobody, false);
    brain->navigation.isSteeredByPlayer = brain->unknownB38 = 1;
    ship->speedOrder->isSet = -1.0f;
    state->throttle = state->rudder = kNotKnown;
    setRudder(&state->task, ::ships::controlsOf(ship).lastRudder);
    setThrottle(&state->task, ::ships::controlsOf(ship).lastThrottle);
    call(::game::exe::fn::director::latchCruise, brain->director, {::ships::controlsOf(ship).lastRudder, headingOf(ship), ::ships::controlsOf(ship).lastThrottle});                                 // the order for the time after
}
void keepWay(CruiseState* state) {
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    avoid(brain, kAvoidNobody, false);
    brain->unknownB38 = 1;
    if (state->throttle < -10.0f) {
        state->throttle = ::ships::controlsOf(ship).lastThrottle;
        state->rudder = isKind(ship, static_cast<UnitKind>(kTorpedoBoat)) ? 0.0f : ::ships::controlsOf(ship).lastRudder;
    }
    setRudder(&state->task, state->rudder);
    setThrottle(&state->task, state->throttle);
}
void stepCruise(CruiseState* state, float) {
    constexpr float kLeastThrottle = 0.05f, kLeastSpeed = 1.0f;              // slower than that a heading cannot be held
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    if (!ship || !ship->bridge) return;
    if (!isLedByComputer(ship->bridge->unit.get())) return copyPlayer(state);
    if (keepsItsWay(ship)) return keepWay(state);
    const Director* director = brain->director.get();
    float throttle = callFloat(::game::exe::fn::ai::stepCruiseCall, director);
    const float speed = std::fabs(speedAhead(ship));
    if (ship->speedOrder->isSet >= 0.0f) throttle = ::ships::throttleForSpeed(ship, ship->speedOrder->speed, callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship));   // ours [realism] sub_speed: at its depth
    avoid(brain, kAvoidAll, callVia<bool>(k3_00521E70, ::game::exe::fn::entity::computerHolds, ship, {0}));
    if (!call<bool>(::game::exe::fn::ai::theCall, director)) setRudder(&state->task, callFloat(::game::exe::fn::ai::theCall2, director));                      // the order is a rudder, not a heading
    else if (std::fabs(throttle) > kLeastThrottle || speed > kLeastSpeed) holdHeading(&state->task, callFloat(::game::exe::fn::ai::stepCruiseCall2, director));
    else setRudder(&state->task, 0.0f);
    setThrottle(&state->task, throttle);
}

// ---- stop
struct StopState : CaptainState { u8 isSlowing; };
void stepStop(StopState* state, float) {
    constexpr float kStill = 0.4f;                                           // metres per second
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    if (isOutsideMap(positionOf(ship))) {                                    // not there: back to the middle of the map
        const Point middle{0.0f, 0.0f};
        return setGoal(&brain->navigation, &middle, false, 1);
    }
    holdHeading(&state->task, headingOf(ship));
    setThrottle(&state->task, 0.0f);
    if (state->isSlowing && std::fabs(speedAhead(ship)) < kStill) state->isSlowing = 0;
    avoid(brain, state->isSlowing ? kAvoidAll : kAvoidNobody, true);
}

// ---- follow: keep the place in a formation
struct FollowState : CaptainState {
    u8 isFar, unknown09[3];
    Point station, goal, direction;                                          // direction: where the formation goes
    float heading, speed;
    u8 goesAhead, unknown2D[3];
    float halfLength;
};
AT(FollowState, station, 0xC); AT(FollowState, direction, 0x1C); AT(FollowState, speed, 0x28); AT(FollowState, halfLength, 0x30);
struct StationPoint { Point place, direction; float turnRate, aside, distance; };                                     // ? the last one: to the place, metres
Point offLand(const ForbiddenZones* zones, const Point& place) { return nearestWater(zones, place, 20.0f); }
void updateStation(FollowState* state) {
    const ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    const Formation* formation = formationOf(ship);
    if (!formation) return;
    const auto* leader = static_cast<const Ship*>(formation->leader.get());
    StationPoint point;
    call(::game::exe::fn::unitGroup::stationPointFor, formation, {ship, &point, 1.0f, 1.0f});
    const float sign = state->goesAhead ? 1.0f : -1.0f;
    const auto* zones = callVirtual<const ForbiddenZones*>(ship, 134);
    state->station = point.place;
    state->direction = point.direction;
    state->halfLength = ship->halfLength * 0.5f;
    const float speed = speedAhead(leader);
    state->goal = offLand(zones, point.place + point.direction * (sign * state->halfLength));
    const Point ahead = state->goal + point.direction * (sign * turnRadius(brain->type.get()) * 1.5f), free = offLand(zones, ahead);
    if (squareOf(free, ahead) > 1.0f) {                                      // land ahead: turn towards the water
        const Point way = (free - state->goal) * sign;
        const float length = lengthOf(way);
        state->direction = length > 0.0f ? way * (1.0f / length) : way;
    }
    state->heading = headingOf(state->direction);
    // near its place the ship goes as fast as the turn asks; far away as the order of the turn says
    const float close = turnSpeedShare(callFloatVia(k3_00811940, ::game::exe::fn::unitInstance::getCurrentCommandYawRate, leader), speed, point.aside), away = turnSpeedShare(point.turnRate, speed, point.aside);
    const float share = ramp(point.distance, 0.0f, close, 400.0f, away);
    state->speed = share * speed;
    callVia<u32>(k3_0070D100, ::game::exe::fn::unitGroup::publishMemberSpeed, formation, {ship, ::ships::speedAtDepth(ship, callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship)) * 1.25f / std::max(share, 0.25f)});                    // the formation waits for its slowest ship; ours [realism] sub_speed: at its depth
}
void noticeDistance(FollowState* state, const Point& place) {                // in two steps, so that it does not change all the time
    const float reach = turnRadius(state->task.brain->type.get()) * 2.5f, square = squareOf(place, state->goal);
    if (state->isFar) state->isFar = !(square < reach * reach);
    else state->isFar = square > 2.0f * reach * reach;
}
void passAside(FollowState* state, const Point& place) {                     // its place lies behind: turn round it, not on the spot
    const Point way = state->goal - place, direction = state->direction, side{-direction.y, direction.x};
    const float ahead = dot(way, direction);
    if (ahead >= 0.0f) return;
    const float step = std::min(-ahead, turnRadius(state->task.brain->type.get())) * 1.5f;
    state->goal = state->goal + side * (dot(side, way) < 0.0f ? step : -step);
}
void stepFollow(FollowState* state, float) {
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    const Formation* formation = formationOf(ship);
    const Unit* leader = formation ? formation->leader.get() : nullptr;
    if (!leader || !isKind(leader, kShip)) return;
    const float speed = speedAhead(static_cast<const Ship*>(leader));
    if (state->goesAhead ? speed <= -1.0f : speed >= 0.0f) state->goesAhead = !state->goesAhead;
    call(::game::exe::fn::shipAi::followUpdateFormationPoint, state);
    const Point place = mapPoint(positionOf(ship));
    noticeDistance(state, place);
    if (state->isFar) passAside(state, place);
    setGoal(&brain->navigation, &state->goal, false, 1);
    Station station{{0, 0}, 0, 0, 0, 0, 1, 1, state->isFar, 0};
    if (!state->isFar) station = {state->direction, state->heading, state->speed, 0.0f, state->halfLength * 1.25f, state->goesAhead, 1, 0, 0};
    setStation(&brain->navigation, &station);
}

// ---- go to a place, or along a path
struct PathCursor;
const PathCursor* pathOf(const ShipBrain* brain) { return call<const PathCursor*>(::game::exe::fn::planes::pathOfOrder, brain->director, {0}); }
bool isOnLastLeg(const ShipBrain* brain) { return callVia<bool>(k3_007ADC60, ::game::exe::fn::entityCommand::isOnFinalLeg, pathOf(brain)); }
bool isInsideTargetBase(const ShipTask* task, Point place, u32 order) {                 // the order was: to a headquarters
    const Director* director = task->brain->director.get();
    const Unit* target = firstOrder(director) == order ? unitOf(ordersOf(director).slots[0].target) : nullptr;
    if (!target || !isKind(target, kHeadquarters)) return false;
    const float distance = lengthOf(place - mapPoint(positionOf(target)));
    const float radius = static_cast<float>(static_cast<const Headquarters*>(target)->captureRadius) - task->brain->ship->halfLength;
    return distance < radius;
}
void finishOrder(ShipTask* task, u32 order) {
    const ShipBrain* brain = task->brain.get();
    const OwnedString result("finished");                                    // for the mission script
    const Target nothing{0, 0, 0, {}, nowhere(), 0.0f};
    callVia<u32>(k3_00984300, ::game::exe::fn::missionScript::reportOrder, owners::missionEvents<Ref<void>>(), {brain->ship, &nothing, order, &result});
    endOrder(brain->director.get(), order);
    holdHeadingAndStop(task);
}
void stepGoTo(CaptainState* state, float) {
    ShipBrain* brain = state->task.brain.get();
    const Point place = mapPoint(positionOf(brain->ship.get()));
    brain = state->task.brain.get();
    const Point goal = mapPoint(brain->goal);
    const bool isLast = isOnLastLeg(brain);
    setGoal(&state->task.brain->navigation, &goal, false, isLast);
    if ((hasReached(state, &goal) && isLast) || isInsideTargetBase(&state->task, place, ::game::exe::var::ai::moveOrder)) finishOrder(&state->task, ::game::exe::var::ai::moveOrder);
}
// ours (path_corner.h): goes on where the game's own test of a point (director_run.cpp walksPath) would leave the ship circling for ever
struct CursorView { u32 table, source; s32 index, mode; u8 goesOnward; };     // of 0x7ADCC0
void passMissedCorner(ShipBrain* brain) {
    const Ship* ship = brain->ship.get();
    const Navigation& navigation = brain->navigation;
    if (!ship || navigation.gear != kAhead || !navigation.goesAhead) return;
    const PathCursor* path = pathOf(brain);
    if (callVia<bool>(k3_007ADC30, ::game::exe::fn::entityCommand::slotHasNoLegs, path) || isOnLastLeg(brain)) return;
    const float limit = navigation.rudderLimit > 0.0f ? std::min(navigation.rudderLimit, 1.0f) : 1.0f;                 // less than 1 for the leader of a formation
    const float circle = corner::circleOf(speedAhead(ship), ::ships::yaw::rateOf(ship, limit, speedAhead(ship)));   // never yawRateNow: with the helm hard over it answers for the real rudder, still near midships (a circle of km: flights CC, TC)
    const float reach = corner::reachOf(ship->halfLength, turnRadius(brain->type.get()));                              // halfLength: the whole length, as walksPath reads it
    const auto& cursor = *reinterpret_cast<const CursorView*>(path);
    Vec3 next;
    const Point way = mapPoint(*callVirtual<const Vec3*>(path, 1, {&next, -1})) - mapPoint(positionOf(ship));
    if (!corner::goesOn(way.x, way.y, headingOf(static_cast<const Unit*>(ship)), circle, reach, corner::isHome(cursor.mode, cursor.index, cursor.goesOnward != 0))) return;
    callVirtual<u32>(path, 2, {call<s32>(::game::exe::fn::scene::EntityCommand_PathCursorNextIndex, path)});            // as the game goes on (0x7ADFDF)
}
struct PathState : CaptainState { u8 isDone; };
void stepPath(PathState* state, float) {
    ShipBrain* brain = state->task.brain.get();
    if (state->isDone || callVia<bool>(k3_007ADC30, ::game::exe::fn::entityCommand::slotHasNoLegs, pathOf(brain))) {              // without points it counts as done
        if (isOnLastLeg(brain)) return holdHeadingAndStop(&state->task);
        state->isDone = 0;
    }
    passMissedCorner(brain);
    Vec3 next;
    const Point goal = mapPoint(*callVirtual<const Vec3*>(pathOf(brain), 1, {&next, -1}));
    const Point place = mapPoint(positionOf(state->task.brain->ship.get()));
    const bool isLast = isOnLastLeg(state->task.brain.get());
    brain = state->task.brain.get();
    if (!isLast) brain->navigation.unknown300 = 1.0f;
    setGoal(&state->task.brain->navigation, &goal, false, isLast);
    if (!(hasReached(state, &goal) && isOnLastLeg(state->task.brain.get())) && !isInsideTargetBase(&state->task, place, ::game::exe::var::ai::followPath)) return;
    state->isDone = 1;
    finishOrder(&state->task, ::game::exe::var::ai::followPath);
}

x32::Rep rows[] = {
    {0x9DF2D0, "ai_ships", "updateStation", GAME_MEMBER(updateStation)},
    {0x9E1170, "ai_ships", "stepCruise", GAME_MEMBER(stepCruise)},
    {0x9E14C0, "ai_ships", "stepStop", GAME_MEMBER(stepStop)},
    {0x9E1610, "ai_ships", "stepFollow", GAME_MEMBER(stepFollow)},
    {0x9E5770, "ai_ships", "stepGoTo", GAME_MEMBER(stepGoTo)},
    {0x9E59C0, "ai_ships", "stepPath", GAME_MEMBER(stepPath)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
