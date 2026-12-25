// plane_steps.cpp - a plane changes its place in the world: on a deck, off it, out of the hangar, down on the runway, out of the map, dead. And the messages that say so.
#include "own/shared/attack_trace.h"
#include "../shared/owners.h"
#include "air_base.h"
#include "airframe.h"
#include "own/shared/handles.h"
#include "own/shared/removed.h"
#include "own/ships/unit_state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <atomic>
#include "own/generated_planes/xplanes7cd520e_calls.h"
#include "arrest.h"                                         // [carrier] arrest: the wires of a carrier deck

namespace game::planes {
namespace {
constexpr s32 kAirfield = 9, kLandingGround = 0x45;                          // ? which of them is the ship; see baseOf() in air_base.cpp
bool isGuestNow() { return owners::game<Ref<ai::Game>>().get()->sessionMode == 2; }
bool isGroundState(s32 state) { return state >= kStowed && state <= kBraking; }
Unit* ownerOfSite(const Site* site) { return site->base ? site->base->owner.get() : nullptr; }
void refreshAngles(Plane* p) { call(::game::exe::fn::planes::updateAngles, p, {0.0f}); }
void lookForSite(Plane* p, float seconds) { call(::game::exe::fn::planes::lookForSite, p, {seconds}); }              // < 0: at once
void tellChange(Plane* p, u32 isNew) { call(::game::exe::fn::planes::stateChanged, p, {isNew}); }
void die(const Plane* p, std::string_view how) { const OwnedString name(how); callVirtual(p, 101, {&name, 0}); }
bool hasPlayer(const Plane* p) { return pilotRoleOwner(p) != kNobody && !isComputer(p, pilotRoleOwner(p)); }

// ---- from the world into a ship and back. The speed is always against the parent
void notifyParent(Plane* p, Unit* parent) { callVirtual(p, 43, {parent}); }
void changeState(Plane* p, s32 state) { call(::game::exe::fn::planes::setState, p, {state}); }
void poseHasChanged(Plane* p) {
    invalidatePose(p);
    refreshSearch(p);                                      // what stands at the place of the plane in the search tables of the world
}
Matrix& localPlanePose(Plane* p) { return at<Matrix>(p, 0x74); }
void moveUnder(Plane* p, Unit* parent) {
    call(::game::exe::fn::planes::changeParent, &p->flight, {parent});
    Matrix& local = localPlanePose(p);
    if (parent) {
        const Turn toParent = worldInverse(parent).turn();
        const Vec3 place = worldInverse(parent).pose().toWorld(local.place.v);
        local = Matrix::of({{toParent.apply(local.right.v), toParent.apply(local.up.v), toParent.apply(local.front.v)}, place});
    } else local = worldPose(p);
    poseHasChanged(p);
    notifyParent(p, parent);
    poseHasChanged(p);
    call(::game::exe::fn::planes::refreshLocal, &p->flight);
}
void requestSurfaceState(Plane* p, s32 next) {
    const s32 state = statusOf(p).state;
    if (state == next) return;
    if (isGuestNow()) {
        if (isOutside(state)) changeState(p, next);
        return;
    }
    sendFlightState(p, state, next);
}
void leaveParent(Plane* p, u32 keepsDirection) {                             // off the deck
    if (at<u8>(p, 0xC49) != 0) return;
    if (parentOf(p)) {
        moveUnder(p, nullptr);
        if ((keepsDirection & 0xFF) != 0) {
            const Vec3 direction = unit(p->flight.velocity);
            call(::game::exe::fn::planes::holdDirection, &p->flight, {&direction, 0.8f});
        }
    }
    requestSurfaceState(p, kFlying);
}
float runwayAngle(const Plane* p, float heading) {
    return std::fabs(wrapAngle(callVirtualFloat(p, 20) - heading));
}
void attachToSite(Plane* p) {                                                // the wheels are down
    const Actuator& gear = p->actuators->gear;
    if (at<u8>(p, 0xC49) != 0 || p->cls->hookOrWheels == 0.0f || !p->site || (gear.exists && gear.place != 1.0f)) return;
    Unit* owner = ownerOfSite(p->site.get());
    if (!owner || carrierOf(p) == owner) return;
    moveUnder(p, owner);
    const auto& speed = p->flight.localVelocity;
    if (arrest_game::touchdown(p)) {}                                         // ours: hook and pendants (arrest.h); the exe's wire stays unused
    else if (isKind(owner, kAirfield) && std::sqrt(speed.x * speed.x + speed.z * speed.z) > 3.3333333f) {                             // the hook takes the wire
        struct { Vec3 place; float heading; } runway{};
        call(::game::exe::fn::planes::foresee, p->site.get(), {&runway, 0.0f});
        if (runwayAngle(p, runway.heading) < 1.0471976f) {
            Vec3 local;
            const Vec3 place = placeOf(p);
            fromTouchdown(p->site.get(), local, place);
            if (local.z < callFloat(::game::exe::fn::planes::setback, p->site.get()) * 2.8f) call(::game::exe::fn::planes::setWire, &p->flight, {std::clamp(local.z - 5.0f, 1.0f, 100.0f) * 0.5f});
        }
    }
    call(::game::exe::fn::planes::requestState, p, {kTakingOffOrLanding, 0});
}
void placeInWorld(Plane* p, const Matrix* pose) {
    Matrix& local = localPlanePose(p);
    local = p->pose = *pose;
    poseHasChanged(p);
}

// ---- states
void enter(Plane* p, s32 state) {
    p->state = statusOf(p).state = state;
    landingOf(p).requestProbe();
}
void setStateFreely(Plane* p, s32 state, u32 isLanding) {                    // what a guest is told; no questions
    p->isLanding = statusOf(p).isLanding = static_cast<u8>(isLanding);
    const s32 before = statusOf(p).state;
    if (before == state) return;
    enter(p, state);
    if (isGroundState(before)) {
        if (!isGroundState(state) && carrierOf(p)) moveUnder(p, nullptr);
        return;
    }
    if (!isGroundState(state)) return;
    call(::game::exe::fn::planes::stopMoving, p);
    if (!p->site) lookForSite(p, -1.0f);
    if (Unit* owner = p->site ? ownerOfSite(p->site.get()) : nullptr) moveUnder(p, owner);
}
void beginFlying(Plane* p) {
    if (isGuestNow()) {
        if (!p->isFlying()) call(::game::exe::fn::planes::leaveParent, p, {0});
    } else if ((statusOf(p).state == kTakingOffOrLanding || statusOf(p).state == kBraking) && p->site) callVirtual(p->site->base->deck.get(), 10, {p});              // its spot is free
    const s32 before = statusOf(p).state;
    if (before == kFlying) return;
    enter(p, kFlying);
    p->unknown910 = 0;
    p->isLanding = statusOf(p).isLanding = 0;
    p->stateSeconds = statusOf(p).stateSeconds = before == kTakingOffOrLanding || before == kLaunching ? 0.0f : 3600.0f;
    tellChange(p, 0);
}
void requestAttachment(Plane* p) { call(::game::exe::fn::planes::attachToSite, p); }
void followToGround(Plane* p) {                                              // a guest hears: it rolls
    if (isGuestNow() && statusOf(p).state != kTakingOffOrLanding && statusOf(p).state != kBraking) requestAttachment(p);
    p->isLanding = statusOf(p).isLanding = 0;
    p->unknown910 = 0;
    p->stateSeconds = statusOf(p).stateSeconds = 0.0f;
    if (!p->isOnSite && statusOf(p).state == kBraking) p->state = statusOf(p).state = kTakingOffOrLanding;
}
void applyGuestState(Plane* p, s32 state, u32 landing) {
    call(::game::exe::fn::planes::setStateFreely, p, {state, landing});
}
void enterUnderPlayer(Plane* p) {
    if (isGuestNow()) applyGuestState(p, kUnderPlayer, 0);
    if (statusOf(p).state == kUnderPlayer) return;
    enter(p, kUnderPlayer);
    p->unknown910 = 0;
    p->isLanding = statusOf(p).isLanding = 0;
    p->unknown90C = statusOf(p).waterFill = 0.0f;
    tellChange(p, 0);
}
void enterShown(Plane* p) {
    if (isGuestNow()) applyGuestState(p, kShown, statusOf(p).isLanding);
    p->input.power = 0.0f;
    if (statusOf(p).state != kShown) {
        enter(p, kShown);
        tellChange(p, 0);
    }
    if (p->index == 0) at<u8>(owners::game<Ref<ai::Game>>().get(), 0x193C) = 0;                        // ? as in returnPlane()
}
void enterStowed(Plane* p) {
    if (isGuestNow()) applyGuestState(p, kStowed, statusOf(p).isLanding);
    if (statusOf(p).state != kStowed) {
        enter(p, kStowed);
        tellChange(p, 0);
    }
    notifyParent(p, p->squadron ? recordOf(p->squadron.get()).home : p->site->base->owner.get());
}
void returnToStock(Plane* p, Unit* home) {
    call(::game::exe::fn::planes::enterStowed, p);
    if (p->squadron) call(::game::exe::fn::planes::returnPlane, p->squadron.get(), {home, p});
}
void startOnGround(Plane* p, u32 brakes) {                                   // on the runway with full power; without a runway it is lost
    if (isGroundState(statusOf(p).state)) {
        call(::game::exe::fn::planes::stopMoving, p);
        refreshSearch(p);
        lookForSite(p, -1.0f);
        if (!p->site) return die(p, "explosion");
    }
    changeState(p, (brakes & 0xFF) != 0 ? kBraking : kTakingOffOrLanding);
    p->input = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f, p->input.brakes, p->input.turbo, p->input.fires, p->input.unknown17};
    if (!p->dead && !isGuestNow()) {
        if (!p->site) return die(p, "explosion");
        callVirtual(p->site->base->deck.get(), 9, {p});
        p->flight.localSpin = kNoVector;
        call(::game::exe::fn::planes::toWorldVelocity, &p->flight);
        call(::game::exe::fn::planes::startTask, p->pilot.get());
    }
    if (p->dead) return;                                                     // 7CA50F: a dead plane ends here, the flag below stays
    if (p->index == 0) at<u8>(owners::game<Ref<ai::Game>>().get(), 0x193C) = 0;
}
enum Deed : s32 { kPlayerLanded = 0, kCarrierLanding = 1, kWaterLanding = 3, kComputerLanded = 4 };
void scoreLanding(const Plane* p, Deed deed) { call(::game::exe::fn::planes::achievement, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x21A0).get(), {p, deed}); }
void orderLanding(Plane* p) {                                                // the computer takes over and parks it
    if (p->pilot && p->squadron) {
        ai::Target target;
        call(::game::exe::fn::planes::targetOfUnit, &target, {p->site->base->owner.get(), 0.0f});
        call(::game::exe::fn::unit::orderGiven, p->squadron.get(), {::game::exe::var::ship::moveCommand, &target, 1});
        call(::game::exe::fn::planes::endTasks, p->pilot.get());
    }
    call(::game::exe::fn::message::sendRole, p, {2, 0});
    const Message m(0x57, ::game::exe::var::planes::landedMessage);
    route(p, m, 0);
}
float airSpeed(const Plane* p) { return callVirtualFloat(p, 129); }
void touchWater(Plane* p) {
    const bool flyingBoat = p->cls->hookOrWheels == 0.0f;
    if (!call<bool>(::game::exe::fn::planes::isDown, p) && !flyingBoat) return;
    if (pilotRoleOwner(p) < kNobody && isKind(p, 20) && airSpeed(p) < 8.0f &&
        p->input.power < 0.1 && p->isActive() && at<u8>(p, 0xC34)) scoreLanding(p, kWaterLanding);
    const bool upright = flyingBoat && worldPose(p).up.v.y > 0.8f;
    if (!upright && !isGuestNow()) die(p, "powerlost");
    requestSurfaceState(p, kUnderPlayer);
}

