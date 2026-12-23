// gun.h - a gun between two shots: reloading, barrels that jump back, the trigger, and whether it can fire at all.
#pragma once
#include "own/shared/attack_trace.h"
#include "../shared/owners.h"
#include "reload_keeper.h"
#include "object_kinds.h"
#include "gun_owner/gun.h"
#include "game_calls.h"
#include "own/ships/unit_state.h"
#include "realism.h"
#include "missile_kind.h"
#include "missiles/missile_reach.h"
#include "missiles/vls_lid_nodes.h"
#include "under_keel.h"   // [realism] missile_terrain*
#if __has_include("gen_src/shared/msl_terrain.h")
#include "gen_src/shared/msl_terrain.h"
#else
#include "msl_terrain.h"
#endif

namespace weapon_cpp::gun {
inline Gun* gunOf(uint32_t* tickPart) { return reinterpret_cast<Gun*>(reinterpret_cast<uint8_t*>(tickPart) - offsetof(Gun, tickPart)); }
inline bool isArtillery(int32_t kind) { return (kind >= kLightArtillery && kind <= kHeavyArtillery) || kind == kDualPurpose; }
inline bool isAntiAir(int32_t kind) { return kind == kMachineGun || kind == kFlak || kind == kDualPurpose; }

inline int32_t __fastcall antiAirDevice(const Entity* device, Edx) {
    return isKind(device, weapons::kinds::kGun) && isAntiAir(static_cast<const Gun*>(device)->cls->kind);
}
inline int32_t __fastcall planeDevice(const Entity* device, Edx) {
    return isKind(device, weapons::kinds::kGun) && static_cast<const Gun*>(device)->cls->kind == kPlaneBarrels;
}
inline int32_t __fastcall artilleryDevice(const Entity* device, Edx) {
    return isKind(device, weapons::kinds::kGun) && isArtillery(static_cast<const Gun*>(device)->cls->kind);
}
inline void __fastcall resetReload(Gun* gun, Edx) {
    for (int32_t i = 0; i < gun->barrelCount; ++i) weapon_cpp::setReload(gun, i, 0.0f, false);
}

// ---- can it fire?
inline bool __fastcall isOperational(const Gun* gun, Edx) { return gun->unit->outOfAction == 0 && gun->destroyed == 0 && gun->dead == 0; }
inline bool __fastcall hasBarrelReadyIn(const Gun* gun, Edx, float seconds) {
    for (int32_t i = 0; i < gun->barrelCount; ++i) if (gun->reloadLeft[i] <= seconds) return true;
    return false;
}
// now = the pauses and the reload count, too
inline bool __fastcall canFire(Gun* gun, Edx, bool now) {
    const auto refused = [gun](const char* reason) {
        if (attack_trace::listener) attack_trace::listener->event(reinterpret_cast<uintptr_t>(static_cast<Unit*>(gun->unit)), "event=gun result=%s", reason);
        return false;
    };
    if (gun->ammunition->shot == nullptr) return refused("shot");
    if (gun->destroyed != 0) return refused("destroyed");
    if (gun->failure > 0) return refused("failure");
    if (now && gun->barrelPause > 0.0f) return refused("barrel_pause");
    if (now && weapons::gun::of(gun).waiting()) return refused("waiting");
    const int32_t kind = gun->cls->kind;
    if (isArtillery(kind) && ::units::stateOf(gun->unit).fire.artilleryPause > 0.0f) return refused("artillery_pause");
    if (kind == kTorpedoTube && ::units::stateOf(gun->unit).fire.torpedoPause > 0.0f) return refused("torpedo_pause");
    if (positionOf(gun).y < 1.0f && (isAntiAir(kind) || isArtillery(kind))) return refused("underwater");                // under water
    if (now ? hasBarrelReadyIn(gun, 0, 0.0f) : gun->barrelCount > 0) return true;
    return refused("barrel");
}
// a missile is fired by the one crew its launcher's Function has (missile_kind.h kMissileCrewByFunction); nullptr = no crew: never by the AI
inline constexpr Ptr32<Crew> Gun::* kCrewOf[] = {nullptr, &Gun::bulletCrew, &Gun::flakCrew, &Gun::shellCrew, &Gun::torpedoCrew};   // by missile::Crew
static_assert(weapons::missile::kAaMachineGun == kMachineGun && weapons::missile::kLightArtillery == kLightArtillery && weapons::missile::kFlak == kFlak &&
              weapons::missile::kTorpedo == kTorpedoTube && weapons::missile::kDepthChargeLauncher == kDepthChargeThrower, "one numbering of Function");
inline Crew* missileCrewFor(const Gun* gun) {
    const auto crew = kCrewOf[static_cast<uint8_t>(weapons::missile::missileCrewOf(gun->cls->kind))];
    return crew != nullptr ? static_cast<Crew*>(gun->*crew) : nullptr;
}
inline Crew* crewFor(const Gun* gun, int32_t shotKind) {
    if (shotKind == weapons::missile::kMissileShot) return missileCrewFor(gun);
    if (shotKind >= kShellFirst && shotKind <= kShellLast) return gun->shellCrew;
    if (shotKind >= kBulletFirst && shotKind <= kBulletLast) return gun->bulletCrew;
    if (shotKind == kFlakShot) return gun->flakCrew;
    if (shotKind == kTorpedoShot) return gun->torpedoCrew;
    if (shotKind == kDepthCharge) return gun->cls->kind == kDepthChargeThrower ? gun->depthChargeCrewB : gun->depthChargeCrewA;
    return nullptr;
}
// the SmartMissile / SmartSamProfiles key of a Missile shot class (missile_kind.h: its vehicle class, Class.ID at +70h)
inline int32_t missileVehicleOf(const ShotClass* shot) {
    const uint32_t vehicle = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(shot) + weapons::missile::kVehicleAt);
    return vehicle != 0 ? *reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(vehicle) + weapons::missile::kVehicleIdAt) : 0;
}
// ours (missiles/missile_reach.h): a missile is only fired when it can meet its target inside margin x its reach (bullet Range is the gun's).
// Not const: positionOf brings the entity's world matrix up to date.
inline bool missileCanHit(Gun* gun, const ShotClass* shot, Actor* target) {
    namespace reach = weapons::missile::reach;
    const Vec3 from = positionOf(gun), at = positionOf(target), v = velocityOf(target);
    return reach::canHit(missileVehicleOf(shot), reach::V{from.x, from.y, from.z}, reach::V{at.x, at.y, at.z}, reach::V{v.x, v.y, v.z},
                         realism::settings().missileReach);                    // ours [realism] missile_reach: the realism rows
}
// ours ([realism] missile_terrain, src/shared/msl_terrain.h LaunchClears): an anti-ship missile is not fired at a ship it cannot reach over the
// ground between (close behind a cliff: the climb it would need is steeper than its pop-up). The world's ground: World_GroundHeightAt (903860).
constexpr uint32_t kWorldAt = 0x19CC;                                       // theGame + 19CCh (ai/ship_avoidance.cpp GameView)
constexpr double kGuidedFrom = 30.0;                                        // m above the launcher where the guidance (and the pop-up) takes over
inline bool worldGround(double x, double z, double& h) {
    const uint32_t world = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(static_cast<Game*>(owners::game<Ptr32<Game>>())) + kWorldAt);
    if (world == 0) return false;
    const Vec3 point{static_cast<float>(x), 0.0f, static_cast<float>(z)};
    float height = 0.0f;
    if (!thiscall<bool, exe::fn::planes::groundHeight>(ptr<void>(world), &point, &height)) return false;
    h = height;
    return true;
}
inline bool missileClearsGround(Gun* gun, Actor* target) {
    const under_keel::Settings& s = under_keel::settings();
    if (!s.terrain || isKind(target, kPlane)) return true;
    msl::TerrainCfg c;
    c.on = true, c.clearance = s.clearSkim, c.lookahead = s.lookahead, c.step = 2.0 * s.step, c.climbDeg = s.climbDeg;
    const Vec3 from = positionOf(gun), at = positionOf(target);
    return msl::LaunchClears([](double x, double z, double& h) { return worldGround(x, z, h); }, from.x, from.z, from.y + kGuidedFrom, at.x, at.z, c);
}
inline bool __fastcall crewAcceptsTarget(Gun* gun, Edx, Actor* target) {
    constexpr int32_t kNeutral = 2;
    const bool againstPlane = gun->cls->kind == kDualPurpose && isKind(target, kPlane);                   // these guns have shells and flak (729BD4: asked first)
    if (target == nullptr || (isKind(target, kUnit) && target->side == kNeutral)) return false;
    const ShotClass* const shot = gun->cls->ammunition[againstPlane ? 1 : 0].shot;
    const float reach = shot->kind == kTorpedoShot ? realism::torpedoReach(shot) : shot->range;                // ours [realism] torpedo_settings: the long run
    if (lengthOf(positionOf(gun) - positionOf(target)) > reach) return false;
    if (shot->kind == weapons::missile::kMissileShot && (!missileCanHit(gun, shot, target) || !missileClearsGround(gun, target))) return false;
    const Crew* const crew = crewFor(gun, shot->kind);
    return crew != nullptr && acceptsTarget(crew, target);
}

