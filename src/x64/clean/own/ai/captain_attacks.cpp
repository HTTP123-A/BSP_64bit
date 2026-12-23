// captain_attacks.cpp - attacks in which the ship itself goes to the target: ramming, depth charges, and the choice between the ways to attack.
#include "own/ai/ranges.h"
#include "own/ships/lever_rates.h"
#include "ship_navigation.h"
#include "own/ships/sub_realism.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
// ---- ramming: first to the place where they meet, then straight at it
struct RamState : CaptainState { u8 runsStraight; };
void enterRam(RamState* state) {
    constexpr float kReplanAfter = 35.0f;                                    // metres that the goal moves
    const Navigation& navigation = state->task.brain->navigation;
    for (int i = 0; i < 2; ++i) planOfTwo(&navigation, i).goalSquare = kReplanAfter * kReplanAfter;
    state->runsStraight = 0;
}
Point meetingPoint(const Unit* target, const Point& way, float distance, const Ship* ship) {
    constexpr float kLeastSpeed = 0.4f, kMostSeconds = ranges::leadSeconds, kEarly = 2.0f;
    const Point before = mapPoint(velocityOf(target)), direction = distance > 0.0f ? Point{way.x / distance, way.y / distance} : way;   // guard: 9E20FB, 9E2103 divide by distance 0, the goal becomes not-a-number
    const float closing = std::max(dot(mapPoint(velocityOf(ship)) - before, direction), kLeastSpeed);
    const Point velocity = mapPoint(velocityOf(target));                    // 9E21CD: the target is asked again
    return mapPoint(positionOf(target)) + velocity * std::clamp(distance / closing - kEarly, 0.0f, kMostSeconds);
}
void ram(RamState* state) {
    constexpr float kStraightFrom = 250.0f, kStraightTo = 300.0f;            // metres
    ShipBrain* brain = state->task.brain.get();
    Navigation& navigation = brain->navigation;
    const Unit* target = brain->target.get();
    const Ship* ship = brain->ship.get();
    const Point place = mapPoint(positionOf(ship)), way = mapPoint(positionOf(target)) - place;
    const float distance = lengthOf(way);
    if (distance > kStraightTo) state->runsStraight = 0;
    const Point goal = meetingPoint(target, way, distance, ship);
    navigation.avoids = ship->side;
    navigation.avoidsShips = !state->runsStraight;
    if (state->runsStraight) {
        holdHeadingNow(brain, headingOf(goal - place));
        brain->mostThrottle = 1.0f;
        return;
    }
    setGoal(&navigation, &goal, false, 0);
    if (isStillAtGoal(&navigation, &goal) && distance < kStraightFrom) state->runsStraight = 1;
}
void stepKamikaze(RamState* state, float) {
    ShipBrain* brain = state->task.brain.get();
    if (brain->target) return ram(state);
    holdHeading(&state->task, headingOf(brain->ship.get()));
    brain->mostThrottle = 1.0f;
}
void stepRam(RamState* state, float) {
    if (state->task.brain->target) ram(state);
    else holdHeadingAndStop(&state->task);
}

// ours [realism] sub_ai (ships/sub_realism.h section 5): farther than the run-in the escort closes at HuntKn at most, below the speed at
// which its sonar goes deaf; then full speed over the place. mostThrottle caps the way (the throttle ceiling 9F4DA0); a lower one stays
void huntSlowly(ShipBrain* brain, float range) {
    const ShipClass* type = brain->type.get();
    if (!type) return;
    const float cap = sub_realism::huntThrottle(range, type->topSpeed, sub_realism::numbers().runIn);
    if (cap < 1.0f && cap < brain->mostThrottle)
        sub_realism::tell(sub_realism::kEvHunt, gameTime(), "escort %.0f m from the contact: at most %.0f kn until %.0f m", range, sub_realism::numbers().huntKn, sub_realism::numbers().runIn);
    brain->mostThrottle = std::min(brain->mostThrottle, cap);
}