void touchDown(Plane* p) {                                                   // out of the flight onto a deck or a runway
    scoreLanding(p, hasPlayer(p) ? kPlayerLanded : kComputerLanded);
    const auto roll = [p] {
        if (statusOf(p).state == kTakingOffOrLanding) return;
        enter(p, kTakingOffOrLanding);
        beginGroundRun(p);
        tellChange(p, 0);
    };
    if (isGuestNow()) {
        if (statusOf(p).state != kTakingOffOrLanding && statusOf(p).state != kBraking) requestAttachment(p);
        return roll();
    }
    roll();
    callVirtual(p->site->base->deck.get(), 9, {p});
    callVirtual(p->site->base->deck.get(), 18);
    if (!hasPlayer(p)) return;
    call(::game::exe::fn::planes::orderLanding, p);
    constexpr s32 kCarrierPlane = 0x17;                                      // ?
    const Unit* owner = p->site->base->owner.get();
    if (p->isActive() && isKind(p, kCarrierPlane) && isKind(owner, kAirfield) && owner->side == p->side) scoreLanding(p, kCarrierLanding);
}

// ---- a new plane finds its state: in the hangar, in the air, or on the water
float waveAt(const Vec3& place) { return callFloat(::game::exe::fn::sea::waveHeight, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19F0).get(), {place.x, place.z}); }
void chooseFirstState(Plane* p) {
    const auto setSpeed = [p](float speed) { callVirtual(p, 15, {speed}); };
    const auto begin = [p](s32 state, float seconds) {
        p->unknown90C = statusOf(p).waterFill = 0.0f;
        p->state = statusOf(p).state = state;
        p->isLanding = statusOf(p).isLanding = p->unknown910 = 0;
        p->stateSeconds = statusOf(p).stateSeconds = seconds;
        tellChange(p, 1);
    };
    const Vec3 place = localPlanePose(p).place.v;
    const PlaneClass* c = p->cls.get();
    if (statusOf(p).state == kLaunching) {
        invalidatePose(p);
        setSpeed(0.0f);
    } else if (c->hookOrWheels == 0.0f && place.y < at<float>(c, 0xA8) - 0.5f) {                     // a flying boat near the water
        begin(kUnderPlayer, 0.0f);
        localPlanePose(p).place.v.y = waveAt(place) + at<float>(c, 0x194);
        invalidatePose(p);
        setSpeed(0.0f);
        call(::game::exe::fn::planes::resetMotion, &p->flight);
    } else {
        begin(kFlying, 3600.0f);
        setSpeed(c->cruiseSpeed);
        invalidatePose(p);
        call(::game::exe::fn::planes::resetMotion, &p->flight);
    }
    syncElevatorPosition(p);
}
void placeOnDeck(Plane* p, AirBase* base) {                                  // it stands ready to start: nose up on its wheels, wings as the deck wants them
    call(::game::exe::fn::planes::resetMotion, &p->flight);
    Matrix spot;
    callVirtual(base->deck.get(), 16, {&spot, p});
    const PlaneClass* c = p->cls.get();
    const bool isRight = spot.place.v.x >= 0.0f;                              // of the runway
    const float flat = flatLength(spot.front.v), cosine = std::cos(c->standingPitch);
    spot.front.v = {spot.front.v.x * (cosine / flat), std::sin(c->standingPitch), spot.front.v.z * (cosine / flat)};
    const Turn turn = squareToFront(spot.turn());
    Matrix& pose = localPlanePose(p);
    pose = Matrix::of({turn, spot.place.v});
    const bool isLandBase = isKind(base->owner.get(), kLandingGround);
    p->noContactSeconds = statusOf(p).noContactSeconds = isLandBase ? 5.0f : 3.0f;
    if (isLandBase) pose.place.v.x += static_cast<float>(p->index) * (isRight ? 1.0f : -1.0f);      // ?
    pose.place.v.y += at<float>(c, 0x1FC);
    p->actuators->put(p->actuators->wings, isLandBase);
    p->actuators->put(p->actuators->gear, true);
    notifyParent(p, base->owner.get());
    refreshSearch(p);
    invalidatePose(p);
    call(::game::exe::fn::planes::effectsOfState, &p->engines, {0});
    refreshAngles(p);
    callVirtual(p, 54);
    call(::game::exe::fn::planes::setSite, p, {base->holder.get()});
    lookForSite(p, -1.0f);
    p->input.power = 0.0f;
    if (statusOf(p).state != kShown) {
        enter(p, kShown);
        tellChange(p, 0);
    }
    p->flight.localVelocity = p->flight.localSpin = kNoVector;
    call(::game::exe::fn::planes::toWorldVelocity, &p->flight);
    if (p->squadron && p->index == 0) callVirtual(p->squadron.get(), 55, {0.0f});
    call(::game::exe::fn::planes::rebuildSightings, at<s32>(owners::game<Ref<ai::Game>>().get()->players[owners::game<Ref<ai::Game>>().get()->localPlayer].get(), 0x30));
    syncElevatorPosition(p);
}