// ---- reloading
constexpr float kNeverLoaded = 3.40282347e+38f;                              // no ammunition left
inline void showLoaded(Gun* gun, int32_t barrel, bool loaded) {              // an effect at the muzzle of a loaded barrel
    if (static_cast<uint32_t>(barrel) >= gun->loadedEffects.size()) return;
    Ptr32<Loaded>& effect = gun->loadedEffects.first[barrel];
    if ((effect != nullptr) == loaded) return;
    if (!loaded) { destroyLoaded(effect); effect = nullptr; return; }
    const EffectLock lock;
    effect = makeLoaded(gun->cls->reloadedEffect);
    setPlace(effect->node, &gun->cls->muzzles.first[barrel]);
    addChild(gun->muzzleNode, effect->node);
    atomicIncrement(&effect->node->users);
}
inline void storeReload(Gun* gun, int32_t barrel, float seconds, bool wholeTime) {
    if (seconds < kNeverLoaded && modifiersOn() && static_cast<Modifiers*>(owners::modifiers<Ptr32<Modifiers>>())->reload != nullptr) seconds /= modifierProduct(kReloadModifier, gun->unit);
    gun->reloadLeft[barrel] = seconds;
    if (wholeTime) gun->reloadTime[barrel] = seconds;
    showLoaded(gun, barrel, !(seconds > 0.0f));                              // 72CFC5 jbe: a time that is no number counts as loaded, as in the game
}
inline void __fastcall setReload(Gun* gun, Edx, int32_t barrel, float seconds, bool wholeTime) {
    storeReload(gun, barrel, seconds, wholeTime);
    if (const ReloadKeeper* const keeper = reloadKeeper; keeper != nullptr) keeper->hasNewTime(gun, barrel);
}
inline void __fastcall rearm(Gun* gun, Edx, int32_t barrel, bool randomTime) {
    Unit* const unit = gun->unit;
    if (!hasAmmunition(unit, gun->cls)) { weapon_cpp::setReload(gun, barrel, kNeverLoaded, false); return; }
    useAmmunition(unit, gun->cls);
    if (randomTime) weapon_cpp::setReload(gun, barrel, randomBetween(gun->ammunition->reloadMin, gun->ammunition->reloadMax), true);
}