// ---- a submarine below: over the place, then in a circle while the depth charges fall
struct CircleState : CaptainState { float turned; u8 circles, unknown0D[3]; float room; };                             // radians; room: in turn radii
void enterCircle(CircleState* state) {
    state->room = 2.5f;
    state->circles = 1;
    state->turned = 0.0f;
}
void countCircle(CircleState* state, const Point& way, float seconds) {
    const ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    const ShipClass* type = brain->type.get();
    if (state->circles) {
        state->turned += std::fabs(callFloat(::game::exe::fn::helm::yawRate, type, {::ships::controlsOf(ship).rudder, callVirtualFloat(ship, 14), 1.0f}) * seconds);                          // its turn rate
        if (state->turned > 2.0f * kPi) state->circles = 0;                  // once round: go away and come back
        return;
    }
    if (lengthOf(way) <= state->room * turnRadius(type)) return;
    state->circles = 1;
    state->room *= 1.5f;
    state->turned = 0.0f;
}
void stepCircle(CircleState* state, float seconds) {                       // as the exe (9E26C0)
    constexpr float kLeastNear = 300.0f, kNearAway = 200.0f, kAside = 1.5f, kMostTurn = 1.0f;  // metres, metres, radians, radians
    ShipBrain* brain = state->task.brain.get();
    const Unit* target = brain->target.get();
    if (!target) return holdHeadingAndStop(&state->task);
    const Ship* ship = brain->ship.get();
    const Point own = mapPoint(positionOf(ship));
    Point goal = mapPoint(positionOf(target));
    float lead = static_cast<float>(static_cast<double>(positionOf(target).y) / -10.0);  // seconds a depth charge sinks to it, at least 3
    const Vec3 velocity = velocityOf(target);
    if (3.0 > lead) lead = 3.0f;
    goal = {goal.x + static_cast<float>(lead * velocity.x), goal.y + static_cast<float>(lead * velocity.z)};
    keepInWorld(&goal, 10.0f);
    const Point way = goal - own;
    const float heading = static_cast<float>(std::atan2(static_cast<double>(way.x), static_cast<double>(way.y)));
    if (!state->circles) callFloat(::game::exe::fn::math::addWrappedAngle, 0, {heading, kPi});   // the exe asks and drops the answer
    float reach = static_cast<float>(turnRadius(brain->type.get()) * 1.5);
    if (300.0 > reach) reach = kLeastNear;
    const float error = callFloat(::game::exe::fn::math::turnBetween, 0, {heading, headingOf(ship)});
    const float aside = error > 0.0f ? error : -0.0f - error;
    if (!state->circles || !(kAside > aside)) reach = kNearAway;
    const float square = static_cast<float>(static_cast<double>(way.x) * way.x + static_cast<double>(way.y) * way.y);
    if (square > static_cast<double>(reach) * reach || (aside > kAside && !state->circles)) {
        ordersOf(brain).throttleMode = 1;
        setGoal(&brain->navigation, &goal, false, 0);
    } else {
        const float off = callFloat(::game::exe::fn::math::turnBetween, 0, {heading, headingOf(ship)});
        float wanted = heading;
        if (off > kMostTurn) wanted = callFloat(::game::exe::fn::math::addWrappedAngle, 0, {headingOf(ship), kMostTurn});
        else if (-kMostTurn > off) wanted = callFloat(::game::exe::fn::math::addWrappedAngle, 0, {headingOf(ship), -kMostTurn});
        holdHeading(&state->task, wanted);
        brain->mostThrottle = state->circles ? callFloat(::game::exe::fn::math::rampThroughTwo, 0, {kPi / 18.0f, 1.0f, kPi / 3.0f, 0.5f, off > 0.0f ? off : -0.0f - off}) : 1.0f;
    }
    if (sub_realism::settings().ai) huntSlowly(brain, std::sqrt(square));   // ours: the contact is held, the sonar must hear
    countCircle(state, way, seconds);
}

// ---- depth charges on a place that is only guessed
struct SearchState : CaptainState { float distance, chargesLeft, elapsed; };                                           // metres at the start; seconds
void dropDepthCharges(const CaptainState* state) {
    constexpr s32 kGun = 0x24, kDepthCharge = 8;
    struct Thrower : Unit { u8 unknown30C[0xE8]; Ref<s32> type; };
    for (Unit* part = state->task.brain->ship->firstPart.get(); part; part = part->nextPart.get())
        if (isKind(part, static_cast<UnitKind>(kGun)) && static_cast<const Thrower*>(part)->type.get()[0x20] == kDepthCharge) callVirtual(part, 124);
}
void enterSearch(SearchState* state) {
    constexpr float kNear = 200.0f;
    state->distance = distanceToGoal(state);
    if (state->distance < kNear) callVia<u32>(k3_009E2B60, ::game::exe::fn::shipAi::fireDepthChargeChildren, state);
    state->chargesLeft = ramp(state->distance, 500.0f, 1.0f, ranges::approachMetres, 0.0f) * randomBetween(30.0f, 40.0f);
    state->elapsed = 0.0f;
}
void leaveSearch(SearchState* state) { state->elapsed = 0.0f; }

