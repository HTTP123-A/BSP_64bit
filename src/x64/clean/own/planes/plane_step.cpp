// plane_step.cpp - one step of the simulation for a plane, 25 times a second: the pilot's input, flight or rolling, what it runs into, what others must know.
#include "../shared/owners.h"
#include "own/ships/role_state.h"
#include "air_base.h"
#include "airframe.h"
#include "../weapons/racks/racks_types.h"

namespace game::planes {
namespace {
constexpr s32 kSinglePlayer = 0, kGuest = 2;                                 // theGame()->sessionMode; 1 = host
constexpr s32 kLevelBomber = 0x10, kFlyingBoat = 0x16, kWeapon = 0x20, kOrdnanceRack = 0x25, kTorpedoRack = 0x2B, kRocketRack = 0x2C, kAnyLoad = 0x2A;            // ? the last four
enum Cause : u8 { kPowerLost = 1, kExplosion = 2 };                          // of C01: the plane dies in this step
enum Hit : s32 { kNothing = 0, kLand = 1, kWater = 2, kShipHit = 4 };        // ? answers of sweep
struct StepParts {                                                           // fields only this file needs
    Plane* p;
    float& unknown914() const { return at<float>(p, 0x914); }                // ? counts down
    Vec3& placeBefore() const { return at<Vec3>(p, 0x918); }
    Vec3& velocity() const { return at<Vec3>(p, 0x648); }
    Vec3& acceleration() const { return at<Vec3>(p, 0x654); }
    Vec3& velocityBefore() const { return at<Vec3>(p, 0x6BC); }
    float& height() const { return at<float>(p, 0x9B4); }                    // above the ground the computer pilots see
    float& heightGained() const { return at<float>(p, 0x9B8); }              // in this step
    float& dragOfLoad() const { return at<float>(p, 0xB48); }
    signed char& cause() const { return at<signed char>(p, 0xC01); }
    Ref<void>& repairZone() const { return at<Ref<void>>(p, 0xC30); }
    float& turboLeft() const { return at<float>(p, 0xE84); }                 // 0 .. 1
    u8& turboIsEmpty() const { return at<u8>(p, 0xE88); }
    bool isShadow() const { return at<u8>(p, 0x9E0) != 0; }                  // ? another machine decides
    bool isMissile() const { return p->unknown520 != 0; }                    // ? the base class moves it alone
    float classNumber(u32 offset) const { return at<float>(p->cls.get(), offset); }
};
s32 sessionMode() { return owners::game<Ref<ai::Game>>().get()->sessionMode; }

// ---- wrecks
void sinkWreck(const StepParts& s) {                                         // in the water: the wreck brakes, parts that went down disappear
    Plane* p = s.p;
    if (!p->dead || !(placeOf(p).y < 15.0f)) return;
    if (!p->flight.fallsDown) {
        const Pose pose = worldPose(p).pose();
        const auto& points = p->cls->contactPoints;
        if (std::any_of(points.begin(), points.end(), [&](Vec3 one) { return pose.toWorld(one).y < -1.0f; })) startFall(p);
    }
    for (s32 i = 0; i < bayOf(p).count; ++i)
        for (Unit *part = firstPartOf(bayOf(p).rack<Unit>(i)), *next; part; part = next) {
            next = nextPartOf(part);
            if (placeOf(part).y < 0.0f) kill(part, 1);
        }
}
void repairOnWater(const StepParts& s) {                                     // a flying boat that comes into a repair zone
    Plane* p = s.p;
    if (p->cls->hookOrWheels != 0.0f || statusOf(p).state != kUnderPlayer) return;
    const Vec3 place = placeOf(p);
    const bool wasInside = static_cast<bool>(s.repairZone());
    setRef(s.repairZone(), callRegisters<void*>(::game::exe::fn::base::dockAround, p, p->side, {&place}));
    if (wasInside || !s.repairZone()) return;
    callVirtual(p, 110);                                                     // all damage is repaired
    call(::game::exe::fn::planes::reloadRacks, p);
}
float sizeOfModel(const Plane* p) {                                          // radius of the ball around it
    const auto at160 = [p] { const void* model = at<Ref<void>>(p, 0x360).get(); return model ? at<Ref<void>>(model, 0x160).get() : nullptr; };
    const void* shape = at160();
    const void* body = shape ? at<Ref<void>>(shape, 0xC).get() : nullptr;
    return body ? at<float>(callVirtual<void*>(body, 18), 0xC) : 30.0f;
}
void checkGround(const StepParts& s) {
    Plane* p = s.p;
    if (isSteeredFromElsewhere(p)) return;
    const Vec3 place = placeOf(p);
    if (place.y < -sizeOfModel(p)) { kill(p, 1); return; }                   // below the sea
    if (!p->isFlying() || !(s.height() < 30.0f)) return;
    const float flat[2] = {place.x, place.z};
    const auto& lands = at<ai::UnitChain>(at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19CC).get(), 0x348);
    for (const ai::UnitNode* n = lands.last.get(); n; n = n->previous.get())
        if (place.y < callFloat(::game::exe::fn::planes::heightOfLand, n->unit.get(), {flat})) { s.cause() = kExplosion; return; }
}
void weighLoad(const StepParts& s) {                                         // what hangs outside slows the plane down
    const Plane* p = s.p;
    s.dragOfLoad() = 1.0f;
    for (s32 i = 0; i < bayOf(p).count; ++i) {
        const Unit* load = callVirtual<const Unit*>(bayOf(p).rack<Unit>(i), 134, {kAnyLoad});
        if (!load) continue;
        const bool isLarge = isKind(p, kLevelBomber) || isKind(p, kFlyingBoat);
        s.dragOfLoad() = tuningNumber(isLarge ? 0x344 : isKind(load, kTorpedoRack) ? 0x33C : isKind(load, kRocketRack) ? 0x340 : 0x338);
        return;
    }
}

// ---- what has been decided since the last step
void fillRacks(const StepParts& s, float seconds) {                          // at a guest: after another loadout was chosen
    Plane* p = s.p;
    if (!airframeOf(p).bay.takeRefill(seconds, p->cls.get() != nullptr)) return;
    if (static_cast<s32>(bayOf(p).loadout) <= 0) return;
    struct Load { u32 unknown00; s32 weapon, rounds; };
    struct Node { u32 unknown00; Ref<Node> next; Ref<Load> load; };
    struct Loadout { u32 unknown00; Ref<Node> first; };
    const auto* chosen = call<const Loadout*>(::game::exe::fn::rack::loadoutOf, p->cls.get(), {bayOf(p).loadout});
    if (!chosen) return;                                                     // memreview: PlaneChangeAmmoType for a class without loadouts
    for (const Node* n = chosen->first.get(); n; n = n->next.get()) {
        if (n->load->rounds <= 1) continue;                                  // one hangs there already
        for (Unit* part = firstPartOf(p); part; part = nextPartOf(part))
            if (isKind(part, kOrdnanceRack) && at<s32>(at<Ref<void>>(part, 0x3F4).get(), 0x6C) == n->load->weapon) callVirtual(part, 111, {n->load->rounds - 1});
    }
}
void endLandingFlag(Plane* p) {
    if (!statusOf(p).isLanding) return;
    if (statusOf(p).state == kFlying || statusOf(p).state == kUnderPlayer) p->isLanding = statusOf(p).isLanding = 0;
    else if (statusOf(p).state == kTakingOffOrLanding && p->index != 0 && p->squadron && !p->squadron->isLanding) call(::game::exe::fn::planes::endLandingMode, p);
}
void leaveHangar(const StepParts& s) {
    Plane* p = s.p;
    if (!p->isInHangar) return;
    const AirBase* base = p->site ? p->site->base.get() : nullptr;
    Message m(0xC7, ::game::exe::vtable::LeaveHangar);
    m.words[0] = at<u16>(base->owner.get(), 0x174);
    route(p, m, kOthers);
    p->isInHangar = 0;
}
void dieOfCause(const StepParts& s) {
    if (s.cause() <= 0) return;
    const OwnedString cause(s.cause() == kPowerLost ? "powerlost" : "explosion");
    callVirtual(s.p, 101, {&cause, 0});
    s.cause() = 0;
}

// ---- the plane moves
void measureHeight(const StepParts& s) {
    const Plane* p = s.p;
    if (!p->squadron) return;
    const void* ground = at<Ref<void>>(p->squadron.get(), 0x34C).get();
    const Vec3 now = placeOf(p), before = now - velocityOf(p);
    s.height() = now.y - callFloat(::game::exe::fn::planes::groundForPilots, ground, {now.x, now.z});
    s.heightGained() = s.height() - (before.y - callFloat(::game::exe::fn::planes::groundForPilots, ground, {before.x, before.z}));
}
void fireGuns(const StepParts& s) {
    Plane* p = s.p;
    const u32 fires = p->kept.fires;
    callVirtual(p, 127, {fires});
    at<u8>(p, 0xC35) = static_cast<u8>(fires);
    auto& places = at<Array<Ref<u8>>>(p->cls.get(), 0x94);                   // of weapons, from the class
    for (Unit* part = firstPartOf(p); part; part = nextPartOf(part)) {
        if (!isKind(part, kWeapon)) continue;
        const s32 number = at<s32>(part, 0x38C);
        if (number >= places.count) call(::game::exe::fn::mountArray::resize, &places, {number + 1});
        if (places[number].get()[0xC] != 0) callVirtual(part, 122, {fires});  // ? a gun that fires forward
    }
}
struct WeaponSelection {                                                     // the ultra patch's weapon selection (1255000)
    u32 plane, table, planeClass, rackClass;
    bool isPlane(const void* p) const { return plane == addressOf(p); }
    bool applies(const Plane* p) const {
        return rackClass && (isPlane(p) || (table == p->table && planeClass == p->cls.address));
    }
};
WeaponSelection& weaponSelection() { return global<WeaponSelection>(::game::exe::var::ultra::ultra_1255000); }
struct RackTiming {
    union { FIELD(0xE0, s32, delayBits); };
};
Ref<RackTiming> timingOf(const Unit* rack) { return at<Ref<RackTiming>>(rack, 0x3F4); }
void releaseNext(Plane* p) {
    const auto& selection = weaponSelection();
    float delay = 0.0f;
    const Unit* load = nullptr;
    const auto matches = [&](s32 kind) { return callVirtual<bool>(load, 2, {kind}); };
    bool fired = false;
    for (Unit* rack = firstPartOf(p); rack; rack = nextPartOf(rack)) {
        if (!isKind(rack, kOrdnanceRack)) continue;
        if (selection.applies(p) && timingOf(rack).address != selection.rackClass) continue;
        if (!callVirtual<bool>(rack, 132, {kAnyLoad, 0}) || callVirtual<bool>(rack, 127)) continue;
        load = callVirtual<const Unit*>(rack, 136, {0});
        callVirtual(rack, 124, {delay});
        fired = true;
        // Firing can change the selected rack.
        if (selection.applies(p)) {
            if (timingOf(rack)->delayBits >= std::bit_cast<s32>(1.0f)) break;
            delay += 0.1f;
            continue;
        }
        if (!isKind(p, kLevelBomber) || matches(44) || matches(43) || matches(51)) break;
        const PlaneClass* cls = p->cls.get();
        const float factor = randomBetween(1, 0.9f, 1.1f);
        if ((cpu().cw & 0x300) == 0) delay += factor * cls->releaseInterval;
        else delay = static_cast<float>(delay + static_cast<double>(factor) * cls->releaseInterval);
        if (matches(49)) {
            Vec3 velocity, point;
            const auto* speed = callVirtual<const Vec3*>(p, 13, {&velocity});
            const auto* target = call<const Vec3*>(::game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, p, {&point});
            weapons::racks::aimAt(reinterpret_cast<weapons::racks::Gun*>(rack), target, speed);
        }
    }
    if (!fired) return;
    bayOf(p).queue.dropping = 1;
    if (!load || !matches(51)) issueReleaseOrders(p->squadron.get(), p);
}
void releaseRounds(const StepParts& s, float seconds) {                      // bombs one after the other
    const Plane* p = s.p;
    if (sessionMode() == kGuest || s.isShadow() || p->hidesHits || p->dead || !isOutside(statusOf(p).state)) return;
    auto& bay = bayOf(p);
    auto& queue = bay.queue;
    if (queue.due(seconds)) {
        releaseNext(s.p);
        queue.delay = randomBetween(1, 0.9f, 1.1f) * p->cls->releaseInterval;
    } else if (queue.dropping && queue.delay < -1.2f) {
        queue.delay = -0.5f;
        publishQueue(s.p);
        for (s32 i = 0; i < bay.count; ++i) if (callVirtual<bool>(bay.rack<Unit>(i), 127)) return;
        queue.dropping = 0;
        at<float>(p, 0xC2C) = 0.0f;
    }
    publishQueue(s.p);
}
float turboBonus(const Plane* p) {
    const void* modifiers = global<u8>(::game::exe::var::modifiersOn) ? owners::modifiers<Ref<void>>().get() : nullptr;
    constexpr s32 kTurboRecharge = 9;                                        // ?
    return modifiers && at<u32>(modifiers, 0xF4) != 0 ? callFloat(::game::exe::fn::sea::modifierProduct, modifiers, {kTurboRecharge, p}) : 1.0f;
}
void stepTurbo(const StepParts& s, float seconds) {
    const Plane* p = s.p;
    const float lasts = s.classNumber(0x5FC);
    if (!(lasts > 0.0f)) return;
    float& left = s.turboLeft();
    if (p->kept.brakes) {                                                    // ? the key for the turbo
        left -= seconds / lasts;
        if (left <= 0.0f) { left = 0.0f; s.turboIsEmpty() = 1; }
    } else if (!isKind(p, kKamikaze) || p->isCommitted) left = std::min(left + seconds / s.classNumber(0x600) * turboBonus(p), 1.0f);
}
void move(const StepParts& s, float seconds) {
    Plane* p = s.p;
    if (p->isFlying()) {
        if (!s.isShadow()) p->stateSeconds = statusOf(p).stateSeconds += seconds;
        call(::game::exe::fn::planes::flyStep, p, {seconds});
    } else if (statusOf(p).state == kTakingOffOrLanding || statusOf(p).state == kBraking) call(::game::exe::fn::planes::rollStep, p, {seconds});
    else if (statusOf(p).state == kUnderPlayer) call(::game::exe::fn::planes::swimStep, p, {seconds});
    else return;
    call(::game::exe::fn::math::makeSquare, &p->pose);
}
void stepBody(const StepParts& s, float seconds) {
    Plane* p = s.p;
    measureHeight(s);
    call(::game::exe::fn::planes::keepInput, p);
    fireGuns(s);
    releaseRounds(s, seconds);
    stepTurbo(s, seconds);
    move(s, seconds);
    if (!s.isShadow() && !p->removed && statusOf(p).state != kStowed && statusOf(p).state != kInside) call(::game::exe::fn::planes::stepEffects, &p->engines, {seconds});
}
void measureMotion(const StepParts& s, float seconds) {                      // from the places, not from the flight model
    if (!(seconds > 0.0f)) return;
    const float perSecond = 1.0f / seconds;
    s.velocityBefore() = s.velocity();
    s.velocity() = (placeOf(s.p) - s.placeBefore()) * perSecond;
    s.acceleration() = (s.velocity() - s.velocityBefore()) * perSecond;
}

// ---- collisions
void forgetLead(Plane* p) {                                                  // ? the target of the guns, and the scripts are told
    ::units::forgetAttacker(p);                                   // the watcher at +2B0 lets go of the attacker, id 0 (DESIGN H1 12 B3)
    ::units::roleOf(p).lastHit.player = 0xFFFFFFFFu;                         // +2D8 lives in units::RoleState (U4c; the exe writes it through the tick part, [esi - 0x38])
    const Guard guard(unitLock());
    const OwnedString name("Collided");
    u32 room[8];
    call(::game::exe::fn::lua::setBool, call<void*>(::game::exe::fn::scriptArgs::thisTableOf, p, {room}), {&name, 1});
    call(::game::exe::fn::lua::end, room);
}
void collide(const StepParts& s, float seconds) {
    Plane* p = s.p;
    if (sessionMode() > 1 || !p->inWorld || !call<bool>(::game::exe::fn::planes::isDown, p) || !(seconds > 0.0f) || s.isMissile()) return;
    if (!p->dead && at<s32>(at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x5FC).get(), 0x908) == p->side) return;            // ? the side that cannot lose planes
    Vec3 velocity = p->flight.velocity;
    const s32 hit = call<s32>(::game::exe::fn::planes::sweep, p, {1, 0, &velocity, seconds});
    if (!call<bool>(::game::exe::fn::entity::isAliveAndVisible, p)) forgetLead(p);
    if (hit == kNothing || (s.isShadow() && (hit == kLand || hit == kShipHit))) return;
    if (hit != kWater || !p->flight.fallsDown) {
        u32 room[16];
        const Vec3 place = placeOf(p);
        routeMessage(p, call<void*>(::game::exe::fn::planes::hitMessage, room, {hit, place.x, place.y, place.z, &velocity}), kOthers);
    }
    call(::game::exe::fn::planes::scoreHit, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x21A0).get(), {p, hit});
    if (hit == kLand) at<u8>(p, 0xC41) = 1;
}
void placePhysicsBody(const Plane* p) {
    void* body = at<Ref<void>>(p, 0x804).get();
    if (!body) return;
    u32 room[16];
    call(::game::exe::fn::planes::makePhysicsPose, room, {&worldPose(p)});
    call(::game::exe::fn::planes::setPhysicsPose, body, {room});
}