// ---- the fixed step
inline void agePending(PendingTimers& timers, float dt) {                    // an ended timer is replaced by the last one
    for (int32_t i = 0; i < timers.count;) {
        PendingTimer& t = timers.first[i];
        t.left -= dt;
        if (t.left < 0.0f) t = timers.first[--timers.count]; else ++i;
    }
}
inline void sendFireOnce(const Gun* gun, uint16_t targetId) {
    struct { Message base; uint16_t target; uint8_t unknown22[2]; } m;
    startMessage(&m.base, kFireOnceMessage, exe::vtable::FireOnceMessage);
    m.target = targetId;
    sendToHost(gun, &m.base);
}
inline void __fastcall step(uint32_t* tickPart, Edx, float dt) {
    Gun* const gun = gunOf(tickPart);
    auto& timers = weapons::gun::of(gun);
    if (timers.orderExpired() && gun->shotOrder != nullptr) {
        destroyOrder(gun->shotOrder);
        gun->shotOrder = nullptr;
    }
    agePending(gun->pending, dt);
    timers.ageTrigger(dt);
    gun->barrelPause -= dt;
    if (!isOperational(gun, 0)) return;
    const ReloadKeeper* const keeper = reloadKeeper;
    if (keeper == nullptr || !keeper->countDown(gun, dt)) {
        for (int32_t i = 0; i < gun->barrelCount; ++i) if (const float left = gun->reloadLeft[i]; left >= 0.0f) weapon_cpp::setReload(gun, i, left - dt, false);
    }
    if (gun->triggerHeld != 0) sendFireOnce(gun, gun->target.object != nullptr ? gun->target.object->networkId : uint16_t{0});
}
inline void __fastcall stepOfTurret(uint32_t* tickPart, Edx, float dt) {
    Gun* const gun = gunOf(tickPart);
    fixedStep(gun, dt);
    if (gun->salvo != 0) sendFireOnce(gun, 0);
}
// guns whose barrels fire one after the other while the trigger is held
inline void __fastcall stepOfSalvoGun(uint32_t* tickPart, Edx, float dt) {
    Gun* const gun = gunOf(tickPart);
    fixedStepOfTurret(gun, dt);
    if (gun->triggerHeld == 0) return;
    if (gun->barrel == static_cast<int32_t>(gun->cls->muzzles.size()) - 1) {
        trigger(gun, false);
        gun->betweenBarrels = 0;
    } else if (gun->barrel != 0) gun->betweenBarrels = 1;
}

