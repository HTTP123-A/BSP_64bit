// artillery_crew.h - the crew of a big gun that the computer aims: picks a spot of the target, leads it by the flight time of the shell, lays the gun
// on the low arc with the error of its skill, and fires a moment after the gun has come to rest there.
#pragma once
#include "gunners.h"
#include "own/ai/dd_shore.h"   // ours: [ddshore] trace

namespace weapon_cpp::artillery_crew {
using namespace gunners;

inline constexpr float kCorrectionSpeed = 30.0f;                             // metres per second on each axis: the aim walks to a new correction
inline constexpr float kErrorTimeMin = 3.0f, kErrorTimeMax = 8.0f;           // seconds from one error to the next
inline constexpr float kFireDelayMost = 0.1f;                                // seconds between "aimed" and the shot, so that a battery does not fire as one
inline constexpr float kOnTarget = 0.00174532933f;                           // 0.1 degree

// ---- which targets it takes: one that the low arc reaches, inside the sectors of the mount, with a free line of fire (asked last)
inline gun_path::Asker askerFor(const Entity* target) {                      // ours [scale_fire] high_arc: at ships and planes as before, also when the lead point lies on land
    return gun_path::isOn() && target != nullptr && gun_path::isAfloatOrFlying(target) ? gun_path::Asker::kCrewAtShip : gun_path::Asker::kCrew;
}
inline bool isShoreTraced(const Gun* gun, const Entity* target) {            // ours: [ddshore] trace, a dual-purpose gun and a target on land
    return ddshore::settings().trace && target != nullptr && gun->cls->kind == kDualPurpose && ddshore::isOnLand([target](int32_t kind) { return isKind(target, kind); });
}
inline bool __fastcall accepts(ArtilleryCrew* crew, Edx, Entity* target) {
    if (target == nullptr || crew->unit == nullptr || crew->unit->parent == nullptr) return false;
    Gun* const gun = crew->gun;
    const Vec3& from = positionOf(gun);
    Vec3 to = positionOf(target);
    // ours [scale_fire] high_arc: for a target on land gravityArc looks along the shell's own way, ground and friends; the straight line says nothing
    const gun_path::Asker asker = askerFor(target);
    const bool looksAlong = asker == gun_path::Asker::kCrew && gun_path::isOn() && gun_path::isFlatShell(gun->ammunition->shot) && gun_path::isOnLand(to);
    if (looksAlong) to.y += gun_path::kAboveFoot;
    Angles wanted;
    const bool bears = layingArc(crew->unit->parent, &to, &from, gun->ammunition->shot->speed, &wanted.pitch, &wanted.yaw, asker) && canReach(gun, wanted);
    const bool may = bears && (looksAlong || mayShootAt(gun, target));
    if (!may && isShoreTraced(gun, target)) ddshore::count(target, bears ? ddshore::kNoFreeLine : ddshore::kOutOfArc);
    return may;
}

// ---- the error of the aim: it glides from one random value to the next
inline void stepError(ArtilleryCrew* crew, float dt) {
    crew->errorLeft -= dt;
    if (crew->errorLeft < 0.0f) {
        crew->errorTime = crew->errorLeft = randomBetween(kErrorTimeMin, kErrorTimeMax);
        newError(crew);
    }
    crew->error.yaw = ramp(0.0f, crew->errorTo.yaw, crew->errorTime, crew->errorFrom.yaw, crew->errorLeft);
    crew->error.pitch = ramp(0.0f, crew->errorTo.pitch, crew->errorTime, crew->errorFrom.pitch, crew->errorLeft);
}

// ---- where the shell has to come down
inline float towards(float value, float goal, float step) {
    if (sizeOf(value - goal) < step) return goal;
    return value < goal ? value + step : value - step;
}
inline void walkCorrection(ArtilleryCrew* crew, float dt) {
    const float step = kCorrectionSpeed * dt;
    Vec3& is = crew->corrected;
    const Vec3& goal = crew->correction;
    is = {towards(is.x, goal.x, step), towards(is.y, goal.y, step), towards(is.z, goal.z, step)};
}
inline void chooseSpot(ArtilleryCrew* crew, const Actor* target) {
    const Vec3 box{0.6f, 0.6f, 0.6f};
    const ArtillerySkill& skill = artillerySkills()[crew->level];
    crew->untilNextSpot = skill.spotTime;
    crew->spot = pointOnHull(target, &box, noVelocity(), skill.from);
}
// v squared / g = the farthest a shell gets; `reach` as a part of that: above 1 = out of range
inline float partOfRange(float distance, const ShotClass* shell) { return distance * kGravity / (shell->speed * shell->speed); }
inline float flightTime(float distance, const ShotClass* shell) {
    const float part = partOfRange(distance, shell);
    const float elevation = part > 1.0f ? kPi / 4 : arcSine(part) * 0.5f;
    return distance / (shell->speed * cosineOf(elevation) * shell->timeFactor);
}
inline Vec3 pointAhead(ArtilleryCrew* crew, Actor* target, float dt) {
    walkCorrection(crew, dt);
    crew->untilNextSpot -= dt;
    if (crew->untilNextSpot < 0.0f) chooseSpot(crew, target);
    refresh(target);
    const Vec3 aimed = placed(crew->spot, target->world) + crew->corrected;
    const float seconds = flightTime(lengthOf(aimed - positionOf(crew->gun)), crew->gun->ammunition->shot);
    return aimed + flat(velocityOf(target)) * seconds;
}
inline Vec3 orderedPlace(ArtilleryCrew* crew) {                              // told to shoot at a place: no spot, no correction
    const ::weapons::OrderTarget& ordered = ::weapons::crewTargetOf(crew);
    crew->corrected = *noVelocity();
    crew->untilNextSpot = -1.0f;
    return ordered.isPlace ? Vec3{ordered.place.x, ordered.place.y, ordered.place.z} : *noVelocity();
}

// ---- laying and firing
inline bool isOnTarget(const Gun* gun, const Angles& wanted) {
    return sizeOf(turnBetween(gun->now.yaw, wanted.yaw)) <= kOnTarget && sizeOf(turnBetween(gun->now.pitch, wanted.pitch)) <= kOnTarget;
}
inline bool lay(ArtilleryCrew* crew, const Vec3& point, const Actor* target, gun_path::Asker asker) {   // false: the shell does not get there
    Gun* const gun = crew->gun;
    Entity* const unit = crew->unit != nullptr ? static_cast<Entity*>(crew->unit->parent) : nullptr;                 // the crew sits in the gun, the gun on the unit
    if (unit == nullptr || !isKind(unit, kUnit)) return true;
    Angles exact;
    const bool reaches = layingArc(unit, &point, &positionOf(gun), gun->ammunition->shot->speed, &exact.pitch, &exact.yaw, asker);
    gun->shotPlace = point;
    if (!reaches) return false;
    const Angles wanted{wrappedByTurns(exact.yaw + crew->error.yaw), wrappedByTurns(exact.pitch + crew->error.pitch)};
    if (!setTarget(gun, wanted) || crew->mayFireSoon != 0 || !isOnTarget(gun, wanted)) return true;
    if (!mayOpenFire(gun->unit, target, lengthOf(flat(point - positionOf(gun))), gun->ammunition->shot->range)) return true;   // ours [realism] open_fire: laid, but still too far (crew->unit is the gun here)
    crew->fireDelay = randomBetween(0.0f, kFireDelayMost);
    crew->mayFireSoon = 1;
    return true;
}
// ours [realism] open_fire, night_fire: a turret keeps the order to fire until it is loaded, and the crew the leave until the captain frees the guns. When the target changes meanwhile,
// both were given for the old one: at Surigao (USN15) ships that shelled the shipyard sent the next salvo 15 to 23 km into the dark at a ship none of them saw
inline void takeBackLeave(ArtilleryCrew* crew, const Actor* target, const Vec3& point) {
    Gun* const gun = crew->gun;
    if ((crew->mayFireSoon == 0 && gun->salvo == 0) || mayOpenFire(gun->unit, target, lengthOf(flat(point - positionOf(gun))), gun->ammunition->shot->range)) return;
    crew->mayFireSoon = gun->salvo = 0;
}
inline bool isForbidden(const Gun* gun) {                                    // by the captain
    if (gun->unit == nullptr) return false;
    const int32_t kind = gun->ammunition->shot->kind;
    return isLocked(gun, kind == kDepthCharge ? kLockDepthCharges : kind == kTorpedoShot ? kLockTorpedoes : kLockArtillery);
}
inline void __fastcall step(ArtilleryCrew* crew, Edx, float dt) {
    if (Actor* const ordered = orderedTarget(crew); ordered != nullptr && !isWorthKeeping(ordered, crew->unit)) forgetTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr || !hasTarget(crew)) return;
    stepError(crew, dt);
    Actor* const target = targetOf(crew);
    const Vec3 point = target != nullptr ? pointAhead(crew, target, dt) : orderedPlace(crew);
    takeBackLeave(crew, target, point);
    if (partOfRange(lengthOf(flat(point - positionOf(gun))), gun->ammunition->shot) <= 1.0f) {
        const gun_path::Asker asker = askerFor(target);
        const bool isLaid = lay(crew, point, target, asker);
        // ours [scale_fire] high_arc: the spot chosen on a large base lies behind a crest: the place accepts has looked at
        if (!isLaid && target != nullptr && asker == gun_path::Asker::kCrew && gun_path::isOn()) lay(crew, positionOf(target) + Vec3{0, gun_path::kAboveFoot, 0}, target, asker);
    }
    if (crew->mayFireSoon == 0 || isForbidden(gun)) return;
    crew->fireDelay -= dt;
    if (crew->fireDelay >= 0.0f) return;
    launch(gun);
    crew->mayFireSoon = 0;
    if (isShoreTraced(gun, target)) ddshore::count(target, ddshore::kShot);  // ours
}
}  // namespace weapon_cpp::artillery_crew
