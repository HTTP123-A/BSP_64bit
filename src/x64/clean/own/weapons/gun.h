// gun.h - a gun between two shots: reloading, barrels that jump back, the trigger, and whether it can fire at all.
#pragma once
#include "own/shared/attack_trace.h"
#include "../shared/owners.h"
#include "reload_keeper.h"
#include "object_kinds.h"
#include "../shared/exe_fields.h"
#include "gun_owner/gun.h"
#include "game_calls.h"
#include "world_ground.h"
#include "own/ships/unit_state.h"
#include "realism.h"
#include "aa/aa_layers_shots.h"
#include "own/ai/dd_shore.h"   // ours: [ddshore] trace
#include "missile_kind.h"
#include "missiles/missile_of_shot.h"
#include "missiles/missile_reach.h"
#include "missiles/rail_arm_nodes.h"
#include "missiles/target_rule.h"
#include "missiles/player_shot.h"
#include "missiles/missile_flight.h"
#include "missiles/vls_lid_nodes.h"
#include "under_keel.h"   // [realism] missile_terrain*
#if __has_include("gen_src/shared/msl_terrain.h")
#include "gen_src/shared/msl_terrain.h"
#else
#include "msl_terrain.h"
#endif
#if __has_include("gen_src/shared/salvo_plan.h")
#include "gen_src/shared/salvo_plan.h"
#else
#include "salvo_plan.h"
#endif

