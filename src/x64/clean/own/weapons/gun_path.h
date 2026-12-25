// gun_path.h - the way a gun's shell takes to a target on land: over the slope in front of it when the low arc strikes it (ours, [scale_fire] high_arc=1).
// The rule: shots/high_arc.h. This is the game's side of it. Everybody who lays a gun asks one function, gravityArc (exe 955630, aiming.h): the player's aim
// (95A060, 95A4B0), the state of his sight (547480) and the crews of the computer (artillery_crew.h accepts and lay). It asks here.
//   sea      a place without ground under it (also the player's aim on the sea) is not ours, nor is the lead point of a ship or a plane, wherever it lies
//            (Asker, hud_aim::isLead): gravityArc works as before, to the bit
//   kept     a way is kept for kKeptSeconds while gun and target stay about where they were; the elevation itself is worked out every time
//   shot     shell_fire.h shotFor: the shell takes the way that is kept for the place the gun was laid on (Gun::shotPlace); none kept = as before
#pragma once
#include <array>
#include <atomic>
#include <functional>
#include <mutex>
#include "own/shared/mission_end.h"
#include "game_calls.h"
#include "scale_fire.h"
#include "world_ground.h"
#include "shots/high_arc.h"
#include "own/menu/hud_aim.h"

namespace x32 { void glog(const char* format, ...); }

