// gunners.h - the computer's gun crews, one step each: find out where the target will be, turn the gun, add a human error, decide whether to fire.
#pragma once
#include "aiming.h"
#include "own/ships/unit_state.h"
#include "own/weapons/director/state/settings.h"
#include "sectors.h"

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
inline void __fastcall bulletCrewStep(BulletCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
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
    const bool inRange = aim.distance > shell->minRange && aim.distance < shell->range;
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