// ---- which runway is near, and does it stand over it. Looked up again after a time that grows with the distance
bool wantsToLand(const Plane* p) {                                           // low, straight and behind a runway of its own side: the wheels go out
    const Site* site = p->site.get();
    if (!at<u8>(p, 0xC02) || !site || !site->base || site->base->owner->side != p->side) return false;
    if (!call<bool>(::game::exe::fn::planes::acceptsPlane, site->base.get(), {p}) || !baseReady(site->base.get()) || !(std::fabs(attitudeOf(p).roll) < 1.0f)) return false;
    const Holder& runway = *reinterpret_cast<const Holder*>(site);
    Vec3 local;
    const Vec3 place = placeOf(p);
    fromTouchdown(site, local, place);
    const float half = runway.length * 0.5f, away = half - local.z, farthest = half + tuningNumber(0x4EC) * 2.5f;
    if (!(away > 0.0f) || away > farthest || local.y > away * 0.2f + 5.0f) return false;
    if (std::max(std::fabs(local.x) - runway.width * 0.8f, 0.0f) / away > 0.8f) return false;
    const float off = runwayAngle(p, runway.heading);
    return off < interpolateClamped(0.3f, 0.34906584f, 0.8f, 0.87266463f, away / farthest);
}
bool hasAttackOrder(const Plane* p) {
    const Squadron* s = p->squadron.get();
    if (!s || !callVirtual(s, 69)) return false;
    const u32 order = call(::game::exe::fn::director::currentOrder, callVirtual<void*>(s, 69));
    return order != 0 && call<bool>(::game::exe::fn::planes::isAttackOrder, order);
}
void moveGear(Plane* p) {
    constexpr s32 kInFlight = 13;                                            // ? what the game does now
    if (at<s32>(owners::game<Ref<ai::Game>>().get(), 0x5D4) != kInFlight) return;
    auto& gear = landingOf(p).gearIsOut;
    gear = 0;
    if (p->cls->hookOrWheels == 0.0f || statusOf(p).state == kUnderPlayer) return;
    if (statusOf(p).gearMode != 0) gear = statusOf(p).gearMode == 1;
    else if (statusOf(p).state != kFlying || statusOf(p).stateSeconds <= at<float>(p->cls.get(), 0x5F8)) gear = 1;                        // it has just started
    else gear = !hasAttackOrder(p) && wantsToLand(p);
}

