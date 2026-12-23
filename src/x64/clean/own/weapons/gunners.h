// gunners.h - the computer's gun crews, one step each: find out where the target will be, turn the gun, add a human error, decide whether to fire.
#pragma once
#include "aiming.h"
#include "own/ships/unit_state.h"
#include "own/weapons/director/state/settings.h"
#include "realism.h"
#include "sectors.h"
#include "aa/aa_gun.h"
#include "missiles/missile_flight.h"

namespace weapon_cpp::gunners {
using namespace aiming;

// ---- what all crews do first
inline bool isWorthKeeping(const Actor* target, const Unit* unit) {
    return target != nullptr && target->dead == 0 && unit != nullptr && unit->parent != nullptr && unit->parent->dead == 0 && areHostile(unit->side, target->side);
}
inline void dropBadTarget(Crew* crew) { if (!isWorthKeeping(orderedTarget(crew), crew->unit)) forgetTarget(crew); }
inline bool computerAims(const Crew* crew) { return isComputerPlayer(crew->unit->controllingPlayer); }
inline bool isLocked(const Gun* gun, LockedWeapons group) { return gun->unit != nullptr && (::units::stateOf(gun->unit).lockedWeapons & group) != 0; }
inline float randomDegrees(float most) { return randomBetween(0.0f, most) * kDegree; }
struct Aim { Vec3 point; float distance; };
inline Aim aimAhead(Gun* gun, const Unit* unit, Actor* target) {
    const bool addsOwn = gun->cls->addsOwnVelocity != 0 && unit != nullptr && isKind(unit, kUnit);                       // a shot from something fast keeps its speed
    const Vec3 own = addsOwn ? velocityOf(unit) : Vec3{0, 0, 0};
    Aim a;
    leadTarget(&positionOf(gun), target, gun->ammunition->shot->speed, addsOwn ? &own : noVelocity(), &a.point, &a.distance);
    return a;
}

// ---- light guns: their aim wanders around the target
// How large the next error is: a part of the target's size as seen from here, and a random angle
inline float nextErrorSize(BulletCrew* crew, Actor* target, const Angles& wanted) {
    const BulletSkill& skill = bulletSkills()[crew->level];
    float size = 0.0f;
    if (skill.ofTargetSize > 0.0f) {
        const Vec3 box{0.8f, 0.5f, 0.8f}, middle{0, 0, 0}, edge = pointOnHull(target, &box, &middle, {-1.0f, 1.0f, 1.0f, 1.0f});
        refresh(target);
        const Angles side = anglesFromMuzzle(crew->gun, placed(edge, target->world) + Vec3{0, 1, 0});
        size = wrapped(turnBetween(wanted.yaw, side.yaw) + turnBetween(wanted.pitch, side.pitch)) * skill.ofTargetSize;
    }
    size += randomDegrees(skill.degrees);
    const Actor* const ordered = orderedTarget(crew);
    if (ordered == nullptr || !isKind(ordered, kShip)) return size;
    const bool ofComputer = computerHolds(ordered, 0);
    return size / (ofComputer ? settings()->errorAgainstComputer : settings()->errorAgainstPlayer);
}
inline void drift(AimError& e, float dt, float distance) {
    e.yaw += e.yawRate * dt;
    e.pitch += e.pitchRate * dt;
    const float most = weapon_ranges::maxAimError / distance;                                     // never more than 25 m beside the target
    for (float* const axis : {&e.yaw, &e.pitch}) {
        if (sizeOf(*axis) <= most) continue;
        *axis = held(*axis, -most, most);
        e.left = 1.0f;                                                       // and now back again
        e.yawRate = e.yaw * -0.5f;
        e.pitchRate = e.pitch * -0.5f;
    }
}
inline bool isWorthFiring(const Gun* gun, float distance, const Angles& wanted) {
    if (distance >= gun->ammunition->shot->range * 0.9f) return false;
    return gapBetween(gun->now.yaw, wanted.yaw) + gapBetween(gun->now.pitch, wanted.pitch) < 5.0f * kDegree;
}
// ---- ours ([aa] ciws=1, aa/aa_rules.h): a CIWS is its own fire control, whoever steers the ship. It looks at the enemy's missiles in flight
// (missile_flight.h) and the enemy planes its side sees, takes the most dangerous one in its reach (missiles first, soonest there), aims
// exactly (radar: no crew error) and fires; after a change of target it waits ciws_switch seconds. The kill of a missile stays the
// SmartCIWS script's (smartweapons.lua luaCIWSControl): this gun shows it and shoots at planes.
struct CiwsMemory { std::atomic<uint64_t> key{0}; std::atomic<float> since{0.0f}; };
inline CiwsMemory& ciwsMemoryOf(const Gun* gun) {
    static CiwsMemory memory[aafire::kSlots];
    return memory[aafire::slotOf(reinterpret_cast<uintptr_t>(gun))];
}
inline bool isFlyingEnemy(const Actor* other, int32_t side) {
    return other != nullptr && other->dead == 0 && isKind(other, kUnit) && (isKind(other, kPlane) || isKind(other, kFlyingE) || isKind(other, kFlyingC)) &&
           areHostile(side, other->side);
}
inline aafire::V3 v3(const Vec3& v) { return {v.x, v.y, v.z}; }
inline void ciwsStep(Gun* gun, Unit* unit) {
    const ShotClass* const shot = gun->ammunition->shot;
    if (shot == nullptr || unit == nullptr) return;
    const aafire::Settings& s = aafire::settings();
    const float reach = shot->range * 0.9f;
    const Vec3 here = positionOf(gun);
    constexpr int kMost = 96;
    aafire::Threat threats[kMost];
    Vec3 points[kMost];
    uint64_t keys[kMost];
    int n = 0;
    weapons::missile::ShotView views[48];
    const int missiles = weapons::missile::missilesInFlight(views, 48);
    for (int i = 0; i < missiles && n < kMost; ++i) {
        const weapons::missile::ShotView& m = views[i];
        if (!areHostile(unit->side, m.side)) continue;
        const Vec3 at{m.x, m.y, m.z}, gap = at - here;
        const float flat2 = m.fx * m.fx + m.fz * m.fz, d = lengthOf(gap);
        const Vec3 velocity = flat2 > 1e-6f ? Vec3{m.fx, 0.0f, m.fz} * (s.ciwsMissileSpeed / rootOf(flat2)) : Vec3{0, 0, 0};
        threats[n] = {true, d, aafire::timeToArrive(v3(gap), v3(velocity))};
        points[n] = at + velocity * (shot->speed > 1.0f ? d / shot->speed : 0.0f);
        keys[n++] = 0x8000000000000000ull | static_cast<uint64_t>(m.id);
    }
    for (const SeenNode* node = knowledgeOf(unit->side)->flying; node != nullptr && n < kMost; node = node->next) {
        Actor* const other = node->seen->unit;
        if (!isFlyingEnemy(other, unit->side)) continue;
        const Vec3 gap = positionOf(other) - here;
        if (lengthOf(gap) > reach * 1.5f) continue;
        const Aim aim = aimAhead(gun, unit, other);
        threats[n] = {false, aim.distance, aafire::timeToArrive(v3(gap), v3(velocityOf(other) - velocityOf(unit)))};
        points[n] = aim.point;
        keys[n++] = reinterpret_cast<uintptr_t>(other);
    }
    const int pick = aafire::ciwsPick(threats, n, reach);
    if (pick < 0) { trigger(gun, false); return; }
    CiwsMemory& memory = ciwsMemoryOf(gun);
    const float now = gameTime();
    if (memory.key.exchange(keys[pick]) != keys[pick]) memory.since.store(now);
    Angles wanted = anglesFromMuzzle(gun, points[pick]);
    if (wanted.pitch < -0.05f) wanted.pitch = -0.05f;                        // sea skimmers: not into the water
    const bool turned = setTarget(gun, wanted);
    const bool settled = !(now >= memory.since.load()) || now - memory.since.load() >= s.ciwsSwitch;
    const bool onTarget = gapBetween(gun->now.yaw, wanted.yaw) + gapBetween(gun->now.pitch, wanted.pitch) < 3.0f * kDegree;
    trigger(gun, turned && settled && onTarget && !isLocked(gun, kLockGuns));
}
inline float threatSecondsAt(const void* unit, const void* target) {
    Entity* const u = static_cast<Entity*>(const_cast<void*>(unit));
    Entity* const t = static_cast<Entity*>(const_cast<void*>(target));
    if (u == nullptr || t == nullptr) return 1.0e9f;
    return aafire::timeToArrive(v3(positionOf(t) - positionOf(u)), v3(velocityOf(t) - velocityOf(u)));
}
inline bool isCiwsGunAt(const void* gun) { return gun != nullptr && aafire::settings().ciws && isCiwsGun(static_cast<const Gun*>(gun)); }
inline const bool kAaHooks = [] {
    aafire::hooks().settings = &aafire::iniSettings;
    aafire::hooks().log = &aafire::logLine;
    aafire::hooks().threatSeconds = &threatSecondsAt;
    aafire::hooks().isCiws = &isCiwsGunAt;
    return true;
}();

inline void __fastcall bulletCrewStep(BulletCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (gun != nullptr && aafire::settings().ciws && isCiwsGun(gun)) { ciwsStep(gun, crew->unit); return; }   // ours: whoever steers
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;

    const Aim aim = aimAhead(gun, crew->unit, target);
    const Angles exact = anglesFromMuzzle(gun, aim.point);
    AimError& error = crew->error;
    error.left -= dt;
    if (error.left < 0.0f) {                                                 // better crews correct themselves sooner
        error.left = randomBetween(3.0f, 8.0f) * ramp(0.0f, 1.0f, 6.0f, 0.2f, static_cast<float>(crew->level));
        const float size = nextErrorSize(crew, target, exact);
        error.yawRate = (randomBell(0.0f, size) - error.yaw) / error.left;
        error.pitchRate = (randomBell(0.0f, size) - error.pitch) / error.left;
    }
    drift(error, dt, aim.distance);
    Angles wanted{wrapped(exact.yaw + error.yaw), wrapped(exact.pitch + error.pitch)};
    if (wanted.pitch < 0.0f) wanted.pitch *= 0.5f;                           // rather too high than into the water

    const bool loaded = gun->ammunition != nullptr && gun->ammunition->shot != nullptr;
    trigger(gun, loaded && setTarget(gun, wanted) && isWorthFiring(gun, aim.distance, wanted) && !isLocked(gun, kLockGuns));
}

// ---- naval guns
// Shells go over the waves: a gun that would point below the horizon is raised; against planes to the horizon, else by half of what is below
inline float overTheWaves(float pitch, const Actor* target) {
    constexpr float kLow = -0.02f;
    if (pitch >= 0.0f) return pitch;
    if (isKind(target, kPlane)) return 0.0f;
    return pitch < kLow ? pitch - (pitch - kLow) * 0.5f : pitch;
}
// ours ([realism] open_fire=1, realism.h): the share of its range at which the AI's guns of this ship open fire on ships (1 = all of it)
inline float openFireShare(const Unit* unit, const Actor* target) {
    if (!realism::settings().openFire || unit == nullptr || target == nullptr || !isKind(target, kShip)) return 1.0f;
    const bool cruiser = isKind(unit, realism::kCruiserKind);
    const uint8_t* const cls = reinterpret_cast<const uint8_t*>(static_cast<const UnitClass*>(unit->cls));
    const bool heavy = cruiser && cls != nullptr && cls[0x808] != 0;                     // VehicleClass +808h (ai/units.h isHeavyCruiser, ?)
    return realism::openFireShare(realism::typeOf(isKind(unit, realism::kDestroyerKind), cruiser, heavy, isKind(unit, realism::kBattleShipKind)));
}
inline void __fastcall shellCrewStep(ShellCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    const Aim aim = aimAhead(gun, crew->unit, target);
    const Angles exact = anglesFromMuzzle(gun, aim.point);
    const Angles wanted{crew->errorYaw + exact.yaw, overTheWaves(crew->errorPitch + exact.pitch, target)};
    setTarget(gun, wanted);
    if (gun->lastShotTime > crew->errorSince) newError(crew);                // another one after every shot
    const ShotClass* const shell = gun->ammunition->shot;
    const bool inRange = aim.distance > shell->minRange && aim.distance < shell->range * openFireShare(crew->unit, target);
    const bool onTarget = gapBetween(gun->now.yaw, wanted.yaw) < kDegree && gapBetween(gun->now.pitch, wanted.pitch) < kDegree;
    trigger(gun, inRange && onTarget && !isLocked(gun, kLockGuns));
}

// ---- depth charges: dropped when the submarine is, or will be, below the ship
inline bool isAboveSubmarine(const DepthChargeCrew* crew, const Vec3& submarine, const Vec3& velocity) {
    const Vec3 ship = positionOf(crew->unit);
    const float sinkTime = (ship.y - submarine.y - weapon_ranges::depthChargeClearance) / crew->gun->ammunition->shot->sinkSpeed;                      // to 15 m above it
    const Vec3 meeting = submarine + velocity * larger(0.0f, sinkTime);
    const float gap2 = smaller(length2(flat(ship - meeting)), length2(flat(ship - submarine)));
    const float radius = depthChargeSkills()[crew->level].radius;
    return gap2 < larger(weapon_ranges::minDepthChargeRadiusSquared, radius * radius);                         // 100 m always count as close
}
inline void __fastcall depthChargeCrewStep(DepthChargeCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    const bool pausing = crew->pause > 0.0f;
    if (pausing) crew->pause -= dt;
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    crew->untilLook -= dt;
    if (crew->untilLook > 0.0f) return;
    crew->untilLook = 0.1f;
    const Vec3 submarine = positionOf(target);
    const bool surfaced = submarine.y > -2.0f;
    const bool drop = !surfaced && isAboveSubmarine(crew, submarine, velocityOf(target)) && crew->pause <= 0.0f && !isLocked(gun, kLockDepthCharges);
    trigger(gun, drop);
    if (!drop) return;
    if (!pausing) crew->pause -= dt;                                         // from 0 to below 0: the next pause begins
    const DepthChargeSkill& skill = depthChargeSkills()[crew->level];
    if (crew->pause < skill.pauseIfBelow) crew->pause = randomBetween(skill.pauseMin, skill.pauseMax);
}

// ---- gunners that aim at one spot of a ship for a while, then at another
// They start to fire 40 m inside of their range and within 6 degrees, they stop 20 m outside of it or beyond 9 degrees
inline bool wantsToFire(const SpotCrew* crew, float distance) {
    const Angles& is = crew->gun->now;
    const float off = gapBetween(is.pitch, crew->wanted.pitch) + gapBetween(is.yaw, crew->wanted.yaw);
    return crew->firing != 0 ? distance <= crew->range + weapon_ranges::stopFireMargin && off <= 9.0f * kDegree : distance < crew->range - weapon_ranges::startFireMargin && off < 6.0f * kDegree;
}
inline void __fastcall holdTriggerFor(SpotCrew* crew, Edx, bool wish, float dt) {                // a wish counts after it has lasted for a moment
    if ((crew->wishesToFire != 0) != wish) {
        crew->wishesToFire = wish;
        crew->wishLeft = wish ? 0.1f : 0.3f;
    } else {
        if (crew->wishLeft >= 0.0f) crew->wishLeft -= dt;
        if (crew->wishLeft <= 0.0f) crew->firing = crew->wishesToFire;
    }
    if (Actor* const target = targetOf(crew)) (void)isKind(target, 2);       // the exe asks and drops the answer (8FEF9A..8FEFB0)
    vcall<void, exe::slot::gun::trigger>(crew->gun, crew->firing);           // the byte as it is (8FEFB5 movzx)
}
inline void chooseSpot(SpotCrew* crew, Actor* target) {
    const Vec3 box{0.6f, 0.6f, 0.6f};
    crew->spot = pointOnHull(target, &box, noVelocity(), spotSkills()[crew->level].from);
    refresh(target);
    const Angles exact = anglesFromMuzzle(crew->gun, placed(crew->spot, target->world));
    crew->wanted.yaw = exact.yaw + randomDegrees(crew->errorDegrees);
    crew->wanted.pitch = exact.pitch + randomDegrees(crew->errorDegrees);
    crew->untilNextSpot = randomBetween(crew->spotTimeMin, crew->spotTimeMax);
}
inline void __fastcall spotCrewStep(SpotCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr) return;
    if (orderedTarget(crew) != nullptr && gun->unit != nullptr) {
        const void* const director = guardOf(gun->unit);
        if (director != nullptr && ::weapons::director::settingsOf(director).antiAir == 0) forgetTarget(crew);
    }
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    crew->untilNextSpot -= dt;
    if (crew->untilNextSpot < 0.0f) chooseSpot(crew, target);
    setTarget(gun, crew->wanted);
    refresh(target);
    holdTrigger(crew, wantsToFire(crew, lengthOf(placed(crew->spot, target->world) - worldOf(gun->muzzleNode).place)), dt);
}
}  // namespace weapon_cpp::gunners