float searchTime() {
    struct Settings { u8 unknown000[0x4D4]; float searchTime; };
    return call<const Settings*>(::game::exe::fn::settings::get, 0)->searchTime;
}
// ours [realism] sub_ai: at least LostSeconds instead of the game's SubmarineLostTime (settings +4D4h, read only here); asked as often as the game
float lostTime() {
    const float game = searchTime();
    return sub_realism::settings().ai ? sub_realism::lostTime(game) : game;
}
// As the exe (9F369F .. 9F3718): the unit is asked for its director only when the time is over, and again for each use of the answer.
void endSearchWhenOver(const SearchState* state) {
    if (!(state->elapsed > lostTime())) return;
    const auto director = [state] { return directorOf(state->task.brain->ship.get()); };
    if (!director()) return;
    if (::weapons::director::progressOf(director()).active == ::weapons::kOverride || state->elapsed > lostTime() + 5.0f) endOrder(director(), ::game::exe::var::attackMoveOrder);
}
void stepSearch(SearchState* state, float seconds) {                         // in circles round the place
    constexpr float kLeastCircle = 500.0f, kMostStep = 300.0f, kMostNear = 80000.0f, kOutside = 30.0f, kInside = 200.0f;  // metres; the third square metres
    ShipBrain* brain = state->task.brain.get();
    const Ship* ship = brain->ship.get();
    state->elapsed += seconds;
    if (!brain->target) return holdHeadingAndStop(&state->task);
    endSearchWhenOver(state);
    const Point place = mapPoint(positionOf(ship));
    const float turn = turnRadius(brain->type.get());
    const Circle circle{mapPoint(brain->goal), (turn > kLeastCircle ? turn : kLeastCircle) * randomBetween(1.2f, 1.5f)};
    Point goal;
    passingPoint(&goal, &circle, &place, std::min(circle.radius, kMostStep), true);
    keepInWorld(&goal, 10.0f);
    const Point way = goal - place;
    float heading = headingOf(ship);                                         // the exe asks the ship always (9F3869), also when the way gives the answer
    const float square = dot(way, way);
    if (square > 1.0f) heading = std::atan2(way.x, way.y);
    const float reach = ship->type->length * 1.5f;
    if (square > (kMostNear > reach * reach ? reach * reach : kMostNear)) {
        ordersOf(brain).throttleMode = 1;
        setGoal(&brain->navigation, &goal, false, 0);
        brain->mostThrottle = 1.0f;
    } else {
        holdHeading(&state->task, heading);
        brain->mostThrottle = 0.5f;
    }
    if (sub_realism::settings().ai) huntSlowly(brain, lengthOf(place - mapPoint(brain->goal)));   // ours: to the last known place, listening
    if (!(state->chargesLeft >= 0.0f)) return;                               // written as the exe's jumps (9F3966, 9F3986, 9F3992): no number = no charges
    const float distance = distanceToGoal(state);
    if (!(distance > static_cast<double>(state->distance) + kOutside || kInside > distance)) return;
    state->chargesLeft -= seconds;
    dropDepthCharges(state);
}