bool singlePrecision() { return (cpu().cw & 0x300) == 0; }
void findSite(Plane* p, float seconds) {
    auto& landing = landingOf(p);
    landing.tickProbe(seconds);
    const Vec3 place = placeOf(p);
    u8& isNear = at<u8>(p, 0xC02);
    float& height = at<float>(p, 0xBFC);
    if (landing.probeSeconds < 0.0f && p->isActive()) {
        float distance = 0.0f;
        const u32 fromAir = p->isFlying() || statusOf(p).state == kUnderPlayer;
        call(::game::exe::fn::planes::setSite, p, {callRegisters<void*>(::game::exe::fn::planes::nearestSite, p->side, p, {&distance, 0, fromAir})});
        isNear = p->site && distance < 1000.0f;
        if (!p->site) { p->isOnSite = 0; height = 999.0f; }
        moveGear(p);
        if (singlePrecision()) landing.schedule<float>(distance);
        else landing.schedule<double>(distance);
    }
    if (isNear && p->site) { p->isOnSite = call<bool>(::game::exe::fn::planes::overRunwayAt, p->site.get(), {&place, &height}); return; }
    isNear = p->isOnSite = 0;
    height = 1000.0f;
}
void onWatched(u8* watcher, void* news) {                                    // a ship or a field near it has ended or appeared: look again
    const Unit* other = callVirtual<const Unit*>(news, 1);
    if (!other) return;                                                      // the game read address 0
    constexpr s32 kLanding = 9;                                              // ? kind of game
    if (!isKind(other, kLandingGround) && (!isKind(other, kAirfield) || call<s32>(::game::exe::fn::session::gameMode, owners::game<Ref<ai::Game>>().get()) == kLanding)) return;
    Plane* p = reinterpret_cast<Plane*>(watcher - 0x10);
    if (p->squadron && p->isActive()) lookForSite(p, -1.0f);
}

