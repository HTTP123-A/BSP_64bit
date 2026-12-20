// plane_state.cpp - from the hangar over the deck into the air and back: the state of a plane, what changes with it, and the moving parts of its model.
#include "../shared/owners.h"
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
// ---- moving parts
bool gearIsDown(const Plane* p) { const Actuator& gear = p->actuators->gear; return !gear.exists || gear.place == 1.0f; }
bool wingsAreOut(const Plane* p) { const Actuator& wings = p->actuators->wings; return !wings.exists || wings.place == 1.0f; }
bool wingsAreIn(const Plane* p) { const Actuator& wings = p->actuators->wings; return !wings.exists || wings.place == 0.0f; }
void foldWings(const Plane* p) { p->actuators->move(p->actuators->wings, false); }
void spreadWings(const Plane* p) { p->actuators->move(p->actuators->wings, true); }
void foldWingsAtOnce(const Plane* p) { p->actuators->put(p->actuators->wings, false); }
void setGearMode(Plane* p, s32 mode, u32 atOnce) {                           // ? 0 = as the state says, 1 = down, 2 = up
    p->gearMode = mode;
    if ((atOnce & 0xFF) == 0 || mode == 0) return;
    p->gearIsOut = mode == 1;
    p->actuators->put(p->actuators->gear, mode == 1);
}

// ---- questions
bool leadsFlight(const Plane* p) { return p->index == 0; }
bool leadsWingmen(const Plane* p) { return p->index == 0 && p->squadron && p->squadron->readyWingmen > 0; }
bool fliesOrStands(const Plane* p) {
    return p->isFlying() || p->state == kUnderPlayer || (p->state == kTakingOffOrLanding && p->isOnSite);
}
bool isCockpitShown(const Plane* p) { return p->isCockpitShown != 0; }
Squadron* squadronOf(const Plane* p) { return p->squadron.get(); }
u8 isDown(const Plane* p) {                                                  // ? can be given up or sent out again
    if (isSteeredFromElsewhere(p)) return p->isDownElsewhere;               // the exe hands on the byte as it is (7BC5B6)
    if ((p->state != kFlying && p->state != kUnderPlayer && p->state != kTakingOffOrLanding) || p->launchDelay > 0.0f) return false;
    if (at<float>(p, 0x150) <= 0.0f) return true;
    const s32 player = at<s32>(p, 0x1AC);
    return player != kNobody && !isComputer(p, player);
}
bool standsAheadOnDeck(const Plane* p) {                                     // beyond the length a landing needs
    if (p->state != kTakingOffOrLanding || !p->isOnSite || !p->site || !p->site->base || !p->site->base->owner) return false;
    const float along = p->site->toLocal.pose().toWorld(worldPose(p).place.v).z;
    return along > (isKind(p->site->base->owner.get(), kShip) ? 40.0f : 80.0f);
}

