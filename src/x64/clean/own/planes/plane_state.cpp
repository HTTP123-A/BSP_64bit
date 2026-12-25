// plane_state.cpp - from the hangar over the deck into the air and back: the state of a plane, what changes with it, and the moving parts of its model.
#include <array>
#include "../shared/owners.h"
#include "air_base.h"
#include "airframe.h"
#include "loadout_number.h"
#include "plane_archive.h"
#include "own/generated_effects/xeffects74d780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

#include "own/native64/marshal_airframe.h"

namespace game::planes {
void sendFlightState(const Plane* p, s32 before, s32 next) {
    Message m(0xC3, ::game::exe::var::planes::stateMessage);
    m.bytes[0] = static_cast<u8>(before);
    m.bytes[1] = static_cast<u8>(next);
    route(p, m, kEverybody);
}

namespace {
Owners<Airframe>& airframes() {
    static Owners<Airframe> all;
    return all;
}
struct AirframeMap : native64::AirframeMarshal {
    static bool importFrom(const Plane& p, Airframe& state, native64::Check& check) {
        if (p.rackCount < 0 || p.rackCount > DeviceLinks::capacity)
            return check.fail("rack count", p.rackCount, "outside the fixed list");
        for (int i = 0; i < p.rackCount; ++i)
            if (!check.pointer(p.racks.items[i].address, sizeof(Unit), "rack")) return false;
        return AirframeMarshal::importFrom(p, state, check);
    }
    // The projectile constructor twin already exports all owners.
    static constexpr auto kRows = [] {
        auto rows = std::to_array(AirframeMarshal::kRows);
        for (auto& row : rows)
            if (row.va == ::game::exe::fn::plane::construct) row.via = "projectile";
        return rows;
    }();
};
constexpr u32 tickOffset = 0x310;
bool planeFromTick(u32 tick, native64::Check& check, std::vector<u32>& found) {
    constexpr u32 offset = tickOffset;
    if (tick <= offset || !check.pointer(tick - offset, sizeof(Plane), "Plane")) return false;
    found.push_back(tick - offset);
    return true;
}
struct ContactBody {
    union { FIELD(0x6C, u32, planeAddress); };
};
AT(ContactBody, planeAddress, 0x6C);
bool planeFromContact(u32 pair, native64::Check& check, std::vector<u32>& found) {
    if (!pair || !check.pointer(pair, 2 * sizeof(u32), "contact pair")) return false;
    const auto read = [](u32 address) { return *x32::gp<const u32>(address); };
    const u32 contact = read(pair);
    if (!contact || !check.pointer(contact, 8, "first contact")) return false;
    const u32 body = read(contact + 4);
    if (!body || !check.pointer(body, sizeof(ContactBody), "contact body")) return false;
    const u32 plane = read(body + offsetof(ContactBody, planeAddress));
    if (!plane || !check.pointer(plane, sizeof(Plane), "contact plane")) return false;
    found.push_back(plane);
    return true;
}
const bool airframeTwins = native64::registerTwin<Plane, Airframe, AirframeMap, airframes>()
    && native64::registerThrough<Plane, Airframe, AirframeMap, airframes, planeFromTick>("tick")
    && native64::registerThrough<Plane, Airframe, AirframeMap, airframes, planeFromContact>("contact");
}

void* planeTick(Plane* plane) { return &at<u32>(plane, tickOffset); }
Airframe& airframeOf(Plane* plane) {
    return *airframes().adopt(native64::shellAddress(plane), [plane](Airframe& state) {
        native64::Check check;
        if (!AirframeMap::importFrom(*plane, state, check)) ownerStop(check.why, plane);
    });
}
std::uint8_t insideBay(const void* plane, unsigned step) {
    if (step >= 2) ownerStop("invalid bay step", plane);
    return airframeOf(static_cast<Plane*>(const_cast<void*>(plane))).bay.inside[step];
}
DeviceLinks::DeviceLinks(const RackSlots& slots) {
    for (int i = 0; i < capacity; ++i) items[i] = slots.items[i].get();
}
DeviceLinks::operator RackSlots() const {
    RackSlots slots{};
    for (int i = 0; i < capacity; ++i) slots.items[i].address = native64::shellAddress(items[i]);
    return slots;
}
void beginAirframe(void* plane) {
    auto& state = *airframes().make(native64::shellAddress(plane));
    native64::Check check;
    if (!AirframeMap::importFrom(*static_cast<Plane*>(plane), state, check)) ownerStop(check.why, plane);
}
OrdnanceBay& bayOf(const void* plane) {
    return airframeOf(static_cast<Plane*>(const_cast<void*>(plane))).bay;
}
void publishQueue(void* plane) {
    auto* p = static_cast<Plane*>(plane);
    const auto& q = bayOf(p).queue;
    p->bombsTriggered = q.pending;
    p->bombing = q.dropping;
    p->bombDelay = q.delay;
    p->roundsToDrop = q.orders;
    p->isSelected = q.selected;
    p->aiBayDoorState = q.doorMode;
}
void setLoadout(void* plane, u32 loadout) {
    auto* p = static_cast<Plane*>(plane);
    bayOf(plane).loadout = p->loadout = planes_loadout::held(p->cls.get(), loadout);   // memreview: Equipment of a scene or SpawnNew, PlaneChangeAmmoType
}
int addRack(void* plane, void* rack) {
    auto& bay = bayOf(plane);
    if (bay.count >= DeviceLinks::capacity) ownerStop("rack list full", plane);
    const int index = bay.count++;
    bay.devices.items[index] = rack;
    auto* p = static_cast<Plane*>(plane);
    setRef(p->racks.items[index], static_cast<Unit*>(rack));
    p->rackCount = bay.count;
    return index;
}
void endAirframe(void* plane) { airframes().drop(native64::shellAddress(plane)); }

void readPlaneArchive(Plane* p, void* reader) { transferPlane<true>(*p, reader); }
void savePlaneArchive(Plane* p, void* writer) {
    ExeFrame frame(24);
    call(::game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, p, {writer});
    transferPlane<false>(*p, writer);
}

void beginGroundRun(Plane* p) {
    if (p->cls->hookOrWheels == 0.0f) return;
    p->isLanding = statusOf(p).isLanding = statusOf(p).stateSeconds > 5.0f;                                   // else it has just started
    landingOf(p).landingTries = 3;                                           // the trace of a hit (84BF00) counts it down, in the owner
}

namespace {
// ---- moving parts
bool gearIsDown(const Plane* p) { const Actuator& gear = p->actuators->gear; return !gear.exists || gear.place == 1.0f; }
bool wingsAreOut(const Plane* p) { const Actuator& wings = p->actuators->wings; return !wings.exists || wings.place == 1.0f; }
bool wingsAreIn(const Plane* p) { const Actuator& wings = p->actuators->wings; return !wings.exists || wings.place == 0.0f; }
void foldWings(const Plane* p) { p->actuators->move(p->actuators->wings, false); }
void spreadWings(const Plane* p) { p->actuators->move(p->actuators->wings, true); }
void foldWingsAtOnce(const Plane* p) { p->actuators->put(p->actuators->wings, false); }
void setGearMode(Plane* p, s32 mode, u32 atOnce) {                           // ? 0 = as the state says, 1 = down, 2 = up
    p->gearMode = statusOf(p).gearMode = mode;
    if ((atOnce & 0xFF) == 0 || mode == 0) return;
    landingOf(p).gearIsOut = mode == 1;
    p->actuators->put(p->actuators->gear, mode == 1);
}

// ---- questions
bool leadsFlight(const Plane* p) { return p->index == 0; }
bool leadsWingmen(const Plane* p) { return p->index == 0 && p->squadron && p->squadron->readyWingmen > 0; }
bool fliesOrStands(const Plane* p) {
    return p->isFlying() || statusOf(p).state == kUnderPlayer || (statusOf(p).state == kTakingOffOrLanding && p->isOnSite);
}
u8 isCockpitShown(const Plane* p) { return statusOf(p).cockpitShown; }
Squadron* squadronOf(const Plane* p) { return p->squadron.get(); }
u8 isDown(const Plane* p) {                                                  // ? can be given up or sent out again
    if (isSteeredFromElsewhere(p)) return p->isDownElsewhere;               // the exe hands on the byte as it is (7BC5B6)
    if ((statusOf(p).state != kFlying && statusOf(p).state != kUnderPlayer && statusOf(p).state != kTakingOffOrLanding) || statusOf(p).launchDelay > 0.0f) return false;
    if (at<float>(p, 0x150) <= 0.0f) return true;
    const s32 player = at<s32>(p, 0x1AC);
    return player != kNobody && !isComputer(p, player);
}
bool standsAheadOnDeck(const Plane* p) {                                     // beyond the length a landing needs
    if (statusOf(p).state != kTakingOffOrLanding || !p->isOnSite || !p->site || !p->site->base || !p->site->base->owner) return false;
    const float along = p->site->toLocal.pose().toWorld(worldPose(p).place.v).z;
    return along > (isKind(p->site->base->owner.get(), kShip) ? 40.0f : 80.0f);
}

// ---- a new state
void stateChanged(Plane* p, u32 atOnce) {
    const s32 state = statusOf(p).state;
    const bool gear = state != kUnderPlayer && !(state == kFlying && statusOf(p).stateSeconds > 5.0f), wings = isOutside(state);
    ActuatorSet& parts = *p->actuators.get();
    if ((atOnce & 0xFF) == 0) {
        parts.move(parts.gear, gear);
        parts.move(parts.wings, wings);
        if (!isOutside(state) && state != kLaunching) {                      // it stands: no speed, engines quiet
            p->input.power = 0.0f;
            p->flight.localVelocity = p->flight.localSpin = kNoVector;
            call(::game::exe::fn::planes::toWorldVelocity, &p->flight);
            call(::game::exe::fn::planes::stopLoops, &p->engines);
            call(::game::exe::fn::planes::stepEffects, &p->engines, {0.0f});
        }
    } else {
        parts.put(parts.gear, gear);
        parts.put(parts.wings, wings);
        call(::game::exe::fn::planes::effectsOfState, &p->engines, {p->isFlying()});
    }
    if (statusOf(p).state == kFlying || statusOf(p).state == kUnderPlayer || statusOf(p).state == kLaunching) p->engineIsOn = 1;
    if (statusOf(p).state == kStowed || statusOf(p).state == kInside || !p->inWorld) syncElevatorPosition(p);
}
bool setState(Plane* p, s32 state) {
    if (state == kShown) p->input.power = 0.0f;
    const s32 before = statusOf(p).state;
    if (before == state) return false;
    p->state = statusOf(p).state = state;
    landingOf(p).requestProbe();
    if (state == kLaunching) p->input.power = 1.0f;
    if (state == kTakingOffOrLanding || state == kBraking) beginGroundRun(p);
    if (state == kUnderPlayer || state == kFlying) {
        constexpr float kLongAgo = 3600.0f;
        p->unknown910 = 0;
        p->isLanding = statusOf(p).isLanding = 0;
        if (state == kUnderPlayer) p->unknown90C = statusOf(p).waterFill = 0.0f;
        else p->stateSeconds = statusOf(p).stateSeconds = before == kTakingOffOrLanding || before == kLaunching ? 0.0f : kLongAgo;
    }
    stateChanged(p, 0);
    return true;
}
void tellState(const Plane* p, s32 state) {
    sendFlightState(p, statusOf(p).state, state);
}
void requestState(Plane* p, s32 state, u32 always) {                         // a guest only does what cannot wait for the host
    const bool asGuest = owners::game<Ref<ai::Game>>().get()->sessionMode == 2;
    if (asGuest && statusOf(p).state == kShown && state == kTakingOffOrLanding) return;
    if ((always & 0xFF) == 0 && statusOf(p).state == state) return;
    if (!asGuest) tellState(p, state);
    else if (state == kLaunching || (isOutside(statusOf(p).state) && isOutside(state))) call(::game::exe::fn::planes::setState, p, {state});
}
void goOnLanding(Plane* p) { if (statusOf(p).isLanding) requestState(p, kTakingOffOrLanding, 1); }
void requestShown(Plane* p) { if (statusOf(p).state != kShown && owners::game<Ref<ai::Game>>().get()->sessionMode != 2) tellState(p, kShown); }
void requestStowed(Plane* p) { if (statusOf(p).state != kStowed && owners::game<Ref<ai::Game>>().get()->sessionMode != 2) tellState(p, kStowed); }
void changeGroundState(Plane* p, s32 state) {
    p->state = statusOf(p).state = state;
    landingOf(p).requestProbe();
    beginGroundRun(p);
    stateChanged(p, 0);
}
void stopBraking(Plane* p) { if (statusOf(p).state == kBraking) changeGroundState(p, kTakingOffOrLanding); }
void startBraking(Plane* p) {                                                // its wheels have touched the deck
    if (statusOf(p).state != kTakingOffOrLanding) return;
    changeGroundState(p, kBraking);
    constexpr s32 kLandedKamikaze = 1;
    if (p->isActive() && isKind(p, kKamikaze) && p->site && p->site->base->owner->side == p->side) call(::game::exe::fn::planes::achievement, ownedByGame(calls::kScoring), {p, kLandedKamikaze});
}
void endLandingMode(Plane* p) { p->isLanding = statusOf(p).isLanding = 0; }
void setLaunchDelay(Plane* p, u32 on) { p->launchDelay = statusOf(p).launchDelay = (on & 0xFF) != 0 ? 5.0f : -1.0f; }
void enterHangar(Plane* p) {
    p->isInHangar = 1;
    attachToElevator(p, false);
}
void showOnDeck(Plane* p) {                                                  // and hide it below
    if (!p->sceneNode) return;
    if (statusOf(p).state == kStowed || statusOf(p).state == kInside) {
        call(::game::exe::fn::planes::disableNode, p, {0});
        attachToElevator(p, false);
        return;
    }
    if (!p->inWorld) call(::game::exe::fn::planes::enableNode, p, {0});
    attachToElevator(p, true);
    call(::game::exe::fn::planes::updateHud, p, {1.0f});
}
void setSite(Plane* p, Site* site) {                                         // the place where it stands; hears of the end of its owner
    const void* watcher = &at<u32>(p, 0x10);
    if (p->site.get() == site) return;
    if (p->site && p->site->base) {
        unwatch(p->site->base->owner.get(), watcher);
        p->site->base->deck[0x1C] = 1;                                       // ? the deck has to look again who stands there
    }
    if (site) watch(site->base->owner.get(), watcher);
    setRef(p->site, site);
}

// ---- hits, the end, new weapons
void impact(Plane* p, const Message* m) {
    struct Hit { s32 kind; Vec3 normal, place; } hit;
    std::memcpy(&hit, m->words, sizeof hit);
    constexpr s32 kGlances = 2, kWater = 3;                                  // ?
    if (hit.kind == kGlances) {
        startFall(p);
        if (p->dead) return;
        callVirtual(p, 28, {1});
        p->unknownC10 = 99.0f;
        return;
    }
    callRegisters(::game::exe::fn::shot::endEffect, p->modeClass.get() + (hit.kind == kWater ? 0x38 : 0x28), &hit.normal, {&hit.place});
    kill(p, 1);
}
struct HitRecord { union { FIELD(0x04, Ref<Unit>, by); FIELD(0x34, s32, part); FIELD(0x38, Ref<u32>, zone); }; };
bool applyHit(Plane* p, HitRecord* hit) {
    p->unknown520 = 0;
    if (hit->by && isKind(hit->by.get(), kVehicle)) p->rammed = statusOf(p).rammed = 1;
    if (owners::playerObject<u32>() == p->squadron.address)
        if (const Unit* from = call<const Unit*>(::game::exe::fn::ship::hitHull, hit)) {
            u8* hud = at<Ref<u8>>(owners::view<Ref<u8>>().get(), 0x68).get();
            call(::game::exe::fn::hitMarks::add, hud + 0x16C, {&worldPose(from).place.v});
        }
    if (!p->hidesHits && !p->dead && p->squadron) callVirtual(p->squadron.get(), 59, {hit});
    if (p->pilot) call(::game::exe::fn::planes::hitPilot, p->pilot.get(), {hit});
    if (hit->part != -1) p->lastHitPart = hit->zone[1];
    call(::game::exe::fn::unitInstance::applyHitRecord, p, {hit});
    return true;
}
void endOwned(Ref<void>& object) {
    if (object) callVirtual(object.get(), 4);
    object.address = 0;
}
void lost(Plane* p) {
    namespace wreck = ::game::exe::var::planes;
    p->wreckSeconds = statusOf(p).wreckSeconds = randomBetween(0, global<float>(wreck::longestWreck), global<float>(wreck::shortestWreck));
    if (pilotRoleOwner(p) != kNobody) p->lastOwner = pilotRoleOwner(p);
    call(::game::exe::fn::planes::unitLost, p);
    if (p->squadron) call(::game::exe::fn::planes::removePlane, p->squadron.get(), {p, 0});
    endOwned(reinterpret_cast<Ref<void>&>(p->pilot));
    endOwned(p->unknown6DC);
}
constexpr s32 kRackKind = 0x25, kBombKind = 0x2A, kMostRacks = 8;            // ? racks: parts that hold bombs, torpedoes or rockets
void reEquip(Plane* p, u32 loadout) {
    auto& bay = bayOf(p);
    bay.refill = 1;
    for (s32 i = 0; i < bay.count; ++i) kill(bay.rack<Unit>(i), 1);
    setLoadout(p, loadout);
    call(::game::exe::fn::planes::addDevices, p, {call(::game::exe::fn::rack::loadoutOf, p->cls.get(), {loadout}), 0, 0});
    bay.count = p->rackCount = 0;
    for (Unit* part = firstPartOf(p); part; part = nextPartOf(part))
        if (isKind(part, kRackKind) && part->unknown05F == 0 && bay.count < kMostRacks) addRack(p, part);
}
void setRoundsToDrop(Plane* p, s32 rounds) { bayOf(p).queue.orders = p->roundsToDrop = rounds > 0 && p->inWorld && call<bool>(::game::exe::fn::planes::canDrop, p, {0}) ? rounds : 0; }
s32 droppableRounds(const Plane* p) {
    s32 rounds = 0;
    for (Unit* part = firstPartOf(p); part; part = nextPartOf(part))
        if (isKind(part, kRackKind) && callVirtual<bool>(part, 132, {kBombKind, 0})) rounds += call<s32>(::game::exe::fn::planes::roundsIn, part);
    return rounds;
}
void restoreHealth(Plane* p) {
    call(::game::exe::fn::planes::restoreHealth, p);
    p->shares = {1.0f, 1.0f, 1.0f, {1.0f, 1.0f, 1.0f, 1.0f}};
    p->unknownBE8 = kNoVector;
    call(::game::exe::fn::planes::resetEngines, &p->engines);
}
void ram(const Ref<void>* bodies) {                                          // two planes have met: the first one takes the damage. Both have to fly
    const auto aircraft = [](const Ref<void>& contact) {
        void* body = call<void*>(::game::exe::fn::planes::bodyOf, contact.get());
        return at<Ref<Plane>>(body, 0x6C).get();
    };
    Plane* plane = aircraft(bodies[0]);
    const Plane* other = aircraft(bodies[1]);
    if (!plane->isFlying() || !other->isFlying() || statusOf(plane).rammed) return;
    plane->rammed = statusOf(plane).rammed = 1;
    callVirtual(plane, 107, {1.0e7f});
}

// ---- the cockpit the player looks out of
void hideNode(void* node) {
    call(::game::exe::fn::node::setVisibility, node, {0.0f, 0});
    Vec3 farAway{1.0e5f, 1.0e5f, 1.0e5f};
    callVirtual(node, 11, {&farAway});
}
void showAtOwner(void* node) { Vec3 here = kNoVector; callVirtual(node, 11, {&here}); }

void attachCockpit(u32 node) { call(::game::exe::fn::planes::attachCockpit, at<Ref<void>>(owners::renderService<Ref<u8>>().get(), 0x0C).get(), {node}); }
bool hasCockpit(const Plane* p) { return p->cockpitNode && p->cockpitParts && at<u32>(owners::renderService<Ref<u8>>().get(), 0x0C) != 0; }
void enterCockpit(Plane* p) {
    if (!hasCockpit(p)) return;
    showAtOwner(p->cockpitNode.get());
    hideNode(p->cockpitParts.get());
    p->isCockpitShown = statusOf(p).cockpitShown = 1;
    attachCockpit(p->cockpitNode.address);
}
const Matrix kNoTurn = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});
void leaveCockpit(Plane* p) {
    if (hasCockpit(p)) {
        hideNode(p->cockpitNode.get());
        call(::game::exe::fn::node::setVisibility, p->cockpitParts.get(), {1.0f, 0});
        showAtOwner(p->cockpitParts.get());
        p->isCockpitShown = statusOf(p).cockpitShown = 0;
        attachCockpit(0);
    }
    auto& status = statusOf(p);
    p->cockpitPose = status.cockpitPose = kNoTurn;
    p->cockpitInverse = status.cockpitInverse = kNoTurn;
}
void turnCockpit(Plane* p) {                                                 // with the head of the pilot
    constexpr float kTooLittle = 0.001f;
    auto& status = statusOf(p);
    if (status.cockpitShown && call<bool>(::game::exe::fn::planes::isViewed, p)) {
        const float turn = std::fabs(statusOf(p).headTurn) > kTooLittle ? -statusOf(p).headTurn : 0.0f, tilt = std::fabs(statusOf(p).headTilt) > kTooLittle ? statusOf(p).headTilt : 0.0f;
        p->cockpitPose = status.cockpitPose = Matrix::of({turnFromAngles(tilt, turn, 0.0f), kNoVector});
        p->cockpitInverse = status.cockpitInverse = inverseOf(status.cockpitPose);
    }
    call(::game::exe::fn::planes::refreshNode, p);
}
void select(Plane* p, u32 on) { bayOf(p).queue.selected = p->isSelected = (on & 0xFF) != 0 ? insideBay(p, currentStep()) : 0; }

