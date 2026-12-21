// helm.cpp - orders to the engine and the rudder: the ring of orders, the levers that need time, and what they make of the speed and the course.
#include "ship_calls.h"
#include "lever_rates.h"
#include "own/native64/marshal_lever_rates.h"
#include "own/native64/marshal_estimate.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
using game::native64::LeverRatesMarshal;
game::Owners<LeverRates>& rates() {
    static game::Owners<LeverRates> table;
    return table;
}
bool helmOfShip(u32 self, game::native64::Check& check, std::vector<u32>& found) {
    constexpr auto offset = offsetof(Ship, helm);
    if (!self || self > UINT32_MAX - offset - sizeof(Helm))
        return check.fail("Helm", self, "invalid ship");
    if (!check.pointer(self + offset, sizeof(Helm), "ship helm")) return false;
    found.push_back(self + offset);
    return true;
}
const bool helmTwins = game::native64::registerTwin<Helm, LeverRates, LeverRatesMarshal, rates>()
    && game::native64::registerThrough<Helm, LeverRates, LeverRatesMarshal, rates, helmOfShip>("ship");
LeverRates& ratesOf(const Helm* shell) {
    return *rates().adopt(game::native64::shellAddress(shell), [=](LeverRates& owner) {
        game::native64::Check check;
        if (!LeverRatesMarshal::importFrom(*shell, owner, check)) game::ownerStop(check.why, shell);
    });
}
s32& helmDelay() { return global<s32>(exe::var::helmDelay); }
void setThrottleNow(Helm* helm, float value) { LeverRates::immediate(ratesOf(helm).controls, value); }
void setNextRudder(Ship* ship, float value) { controlsOf(ship).pending().rudder = value; }
void backfill(Helm* ring, float power, float rudder, u8 emergency, s32 steps) {
    LeverRates::backfill(ratesOf(ring).controls, power, rudder, emergency, steps, helmDelay());
}

// ---- the ring of orders
Helm* constructHelm(Helm* helm) {
    helm->current = 0;                                                       // the memory is fresh: what is written below must be there before it is read
    helm->newest = 4;
    auto& state = *rates().make(game::native64::shellAddress(helm));
    game::native64::Check check;
    if (!LeverRatesMarshal::importFrom(*helm, state, check)) game::ownerStop(check.why, helm);
    state.throttle = 8;
    state.rudder = 2;
    auto& controls = state.controls;
    for (HelmOrder& order : controls.orders) {
        order.throttle = order.rudder = 0.0f;
        order.isFilledIn = 1;
        order.throttleMax = order.rudderMax = 2.0f;
        order.throttleMin = order.rudderMin = -2.0f;
        order.isEmergency = 0;
    }
    helmDelay() = 4;
    controls.current = 0;
    controls.newest = helmDelay();
    controls.throttle = controls.rudder = 0.0f;
    return helm;
}
void setRudderNow(Helm* helm, float rudder) {                                // without the time of the lever
    auto& controls = ratesOf(helm).controls;
    for (s32 i = controls.current; i != controls.newest; i = (i + 1) % Helm::kOrders) controls.orders[i].rudder = rudder;
    controls.orders[controls.newest].rudder = rudder;
    controls.rudder = rudder;
}
void giveOrder(Ship* ship, const HelmOrder* order) {
    auto& helm = controlsOf(ship);
    HelmOrder& place = helm.orders[helm.newest];
    helm.lastThrottle = place.throttle = order->throttle;
    helm.lastRudder = place.rudder = order->rudder;
    helm.lastIsEmergency = place.isEmergency = order->isEmergency;
    place.isFilledIn = 0;
}
void setNextThrottle(Ship* ship, float throttle) { controlsOf(ship).pending().throttle = throttle; }
float moved(float value, float target, float most) {                         // 42AC60: a step that is longer than the way lands; else up or down by the step
    if (most > std::fabs(target - value)) return target;
    return target > value ? value + most : value - most;
}
float within(float value, float low, float high) { return low > value ? low : value > high ? high : value; }   // 81303C
void stepHelm(Helm* helm, float seconds) {
    auto& state = ratesOf(helm);
    auto& controls = state.controls;
    const HelmOrder& order = controls.orders[controls.current];
    controls.throttle = moved(controls.throttle, within(order.throttle, order.throttleMin, order.throttleMax), state.throttle * seconds);
    controls.rudder = moved(controls.rudder, within(order.rudder, order.rudderMin, order.rudderMax), state.rudder * seconds);
    controls.isEmergency = order.isEmergency;
    if (!order.isFilledIn) {
        controls.lastThrottle = controls.throttle;
        controls.lastRudder = controls.rudder;
        controls.lastIsEmergency = order.isEmergency;
    }
    const auto following = [](s32 i) { return i + 1 >= Helm::kOrders ? 0 : i + 1; };     // 813161 / 8131B6: past the end back to 0 (not a remainder)
    const s32 next = following(controls.newest);                               // until a new order comes the last one goes on
    controls.orders[next] = controls.orders[controls.newest];
    controls.orders[next].isFilledIn = 1;
    controls.current = isGuest() ? following(controls.current) : controls.newest;   // only guests wait for late orders
    controls.newest = next;
}
struct HelmMessage : Message { u32 order[8]; HelmMessage() : Message(142, ::game::exe::vtable::HelmMessage) { importance = 0; } };
void steer(Ship* ship, float throttle, float rudder, u32 isEmergency) {
    const HelmOrder order = clampedOrder(throttle, rudder, isEmergency);
    giveOrder(ship, &order);
    if (!isGuest()) return;
    HelmMessage message;
    std::memcpy(message.order, &order, sizeof order);
    send(ship, message, kUsual);
}
struct ArrivedOrder { union { FIELD(0x0C, s32, step); FIELD(0x1C, float, throttle); FIELD(0x20, float, rudder); FIELD(0x38, u8, isEmergency); }; };
void takeLateOrder(Ship* ship, const ArrivedOrder* order) {
    fillInOrder(ship->helm, order->throttle, order->rudder, order->isEmergency, std::min(s32(u32(stepNumber()) - u32(order->step)), helmDelay()));
}