// ---- a new state
void stateChanged(Plane* p, u32 atOnce) {
    const s32 state = p->state;
    const bool gear = state != kUnderPlayer && !(state == kFlying && p->stateSeconds > 5.0f), wings = isOutside(state);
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
    if (p->state == kFlying || p->state == kUnderPlayer || p->state == kLaunching) p->engineIsOn = 1;
    if (p->state == kStowed || p->state == kInside || !p->inWorld) call(::game::exe::fn::planes::syncElevator, p);
}
bool setState(Plane* p, s32 state) {
    if (state == kShown) p->input.power = 0.0f;
    const s32 before = p->state;
    if (before == state) return false;
    p->state = state;
    p->unknownC04 = -1.0f;
    if (state == kLaunching) p->input.power = 1.0f;
    if (state == kTakingOffOrLanding || state == kBraking) beginGroundRun(p);
    if (state == kUnderPlayer || state == kFlying) {
        constexpr float kLongAgo = 3600.0f;
        p->unknown910 = 0;
        p->isLanding = 0;
        if (state == kUnderPlayer) p->unknown90C = 0.0f;
        else p->stateSeconds = before == kTakingOffOrLanding || before == kLaunching ? 0.0f : kLongAgo;
    }
    call(::game::exe::fn::planes::stateChanged, p, {0});
    return true;
}
void tellState(const Plane* p, s32 state) {
    Message m(0xC3, ::game::exe::var::planes::stateMessage);
    m.bytes[0] = static_cast<u8>(p->state);
    m.bytes[1] = static_cast<u8>(state);
    route(p, m, kEverybody);
}
void requestState(Plane* p, s32 state, u32 always) {                         // a guest only does what cannot wait for the host
    const bool asGuest = owners::game<Ref<ai::Game>>().get()->sessionMode == 2;
    if (asGuest && p->state == kShown && state == kTakingOffOrLanding) return;
    if ((always & 0xFF) == 0 && p->state == state) return;
    if (!asGuest) tellState(p, state);
    else if (state == kLaunching || (isOutside(p->state) && isOutside(state))) call(::game::exe::fn::planes::setState, p, {state});
}
void goOnLanding(Plane* p) { if (p->isLanding) requestState(p, kTakingOffOrLanding, 1); }
void requestShown(Plane* p) { if (p->state != kShown && owners::game<Ref<ai::Game>>().get()->sessionMode != 2) tellState(p, kShown); }
void requestStowed(Plane* p) { if (p->state != kStowed && owners::game<Ref<ai::Game>>().get()->sessionMode != 2) tellState(p, kStowed); }
void changeGroundState(Plane* p, s32 state) {
    p->state = state;
    p->unknownC04 = -1.0f;
    beginGroundRun(p);
    call(::game::exe::fn::planes::stateChanged, p, {0});
}
void stopBraking(Plane* p) { if (p->state == kBraking) changeGroundState(p, kTakingOffOrLanding); }
void startBraking(Plane* p) {                                                // its wheels have touched the deck
    if (p->state != kTakingOffOrLanding) return;
    changeGroundState(p, kBraking);
    constexpr s32 kLandedKamikaze = 1;
    if (p->isActive() && isKind(p, kKamikaze) && p->site && p->site->base->owner->side == p->side) call(::game::exe::fn::planes::achievement, ownedByGame(calls::kScoring), {p, kLandedKamikaze});
}
void endLandingMode(Plane* p) { p->isLanding = 0; }
void setLaunchDelay(Plane* p, u32 on) { p->launchDelay = (on & 0xFF) != 0 ? 5.0f : -1.0f; }
void enterHangar(Plane* p) {
    p->isInHangar = 1;
    call(::game::exe::fn::plane::setElevatorAttachment, p, {0});
}
void showOnDeck(Plane* p) {                                                  // and hide it below
    if (!p->sceneNode) return;
    if (p->state == kStowed || p->state == kInside) {
        call(::game::exe::fn::planes::disableNode, p, {0});
        call(::game::exe::fn::plane::setElevatorAttachment, p, {0});
        return;
    }
    if (!p->inWorld) call(::game::exe::fn::planes::enableNode, p, {0});
    call(::game::exe::fn::plane::setElevatorAttachment, p, {1});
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
        call(::game::exe::fn::planes::tearDown, &p->flight, {0});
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
    if (hit->by && isKind(hit->by.get(), kVehicle)) p->rammed = 1;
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
    p->wreckSeconds = callFloat(::game::exe::fn::random::between, 0, {global<float>(::game::exe::var::planes::longestWreck), global<float>(::game::exe::var::planes::shortestWreck)});
    if (pilotRoleOwner(p) != kNobody) p->lastOwner = pilotRoleOwner(p);
    call(::game::exe::fn::planes::unitLost, p);
    if (p->squadron) call(::game::exe::fn::planes::removePlane, p->squadron.get(), {p, 0});
    endOwned(reinterpret_cast<Ref<void>&>(p->pilot));
    endOwned(p->unknown6DC);
}
constexpr s32 kRackKind = 0x25, kBombKind = 0x2A, kMostRacks = 8;            // ? racks: parts that hold bombs, torpedoes or rockets
void reEquip(Plane* p, u32 loadout) {
    p->wasReEquipped = 1;
    for (s32 i = 0; i < p->rackCount; ++i) kill(p->racks[i].get(), 1);
    p->loadout = loadout;
    call(::game::exe::fn::planes::addDevices, p, {call(::game::exe::fn::rack::loadoutOf, p->cls.get(), {loadout}), 0, 0});
    p->rackCount = 0;
    for (Unit* part = firstPartOf(p); part; part = nextPartOf(part))
        if (isKind(part, kRackKind) && part->unknown05F == 0 && p->rackCount < kMostRacks) setRef(p->racks[p->rackCount++], part);
}
void setRoundsToDrop(Plane* p, s32 rounds) { p->roundsToDrop = rounds > 0 && p->inWorld && call<bool>(::game::exe::fn::planes::canDrop, p, {0}) ? rounds : 0; }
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
    Plane* plane = at<Ref<Plane>>(call<void*>(::game::exe::fn::planes::bodyOf, bodies[0].get()), 0x6C).get();
    const Plane* other = at<Ref<Plane>>(call<void*>(::game::exe::fn::planes::bodyOf, bodies[1].get()), 0x6C).get();
    if (!plane->isFlying() || !other->isFlying() || plane->rammed) return;
    plane->rammed = 1;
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
    call(::game::exe::fn::planes::hideModel, p->cockpitParts.get());
    p->isCockpitShown = 1;
    attachCockpit(p->cockpitNode.address);
}
const Matrix kNoTurn = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});
void leaveCockpit(Plane* p) {
    if (hasCockpit(p)) {
        call(::game::exe::fn::planes::hideModel, p->cockpitNode.get());
        call(::game::exe::fn::node::setVisibility, p->cockpitParts.get(), {1.0f, 0});
        showAtOwner(p->cockpitParts.get());
        p->isCockpitShown = 0;
        attachCockpit(0);
    }
    p->cockpitPose = p->cockpitInverse = kNoTurn;
}
void turnCockpit(Plane* p) {                                                 // with the head of the pilot
    constexpr float kTooLittle = 0.001f;
    if (p->isCockpitShown && call<bool>(::game::exe::fn::planes::isViewed, p)) {
        const float turn = std::fabs(p->headTurn) > kTooLittle ? -p->headTurn : 0.0f, tilt = std::fabs(p->headTilt) > kTooLittle ? p->headTilt : 0.0f;
        p->cockpitPose = Matrix::of({turnFromAngles(tilt, turn, 0.0f), kNoVector});
        p->cockpitInverse = inverseOf(p->cockpitPose);
    }
    call(::game::exe::fn::planes::refreshNode, p);
}
void select(Plane* p, u32 on) { p->isSelected = (on & 0xFF) != 0 ? at<u8>(p, 0x9C3 + 8 * currentStep()) : 0; }