extern "C" const x32::Fn k3a_007BAC80 = GAME_MEMBER(hideNode); extern "C" void k3_007BAC80(x32::Cpu& c) { k3a_007BAC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BCBE0 = GAME_MEMBER(setRoundsToDrop); extern "C" void k3_007BCBE0(x32::Cpu& c) { k3a_007BCBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1430 = GAME_MEMBER(setState); extern "C" void k3_007C1430(x32::Cpu& c) { k3a_007C1430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8CE0 = GAME_MEMBER(setGearMode); extern "C" void k3_007B8CE0(x32::Cpu& c) { k3a_007B8CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B96C0 = GAME_MEMBER(enterHangar); extern "C" void k3_007B96C0(x32::Cpu& c) { k3a_007B96C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BC5B0 = GAME_MEMBER(isDown); extern "C" void k3_007BC5B0(x32::Cpu& c) { k3a_007BC5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1680 = GAME_MEMBER(stopBraking); extern "C" void k3_007C1680(x32::Cpu& c) { k3a_007C1680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C16F0 = GAME_MEMBER(startBraking); extern "C" void k3_007C16F0(x32::Cpu& c) { k3a_007C16F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8AD0 = GAME_MEMBER(leadsFlight); extern "C" void k3_007B8AD0(x32::Cpu& c) { k3a_007B8AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8D10 = GAME_MEMBER(wingsAreOut); extern "C" void k3_007B8D10(x32::Cpu& c) { k3a_007B8D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8D70 = GAME_MEMBER(gearIsDown); extern "C" void k3_007B8D70(x32::Cpu& c) { k3a_007B8D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8DA0 = GAME_MEMBER(foldWings); extern "C" void k3_007B8DA0(x32::Cpu& c) { k3a_007B8DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8DC0 = GAME_MEMBER(spreadWings); extern "C" void k3_007B8DC0(x32::Cpu& c) { k3a_007B8DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BB150 = GAME_MEMBER(select); extern "C" void k3_007BB150(x32::Cpu& c) { k3a_007BB150(c); }   // K3 direct target

namespace effects = ::game::xeffects74d780e;
s32 fireEngine(Plane* p, void* args) {
    s32 index = -1;
    if (args) {
        effects::LuaObject argument{};
        auto* value = effects::exe::LuaObject_GetInteger(effects::exe::LuaObject_ArgumentAt(args, &argument, 2));
        index = static_cast<s32>(addressOf(value));
        effects::exe::LuaObject_Destruct(&argument, value);
    }
    if (index != -1) return index;
    return effects::exe::RandomThreads_NextU32(1) % p->cls->fireSources;
}
bool startNamedEffect(Plane* p, const String* name, void* args) {
    const auto named = [name](u32 text) {
        return effects::exe::NativeString_EqualsCStringInsensitive(name, text);
    };
    const bool explode = named(effects::kText_explosion) || !isOutside(statusOf(p).state) ||
                         (!p->isFlying() && unitSpeed(p) < 0.2777778f);
    const bool delayed = named(effects::kText_explosion_delayed);
    if (explode || delayed) {
        p->unknownC10 = delayed && !explode && !statusOf(p).rammed
            ? randomBetween(0, std::bit_cast<float>(effects::g_E18710), std::bit_cast<float>(effects::g_E1870C)) : -1.0f;
        const float delay = p->unknownC10;
        Message m(99, effects::kTable_SessionMessage99);
        m.numbers[0] = delay;
        route(p, m, kEverybody);
        return true;
    }
    u32 room[24]{};
    const auto send = [p](effects::SessionMessage* m) { effects::exe::Session_RouteMessage(p, m, kEverybody, 0); };
    if (named(effects::kText_splash)) {
        send(effects::exe::SessionMessage100_Construct(room));
        return true;
    }
    if (named(effects::kText_enginefire)) {
        if (p->cls->fireSources > 0)
            send(effects::exe::SessionMessage_ENGINEFIREFAILURE_Construct(room, fireEngine(p, args), 99.0f));
        return true;
    }
    if (named(effects::kText_powerlost)) {
        p->unknownC10 = 1000.0f;
        send(effects::exe::SessionMessage_ENGINESLOSTFAILURE_Construct(room, p->unknownC10));
    } else {
        const bool random = named(effects::kText_spinning);
        const bool left = !random && named(effects::kText_leftspinning);
        if (!random && !left && !named(effects::kText_rightspinning)) return true;
        p->unknownC10 = 1000.0f;
        if (!p->spinsDown) {
            const bool right = random ? randomBetween(1, 0.0f, 1.0f) < 0.5f : !left;
            send(effects::exe::SessionMessage_SPINNINGFAILURE_Construct(room, right, p->unknownC10));
        }
    }
    if (owners::game<Ref<ai::Game>>().get()->sessionMode != 0)
        send(effects::exe::SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(room, p));
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Plane_StartNamedEffect), "planes_state", "startNamedEffect", GAME_MEMBER(startNamedEffect)},
    {EXE_ROW(fn::planes::BSP_Plane_SaveToArchive), "planes_state", "savePlaneArchive", GAME_MEMBER(savePlaneArchive)},
    {0x7B83F0, "planes_state", "setLaunchDelay", GAME_MEMBER(setLaunchDelay)},
    {0x7B8450, "planes_state", "endLandingMode", GAME_MEMBER(endLandingMode)},
    {0x7B8AD0, "planes_state", "leadsFlight", k3a_007B8AD0},
    {0x7B8BD0, "planes_state", "fliesOrStands", GAME_MEMBER(fliesOrStands)},
    {0x7B8C20, "planes_state", "isCockpitShown", GAME_MEMBER(isCockpitShown)},
    {0x7B8CE0, "planes_state", "setGearMode", k3a_007B8CE0},
    {0x7B8D10, "planes_state", "wingsAreOut", k3a_007B8D10},
    {0x7B8D40, "planes_state", "wingsAreIn", GAME_MEMBER(wingsAreIn)},
    {0x7B8D70, "planes_state", "gearIsDown", k3a_007B8D70},
    {0x7B8DA0, "planes_state", "foldWings", k3a_007B8DA0},
    {0x7B8DC0, "planes_state", "spreadWings", k3a_007B8DC0},
    {0x7B8DE0, "planes_state", "foldWingsAtOnce", GAME_MEMBER(foldWingsAtOnce)},
    {0x7B8E80, "planes_state", "setSite", GAME_MEMBER(setSite)},
    {0x7B95E0, "planes_state", "leadsWingmen", GAME_MEMBER(leadsWingmen)},
    {0x7B96C0, "planes_state", "enterHangar", k3a_007B96C0},
    {0x7B97E0, "planes_state", "squadronOf", GAME_MEMBER(squadronOf)},
    {0x7B97F0, "planes_state", "restoreHealth", GAME_MEMBER(restoreHealth)},
    {0x7BAC80, "planes_state", "hideNode", k3a_007BAC80},
    {0x7BAD00, "planes_state", "ram", GAME_STDCALL(ram)},
    {0x7BB150, "planes_state", "select", k3a_007BB150},
    {0x7BB310, "planes_state", "turnCockpit", GAME_MEMBER(turnCockpit)},
    {0x7BBA10, "planes_state", "impact", GAME_MEMBER(impact)},
    {0x7BBC50, "planes_state", "standsAheadOnDeck", GAME_MEMBER(standsAheadOnDeck)},
    {0x7BBCF0, "planes_state", "applyHit", GAME_MEMBER(applyHit)},
    {0x7BC550, "planes_state", "showOnDeck", GAME_MEMBER(showOnDeck)},
    {0x7BC5B0, "planes_state", "isDown", k3a_007BC5B0},
    {0x7BC610, "planes_state", "enterCockpit", GAME_MEMBER(enterCockpit)},
    {0x7BC690, "planes_state", "leaveCockpit", GAME_MEMBER(leaveCockpit)},
    {0x7BCAA0, "planes_state", "lost", GAME_MEMBER(lost)},
    {0x7BCB30, "planes_state", "reEquip", GAME_MEMBER(reEquip)},
    {0x7BCBE0, "planes_state", "setRoundsToDrop", k3a_007BCBE0},
    {0x7C11E0, "planes_state", "stateChanged", GAME_MEMBER(stateChanged)},
    {0x7C1430, "planes_state", "setState", k3a_007C1430},
    {0x7C1570, "planes_state", "requestState", GAME_MEMBER(requestState)},
    {0x7C1680, "planes_state", "stopBraking", k3a_007C1680},
    {0x7C16F0, "planes_state", "startBraking", k3a_007C16F0},
    {0x7C17D0, "planes_state", "goOnLanding", GAME_MEMBER(goOnLanding)},
    {0x7C1F60, "planes_state", "droppableRounds", GAME_MEMBER(droppableRounds)},
    {0x7C2090, "planes_state", "requestShown", GAME_MEMBER(requestShown)},
    {0x7C2130, "planes_state", "requestStowed", GAME_MEMBER(requestStowed)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
