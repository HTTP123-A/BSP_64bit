#include "own/ships/role_state.h"   // the sell time lives in the owner of the role owner layer
#include "lever_rates.h"
// motion.cpp - one step of a ship: timers, helm, engine, sinking, and the water it stands in; a submarine looks at the ground around it besides.
#include "site_types.h"
#include "own/ships/depth_speed.h"
#include "own/ships/sub_realism.h"
#include "own/ships/sub_oxygen.h"
#include "own/ships/sonar_arc.h"
#include "own/shared/mission_end.h"
#include "../shared/exe_fields.h"

namespace ships {
namespace {
const ::game::mission_end::Registered kSonarEnd("sonar", nullptr, +[] {
    auto& contacts = ::sonar_arc::contacts();
    std::lock_guard guard(contacts.lock);
    contacts.of.clear();
});
// a boat of the next mission at an old one's address would start with its used air: the clock runs on over RESTART MISSION
const ::game::mission_end::Registered kMissionEnd("sub_oxygen", nullptr, +[] { auto& st = ::sub_oxygen::store(); std::lock_guard<std::mutex> g(st.lock); st.boats.clear(); });
constexpr u32 kVehiclePart = offsetof(exe_fields::Unit, vehiclePart);
constexpr u32 kRunOutAt = offsetof(exe_fields::ShipClass, airRunOutTime), kReloadAt = offsetof(exe_fields::ShipClass, airReloadTime);
constexpr u32 kAirNeededAt = offsetof(exe_fields::SettingsOfLua, submarineAirNeeded), kAirEnoughAt = offsetof(exe_fields::SettingsOfLua, submarineAirEnough);
constexpr Kind kFastBoat{14};                                               // a torpedo boat
Ship* shipOf(u8* vehiclePart) { return reinterpret_cast<Ship*>(vehiclePart - kVehiclePart); }

// ---- timers
void runDown(float& seconds, float step) { if (seconds > 0.0f) seconds -= step; }
void stepAssist(float& assist, float& secondsLeft, float step) {             // the crew helps after a hit of luck: in and out within a second
    if (secondsLeft <= 0.0f) { assist = 0.0f; return; }
    secondsLeft -= step;
    assist = std::min(std::clamp(secondsLeft, 0.0f, 1.0f), assist + 2.0f * step);
}
void stepContacts(Ship* ship, float seconds) {
    if (!ship->hasContacts) return;
    ship->hasContacts = 0;
    for (Contact& contact : ship->contacts) {
        if (contact.isActive && (contact.secondsLeft -= seconds) < 0.0f) contact.isActive = 0;
        ship->hasContacts |= contact.isActive;
    }
}
void takeNewOrder(Ship* ship) {                                              // two slots: one is in use, the other is being written
    OrderSlot& written = ship->orderSlots[1 - ship->orderSlot];
    if (!written.isNew) return;
    written.isNew = 0;
    ship->orderSlot = 1 - ship->orderSlot;
    thiscall<void, ::game::exe::fn::unitAiOrderSlot::copy>(&ship->orderSlots[1 - ship->orderSlot], &written);
}

// ---- a wreck. True: it is down and leaves the game
bool sink(Ship* ship, float seconds) {
    constexpr u32 kUpright = 8;                                              // ? group of the shapes that keeps the hull straight
    HullBody* const body = bodyOf(ship);
    ship->sinkingSeconds += seconds;
    if (ship->sinkingSeconds > 60.0f || (ship->is(kFastBoat) && ship->sinkingSeconds > 20.0f)) {
        for (Shape* shape = firstShape(body); shape; shape = shape->next.get())
            if (shape->groups & kUpright) removeGroups(shape, kUpright);
        if (ship->is(Kind::Submarine)) {
            static_cast<Submarine*>(ship)->periscopeJoint.address = 0;
            bodyOf(ship)->periscopeJoint.address = 0;
        }
    }
    const float rise = axis(ship->matrix().forward).y * (ship->shipClass->length * 0.5f), bow = ship->place().y + rise, stern = ship->place().y - rise;
    if (const float sunk = settings().sunkHeight; bow < sunk && stern < sunk) {
        kill(ship, DeathWay{1});
        clearHullShape(body);
        return true;
    }
    if (bow < 0.0f && stern < 0.0f) ship->underWaterSeconds += seconds;
    else ship->underWaterSeconds = 0.0f;
    if (ship->sinkingSeconds < 30.0f) thiscall<void, ::game::exe::fn::shipSystems::sinkGridEffects>(body);        // bubbles all over it
    if (ship->underWaterSeconds < 40.0f) thiscall<void, ::game::exe::fn::shipSystems::sinkSprayEffect>(body);     // spray
    return false;
}

// ---- engine and rudder
bool sternIsInWater(Ship* ship) {
    const BuildingClass& kind = *ship->shipClass.get();
    const Matrix& m = ship->matrix();
    const Vec3 keel = plus(plus(m.place, axis(m.forward), -0.5f * kind.length), axis(m.up), -0.5f * kind.height);
    return waterHeight(keel.x, keel.z) * 0.5f >= keel.y;
}
struct FastBoat : Ship { using Base = Ship; union { MORE(0x1188, float, boostSeconds); MORE(0x118C, u8, isBoosting); }; };
struct FastBoatClass { union { FIELD(0x808, float, boostSeconds); FIELD(0x80C, float, boostSpeed); FIELD(0x810, float, refillSeconds); }; };
void boost(FastBoat* ship, float& speed, float seconds) {                    // full speed and more, for a while; then it has to fill up again
    const auto* const kind = reinterpret_cast<const FastBoatClass*>(ship->shipClass.get());
    ship->isBoosting = controlsOf(ship).isEmergency;
    if (!ship->isBoosting) ship->boostSeconds = std::min(ship->boostSeconds + seconds * kind->boostSeconds / kind->refillSeconds, kind->boostSeconds);
    else if (ship->boostSeconds > 0.0f) {
        speed = referenceSpeed(ship) * kind->boostSpeed;
        ship->boostSeconds -= seconds;
    }
}
void drive(Ship* ship, float seconds) {
    const bool engineRuns = !ship->engineIsJammed && ship->enginePower != 0.0f;
    ship->mass = ship->shipClass->mass;
    forgetPose(ship);
    const bool isInWater = sternIsInWater(ship);
    float throttle = isInWater ? controlsOf(ship).throttle : 0.0f;
    if (isSubmerged(ship)) throttle *= submergedShareOf(ship);   // ours [realism] sub_speed
    if (ship->isDead) throttle = 0.0f;
    float speed = ship->topSpeed * modifier(kShipSpeedModifier, ship) * throttle * (engineRuns ? 1.0f : 0.0f);
    HullBody* const body = bodyOf(ship);
    vcall<void, exe::slot::body::step>(body, seconds);
    if (ship->is(kFastBoat)) boost(static_cast<FastBoat*>(ship), speed, seconds);
    if (!isInWater) return;
    thiscall<void, ::game::exe::fn::ship::drive>(body, speed, seconds);
    if (!ship->steeringIsJammed) thiscall<void, ::game::exe::fn::unitController::applySteering>(body, controlsOf(ship).rudder, seconds);
}

void stepShip(u8* vehiclePart, float seconds) {
    Ship* const ship = shipOf(vehiclePart);
    takeNewOrder(ship);
    runDown(ship->wakePause, seconds);
    thiscall<void, ::game::exe::fn::ship::stepShip>(vehiclePart, seconds);
    stepAssist(ship->turnAssist, ship->turnAssistSeconds, seconds);
    stepAssist(ship->accelerationAssist, ship->accelerationAssistSeconds, seconds);
    runDown(ship->unknownPause, seconds);
    thiscall<void, ::game::exe::fn::helm::step>(&ship->helm, seconds);
    if (ship->cheatSpeed > 0.0f) seconds *= ship->cheatSpeed;
    ship->landingPause = std::max(ship->landingPause - seconds, 0.0f);
    thiscall<void, ::game::exe::fn::ship::stepDock>(ship, seconds);                                 // the dock
    stepContacts(ship, seconds);
    if (ship->stepsToLaunch != 0 && --ship->stepsToLaunch == 0) thiscall<void, ::game::exe::fn::unitInstance::routeShipyardLaunch>(ship);
    if (!ship->isDead) ship->sinkingSeconds = 0.0f;
    else if (sink(ship, seconds)) return;
    if (isGuided(ship)) followEstimate(&ship->helm, estimateOf(ship).throttle.value, estimateOf(ship).rudder.value);
    drive(ship, seconds);
    vcall<void, exe::slot::unit::familyStep>(ship, seconds);                                       // what its family does besides
    const float* const forward = ship->matrix().forward;
    ship->heading = std::atan2(forward[0], forward[2]);
    thiscall<void, ::game::exe::fn::network::BSP_UnitController_ApplyNetworkCorrection>(bodyOf(ship), 0);   // only a body that follows a network state (+60h)
    const float turn = yawRateNow(ship, controlsOf(ship).rudder);
    const Vec3& place = ship->place();
    thiscall<void, ::game::exe::fn::unitWake::appendSample>(&ship->wake, &place, vcall<float, exe::slot::unit::heading>(ship), turn);
    if (thiscall<bool, ::game::exe::fn::entity::isOccupantOwner>(ship) && (ship->formationPause -= seconds) < 0.0f) {                 // it leads a formation
        ship->formationPause += settings().formationPause;
        thiscall<void, ::game::exe::fn::formation::step>(formationOf(ship));
    }
    if (::units::roleOf(ship).sellTime != 0.0f) thiscall<void, ::game::exe::fn::unitInstance::expireAtScheduledTime>(ship);
}

// ---- soundings of a submarine: one point of the ground around it per step, thirteen make a round
constexpr int kSoundings = 13, kOnlyGround = 10;                             // the last three look far ahead into the turn
struct PointAround { float widths, lengths; };
constexpr PointAround kAround[kOnlyGround] = {{1, 0.6f}, {-1, 0.6f}, {1, -0.6f}, {-1, -0.6f}, {2, 1}, {0, 1}, {-2, 1}, {2, -1}, {0, -1}, {-2, -1}};
bool isAhead(s32 step) { return step < 2 || (step >= 4 && step < 7); }
Vec3 soundingPoint(const Submarine* s, float speed) {
    const BuildingClass& kind = *s->shipClass.get();
    const s32 step = s->soundingStep;
    if (step < kOnlyGround) return {kAround[step].widths * kind.width, 0.0f, kAround[step].lengths * kind.length};
    const float share = std::fabs(speed) / kind.topSpeed, turn = 3.0f * -controlsOf(s).rudder * share, spread = 1.0f + 1.5f * share;
    const float aside = step == 10 ? spread + turn : step == 11 ? turn : turn - spread;
    return {aside * 2.0f * kind.width, 0.0f, speed * (step == 11 ? 10.0f : 9.0f) + (speed < 0.0f ? -kind.length : kind.length)};
}
void sound(Submarine* s, float seconds, const Vec3& point, float height) {
    constexpr int kLands = 68;                                               // world list ?
    constexpr float kRoom = 3.0f;                                            // metres under the keel
    for (const UnitNode* node = world()->lists[kLands].last.get(); node; node = node->previous.get()) {
        const float ground = thiscall<float, ::game::exe::fn::entity::groundHeight>(node->unit.get(), point.x, point.z);
        if (ground == 0.0f) continue;
        const float lowest = ground + s->shipClass->height + kRoom;
        s->nextLowestHeight = std::max(s->nextLowestHeight, lowest);
        if (s->soundingStep >= kOnlyGround || lowest <= height) continue;
        float& rise = isAhead(s->soundingStep) ? s->nextRiseAhead : s->nextRiseBehind;
        rise = std::max(rise, (lowest - height) / seconds);
    }
}
// ours [sub_o2] (sub_oxygen.h): the second store; below the game's must-surface limit it sets the game's needsAir after the game's air step
void stepOxygen(Submarine* s, float height, float seconds) {
    if (!sub_oxygen::settings().on) return;
    const u32 settingsAt = ::game::call<u32>(::game::exe::fn::settings::get, 0);                                        // +4BCh need, +4C0h enough
    const u32 cls = s->shipClass.address;                                                                       // +838h AirRunOutTime, +83Ch AirReloadTime
    if (!settingsAt || !cls) return;
    const bool under = sub_oxygen::underWater(height, s->depths[kPeriscopeDepth]);
    const u32 unit = ::game::addressOf(s);
    const float now = gameTime();
    sub_oxygen::Boat before, after;
    const bool known = sub_oxygen::read(unit, now, before);
    if (sub_oxygen::stepBoat(unit, now, under, s->airIsUnlimited != 0, global<float>(cls + kRunOutAt),
                             global<float>(cls + kReloadAt), global<float>(settingsAt + kAirNeededAt), global<float>(settingsAt + kAirEnoughAt), seconds))
        s->needsAir = 1;
    if (known && sub_oxygen::read(unit, now, after))                         // B20.8 event lines: O2 below 0.5, 0.25, 0.1
        if (const float level = sub_realism::levelCrossed(before.o2, after.o2))
            sub_realism::tell(sub_realism::kEvO2, now, "boat %08X below %.2f%s", unit, level, after.mustSurface ? ", must surface" : "");
}
// ---- ours [realism] sub_oil: a damaged boat under water leaks oil, and air when worse (sub_realism.h section 4)
void startAbove(Submarine* s, int number) {                                  // on the water right above it, if this mission has the effect
    void* const kinds = stdcall_<void*, ::game::exe::fn::effects::effectKinds>();
    if (!kinds) return;
    EffectHolder kind;
    thiscall<void, ::game::exe::fn::effects::effectById>(kinds, &kind, number, 0u);   // not sure (0): only one that was loaded, none is made here
    if (!kind) return;                                                       // the overlay is not installed: nothing
    const Vec3& at = s->place();
    EffectHolder effect;
    startInWorld(effect, kind.get(), standingAt({at.x, waterHeight(at.x, at.z), at.z}));
    if (effect) stateOf(effect.get()).isOver = 1;                            // it ends by itself when its particles are gone
}
void leakOil(Submarine* s) {
    const bool submerged = s->place().y <= (s->depths[kSurface] + s->depths[kPeriscopeDepth]) / 3.0f;   // as submarine.cpp surfaceLimit
    if (!submerged || !isAlive(s)) return;
    const float now = gameTime();
    const sub_realism::Leak leak = sub_realism::leakNow(sub_realism::boatAt(s, now), now, health(s), true, sub_realism::numbers());
    if (!leak.oil) return;
    sub_realism::changeBoat(s, now, [now](sub_realism::Boat& b) { b.slickAt = now; });
    startAbove(s, sub_realism::kOilSlickEffect);
    if (leak.bubbles) startAbove(s, sub_realism::kLeakBubblesEffect);
    sub_realism::tell(sub_realism::kEvOil, now, "boat %08X at %.0f m, health %.2f", sub_realism::addressBits(s), s->place().y, health(s));
    if (leak.bubbles) sub_realism::tell(sub_realism::kEvBubbles, now, "boat %08X, health %.2f", sub_realism::addressBits(s), health(s));
}
void stepSubmarine(u8* vehiclePart, float seconds) {
    auto* const s = static_cast<Submarine*>(shipOf(vehiclePart));
    thiscall<void, ::game::exe::fn::vehicle::move>(vehiclePart, seconds);
    if (s->soundingStep == 0) {                                              // the round is over: its results count
        s->lowestHeight = s->nextLowestHeight;
        s->riseAhead = s->nextRiseAhead;
        s->riseBehind = s->nextRiseBehind;
        s->nextRiseAhead = s->nextRiseBehind = 0.0f;
        s->nextLowestHeight = s->depths[kDeepest];
    }
    const float speed = forwardSpeed(s->body.get());
    const Vec3 point = soundingPoint(s, speed);
    const float distance = std::max(std::sqrt(point.x * point.x + point.z * point.z) - 0.6f * s->shipClass->length, 0.1f);
    const float height = s->place().y;
    sound(s, distance / std::max(std::fabs(speed), 1.0f), transformed(point, s->matrix()), height);
    s->soundingStep = (s->soundingStep + 1) % kSoundings;
    const float airBefore = s->air;
    thiscall<void, ::game::exe::fn::submarineUnit::stepAirSupply>(s, seconds);                                    // air
    if (sub_realism::settings().battery) {                                   // ours [realism] sub_battery: the loss goes with the speed
        const float top = s->topSpeed * submergedShareOf(s);
        s->air = sub_realism::airAfter(airBefore, s->air, sub_realism::shareOf(speed, top), s->airIsUnlimited != 0);
        if (const float level = sub_realism::levelCrossed(airBefore, s->air))
            sub_realism::tell(sub_realism::kEvBattery, gameTime(), "boat %08X below %.2f (speed %.0f %% of its submerged top)", sub_realism::addressBits(s), level,
                              100.0f * sub_realism::shareOf(speed, top));
    }
    thiscall<void, ::game::exe::fn::submarineUnit::stepCrushDepthDamage>(s, seconds);                                    // what the depth does to the hull
    stepOxygen(s, height, seconds);                                          // ours [sub_o2]: the crew's air, apart from the battery
    if (sub_realism::settings().oil) leakOil(s);                             // ours [realism] sub_oil: a slick above a damaged boat
}

float horizontalSpeed(const Unit* unit) { const Vec3 v = ::script::velocity(unit); return std::sqrt(v.x * v.x + v.z * v.z); }
// ours [realism] sub_sensors (sub_realism.h section 1): one observer and one submerged boat, for ships/detection.cpp
sub_realism::Hunt huntOfBoat(const void* observerUnit, const void* boatUnit, int state, float metresSq, float signature) {
    sub_realism::Hunt h;
    h.state = state;
    h.metresSq = metresSq;
    h.signature = signature;
    const auto* observer = static_cast<const Unit*>(observerUnit);
    h.byShip = observer->is(::script::Kind::Ship) && !observer->is(::script::Kind::Submarine);
    if (h.byShip) h.observerSpeed = horizontalSpeed(observer);
    const auto* boat = static_cast<const Submarine*>(boatUnit);              // the caller asked IsKindOf(8)
    const float top = boat->topSpeed * submergedShareOf(boat);   // as stepSubmarine
    h.share = ::sub_realism::shareOf(horizontalSpeed(boat), top);
    const float now = gameTime();
    h.slick = ::sub_realism::slickIsFresh(now, ::sub_realism::boatAt(boatUnit, now).slickAt, ::sub_realism::numbers());
    h.now = now;
    return h;
}
x32::Rep rows[] = {
    {0x825F20, "ship_motion", "stepShip", GAME_MEMBER(stepShip)},
    {0x855420, "ship_motion", "stepSubmarine", GAME_MEMBER(stepSubmarine)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
sub_realism::Hunt sub_realism::huntOf(const void* observer, const void* boat, int state, float metresSq, float signature) {
    return ships::huntOfBoat(observer, boat, state, metresSq, signature);
}