x32::Rep rows[] = {
    {0x7B83F0, "planes_state", "setLaunchDelay", GAME_MEMBER(setLaunchDelay)},
    {0x7B8450, "planes_state", "endLandingMode", GAME_MEMBER(endLandingMode)},
    {0x7B8AD0, "planes_state", "leadsFlight", GAME_MEMBER(leadsFlight)},
    {0x7B8BD0, "planes_state", "fliesOrStands", GAME_MEMBER(fliesOrStands)},
    {0x7B8C20, "planes_state", "isCockpitShown", GAME_MEMBER(isCockpitShown)},
    {0x7B8CE0, "planes_state", "setGearMode", GAME_MEMBER(setGearMode)},
    {0x7B8D10, "planes_state", "wingsAreOut", GAME_MEMBER(wingsAreOut)},
    {0x7B8D40, "planes_state", "wingsAreIn", GAME_MEMBER(wingsAreIn)},
    {0x7B8D70, "planes_state", "gearIsDown", GAME_MEMBER(gearIsDown)},
    {0x7B8DA0, "planes_state", "foldWings", GAME_MEMBER(foldWings)},
    {0x7B8DC0, "planes_state", "spreadWings", GAME_MEMBER(spreadWings)},
    {0x7B8DE0, "planes_state", "foldWingsAtOnce", GAME_MEMBER(foldWingsAtOnce)},
    {0x7B8E80, "planes_state", "setSite", GAME_MEMBER(setSite)},
    {0x7B95E0, "planes_state", "leadsWingmen", GAME_MEMBER(leadsWingmen)},
    {0x7B96C0, "planes_state", "enterHangar", GAME_MEMBER(enterHangar)},
    {0x7B97E0, "planes_state", "squadronOf", GAME_MEMBER(squadronOf)},
    {0x7B97F0, "planes_state", "restoreHealth", GAME_MEMBER(restoreHealth)},
    {0x7BAC80, "planes_state", "hideNode", GAME_MEMBER(hideNode)},
    {0x7BAD00, "planes_state", "ram", GAME_STDCALL(ram)},
    {0x7BB150, "planes_state", "select", GAME_MEMBER(select)},
    {0x7BB310, "planes_state", "turnCockpit", GAME_MEMBER(turnCockpit)},
    {0x7BBA10, "planes_state", "impact", GAME_MEMBER(impact)},
    {0x7BBC50, "planes_state", "standsAheadOnDeck", GAME_MEMBER(standsAheadOnDeck)},
    {0x7BBCF0, "planes_state", "applyHit", GAME_MEMBER(applyHit)},
    {0x7BC550, "planes_state", "showOnDeck", GAME_MEMBER(showOnDeck)},
    {0x7BC5B0, "planes_state", "isDown", GAME_MEMBER(isDown)},
    {0x7BC610, "planes_state", "enterCockpit", GAME_MEMBER(enterCockpit)},
    {0x7BC690, "planes_state", "leaveCockpit", GAME_MEMBER(leaveCockpit)},
    {0x7BCAA0, "planes_state", "lost", GAME_MEMBER(lost)},
    {0x7BCB30, "planes_state", "reEquip", GAME_MEMBER(reEquip)},
    {0x7BCBE0, "planes_state", "setRoundsToDrop", GAME_MEMBER(setRoundsToDrop)},
    {0x7C11E0, "planes_state", "stateChanged", GAME_MEMBER(stateChanged)},
    {0x7C1430, "planes_state", "setState", GAME_MEMBER(setState)},
    {0x7C1570, "planes_state", "requestState", GAME_MEMBER(requestState)},
    {0x7C1680, "planes_state", "stopBraking", GAME_MEMBER(stopBraking)},
    {0x7C16F0, "planes_state", "startBraking", GAME_MEMBER(startBraking)},
    {0x7C17D0, "planes_state", "goOnLanding", GAME_MEMBER(goOnLanding)},
    {0x7C1F60, "planes_state", "droppableRounds", GAME_MEMBER(droppableRounds)},
    {0x7C2090, "planes_state", "requestShown", GAME_MEMBER(requestShown)},
    {0x7C2130, "planes_state", "requestStowed", GAME_MEMBER(requestStowed)},
};
extern "C" const x32::Fn k3a_007C1430 = GAME_MEMBER(setState); extern "C" void k3_007C1430(x32::Cpu& c) { k3a_007C1430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8CE0 = GAME_MEMBER(setGearMode); extern "C" void k3_007B8CE0(x32::Cpu& c) { k3a_007B8CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B96C0 = GAME_MEMBER(enterHangar); extern "C" void k3_007B96C0(x32::Cpu& c) { k3a_007B96C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BAC80 = GAME_MEMBER(hideNode); extern "C" void k3_007BAC80(x32::Cpu& c) { k3a_007BAC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BC5B0 = GAME_MEMBER(isDown); extern "C" void k3_007BC5B0(x32::Cpu& c) { k3a_007BC5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BCBE0 = GAME_MEMBER(setRoundsToDrop); extern "C" void k3_007BCBE0(x32::Cpu& c) { k3a_007BCBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1680 = GAME_MEMBER(stopBraking); extern "C" void k3_007C1680(x32::Cpu& c) { k3a_007C1680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C16F0 = GAME_MEMBER(startBraking); extern "C" void k3_007C16F0(x32::Cpu& c) { k3a_007C16F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8AD0 = GAME_MEMBER(leadsFlight); extern "C" void k3_007B8AD0(x32::Cpu& c) { k3a_007B8AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8D10 = GAME_MEMBER(wingsAreOut); extern "C" void k3_007B8D10(x32::Cpu& c) { k3a_007B8D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8D70 = GAME_MEMBER(gearIsDown); extern "C" void k3_007B8D70(x32::Cpu& c) { k3a_007B8D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8DA0 = GAME_MEMBER(foldWings); extern "C" void k3_007B8DA0(x32::Cpu& c) { k3a_007B8DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B8DC0 = GAME_MEMBER(spreadWings); extern "C" void k3_007B8DC0(x32::Cpu& c) { k3a_007B8DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BB150 = GAME_MEMBER(select); extern "C" void k3_007BB150(x32::Cpu& c) { k3a_007BB150(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