// ---- the trigger
inline bool __fastcall fireIfReady(Gun* gun, Edx) {
    if (!canFireNow(gun)) return false;
    fire(gun);
    return true;
}
inline void __fastcall holdTrigger(Gun* gun, Edx, uint8_t wish) {
    const uint8_t holds = gun->unit != nullptr && gun->unit->dead == 0 && gun->dead == 0 ? wish : 0;
    if (!holds && gun->target.object != nullptr) watchEnds(gun->target.object, &gun->target);
    if (gun->triggerHeld == holds) return;
    if (isKind(gun, kRemoteGun)) {
        struct { Message base; uint8_t held, unknown21[3]; } m;
        startMessage(&m.base, kTriggerMessage, exe::vtable::TriggerMessage);
        m.held = holds;
        sendToAll(gun, &m.base);
    }
    gun->triggerHeld = holds;
    if (holds) weapons::gun::of(gun).triggerPause = randomBetween(0.0f, 0.12f);
    else stopFiringEffects(gun);
}

// ---- recoil: a barrel is thrown back, slows down, and returns at an even speed
inline void moveBarrel(Barrel& barrel, const GunClass* cls, float dt) {
    constexpr float kStep = 1.0f / 120.0f;
    barrel.moving = barrel.speed != 0.0f;
    if (barrel.moving == 0) return;
    for (barrel.waiting += dt; barrel.waiting >= kStep;) {
        barrel.waiting -= kStep;
        barrel.recoil += barrel.speed;
        if (barrel.speed < 0.0f) {
            barrel.speed = barrel.recoil <= cls->recoilDistance ? cls->returnSpeed : barrel.speed * cls->recoilBrake;
        } else if (barrel.recoil >= 0.0f) barrel.recoil = barrel.speed = barrel.waiting = 0.0f;
    }
}
inline bool isSameText(const char* a, const char* b) {                       // capitals do not count
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c + 32 : +c; };
    for (; lower(*a) == lower(*b); ++a, ++b) if (*a == 0) return true;
    return false;
}
// the model has a whole gun and a destroyed one; parts with this name belong to the destroyed one
inline void show(Gun* gun, bool wreck) {
    Node* const whole = gun->mesh;
    Node* const all = whole->parent;
    setVisibility(whole, wreck ? 0.0f : 1.0f);
    for (Node* n = all->firstChild; n != nullptr; n = n->next) {
        const char* const name = nameOf(n);
        if (name != nullptr && isSameText(name, "MeshHolder")) setVisibility(n, wreck ? 1.0f : 0.0f);
    }
}
inline void __fastcall showState(Gun* gun, Edx) { show(gun, gun->failure != 0); }
inline void __fastcall showWreck(Gun* gun, Edx) { show(gun, true); }
inline void __fastcall updateBarrels(Gun* gun, Edx, float dt) {
    if (gun->mesh != nullptr && (gun->unit->dead != 0 || isKind(gun->unit, kSubmarine)) && gun->mesh->parent != nullptr) {
        if (worldOf(gun->yawNode).place.y < 0.0f) weapon_cpp::showState(gun); else weapon_cpp::showWreck(gun);
    }
    syncAnimation(gun, dt);
    for (uint32_t i = 0; i < gun->barrels.size(); ++i) moveBarrel(gun->barrels.first[i], gun->cls, dt);
    vls_lids::showFor(gun);                                                  // ours: the cell lids this launcher opened (missiles/vls_lid_nodes.h)
}

// ---- damage
inline void __fastcall damage(Gun* gun, Edx, float amount) { if (gun->destroyed == 0) damageDevice(gun, amount); }
inline void __fastcall repaired(Gun* gun, Edx, const void* message) {
    if (messageIsKind(message, kRepaired)) {
        gun->destroyed = 0;
        tellDestroyed(gun, false);
        showParts(gun, true);
        cancelRemoval(gun);
    }
    listWeaponsAgain(gun->unit);
}

// How deep a torpedo shall run: as deep as the submarine will be when it arrives, else 2.5 m
inline Entity* submarineToHit(const Gun* tube) {
    if (Entity* const s = asSubmarine(targetOf(tube->torpedoCrew))) return s;
    const Ship* const ship = asShip(tube->unit);
    return ship != nullptr ? castSubmarine(directorTarget(ship->director)) : nullptr;
}
inline float __fastcall torpedoDepth(Gun* tube, Edx) {
    constexpr float kUsual = -2.5f;
    if (tube->unit == nullptr || !isKind(tube->unit, kSubmarine) || tube->torpedoCrew == nullptr || tube->cls->kind != kTorpedoTube) return kUsual;
    Entity* const submarine = submarineToHit(tube);
    if (submarine == nullptr) return kUsual;
    const ShotClass* const shot = tube->cls->ammunition->shot;
    if (shot == nullptr || shot->kind != kTorpedoShot) return kUsual;
    return depthInFuture(submarine, lengthOf(positionOf(submarine) - positionOf(tube)) / shot->swimSpeed);
}
}  // namespace weapon_cpp::gun