// ---- in the air
void stepControls(Plane* p, float seconds) { callVirtual(p, 123, {seconds}); }
void signalTakeoff(Plane* p) {
    const Message m(0xC6, ::game::exe::var::rdata::rdata_CFAA20);
    route(p, m, 1);
}
void groundRollStep(Plane* p, float seconds) {
    findSite(p, seconds);
    if (!statusOf(p).isLanding) p->actuators->move(p->actuators->wings, true);
    if (p->dead) {
        p->groundWreckTime -= seconds;
        if (!p->engineIsOn && !(5.0f > p->groundWreckTime)) p->groundWreckTime = 5.0f;
        if (p->groundWreckTime <= 0.0f) {
            const auto* game = owners::game<Ref<ai::Game>>().get();
            if (game && (game->sessionMode == 0 || game->sessionMode == 1)) die(p, "explosion");
            return;
        }
    }
    p->engineIsOn = !statusOf(p).isLanding && statusOf(p).state != kBraking;
    if (!p->squadron || !p->squadron->keepEngineOn) {
        const float speed = p->flight.speed;
        p->engineIsOn &= speed > tuningNumber(0x18C);
    }
    stepControls(p, seconds);
    arrest_game::beforeRoll(p, seconds);                                     // the law below learns the wire's deceleration (motion.cpp)
    callVia<bool>(k3_007DCCF0, ::game::exe::fn::render::BSP_PlaneFlight_GroundRollLaw, &p->flight, {seconds, statusOf(p).state == kShown});
    arrest_game::afterRoll();
    if (!statusOf(p).isLanding) p->actuators->move(p->actuators->wings, true);
    else if (p->site && p->site->base && callVirtual<bool>(p->site->base->deck.get(), 14, {p}))
        p->actuators->move(p->actuators->wings, false);
    if (statusOf(p).state == kBraking) return;
    const float clearance = at<float>(p, 0xBFC) - at<float>(p->cls.get(), 0x1FC);
    if (!isGuestNow() && clearance > 0.8f && p->verticalMotion > 0.1f) return signalTakeoff(p);
    if (p->isOnSite) return;
    if (p->site && p->site->base && isKind(p->site->base->owner.get(), kAirfield)) return signalTakeoff(p);
    if (!isGuestNow() && !p->isOnSite) p->deathCause = 2;
}
void flyStep(Plane* p, float seconds) {
    arrest_game::airborne(p);
    stepControls(p, seconds);
    call(::game::exe::fn::planes::freeFlight, &p->flight, {seconds});
    u8& shallFire = p->lastGunState;
    if (p->removed) shallFire = 0;
    const bool fires = p->firingListed != 0;                                // its guns are in the list of those that fire
    if (shallFire != 0 && !fires) call(::game::exe::fn::planes::beginFire, p);
    else if (shallFire == 0 && fires) call(::game::exe::fn::planes::endFire, p);
    if (p->dead && !isGuest()) {
        u8& hasSplashed = p->hasSplashed;
        if (hasSplashed || !(placeOf(p).y < 3.0f)) return;
        die(p, "splash");
        hasSplashed = 1;
        return;
    }
    lookForSite(p, seconds);
    const PlaneClass* c = p->cls.get();
    const Actuator& gear = p->actuators->gear;
    if (p->isOnSite && at<float>(p, 0xBFC) <= at<float>(c, 0x1FC) && statusOf(p).stateSeconds > 10.0f && (!gear.exists || gear.place == 1.0f) && velocityOf(p).y > -6.0f) {
        u32 room[16];
        routeMessage(p, call<void*>(::game::exe::fn::planes::attachMessage, room), 1);
        return;
    }
    const Vec3 place = placeOf(p);
    const float water = waveAt(place);
    if (place.y < at<float>(c, 0x194) + water + c->waterOffset) call(::game::exe::fn::planes::touchWater, p);
}
inline bool refusedDrop(const Plane* plane, const char* reason) {
    if (attack_trace::listener) attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=rack result=%s", reason);
    return false;
}
bool mayDive(const Plane* p, bool hasDoorsToOpen) {                          // the way it flies allows to drop bombs out of a dive
    const u8* doors = reinterpret_cast<const u8*>(p->actuators.get()) + 0x60;
    if (hasDoorsToOpen && doors[0] != 0 && at<float>(doors, 4) != 1.0f && insideBay(p, currentStep()) != 0) return refusedDrop(p, "doors");
    const Unit* bomb = call<const Unit*>(::game::exe::fn::planes::firstBomb, p);
    constexpr s32 kFreeBomb = 0x33;
    if (bomb && isKind(bomb, kFreeBomb) && at<float>(at<Ref<void>>(bomb, 0x314).get(), 0xE0) <= 0.0f) return true;
    if (attitudeOf(p).pitch > tuningNumber(0x568)) return refusedDrop(p, "pitch");
    if (attitudeOf(p).pitch < tuningNumber(0x564)) return true;
    return std::fabs(attitudeOf(p).roll) <= interpolateClamped(tuningNumber(0x560), tuningNumber(0x558), tuningNumber(0x55C), tuningNumber(0x554), attitudeOf(p).pitch) || refusedDrop(p, "roll");
}
bool mayDiveEntry(const Plane* p, u32 hasDoors) { return mayDive(p, (hasDoors & 0xFF) != 0); }
bool mayDrop(const Plane* p, u32 hasDoors) {                                 // a level bomber must fly straight
    constexpr s32 kLevelBomber = 0x10;
    if (!isKind(p, kLevelBomber)) return call<bool>(::game::exe::fn::planes::mayDive, p, {hasDoors});
    const u8* doors = reinterpret_cast<const u8*>(p->actuators.get()) + 0x60;
    if (doors[0] != 0 && at<float>(doors, 4) != 1.0f && insideBay(p, currentStep()) != 0) return refusedDrop(p, "doors");
    if (!(std::fabs(attitudeOf(p).roll) <= tuningNumber(0x550))) return refusedDrop(p, "level_roll");
    return std::fabs(attitudeOf(p).pitch) <= tuningNumber(0x550) || refusedDrop(p, "level_pitch");
}
bool localInputEnabled(const Plane* p) {
    if (!p->engineIsOn || statusOf(p).launchDelay > 0.0f) return false;
    const auto& wings = p->actuators->wings;
    if (wings.exists && wings.place != 1.0f) return false;
    if (p->squadron && p->squadron->isLanding) return false;
    return !callVia<bool>(k3_00604A20, ::game::exe::fn::camera::BSP_InGameInterface_AllowsInput, p) && !p->dead;
}
float flightRamp(float start, float low, float end, float high, float value) {
    if (start == end) return low;
    if (!singlePrecision()) return interpolateClamped(start, low, end, high, value);
    const float fraction = (value - start) / (end - start);
    const float result = fraction * (high - low) + low;
    return std::clamp(result, std::min(low, high), std::max(low, high));
}
struct WaterSettings {
    union {
        FIELD(0x24C, float, speedScale);
        FIELD(0x2B4, float, descentLimit);
        FIELD(0x2B8, float, noseDownLimit);
        FIELD(0x2BC, float, noseUpLimit);
        FIELD(0x2C0, float, rollLimit);
        FIELD(0x2C8, float, slowSpeed);
        FIELD(0x2D4, float, depthLimit);
    };
};
bool stillOnWater(Plane* p, float depth) {
    const PlaneClass* cls = p->cls.get();
    const double limit = static_cast<double>(cls->waterOffset) + 1.5;
    if ((singlePrecision() ? static_cast<float>(limit) : limit) > -depth) return true;
    if (!p->checkWaterPoints) return false;
    const auto count = cls->contactPoints.end() - cls->contactPoints.begin();
    for (s32 i = 0; i < count; ++i) {
        const auto pose = worldPose(p).pose();
        const Vec3 point = pose.toWorld(p->cls->contactPoints.begin()[i]);
        if (waveAt(point) > point.y) return true;
    }
    callVirtual(&p->controlMode, 9, {0});
    return false;
}
template<class Real> void addWater(FlightStatus& status, float depth, float speed, float limit) {
    const float amount = depth + 0.5f;
    if (amount > 0.0f && limit > speed) {
        const float share = static_cast<float>(Real(1) - Real(speed) / limit);
        status.waterFill = static_cast<float>(Real(amount) * share + status.waterFill);
    }
}
void waterSurfaceStep(Plane* p, float seconds) {
    const PlaneClass* original = p->cls.get();
    stepControls(p, seconds);
    const auto& limits = *static_cast<const WaterSettings*>(flightSettings());
    if (p->dead && !isGuest() && !p->hasSplashed && placeOf(p).y < 3.0f) {
        const auto& angles = attitudeOf(p);
        if (airSpeed(p) > original->speedInLevelFlight || p->verticalMotion < -limits.descentLimit ||
            angles.pitch < -limits.noseDownLimit || angles.pitch > limits.noseUpLimit || std::fabs(angles.roll) > limits.rollLimit) {
            die(p, "splash");
            p->hasSplashed = 1;
        }
    }
    if (p->dead && !p->flight.fallsDown) {
        startFall(p);
        p->unknownC10 = 99.0f;
    }
    const float depth = callFloatVia(k3_007DCDD0, ::game::exe::fn::render::BSP_PlaneFlight_WaterSurfaceLaw, &p->flight, {seconds, statusOf(p).waterFill});
    const bool floating = stillOnWater(p, depth);
    const PlaneClass* cls = p->cls.get();
    const float fast = static_cast<const WaterSettings*>(flightSettings())->speedScale * cls->stallSpeed;
    const float factor = flightRamp(limits.slowSpeed, 1.0f, fast, 0.5f, airSpeed(p));
    if (depth > limits.depthLimit * factor) {
        const auto* game = owners::game<Ref<ai::Game>>().get();
        if (game && (game->sessionMode == 0 || game->sessionMode == 1)) return die(p, "powerlost");
    }
    const float speed = unitSpeed(p);
    if (singlePrecision()) addWater<float>(statusOf(p), depth, speed, original->hookOrWheels);
    else addWater<double>(statusOf(p), depth, speed, original->hookOrWheels);
    if (!floating) requestSurfaceState(p, kFlying);
}
float bombLoadFactor(const Plane* p) {
    const auto& bay = bayOf(p);
    float factor = 1.0f;
    for (s32 i = 0; i < bay.count; ++i) {
        if (!callVirtual<bool>(bay.rack<void>(i), 132, {42, 0})) continue;
        const PlaneClass* cls = p->cls.get();
        const float load = callVirtualFloat(bay.rack<void>(i), 133);
        factor = flightRamp(0.0f, 1.0f, 0.8f, cls->loadedSpeedFactor, load);
        break;
    }
    return p->turboActive ? p->cls->turboSpeedFactor * factor : factor;
}
void* flightCamera() { return at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x1ED4).get(); }
void stepFlash(Plane* p, float seconds) {                                    // ? a small effect near the camera from time to time
    float& left = at<float>(p, 0x964);
    const float before = left;
    const float rate = flightRamp(5.0f, 0.0f, 25.0f, 1.0f, callFloat(::game::exe::fn::planes::forwardSpeed, &p->flight));
    if (singlePrecision()) left = before - rate * seconds;
    else left = static_cast<float>(before - static_cast<double>(rate) * seconds);
    void* camera = flightCamera();
    if (!camera || !(left < 0.0f)) return;
    if (statusOf(p).state != kUnderPlayer && (!p->isFlying() || (p->isOnSite && p->site) || !(placeOf(p).y < 8.0f))) return;
    camera = flightCamera();
    Matrix room;
    const Vec3 eye = callVirtual<const Matrix*>(camera, 69, {&room})->place.v;
    const Vec3 above{eye.x, 20.0f, eye.z}, below{eye.x, 0.0f, eye.z};
    if (statusOf(p).state != kUnderPlayer && call<bool>(::game::exe::fn::planes::groundBetween, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19CC).get(), {&above, &below})) return;
    left = randomBetween(0, 0.07f, 0.18f);
    Ref<void> made;
    const Vec3 spot{eye.x, 1.0f, eye.z};
    void* kind = at<Ref<void>>(p->cls.get(), 0x218).get();
    if (kind) std::atomic_ref(at<s32>(kind, 4)).fetch_add(1);                // the call takes one reference
    const Ref<u8>* effect = callRegisters<const Ref<u8>*>(::game::exe::fn::effect::startAtPlace, &made, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19EC).get(), {kind, &spot, 0, 0});
    u8* started = effect->get();
    call(::game::exe::fn::planes::releaseEffect, &made);
    started[9] = 1;
}

