// helm.cpp - orders to the engine and the rudder: the ring of orders, the levers that need time, and what they make of the speed and the course.
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
// ---- the ring of orders
Helm* constructHelm(Helm* helm) {
    for (HelmOrder& order : helm->orders) {
        order.throttle = order.rudder = 0.0f;
        order.isFilledIn = 1;
        order.throttleMax = order.rudderMax = 2.0f;
        order.throttleMin = order.rudderMin = -2.0f;
        order.isEmergency = 0;
    }
    global<s32>(exe::var::helmDelay) = 4;
    helm->current = 0;
    helm->newest = global<s32>(exe::var::helmDelay);
    helm->throttle = helm->rudder = 0.0f;
    helm->throttleSpeed = 8.0f;
    helm->rudderSpeed = 2.0f;
    return helm;
}
void setRudderNow(Helm* helm, float rudder) {                                // without the time of the lever
    for (s32 i = helm->current; i != helm->newest; i = (i + 1) % Helm::kOrders) helm->orders[i].rudder = rudder;
    helm->orders[helm->newest].rudder = rudder;
    helm->rudder = rudder;
}
void giveOrder(Ship* ship, const HelmOrder* order) {
    Helm& helm = ship->helm;
    HelmOrder& place = helm.orders[helm.newest];
    helm.lastThrottle = place.throttle = order->throttle;
    helm.lastRudder = place.rudder = order->rudder;
    helm.lastIsEmergency = place.isEmergency = order->isEmergency;
    place.isFilledIn = 0;
}
void setNextThrottle(Ship* ship, float throttle) { ship->helm.orders[ship->helm.newest].throttle = throttle; }
float moved(float value, float target, float most) {                         // 42AC60: a step that is longer than the way lands; else up or down by the step
    if (most > std::fabs(target - value)) return target;
    return target > value ? value + most : value - most;
}
float within(float value, float low, float high) { return low > value ? low : value > high ? high : value; }   // 81303C
void stepHelm(Helm* helm, float seconds) {
    const HelmOrder& order = helm->orders[helm->current];
    helm->throttle = moved(helm->throttle, within(order.throttle, order.throttleMin, order.throttleMax), helm->throttleSpeed * seconds);
    helm->rudder = moved(helm->rudder, within(order.rudder, order.rudderMin, order.rudderMax), helm->rudderSpeed * seconds);
    helm->isEmergency = order.isEmergency;
    if (!order.isFilledIn) {
        helm->lastThrottle = helm->throttle;
        helm->lastRudder = helm->rudder;
        helm->lastIsEmergency = order.isEmergency;
    }
    const auto following = [](s32 i) { return i + 1 >= Helm::kOrders ? 0 : i + 1; };     // 813161 / 8131B6: past the end back to 0 (not a remainder)
    const s32 next = following(helm->newest);                               // until a new order comes the last one goes on
    helm->orders[next] = helm->orders[helm->newest];
    helm->orders[next].isFilledIn = 1;
    helm->current = isGuest() ? following(helm->current) : helm->newest;   // only guests wait for late orders
    helm->newest = next;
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
    fillInOrder(ship->helm, order->throttle, order->rudder, order->isEmergency != 0, std::min(stepNumber() - order->step, global<s32>(exe::var::helmDelay)));
}

// ---- levers judged by the movement of a ship that another machine steers
void estimateLevers(HelmEstimate* e, float x, float y, float z, float heading, float time) {
    const Vec3 place{x, y, z};
    if (e->time > 0.0f && time < e->time) { e->time = -1.0f; e->isFirst = 1; }                       // the clock started again
    if (e->time < 0.0f) {
        e->time = time;
        e->speed = 0.0f;
        e->isFirst = 1;
    } else if (const float seconds = time - std::exchange(e->time, time); seconds > 0.0f) {
        const BuildingClass* const kind = e->ship->shipClass.get();
        const Vec3 way = plus(place, e->place, -1.0f);
        const float speed = std::sqrt(dot(way, way)) / seconds;
        e->speed = speed > 0.00001f ? speed : 0.0f;
        float throttle = std::min(1.0f, e->speed / kind->topSpeed);
        if (std::fabs(turnBetween(headingOf(way.x, way.z), heading)) > 0.5f * kPi) throttle = -throttle;                            // it goes astern
        const float rudder = turnBetween(e->heading, heading) / seconds / yawRate(kind, 1.0f, e->speed);
        if (e->isFirst) {
            e->rudder.value = rudder;
            e->throttle.value = throttle;
            e->isFirst = 0;
        } else {
            approach(e->rudder, rudder, seconds);
            approach(e->throttle, throttle, seconds);
        }
    }
    e->place = place;
    e->heading = heading;
}
void estimateLeversOf(Ship* ship, float x, float y, float z, float forwardX, float, float forwardZ, float, float, float, float time) {
    estimateLevers(&ship->estimate, x, y, z, headingOf(forwardX, forwardZ), time);
}

// ---- speed and course
float topSpeedOf(const Ship* ship) { return ship->topSpeed * modifier(kShipSpeedModifier, ship); }
float turnRateNow(const Ship* ship) { return yawRateNow(ship, ship->helm.rudder); }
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
    const float more = std::min(size, settings().turnAssistFactor * (limit - size)) * ship->turnAssist;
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
CommandTarget* copyActiveTarget(const Ship* ship, CommandTarget* out) { return static_cast<CommandTarget*>(std::memcpy(out, activeTarget(reinterpret_cast<const WeaponDirector*>(ship->director.get())), sizeof *out)); }

x32::Rep rows[] = {
    {0x812D40, "ship_helm", "constructHelm", GAME_MEMBER(constructHelm)},
    {0x80DA00, "ship_helm", "setRudderNow", GAME_MEMBER(setRudderNow)},
    {0x80DAD0, "ship_helm", "giveOrder", GAME_MEMBER(giveOrder)},
    {0x80E170, "ship_helm", "setNextThrottle", GAME_MEMBER(setNextThrottle)},
    {0x813020, "ship_helm", "stepHelm", GAME_MEMBER(stepHelm)},
    {0x816A40, "ship_helm", "steer", GAME_MEMBER(steer)},
    {0x8141A0, "ship_helm", "takeLateOrder", GAME_MEMBER(takeLateOrder)},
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