void fixedStep(u8* part, float seconds) {                                    // part = the second base of the object
    Plane* p = reinterpret_cast<Plane*>(part - 0x310);
    const StepParts s{p};
    if (s.unknown914() >= 0.0f) s.unknown914() -= seconds;
    call(::game::exe::fn::ship::stepShip, part, {seconds});
    p->launchDelay = statusOf(p).launchDelay -= seconds;
    if (!s.isMissile()) {
        if (sessionMode() == kSinglePlayer) call(::game::exe::fn::planes::stepWanderer, &p->drift, {seconds});
        sinkWreck(s);
        if (sessionMode() != kGuest) { repairOnWater(s); checkGround(s); }
        weighLoad(s);
    }
    if (sessionMode() == kGuest) fillRacks(s, seconds);
    else {
        if (!isOutside(statusOf(p).state) && p->dead) s.cause() = kExplosion;
        endLandingFlag(p);
    }
    if (!s.isShadow() && !s.isMissile()) {
        leaveHangar(s);
        if (const float pace = at<float>(p, 0x340); pace > 0.0f) seconds *= pace;
        dieOfCause(s);
    }
    callVirtual(p, 119, {seconds});
    if (!p->removed) {
        call(::game::exe::fn::planes::useCommand, p);
        if (!s.isMissile()) stepBody(s, seconds);
        measureMotion(s, seconds);
        invalidatePose(p);
        call(::game::exe::fn::planes::updateAngles, p, {seconds});
        collide(s, seconds);
    }
    call(::game::exe::fn::planes::publishStep, p);
    placePhysicsBody(p);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::releaseNext), "planes_fixed", "releaseNext", GAME_MEMBER(releaseNext)},
    {0x7CE040, "planes_fixed", "fixedStep", GAME_MEMBER(fixedStep)},
};
const bool installed = game::install(rows);
}  // namespace

// memguard 24.12 (ships/unit_game_object_destruct.cpp): the selection must not keep a plane that is gone: the ultra patch's weaponNameOf read
// +900 of the freed plane (ASan sweep 24.12, 10 missions); its code takes a plane it has not met as new, as for any other plane
void forgetSelectedPlane(const void* unit) {
    WeaponSelection& selection = weaponSelection();
    if (selection.isPlane(unit)) selection.plane = 0;
}
}  // namespace game::planes
