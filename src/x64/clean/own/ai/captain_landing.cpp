// captain_landing.cpp - a landing ship of the computer: to a free place on the beach of a headquarters, then straight on to the sand.
#include "ship_navigation.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
struct LandingPlace { u8 unknown000[0x220]; Ref<Unit> base; };
struct LandingShip : Ship { u8 unknown101C[0x1E4]; Ref<LandingPlace> landingPlace; };
AT(LandingShip, landingPlace, 0x1200); AT(LandingPlace, base, 0x220);
struct LandState : CaptainState {
    float patience, untilSearch;                                             // seconds
    u8 isLanding, goesStraight, unknown12[2];
    float heading;
    Vec3 goal;
};
AT(LandState, untilSearch, 0xC); AT(LandState, heading, 0x14); AT(LandState, goal, 0x18);
const LandingShip* landingShipOf(const ShipBrain* brain) {
    const Ship* ship = brain->ship.get();
    return ship && isKind(ship, static_cast<UnitKind>(kLandingShip)) ? static_cast<const LandingShip*>(ship) : nullptr;
}
void enterLand(LandState* state) {
    const ShipBrain* brain = state->task.brain.get();
    const LandingShip* ship = landingShipOf(brain) ? landingShipOf(brain) : nullptr;   // 9E18FC, 9E1919: asked twice
    state->patience = ship ? callVirtualFloat(ship, 146) : 0.0f;
    state->untilSearch = 1.0f;
    state->isLanding = 0;
    callVia<u32>(k3_0092BD70, ::game::exe::fn::unitController::setCollisionGroup, call<void*>(::game::exe::fn::unitInstance::getPartsObject, brain->ship), {0});                 // ? it may touch the land
}
const LandingPlace* choosePlace(LandState* state, float seconds) {           // null = no place needed or none free
    const ShipBrain* brain = state->task.brain.get();
    const LandingShip* ship = landingShipOf(brain);
    if (!ship) return nullptr;
    const LandingPlace* place = ship->landingPlace.get();
    const void* user = place ? callVia<const void*>(k3_006AC220, ::game::exe::fn::ai::buildingPadOccupant, place) : nullptr;
    if (user && user != ship) {                                              // somebody else is on it
        place = nullptr;
        state->untilSearch = -1.0f;
    }
    if (state->isLanding) return place;
    state->untilSearch -= seconds;
    if (state->untilSearch >= 0.0f && place) return place;
    state->untilSearch = randomBetween(3.0f, 5.0f);
    const Unit* base = place ? place->base.get() : nullptr;
    if (!base && brain->target && isKind(brain->target.get(), kHeadquarters)) base = brain->target.get();
    const auto* free = base ? callVia<const LandingPlace*>(k3_006F2E60, ::game::exe::fn::commandBuilding::findPadForUnit, base, {ship, 0}) : nullptr;
    if (!free || free == place) return place;
    call(::game::exe::fn::commandBuilding::releasePadUnderLock, base, {ship, free});                                      // take it
    return free;
}
Point approachOf(const LandingPlace* place, const Ship* ship) {
    constexpr float kBefore = 200.0f;
    struct Depths { u8 unknown000[0x570]; s32 zones; };                      // ?
    Vec3 point;
    const s32 zones = reinterpret_cast<const Depths*>(ship->type.get())->zones;
    return mapPoint(*call<const Vec3*>(::game::exe::fn::shipAi::landPadApproachPoint, place, {&point, &positionOf(ship), zones, kBefore}));
}
void setGoalOf(LandState* state, const Point& goal) { state->goal = {goal.x, 0.0f, goal.y}; }
void goToBeach(LandState* state, Point goal, const Point& place, float seconds) {
    constexpr float kLeastReach = 300.0f, kNear = 12000.0f;                  // metres; square metres
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    goal = nearestWater(deepZonesOf(ship->type.get()), goal, 10.0f);
    brain->navigation.avoidsShips = 1;
    setGoal(&brain->navigation, &goal, false, 0);
    brain->navigation.avoids = kAvoidAll;
    setGoalOf(state, goal);
    const float square = squareOf(place, goal), reach = std::max(callFloat(::game::exe::fn::unit::turnCircleRadiusAtThrottle, ship, {1.0f}) * 2.0f, kLeastReach);
    if (square < reach * reach && (callVirtual<bool>(state, 11, {&goal}) || isStillAtGoal(&brain->navigation, &goal) || square < kNear)) state->isLanding = 1;
    brain->mostThrottle = 1.0f;
    if (state->patience <= -1.0f) return;
    state->patience -= seconds;
    brain->mostThrottle = ramp(state->patience, -1.0f, 1.0f, 0.0f, 0.0f);    // waits before the beach until its patience is out
}
void runAshore(LandState* state, const Point& goal, const Point& place) {
    ShipBrain* brain = state->task.brain.get();
    state->untilSearch = 99.0f;
    brain->navigation.avoidsShips = 0;
    brain->navigation.avoids = kAvoidNobody;
    if (state->goesStraight) setGoalOf(state, place + directionTo(state->heading) * 100.0f);
    else {
        state->heading = headingOf(goal - place);
        state->goesStraight = squareOf(goal, place) < 100.0f * 100.0f;
    }
    const float error = std::fabs(angleBetween(headingOf(brain->ship.get()), state->heading)), throttle = ramp(error, kPi / 12.0f, 1.0f, kPi / 4.0f, 0.5f);
    holdHeading(&state->task, state->heading);
    setThrottle(&state->task, throttle);
    brain->mostThrottle = throttle;
}
void stepLand(LandState* state, float seconds) {
    constexpr float kRunFrom = 350.0f, kLooksAt = kPi / 4.0f;
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    const Point place = mapPoint(positionOf(ship));
    Point goal = mapPoint(brain->goal);
    const LandingPlace* beach = choosePlace(state, seconds);
    brain->navigation.unknown300 = 1.0f;
    if (beach) {
        goal = approachOf(beach, ship);
        state->goesStraight = 0;
    }
    setGoalOf(state, goal);
    if (!state->isLanding && squareOf(goal, place) < kRunFrom * kRunFrom && std::fabs(angleBetween(headingOf(ship), headingOf(goal - place))) < kLooksAt) state->isLanding = 1;
    if (state->isLanding) runAshore(state, goal, place);
    else goToBeach(state, goal, place, seconds);
}

x32::Rep rows[] = {
    {0x9E18D0, "ai_ships", "enterLand", GAME_MEMBER(enterLand)},
    {0x9E1950, "ai_ships", "stepLand", GAME_MEMBER(stepLand)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