namespace weapon_cpp::gun_path {
namespace ha = ::weapons::high_arc;
namespace ff = ::weapons::flat_fire;
using ha::Way;

inline bool isOn() { return ::scale_fire::settings().flat && ::scale_fire::settings().highArc; }
inline bool isFlatShell(const ShotClass* cls) {
    return cls != nullptr && cls->kind >= kShellFirst && cls->kind <= kShellLast && ff::isFlat(cls->speed, cls->timeFactor, cls->range);
}

// ---- a target on land: there is ground, and the place is not in the air above it (a plane over an island)
constexpr float kLeastGround = 0.5f, kTallest = 60.0f, kDeepest = 10.0f;     // metres: over the sea; a building on the ground; one set too deep into it
constexpr float kAboveFoot = 5.0f;                                           // metres: a building is hit above its foot (as the line of fire, sight.cpp kAbove)
inline bool isOnLand(const Vec3& place) {
    double ground = 0.0;
    return place.y > kLeastGround && gun::worldGround(place.x, place.z, ground) && ground > kLeastGround &&
           place.y < static_cast<float>(ground) + kTallest && place.y > static_cast<float>(ground) - kDeepest;
}
inline bool isAfloatOrFlying(const Entity* target) { return isKind(target, kShip) || isKind(target, kPlane) || isKind(target, kSquadron); }
// a gun of the medium and heavy class loads its charge apart from the shell
inline ha::Ballistics ballisticsOf(const Gun* gun) {
    const ShotClass* const shot = gun->ammunition->shot;
    const bool apart = gun->cls->kind == kMediumArtillery || gun->cls->kind == kHeavyArtillery;
    return {shot->speed, shot->range, ::scale_fire::settings().reducedCharge && apart};
}

// ---- what is in the way
// A ship of one's own side: the way is asked in pieces, straight lines between places of the arc, as long as it runs below the masts
constexpr double kMastHeight = 60.0;                                         // metres
constexpr double kPieces[] = {0.0, 0.08, 0.2, 0.4, 0.7, 1.0};                // shares of the way
inline bool isFreeOfFriends(const Gun* gun, const Vec3& from, const Vec3& to, const ha::Arc& arc, double way) {
    constexpr int32_t kUnits = 5;                                            // isKind: units
    Entity* const shooter = gun->unit;
    if (shooter == nullptr) return true;
    const auto at = [&](double share) {
        return Vec3{static_cast<float>(from.x + (to.x - from.x) * share), static_cast<float>(from.y + ha::heightAt(arc, way * share)), static_cast<float>(from.z + (to.z - from.z) * share)};
    };
    for (size_t i = 0; i + 1 < std::size(kPieces); ++i) {
        const Vec3 a = at(kPieces[i]), b = at(kPieces[i + 1]);
        if (a.y > kMastHeight && b.y > kMastHeight) continue;
        HitRecord hit{};
        const bool met = thiscall<bool, exe::fn::hit::nearestUnitOnLine>(cdecl_<void*, exe::fn::hit::space>(), &a, &b, notHitBy(shooter), static_cast<const void*>(nullptr), &hit, kUnits);
        const Entity* const other = hit.hit;
        const bool isOwn = met && other != nullptr && other->side == shooter->side;
        weapon_cpp::letGo(&hit);
        if (isOwn) return false;
    }
    return true;
}
inline Angles unitAngles(Entity* unit, float bearing, float pitch) {         // as gravityArc: in the axes of the unit, yaw the other way round
    const Angles a = anglesOf(turned(directionOf({bearing, pitch}), inverseOf(unit).axes()));
    return {wrapped(-a.yaw), wrapped(a.pitch)};
}

// ---- the ways that are kept
constexpr float kKeptSeconds = 0.5f, kUpSeconds = 3.0f;                      // a way; how long a gun that was up counts as up
constexpr float kSamePlace = 5.0f, kSameGun = 25.0f, kSameTarget = 60.0f;    // metres
struct Kept { const Gun* gun; Vec3 from, to; float time, asked; Way way; double speed; };   // time: worked out; asked: last
class Memory {
    static constexpr size_t kGuns = 1024, kEach = 6;                         // no allocation: the one not asked for longest goes
    std::array<Kept, kGuns * kEach> rows{};
    std::mutex lock;
    static bool isNear(const Vec3& a, const Vec3& b, float metres) { return length2(a - b) < metres * metres; }
    Kept* bucketOf(const Gun* gun) { return &rows[(std::hash<const Gun*>{}(gun) * 0x9E3779B97F4A7C15ull >> 54) * kEach]; }   // 10 bits: kGuns
public:
    void clear() { std::lock_guard g(lock); rows.fill(Kept{}); }
    bool find(const Gun* gun, const Vec3& from, const Vec3& to, float now, Kept* out, bool* wasUp) {
        std::lock_guard g(lock);
        Kept* const b = bucketOf(gun);
        *wasUp = false;
        for (size_t i = 0; i < kEach; ++i) {
            const float age = now - b[i].time;
            if (b[i].gun != gun || !(age >= 0.0f && age < kUpSeconds)) continue;                // another mission starts its clock again
            if (age < kKeptSeconds && isNear(b[i].from, from, kSameGun) && isNear(b[i].to, to, kSamePlace)) { b[i].asked = now; *out = b[i]; return true; }
            if ((b[i].way == Way::kHigh || b[i].way == Way::kReduced) && isNear(b[i].to, to, kSameTarget)) *wasUp = true;
        }
        return false;
    }
    bool laidOn(const Gun* gun, const Vec3& place, float now, Kept* out) {   // the way the gun was laid by, for its shot
        std::lock_guard g(lock);
        const Kept* const b = bucketOf(gun);
        bool found = false;
        for (size_t i = 0; i < kEach; ++i)
            if (const float age = now - b[i].time; b[i].gun == gun && age >= 0.0f && age < kUpSeconds && isNear(b[i].to, place, kSamePlace) && (!found || b[i].time > out->time)) {
                *out = b[i];
                found = true;
            }
        return found;
    }
    void keep(const Kept& k) {
        std::lock_guard g(lock);
        Kept* const b = bucketOf(k.gun);
        Kept* place = b;
        for (size_t i = 0; i < kEach; ++i) {
            if (b[i].gun == k.gun && isNear(b[i].to, k.to, kSamePlace)) { place = &b[i]; break; }
            if (b[i].gun == nullptr || b[i].time > k.time) { place = &b[i]; continue; }               // free, or of an earlier mission
            if (place->gun != nullptr && place->time <= k.time && b[i].asked < place->asked) place = &b[i];
        }
        *place = k;
    }
};
inline Memory& memory() { static Memory m; return m; }
inline const ::game::mission_end::Registered kMissionEnd("gun paths", nullptr, +[] { memory().clear(); });

// for the judge of a flight: the first lines of each way
inline void tell(const Gun* gun, const ha::Choice& c, double way, float up) {
    constexpr int kLines = 25;
    static constexpr const char* kNames[] = {"low", "thrown", "reduced", "none"};
    static std::atomic<int> told[std::size(kNames)];
    const auto i = static_cast<size_t>(c.way);
    if (told[i].fetch_add(1, std::memory_order_relaxed) < kLines)
        x32::glog("high arc: %s, V0 %.0f range %.0f, target %.0f m away %.0f m up: %.1f deg %.1f s", kNames[i], gun->ammunition->shot->speed, gun->ammunition->shot->range, way, up,
                  c.pitch / kDegree, c.seconds);
}
// The way of this gun to a place on land; kNone: no way is free
inline ha::Choice wayTo(Gun* gun, Entity* unit, const Vec3& from, const Vec3& to) {
    const ha::Ballistics b = ballisticsOf(gun);
    const Vec3 gap = to - from;
    const float now = gameTime();
    const double way = std::sqrt(static_cast<double>(gap.x) * gap.x + static_cast<double>(gap.z) * gap.z);
    Kept kept{};
    bool wasUp = false;
    if (memory().find(gun, from, to, now, &kept, &wasUp)) {
        ha::Arc arc;
        if (kept.way == Way::kNone) return {};
        if (ha::arcTo(way, gap.y, kept.speed, kept.way == Way::kHigh, &arc)) return {kept.way, arc.speed, std::atan(arc.slope), ha::secondsOver(arc, way)};
    }
    const float bearing = arcTangent(gap.x, gap.z);
    const ha::Choice c = ha::choose(b, {from.x, from.y, from.z}, {to.x, to.y, to.z}, wasUp,
        [](double x, double z, double& h) { return gun::worldGround(x, z, h); },
        [&](double pitch) { return canReach(gun, unitAngles(unit, bearing, static_cast<float>(pitch))); },
        [&](const ha::Arc& arc, double metres) { return isFreeOfFriends(gun, from, to, arc, metres); });
    memory().keep({gun, from, to, now, now, c.way, c.speed});
    tell(gun, c, way, gap.y);
    return c;
}

// ---- for gravityArc. The callers that give a unit give the place in the gun itself (&positionOf(gun)): five in the exe, two in artillery_crew.h
enum class Asker { kSight, kCrew, kCrewAtShip };                              // the player's aim and sight (the exe's callers); a crew of the computer
inline Gun* gunAt(const Vec3* place) { return reinterpret_cast<Gun*>(reinterpret_cast<uintptr_t>(place) - offsetof(Entity, world) - offsetof(Matrix, place)); }
inline bool isPlayersGun(const Gun* gun, const Entity* unit) {
    return unit == static_cast<const Entity*>(owners::playerObject<Ptr32<Actor>>()) && !isComputerPlayer(gun->controllingPlayer);
}
// true: the target is on land and *out is the way; false: not ours, the low arc as before
inline bool decides(Entity* unit, const Vec3* target, const Vec3* gunPlace, Asker asker, ha::Choice* out) {
    if (!isOn() || unit == nullptr || asker == Asker::kCrewAtShip) return false;
    if (asker == Asker::kSight && hud_aim::isLead(target->x, target->y, target->z)) return false;
    Gun* const gun = gunAt(gunPlace);
    if (!isFlatShell(gun->ammunition->shot) || !isOnLand(*target)) return false;
    *out = wayTo(gun, unit, *gunPlace, *target);
    if (asker == Asker::kSight && isPlayersGun(gun, unit)) hud_aim::publishWay(unit, static_cast<hud_aim::ShellWay>(out->way), static_cast<float>(out->seconds), gameTime());
    return true;
}

// ---- for the shot. False: not laid on a place on land; the line of the barrel as before
struct Launch { float pitch, speed; };                                       // speed 0 = the shell's own
inline bool launchOver(Gun* gun, float barrel, const ShotClass* normal, const ShotClass* fired, Launch* out) {
    Kept laid{};
    if (!isOn() || !isFlatShell(normal) || !memory().laidOn(gun, gun->shotPlace, gameTime(), &laid)) return false;
    const Vec3 gap = gun->shotPlace - positionOf(gun);
    const float way = lengthOf(flat(gap));
    const ha::Choice c = ha::alongBarrel(ballisticsOf(gun), laid.way, laid.speed, way, gap.y, barrel);
    if (c.way == Way::kNone) return false;
    if (c.way != Way::kLow) { *out = {barrel, static_cast<float>(c.speed)}; return true; }
    *out = {ha::pitchOverSight(barrel, arcTangent(gap.y, way), normal->speed, fired->speed, fired->range), 0.0f};
    return true;
}
}  // namespace weapon_cpp::gun_path