using game::native64::EstimateMarshal;
using game::native64::shellAddress;
game::Owners<Estimate>& estimates() {
    static game::Owners<Estimate> table;
    return table;
}
bool estimateOfShip(u32 self, game::native64::Check& check, std::vector<u32>& found) {
    constexpr auto offset = offsetof(Ship, estimate);
    if (!self || self > UINT32_MAX - offset - sizeof(HelmEstimate))
        return check.fail("Estimate", self, "invalid ship");
    if (!check.pointer(self + offset, sizeof(HelmEstimate), "ship estimate")) return false;
    found.push_back(self + offset);
    return true;
}
const bool estimateTwins = game::native64::registerTwin<HelmEstimate, Estimate, EstimateMarshal, estimates>()
    && game::native64::registerThrough<HelmEstimate, Estimate, EstimateMarshal, estimates, estimateOfShip>("ship");
Estimate& estimateState(const HelmEstimate* e) {
    return *estimates().adopt(shellAddress(e), [=](Estimate& state) {
        game::native64::Check check;
        if (!EstimateMarshal::importFrom(*e, state, check)) game::ownerStop(check.why, e);
    });
}
void rateLimit(SmoothedValue* v, float target, float seconds) {
    if (v->integrateRate(target, seconds))
        fastcall<void, exe::fn::other::BSP_Math_ClampInPlace>(v, shellAddress(&v->minimum), &v->maximum);
}
}  // namespace

Controls& controlsOf(const void* body) {
    auto* ship = static_cast<const Ship*>(body);
    return ratesOf(&ship->helm).controls;
}

Estimate& estimateOf(const void* vehicle) {
    return estimateState(&static_cast<const Ship*>(vehicle)->estimate);
}

void beginEstimate(void* body) {
    auto* ship = static_cast<Ship*>(body);
    auto& e = ship->estimate;
    auto& state = *estimates().make(shellAddress(&e));
    state.heading = e.heading;
    state.x = e.place.x;
    state.y = e.place.y;
    state.z = e.place.z;
    state.speed = e.oldSpeed;
    state.throttle = {0, -0.5f, 1, 0, 1, 2};
    state.rudder = {0, -1, 1, 0, 1.5f, 3};
    state.ship = ship;
}
void followEstimate(void* shell, const float& throttle, const float& rudder) {
    auto* helm = static_cast<Helm*>(shell);
    setThrottleNow(helm, throttle);
    setRudderNow(helm, rudder);
}
void endHelm(void* body) { rates().drop(shellAddress(&static_cast<Ship*>(body)->helm)); }
void endEstimate(void* body) {
    estimates().drop(shellAddress(&static_cast<Ship*>(body)->estimate));
}