// ---- which of them
struct StateMachine { u32 unknown00; Ref<CaptainState> current; };
struct AttackState : CaptainState {
    CaptainState shoot;                                                      // ? round the target at gun range
    u8 unknown10[0x14B0];
    RamState ram;
    CircleState circle;
    SearchState search;
    u8 unknown14F4[8];
    float period, left;                                                      // seconds between two choices
    StateMachine states;
};
AT(AttackState, shoot, 8); AT(AttackState, ram, 0x14C0); AT(AttackState, circle, 0x14CC); AT(AttackState, search, 0x14E0); AT(AttackState, period, 0x14FC); AT(AttackState, states, 0x1504);
void setState(AttackState* attack, CaptainState* state) { callVia<u32>(k3_007B6EE0, ::game::exe::fn::stateMachine::setCurrentState, &attack->states, {state}); }
bool canRam(const CaptainState* shoot) {                                     // asked of the state "shoot" (9E87C2). ? a ship with something for it, the goal near and not on land
    constexpr float kNear = ranges::nearMetres;
    struct Loads { u8 unknown000[0x510]; float first, second; };
    const ShipBrain* brain = shoot->task.brain.get();
    const Ship* ship = brain->ship.get();
    if (!ship) return false;
    const auto* loads = reinterpret_cast<const Loads*>(ship->type.get());
    if (!(loads->first > 0.0f || loads->second > 0.0f)) return false;
    const Point place = mapPoint(positionOf(ship));
    brain = shoot->task.brain.get();
    const Point goal = mapPoint(brain->goal);
    return !zoneAt(deepZonesOf(brain->ship->type.get()), goal) && squareOf(place, goal) < kNear * kNear;
}
CaptainState* bestState(AttackState* attack, const Unit* target) {
    const CaptainState* now = attack->states.current.get();
    if (isKind(target, static_cast<UnitKind>(kSubmarine))) {
        if (call<bool>(::game::exe::fn::entity::isBelowAltitudeThird, target)) return attack->task.brain->knowsGoal ? static_cast<CaptainState*>(&attack->circle) : &attack->search;        // it is deep
        return now == &attack->ram ? &attack->ram : &attack->shoot;
    }
    const bool isBase = isKind(target, kHeadquarters);                      // 9E8799: asked whatever runs now
    return now == &attack->ram && !isBase ? &attack->ram : &attack->shoot;
}
void chooseAttack(AttackState* attack, float seconds) {
    if (!(seconds >= attack->left)) {                                        // 9E8708 jb: also when one of them is no number
        attack->left -= seconds;
        return;
    }
    attack->left += attack->period - seconds;
    const Unit* target = attack->task.brain->target.get();
    setState(attack, target ? bestState(attack, target) : &attack->shoot);
    if (target && attack->states.current.get() == &attack->shoot && callVia<bool>(k3_009E85B0, ::game::exe::fn::shipAi::attackMoveEngageGate, &attack->shoot)) setState(attack, &attack->ram);
}
bool hasOtherCarrier(const Formation* formation, const Ship* self) {
    bool found = false;
    const s32 count = formation ? formation->count : 0;
    for (s32 i = 0; i < count; ++i) {                                        // 9E8870: every member is asked, also after the first carrier
        const Unit* member = call<const Unit*>(::game::exe::fn::unitGroup::memberAt, formation, {i});
        if (member && member != self && isKind(member, static_cast<UnitKind>(kMotherShip))) found = true;
    }
    return found;
}
void stepAttack(AttackState* attack, float seconds) {
    const Ship* ship = attack->task.brain->ship.get();
    if (ship && isKind(ship, static_cast<UnitKind>(kMotherShip)) && !hasOtherCarrier(formationOf(ship), ship)) return endOrder(directorOf(ship), ::game::exe::var::attackMoveOrder);              // ? the only carrier does not go near
    callVia<u32>(k3_009E86F0, ::game::exe::fn::shipAi::attackMoveSelectSubState, attack, {seconds});
    callVirtual(attack->states.current.get(), 3, {seconds});
}
void enterAttack(AttackState* attack) {
    attack->left = 0.0f;
    callVirtual(attack->states.current.get(), 1);
}
void leaveAttack(AttackState* attack) { callVirtual(attack->states.current.get(), 2); }

x32::Rep rows[] = {
    {0x9DB320, "ai_ships", "enterRam", GAME_MEMBER(enterRam)},
    {0x9DB670, "ai_ships", "enterCircle", GAME_MEMBER(enterCircle)},
    {0x9DB7D0, "ai_ships", "leaveSearch", GAME_MEMBER(leaveSearch)},
    {0x9E2020, "ai_ships", "stepKamikaze", GAME_MEMBER(stepKamikaze)},
    {0x9E23B0, "ai_ships", "stepRam", GAME_MEMBER(stepRam)},
    {0x9E26C0, "ai_ships", "stepCircle", GAME_MEMBER(stepCircle)},
    {0x9E2B60, "ai_ships", "dropDepthCharges", GAME_MEMBER(dropDepthCharges)},
    {0x9E2BB0, "ai_ships", "enterSearch", GAME_MEMBER(enterSearch)},
    {0x9E85B0, "ai_ships", "canRam", GAME_MEMBER(canRam)},
    {0x9E86C0, "ai_ships", "enterAttack", GAME_MEMBER(enterAttack)},
    {0x9E86E0, "ai_ships", "leaveAttack", GAME_MEMBER(leaveAttack)},
    {0x9E86F0, "ai_ships", "chooseAttack", GAME_MEMBER(chooseAttack)},
    {0x9F3670, "ai_ships", "stepSearch", GAME_MEMBER(stepSearch)},
    {0x9E8820, "ai_ships", "stepAttack", GAME_MEMBER(stepAttack)},
};
extern "C" const x32::Fn k3a_009E2B60 = GAME_MEMBER(dropDepthCharges); extern "C" void k3_009E2B60(x32::Cpu& c) { k3a_009E2B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E85B0 = GAME_MEMBER(canRam); extern "C" void k3_009E85B0(x32::Cpu& c) { k3a_009E85B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E86F0 = GAME_MEMBER(chooseAttack); extern "C" void k3_009E86F0(x32::Cpu& c) { k3a_009E86F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