// ---- at the border of the map: first a warning, then it is sent home
void watchBorder(Plane* p, float seconds) {
    if (p->dead) return;
    auto& [zone, left] = units::stateOf(p).border;
    Squadron* s = p->squadron.get();
    const Vec3 place = placeOf(p);
    if (!call<bool>(::game::exe::fn::planes::isOutsideMap, owners::game<Ref<ai::Game>>().get(), {&place}) || (s && !call<bool>(::game::exe::fn::planes::leavesOnPurpose, s, {1}))) {
        left = tuningNumber(0x34C);
        zone = units::kInside;
        if (p->index == 0 && s) at<float>(s, 0x36C) = 0.0f;
        return;
    }
    const float margin = tuningNumber(0x348);
    left -= seconds;
    const bool isOut = call<bool>(::game::exe::fn::border::isFarOutside, owners::game<Ref<ai::Game>>().get(), {&place, margin}) || left < 0.0f;
    if (isOut) left = -1.0f;
    if (p->index == 0) {
        float* untilWarning = s ? &at<float>(s, 0x36C) : nullptr;
        if (s) *untilWarning = call<bool>(::game::exe::fn::unit::isLocalPlayersRole, p, {0}) ? *untilWarning - seconds : 1.0f;
        if (zone == units::kInside || (s && *untilWarning < 0.0f)) {
            call(::game::exe::fn::events::reportBorder, owners::missionEvents<Ref<void>>().get(), {p, 0});
            if (s) *untilWarning = tuningNumber(0x350);
        }
    }
    zone = isOut ? units::kMustLeave : units::kWarned;
    if (left < 0.0f) call(::game::exe::fn::planes::tellLeaving, s, {p, call<void*>(::game::exe::fn::border::exitAt, owners::game<Ref<ai::Game>>().get(), {&place})});
}
void leftMap(Plane* p, u32 zone) {
    {
        const Guard lock(unitLock());
        setLuaNumber(p, "ExitZoneParty", zone);
    }
    if (p->squadron) call(::game::exe::fn::planes::planeLeftMap, p->squadron.get(), {p, zone});
}