namespace {
// ---- levers judged by the movement of a ship that another machine steers
void estimateLevers(HelmEstimate* e, float x, float y, float z, float heading, float time) {
    const Vec3 place{x, y, z};
    auto& state = estimateState(e);
    if (const float seconds = state.elapsed(time); seconds > 0) {
        const BuildingClass* const kind = state.ship->shipClass.get();
        const Vec3 way = plus(place, {state.x, state.y, state.z}, -1.0f);
        const float speed = std::sqrt(dot(way, way)) / seconds;
        state.speed = speed > 0.00001f ? speed : 0.0f;
        float throttle = std::min(1.0f, state.speed / kind->topSpeed);
        if (std::fabs(turnBetween(headingOf(way.x, way.z), heading)) > 0.5f * kPi) throttle = -throttle;                            // it goes astern
        const float rudder = turnBetween(state.heading, heading) / seconds / yawRate(kind, 1.0f, state.speed);
        if (state.first) {
            state.rudder.value = rudder;
            state.throttle.value = throttle;
            state.first = 0;
        } else {
            // The clamp takes pointers into a guest record.
            const auto update = [seconds](SmoothedValue& lever, float target) {
                auto record = lever;
                rateLimit(&record, target, seconds);
                lever = record;
            };
            update(state.rudder, rudder);
            update(state.throttle, throttle);
        }
    }
    state.x = x;
    state.y = y;
    state.z = z;
    state.heading = heading;
}
void estimateLeversOf(Ship* ship, float x, float y, float z, float forwardX, float, float forwardZ, float, float, float, float time) {
    estimateLevers(&ship->estimate, x, y, z, headingOf(forwardX, forwardZ), time);
}

// ---- speed and course
float topSpeedOf(const Ship* ship) { return ship->topSpeed * modifier(kShipSpeedModifier, ship); }
float turnRateNow(const Ship* ship) { return yawRateNow(ship, controlsOf(ship).rudder); }
Vec3* placeAfter(Ship* ship, Vec3* out, float seconds) {                     // if the levers stay as they are
    float turn = turnRateNow(ship) * seconds;
    Vec3 way = velocity(ship);
    if (std::fabs(turn) > 0.1f && speed(ship) > 3.0f / 3.6f) {               // on a curve: in the mean along the course of half the time
        turn = std::clamp(turn, -1.0f, 1.0f);
        float direction[2];
        directionOf(turnBetween(headingOf(way.x, way.z), 0.5f * turn), direction);
        const float metres = speed(ship);
        way = {direction[0] * metres, 0.0f, direction[1] * metres};
    }
    *out = plus(ship->place(), way, seconds);
    return out;
}
}  // namespace
// used by hydro.cpp as well (ship_calls.h)
float assistedTurn(const Ship* ship, float turn) {                           // a good crew makes small turns stronger
    if (ship->turnAssist <= 0.0f) return turn;
    const float size = std::fabs(turn), limit = settings().turnAssistBelow;
    if (size >= limit) return turn;
    const float share = settings().turnAssistFactor * (limit - size), more = (size < share ? size : share) * ship->turnAssist;   // no number: the share
    return turn < 0.0f ? turn - more : turn + more;
}
float accelerationOf(const Ship* ship) {
    const float own = ship->shipClass->acceleration;
    return ship->accelerationAssist > 0.0f ? (ship->accelerationAssist * (settings().accelerationAssist - 1.0f) + 1.0f) * own : own;
}
namespace {
void resetAvoidance(Ship* ship, u8 isWanted) {
    Avoidance* const driver = ship->driver.get();
    if (!isWanted || !driver) return;
    driver->isDefault = 1;
    std::copy_n(settings().avoidance, std::size(driver->value), driver->value);
}
float flakMounts(const Ship* ship) { return static_cast<float>(gunsIn(ship, exe::var::categories::antiAir)); }
CommandTarget* copyActiveTarget(const Ship* ship, CommandTarget* out) { return static_cast<CommandTarget*>(std::memcpy(out, &::weapons::director::activeTarget(ship->director.get()), sizeof *out)); }

x32::Rep rows[] = {
    {EXE_ROW(fn::helm::fillInOrder), "ship_helm", "backfill", game::entryOf<x32::CC_THISCALL, &backfill>()},
    {EXE_ROW(fn::other::BSP_UnitOrderRing_SetWriteSlotParamB), "ship_helm", "setNextRudder", game::entryOf<x32::CC_THISCALL, &setNextRudder>()},
    {EXE_ROW(fn::planes::BSP_UnitOrderRing_SetThrottleImmediate), "ship_helm", "setThrottleNow", game::entryOf<x32::CC_THISCALL, &setThrottleNow>()},
    {0x812D40, "ship_helm", "constructHelm", GAME_MEMBER(constructHelm)},
    {0x80DA00, "ship_helm", "setRudderNow", GAME_MEMBER(setRudderNow)},
    {0x80DAD0, "ship_helm", "giveOrder", GAME_MEMBER(giveOrder)},
    {0x80E170, "ship_helm", "setNextThrottle", GAME_MEMBER(setNextThrottle)},
    {0x813020, "ship_helm", "stepHelm", GAME_MEMBER(stepHelm)},
    {0x816A40, "ship_helm", "steer", GAME_MEMBER(steer)},
    {0x8141A0, "ship_helm", "takeLateOrder", GAME_MEMBER(takeLateOrder)},
    {EXE_ROW(fn::math::approach), "ship_helm", "rateLimit", game::entryOf<x32::CC_THISCALL, &rateLimit>()},
    {0x810A90, "ship_helm", "estimateLevers", GAME_MEMBER(estimateLevers)},
    {0x810CF0, "ship_helm", "estimateLeversOf", GAME_MEMBER(estimateLeversOf)},
    {0x80FC30, "ship_helm", "topSpeedOf", GAME_MEMBER(topSpeedOf)},
    {0x811940, "ship_helm", "turnRateNow", GAME_MEMBER(turnRateNow)},
    {0x8120E0, "ship_helm", "placeAfter", GAME_MEMBER(placeAfter)},
    {0x825DE0, "ship_helm", "assistedTurn", GAME_MEMBER(assistedTurn)},
    {0x825EC0, "ship_helm", "accelerationOf", GAME_MEMBER(accelerationOf)},
    {0x822B70, "ship_helm", "resetAvoidance", GAME_MEMBER(resetAvoidance)},
    {0x812600, "ship_helm", "flakMounts", GAME_MEMBER(flakMounts)},
    {0x812CD0, "ship_helm", "copyActiveTarget", GAME_MEMBER(copyActiveTarget)},
};
extern "C" const x32::Fn k3a_00816A40 = GAME_MEMBER(steer); extern "C" void k3_00816A40(x32::Cpu& c) { k3a_00816A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080FC30 = GAME_MEMBER(topSpeedOf); extern "C" void k3_0080FC30(x32::Cpu& c) { k3a_0080FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00811940 = GAME_MEMBER(turnRateNow); extern "C" void k3_00811940(x32::Cpu& c) { k3a_00811940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813020 = GAME_MEMBER(stepHelm); extern "C" void k3_00813020(x32::Cpu& c) { k3a_00813020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00822B70 = GAME_MEMBER(resetAvoidance); extern "C" void k3_00822B70(x32::Cpu& c) { k3a_00822B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00825DE0 = GAME_MEMBER(assistedTurn); extern "C" void k3_00825DE0(x32::Cpu& c) { k3a_00825DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080DA00 = GAME_MEMBER(setRudderNow); extern "C" void k3_0080DA00(x32::Cpu& c) { k3a_0080DA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E170 = GAME_MEMBER(setNextThrottle); extern "C" void k3_0080E170(x32::Cpu& c) { k3a_0080E170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080D9B0 = game::entryOf<x32::CC_THISCALL, &setThrottleNow>();
extern "C" void k3_0080D9B0(x32::Cpu& c) { k3a_0080D9B0(c); }
extern "C" const x32::Fn k3a_0080E190 = game::entryOf<x32::CC_THISCALL, &setNextRudder>();
extern "C" void k3_0080E190(x32::Cpu& c) { k3a_0080E190(c); }
extern "C" const x32::Fn k3a_00812FA0 = game::entryOf<x32::CC_THISCALL, &backfill>();
extern "C" void k3_00812FA0(x32::Cpu& c) { k3a_00812FA0(c); }
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