namespace weapon_cpp::gunners { inline float openFireShare(const Unit* unit, const Actor* target); }   // gunners.h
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
using weapon_cpp::missileVehicleOf;                                          // missiles/missile_of_shot.h
// ours (missiles/target_rule.h): what a target is to a missile, and whether this missile may be fired at it. Not const: positionOf refreshes it
inline weapons::missile::rule::Thing missileThingOf(Actor* target) {
    namespace rule = weapons::missile::rule;
    if (target == nullptr) return rule::Thing::None;
    rule::Kinds k{};
    k.plane = isKind(target, kPlane), k.squadron = isKind(target, kSquadron), k.kamikaze = isKind(target, weapons::kinds::kKamikaze), k.missileShot = isKind(target, weapons::kinds::kMissile);
    k.ship = isKind(target, kShip), k.submarine = k.ship && isKind(target, kSubmarine);
    if (k.kamikaze) {                                                       // its vehicle class: Unit +538h, number +70h (weapon_groups.h samTarget)
        const uint32_t cls = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(target) + offsetof(Unit, cls));
        k.vehicle = cls != 0 ? *reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(cls) + weapons::missile::kVehicleIdAt) : 0;
    }
    if (k.submarine) k.height = positionOf(target).y;
    return rule::thingOf(k);
}
inline bool isSteered(const Unit* unit) { return unit != nullptr && static_cast<const Actor*>(unit) == static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>()); }
inline bool missileAcceptsThing(const ShotClass* shot, Actor* target) { return weapons::missile::rule::accepts(missileVehicleOf(shot), missileThingOf(target)); }
// ours: a squadron is where its planes are: the nearest living one, which is what the missile is given (luaStandardGetPlane); no plane left: itself (target_rule.h flies)
inline Actor* nearestPlaneOf(Gun* gun, Actor* target) {
    if (!isKind(target, kSquadron)) return target;
    const Squadron* const squadron = static_cast<const Squadron*>(target);
    const Vec3 from = positionOf(gun);
    Actor* best = target;
    float least = 3.0e38f;
    const auto look = [&](Plane* plane) {
        if (plane == nullptr || !weapons::missile::rule::flies(plane->dead != 0, plane->dying != 0, plane->networkId)) return;
        if (const float metres = lengthOf(positionOf(plane) - from); metres < least) { least = metres; best = plane; }
    };
    if (squadron->planeCount > 0) look(squadron->leader);
    for (int32_t i = 0; i < 4 && i + 1 < squadron->planeCount; ++i) look(squadron->others[i]);
    return best;
}
// ours (missiles/missile_reach.h): a missile is only fired when it can meet its target inside margin x its reach (bullet Range is the gun's).
// Not const: positionOf brings the entity's world matrix up to date.
inline bool missileCanHit(Gun* gun, const ShotClass* shot, Actor* target) {
    namespace reach = weapons::missile::reach;
    target = nearestPlaneOf(gun, target);
    const Vec3 from = positionOf(gun), at = positionOf(target), v = velocityOf(target);
    return reach::canHit(missileVehicleOf(shot), reach::V{from.x, from.y, from.z}, reach::V{at.x, at.y, at.z}, reach::V{v.x, v.y, v.z},
                         realism::settings().missileReach);                    // ours [realism] missile_reach: the realism rows
}
// ours ([realism] missile_terrain, src/shared/msl_terrain.h): a missile that cannot reach its target over the ground between is not fired - not by a
// crew, not by the player (gun_fire.h playersShotRefused tells him). Anti-ship (LaunchClears): a ship close behind a cliff needs a steeper climb than
// the pop-up. SAM (SamWay): it climbs as steeply as it must, so only the length counts: over the hill and down to the aircraft must lie within the
// reach it is fired at (missile_reach.h); an aircraft too far even without the hill is missileCanHit's. The world's ground: World_GroundHeightAt (903860).
constexpr double kGuidedFrom = 30.0;                                        // m above the launcher where the guidance (and the pop-up) takes over
inline bool missileClearsGround(Gun* gun, const ShotClass* shot, Actor* target) {
    const under_keel::Settings& s = under_keel::settings();
    if (!s.terrain) return true;
    const int32_t vehicle = missileVehicleOf(shot);
    msl::TerrainCfg c;
    target = nearestPlaneOf(gun, target);
    const Vec3 from = positionOf(gun), at = positionOf(target);
    const weapons::missile::reach::Row* const reach = weapons::missile::reach::rowOf(vehicle, realism::settings().missileReach);
    if (weapons::missile::rule::isSam(vehicle)) {
        if (reach == nullptr || !under_keel::samTerrain(c)) return true;
        const msl::Way way = msl::SamWay([](double x, double z, double& h) { return worldGround(x, z, h); }, from.x, from.y, from.z, at.x, at.y, at.z, c);
        return way.isWithin(static_cast<double>(reach->margin) * reach->range);
    }
    if (isKind(target, kPlane)) return true;
    c.on = true, c.clearance = weapons::missile::rule::hitsLand(vehicle) ? s.clearCruise : s.clearSkim, c.lookahead = s.lookahead, c.step = 2.0 * s.step, c.climbDeg = s.climbDeg;
    if (reach != nullptr) c.lead = msl::LeadAt(reach->speed);
    return msl::LaunchClears([](double x, double z, double& h) { return worldGround(x, z, h); }, from.x, from.z, from.y + kGuidedFrom, at.x, at.z, c);
}
// ours (shared/salvo_plan.h, owner 25.12): enough of the side's SAMs are on their way to this plane or missile. The crew then takes its next target
// (ai/gunnery_step.cpp asks for one after the other). While he has the missiles chosen the crew only aims for the player: it passes over nothing.
inline bool hasEnoughSams(Gun* gun, const ShotClass* shot, Actor* target) {
    if (!weapons::missile::rule::isSam(missileVehicleOf(shot))) return false;
    if (weapons::missile::isSelected(addressOf(gun->unit), addressOf(static_cast<const void*>(static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>()))))) return false;
    const Actor* const plane = nearestPlaneOf(gun, target);
    return weapons::missile::committedOn(plane->networkId, gun->unit->side, true) >= msl::salvo::wantedInAir(isKind(plane, weapons::kinds::kKamikaze));
}
// ours (shared/salvo_plan.h, owner 25.12): torpedo boats and landing craft (the kind of their class) are for the guns of an AI ship as long as one of its working
// guns reaches them, no big missile is spent on them. Reaches = the range its gunners open fire at (gunners.h openFireShare); launchers are no guns.
// The ship the player steers never asks: his missiles are his.
inline bool gunReaches(Unit* ship, Actor* target) {
    if (isSteered(ship)) return false;
    const float away = lengthOf(positionOf(target) - positionOf(ship)), share = gunners::openFireShare(ship, target);
    const auto partAt = [](uint32_t address) { return reinterpret_cast<const Entity*>(static_cast<uintptr_t>(address)); };
    const auto fields = [](const Entity* e) { return reinterpret_cast<const exe_fields::Entity*>(e); };
    for (const Entity* part = partAt(fields(ship)->firstPart); part != nullptr; part = partAt(fields(part)->nextPart)) {
        if (!isKind(part, weapons::kinds::kGun)) continue;
        const Gun* const one = static_cast<const Gun*>(part);
        if (!isArtillery(one->cls->kind) || one->ammunition == nullptr || !isOperational(one, {})) continue;
        const ShotClass* const shell = one->cls->ammunition[0].shot;
        if (shell != nullptr && shell->kind != weapons::missile::kMissileShot && away < shell->range * share) return true;
    }
    return false;
}
inline bool leavesToGuns(Unit* ship, Actor* target) {
    return (isKind(target, weapons::kinds::kTorpedoBoat) || isKind(target, weapons::kinds::kLandingShip)) && gunReaches(ship, target);
}
inline const bool kGunReachesHook = [] {
    weapons::missile::gunReachesHook().store([](uint32_t ship, uint32_t target) {
        return gunReaches(reinterpret_cast<Unit*>(static_cast<uintptr_t>(ship)), reinterpret_cast<Actor*>(static_cast<uintptr_t>(target)));
    });
    return true;
}();
inline bool __fastcall crewAcceptsTarget(Gun* gun, Edx, Actor* target) {
    constexpr int32_t kNeutral = 2;
    const bool againstPlane = gun->cls->kind == kDualPurpose && isKind(target, kPlane);                   // these guns have shells and flak (729BD4: asked first)
    if (target == nullptr || (isKind(target, kUnit) && target->side == kNeutral)) return false;
    const ShotClass* const shot = gun->cls->ammunition[againstPlane ? 1 : 0].shot;
    const float reach = shot->kind == kTorpedoShot ? realism::torpedoReach(shot) : aa_layers::reachOf(shot, positionOf(target).y);   // ours: [realism] torpedo_settings, the long run; [aa] layers
    const bool shoreTrace = ddshore::settings().trace && gun->cls->kind == kDualPurpose && ddshore::isOnLand([target](int32_t kind) { return isKind(target, kind); });   // ours
    if (shoreTrace) ddshore::count(target, ddshore::kAsked);
    if (lengthOf(positionOf(gun) - positionOf(target)) > reach) {
        if (shoreTrace) ddshore::count(target, ddshore::kOutOfRange);
        return false;
    }
    // ours: the anti-ship missiles of the ship the player steers are his (missiles/player_shot.h KeptAntiShip)
    if (shot->kind == weapons::missile::kMissileShot && isSteered(gun->unit) && weapons::missile::rule::isAntiShip(missileVehicleOf(shot))) return false;
    if (shot->kind == weapons::missile::kMissileShot && weapons::missile::rule::isAntiShip(missileVehicleOf(shot)) && leavesToGuns(gun->unit, target)) return false;
    if (shot->kind == weapons::missile::kMissileShot && (!missileAcceptsThing(shot, target) || hasEnoughSams(gun, shot, target) || !missileCanHit(gun, shot, target) || !missileClearsGround(gun, shot, target))) return false;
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
    rail_arms::drive(gun, dt);                                               // ours: an arm launcher and its orders (missiles/rail_arm_nodes.h). Here, once a fixed step: turret::step runs in every picture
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
    rail_arms::showFor(gun, dt);                                             // ours: the missile on the rail of an arm launcher (missiles/rail_arm_nodes.h)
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