// ---- the end
void chooseDeath(Plane* p) {                                                 // the numbers of PlaneGlobals are shares of 1
    const float explodes = tuningNumber(0x10), later = explodes + tuningNumber(0x14), powerless = later + tuningNumber(0x1C);   // as 7CA8A0: read before the test
    if (!(at<float>(p, 0x370) <= 0.0f)) return;                              // comiss: a NaN life also returns
    const float dice = randomBetween(0, 0.0f, 1.0f);
    if (statusOf(p).rammed) return die(p, "explosion");
    constexpr u32 kLeftWing = 0, kRightWing = 1;
    if (p->lastHitPart <= kRightWing && dice < tuningNumber(0x18)) return die(p, p->lastHitPart == kLeftWing ? "leftspinning" : "rightspinning");
    die(p, dice < explodes ? "explosion" : dice < later || dice >= powerless ? "explosion_delayed" : "powerlost");
}

// ---- what the others are told once per step, and what comes in
void publishStep(Plane* p) {
    const u8* doors = reinterpret_cast<const u8*>(p->actuators.get());
    const unsigned next = global<u16>(::game::exe::var::planes::nextStep);
    if (next >= 2) ownerStop("invalid bay step", p);
    Wingman& w = p->wingman[next];
    w.doorsAreOpen = doors && (doors[0x60] == 0 || at<float>(doors, 0x64) == 1.0f);
    w.canDrop = call<bool>(::game::exe::fn::planes::canDrop, p, {0});
    w.unknown2 = p->unknown520;
    w.share = callFloat(::game::exe::fn::planes::waitOfWingman, p);
    airframeOf(p).bay.inside[next] = call<bool>(::game::exe::fn::planes::holdsBombBehindDoor, p);
}
bool receiveState(Plane* p, u8 from, u8 to) {
    const bool brakes = to == kBraking;
    switch (to) {
    case kStowed: call(::game::exe::fn::planes::enterStowed, p); break;
    case kShown: call(::game::exe::fn::planes::enterShown, p); break;
    case kTakingOffOrLanding: case kBraking:
        if (from == kFlying) call(::game::exe::fn::planes::touchDown, p);
        else if (call<bool>(::game::exe::fn::planes::isOnGround, p)) call(::game::exe::fn::planes::followToGround, p);
        else call(::game::exe::fn::planes::startOnGround, p, {brakes});
        break;
    case kUnderPlayer: call(::game::exe::fn::planes::enterUnderPlayer, p); break;
    case kFlying: call(::game::exe::fn::planes::beginFlying, p); break;
    default: break;
    }
    return true;
}
bool receive(Plane* p, const Message* m) {                                   // true: understood
    constexpr s32 kDeathMessages = 0x62;
    if (callVirtual<bool>(m, 3, {kDeathMessages})) { callVirtual(p, 130, {m}); return true; }
    switch (reinterpret_cast<const u8*>(m)[0x10]) {
    case 0x7A: call(::game::exe::fn::planes::setLaunchDelay, p, {m->bytes[0]}); return true;
    case 0xC3: return receiveState(p, m->bytes[0], m->bytes[1]);
    case 0xC4: call(::game::exe::fn::planes::releaseOrdnance, p); return true;
    case 0xC5: requestAttachment(p); return true;
    case 0xC6: call(::game::exe::fn::planes::leaveParent, p, {m->bytes[0]}); return true;
    case 0xC7: call(::game::exe::fn::planes::returnToStock, p, {call(::game::exe::fn::planes::unitOfMessage, m)}); return true;
    case 0xC8: { const Vec3 spin{m->numbers[0], m->numbers[1], m->numbers[2]}; call(::game::exe::fn::planes::setTumble, &p->flight, {&spin}); return true; }
    case 0xC9: std::memcpy(&p->shares, m->words, sizeof p->shares); return true;
    case 0xCA: call(::game::exe::fn::planes::impact, p, {m}); return true;
    case 0xCC: call(::game::exe::fn::planes::setCommandTime, p, {m->words[1], m->numbers[0]}); return true;
    default: return call<bool>(::game::exe::fn::ship::handleMessage, p, {m});
    }
}

extern "C" const x32::Fn k3a_007CB7F0 = GAME_MEMBER(touchWater); extern "C" void k3_007CB7F0(x32::Cpu& c) { k3a_007CB7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C5AC0 = GAME_MEMBER(findSite); extern "C" void k3_007C5AC0(x32::Cpu& c) { k3a_007C5AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C5F60 = GAME_MEMBER(placeOnDeck); extern "C" void k3_007C5F60(x32::Cpu& c) { k3a_007C5F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C7600 = GAME_MEMBER(mayDiveEntry); extern "C" void k3_007C7600(x32::Cpu& c) { k3a_007C7600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CC8E0 = GAME_MEMBER(mayDrop); extern "C" void k3_007CC8E0(x32::Cpu& c) { k3a_007CC8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CDC70 = GAME_MEMBER(publishStep); extern "C" void k3_007CDC70(x32::Cpu& c) { k3a_007CDC70(c); }   // K3 direct target

namespace sync = ::game::xplanes7cd520e;
using FlightMessage = sync::PlaneStateRecord;
void applyFlightMessage(Plane* p, FlightMessage* message) {
    removedRow("7D1360 applyFlightMessage");
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::Plane_ApplyControlStateMessage), "planes_steps", "applyFlightMessage", GAME_MEMBER(applyFlightMessage)},
    {EXE_ROW(fn::planes::swimStep), "planes_steps", "waterSurfaceStep", GAME_MEMBER(waterSurfaceStep)},
    {EXE_ROW(fn::planes::rollStep), "planes_steps", "groundRollStep", GAME_MEMBER(groundRollStep)},
    {EXE_ROW(fn::planes::BSP_Plane_IsLocalInputEnabled), "planes_steps", "localInputEnabled", GAME_MEMBER(localInputEnabled)},
    {EXE_ROW(fn::planes::bombLoad), "planes_steps", "bombLoadFactor", GAME_MEMBER(bombLoadFactor)},
    {EXE_ROW(fn::planes::touchWater), "planes_steps", "touchWater", k3a_007CB7F0},
    {EXE_ROW(fn::planes::BSP_Plane_StepCountdown964), "auto_planes", "stepFlash", GAME_MEMBER(stepFlash)}, {0x7C3EA0, "planes_steps", "orderLanding", GAME_MEMBER(orderLanding)}, {0x7C5AC0, "planes_steps", "findSite", k3a_007C5AC0},
    {0x7C5F60, "planes_steps", "placeOnDeck", k3a_007C5F60}, {0x7C6340, "planes_steps", "chooseFirstState", GAME_MEMBER(chooseFirstState)}, {0x7C6C30, "planes_steps", "watchBorder", GAME_MEMBER(watchBorder)},
    {0x7C6E90, "planes_steps", "onWatched", GAME_MEMBER(onWatched)}, {0x7C6F50, "planes_steps", "leaveParent", GAME_MEMBER(leaveParent)}, {0x7C7110, "planes_steps", "beginFlying", GAME_MEMBER(beginFlying)},
    {0x7C71E0, "planes_steps", "attachToSite", GAME_MEMBER(attachToSite)}, {0x7C7430, "planes_steps", "followToGround", GAME_MEMBER(followToGround)}, {0x7C7600, "planes_steps", "mayDive", k3a_007C7600},
    {0x7C78A0, "planes_steps", "setStateFreely", GAME_MEMBER(setStateFreely)}, {0x7C9540, "planes_steps", "placeInWorld", GAME_MEMBER(placeInWorld)}, {0x7CA3F0, "planes_steps", "startOnGround", GAME_MEMBER(startOnGround)},
    {0x7CA790, "planes_steps", "leftMap", GAME_MEMBER(leftMap)}, {0x7CA8A0, "planes_steps", "chooseDeath", GAME_MEMBER(chooseDeath)}, {0x7CB5F0, "planes_steps", "touchDown", GAME_MEMBER(touchDown)},
    {0x7CB9E0, "planes_steps", "enterUnderPlayer", GAME_MEMBER(enterUnderPlayer)}, {0x7CC2F0, "planes_steps", "flyStep", GAME_MEMBER(flyStep)}, {0x7CC7A0, "planes_steps", "enterShown", GAME_MEMBER(enterShown)},
    {0x7CC820, "planes_steps", "enterStowed", GAME_MEMBER(enterStowed)}, {0x7CC8B0, "planes_steps", "returnToStock", GAME_MEMBER(returnToStock)}, {0x7CC8E0, "planes_steps", "mayDrop", k3a_007CC8E0},
    {0x7CCFA0, "planes_steps", "receive", GAME_MEMBER(receive)}, {0x7CDC70, "planes_steps", "publishStep", k3a_007CDC70},
};
const bool installed = game::install(rows);
extern "C" const x32::Fn k3a_007BB9A0 = GAME_MEMBER(localInputEnabled); extern "C" void k3_007BB9A0(x32::Cpu& c) { k3a_007BB9A0(c); }   // K3 direct target: the own row of this table wins at start
}  // namespace
}  // namespace game::planes

namespace game::planes::arrest_game {
void forgetPlane(const void* plane) { forget(plane); }                       // fix2010: PlaneUnitInstance_Destruct (plane_unit_instance_destruct.cpp)
}  // namespace game::planes::arrest_game
