// shell_fire.h - which class a gun fires and along which line (ours, [scale_fire]; gun_fire.h createShot). The kinds: shell_kinds.h,
// the flight: shots/flat_fire.h. Without the switches every gun fires its device's bullet along the line it was given, as the game.
#pragma once
#include "game_calls.h"
#include "realism.h"
#include "scale_fire.h"
#include "shell_kinds.h"
#include "../shared/exe_fields.h"
#include "shots/flat_fire.h"
#include "gun_path.h"
#include "own/ships/sub_realism.h"
#include "missile_kind.h"
#include "own/ships/damage_model.h"
#include "own/ships/class_name.h"
namespace x32 { void glog(const char* format, ...); }

namespace weapon_cpp::shell_fire {
namespace ff = weapons::flat_fire;
using gun_path::isFlatShell;
// the same line, raised or lowered to `pitch` above the horizon (the length and the side stay)
inline Vec3 pitchedTo(const Vec3& line, float pitch) {
    const float length = lengthOf(line), side = lengthOf(flat(line));
    if (length <= 0.0f || side <= 0.0f) return line;
    const Vec3 way = flat(line) * (1.0f / side);
    return (way * cosineOf(pitch) + Vec3{0, 1, 0} * sineOf(pitch)) * length;
}
inline float pitchOf(const Vec3& line) { return arcTangent(line.y, lengthOf(flat(line))); }

// what the gun shoots at (its own target, else its shell crew's), as the AI sees it
constexpr int32_t kCarrierKind = 9, kCruiserKind = 10, kBattleshipKind = 13;           // isKind numbers (ai/units.h ClassId)
inline shell_kinds::Target targetKindOf(Actor* target) {
    using shell_kinds::Target;
    if (target == nullptr) return Target::None;
    if (isKind(target, kPlane) || isKind(target, kSquadron)) return Target::Plane;
    if (!isKind(target, kShip)) return Target::Land;
    if (isKind(target, kBattleshipKind) || isKind(target, kCarrierKind)) return Target::Heavy;
    return isKind(target, kCruiserKind) ? Target::Cruiser : Target::Light;
}
inline Actor* shellTargetOf(Gun* gun) {
    if (gun->target.object != nullptr) return gun->target.object;
    return gun->shellCrew != nullptr ? targetOf(gun->shellCrew) : nullptr;
}
// ours [damage_model] ai_expected (slices 4 and 6, damage_model.h): against a ship the AI fires the kind that takes most hull points from her: the damage of
// each shell less her armour x the factor of the faces it meets at this distance and angle, its water, and its fire while she is not already burning
// all over. The historical choice stays unless another is worth 15 % more (battleships and carriers: 50 %, the doctrine of AP against armour); planes and
// land: as aiChoice. The same rule for both sides. Cost: at a shot of a gun with several kinds, a look-up per kind; no gun of ours asks every frame.
inline double angleOffSide(Entity* target, Entity* from) {                              // radians, 0 = the shell comes square on her side, pi/2 = on bow or stern
    const Vec3 way = flat(positionOf(target) - positionOf(from)), bow = flat(target->world.forward);
    const float size = lengthOf(way) * lengthOf(bow);
    return size > 0.0f ? std::asin(std::min(1.0, std::fabs(static_cast<double>(dot(way, bow)) / size))) : 0.0;
}
inline shell_kinds::Kind byWorth(const shell_kinds::Family& family, shell_kinds::Kind historical, Actor* target, float distance, Gun* gun) {
    namespace dm = damage_model;
    if (!dm::settings().enabled || !dm::settings().aiExpected || target == nullptr || !isKind(target, kShip) || historical <= shell_kinds::kDefault) return historical;
    const auto* const cls = reinterpret_cast<const uint8_t*>(static_cast<const UnitClass*>(static_cast<Unit*>(target)->cls));
    if (cls == nullptr) return historical;
    const uint32_t address = static_cast<Unit*>(target)->cls.address;
    if (dm::settings().classRows) ships::class_name::rowOf(cls, address, [] { return cdecl_<const void*, exe::fn::mission::unitClasses>(); });   // her own armour before the first hit
    const auto number = [cls](size_t offset) { return *reinterpret_cast<const float*>(cls + offset); };
    const float length = number(offsetof(exe_fields::VehicleClass, length)), width = number(offsetof(exe_fields::VehicleClass, width)),
                mass = number(offsetof(exe_fields::VehicleClass, mass)), armour = number(offsetof(exe_fields::VehicleClass, armour));
    const dm::ShipType type = isKind(target, kSubmarine) ? dm::kSubmarine : isKind(target, kBattleshipKind) ? dm::kBattleship : isKind(target, kCarrierKind) ? dm::kCarrier
                              : isKind(target, kCruiserKind) ? dm::kCruiser : dm::kOtherShip;
    const auto* const rules = reinterpret_cast<const uint8_t*>(settings());
    const dm::Rates rates{*reinterpret_cast<const float*>(rules + offsetof(exe_fields::SettingsOfLua, waterTickDamage)),
                          *reinterpret_cast<const float*>(rules + offsetof(exe_fields::SettingsOfLua, fireTickDamage))};
    const double burning = dm::burningOf(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(target)), gameTime());
    const int bin = dm::angleBin(angleOffSide(target, gun));
    double worth[5] = {};
    for (int k = shell_kinds::kAP; k < shell_kinds::kKinds; ++k) {
        if (!family.has(static_cast<shell_kinds::Kind>(k))) continue;
        dm::Expected hits;
        if (!dm::hitsAgainst(family.classes[k], address, type, mass, width, length, distance, &hits)) {
            if (k == historical) return historical;                                       // nothing to compare with
            continue;
        }
        const auto* const shell = static_cast<const uint8_t*>(family.classes[k]);
        const auto of = [shell](size_t offset) { return static_cast<double>(*reinterpret_cast<const float*>(shell + offset)); };
        const dm::Punch punch{of(offsetof(exe_fields::BulletClass, damageMin)), of(offsetof(exe_fields::BulletClass, damageMax)), of(offsetof(exe_fields::BulletClass, waterSeconds)),
                              of(offsetof(exe_fields::BulletClass, fireSeconds)), of(offsetof(exe_fields::BulletClass, fireChance))};
        worth[k] = dm::hullPoints(hits.by[bin], punch, armour, burning, rates, dm::settings().fireCap);
    }
    const bool heavy = type == dm::kBattleship || type == dm::kCarrier;
    const auto best = static_cast<shell_kinds::Kind>(dm::bestKind(worth, historical, heavy ? dm::model().aiMarginHeavy : dm::model().aiMargin));
    static std::atomic<int> logged{0};
    if (best != historical && logged.fetch_add(1) < dm::settings().logHits)
        x32::glog("damage model: AI fires %s not %s at %.0f t, %.0f m, %s, burning %.0f s: %.0f vs %.0f hull points a hit", shell_kinds::nameOf(best), shell_kinds::nameOf(historical),
                  mass, distance * dm::settings().historyPerEngineMetre, bin == 0 ? "broadside" : bin == 1 ? "slanting" : "end on", burning, worth[best], worth[historical]);
    return best;
}
inline bool isPlayersUnit(const Unit* unit) { return unit != nullptr && static_cast<const Actor*>(unit) == static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>()); }

// The class of this shot; `line` is raised or lowered for the class fired (its V0) and held within its range. launchSpeed: 0 = the speed of its class
inline ShotClass* shotFor(Gun* gun, Vec3& line, float& launchSpeed) {
    launchSpeed = 0.0f;
    ShotClass* const normal = gun->ammunition->shot;
    if (normal != nullptr && normal->kind == kTorpedoShot) {                 // ours [realism] torpedo_settings: the setting its AI crew chose (torpedo_crew.h)
        const void* const slow = realism::longOf(normal);
        return slow != nullptr && realism::firesLong(gun) ? static_cast<ShotClass*>(const_cast<void*>(slow)) : normal;
    }
    const ::scale_fire::Settings& s = ::scale_fire::settings();
    if (normal == nullptr || (!s.flat && !s.shells)) return normal;
    ShotClass* fired = normal;
    shell_kinds::Family family;
    if (s.shells && normal->kind >= kShellFirst && normal->kind <= kShellLast && shell_kinds::familyOf(normal, &family)) {
        const void* const gunAt = gun;
        const shell_kinds::Kind loaded = shell_kinds::loadedIn(gunAt, normal, family.normal);
        Unit* const unit = gun->unit;
        shell_kinds::Kind next = isPlayersUnit(unit) ? shell_kinds::chosenFor(unit) : shell_kinds::kDefault;
        if (next == shell_kinds::kDefault) {                              // the AI: by the target; the round in the barrel goes as it is
            Actor* const target = shellTargetOf(gun);
            const float distance = target != nullptr ? lengthOf(positionOf(target) - positionOf(gun)) : 0.0f;
            next = byWorth(family, shell_kinds::aiChoice(family, targetKindOf(target), distance, normal->range), target, distance, gun);
        }
        if (family.has(next) && next != loaded) shell_kinds::load(gunAt, normal, next);
        fired = static_cast<ShotClass*>(const_cast<void*>(family.classOf(loaded)));
    }
    if (s.flat && isFlatShell(fired)) {
        const float aimed = pitchOf(line);
        if (gun_path::Launch over; gun_path::launchOver(gun, aimed, normal, fired, &over)) {      // ours [scale_fire] high_arc: at a place on land
            if (over.pitch != aimed) line = pitchedTo(line, over.pitch);
            launchSpeed = over.speed;
            return fired;
        }
        float pitch = aimed;
        if (fired != normal && isFlatShell(normal)) pitch = ff::repitched(pitch, normal->speed, fired->speed);   // the range table of this shell
        pitch = ff::clampedPitch(pitch, fired->speed, fired->range);
        if (pitch != aimed) line = pitchedTo(line, pitch);                // untouched when nothing is to change
    }
    return fired;
}

// ---- ours [realism] sub_flinch (ships/sub_realism.h 3.): a shaken boat's torpedo leaves off course
// The extra angle (radians) of a torpedo this unit fires now; 0 = none, and then no number of the game's stream is drawn
inline float flinchError(Unit* unit) {
    if (!sub_realism::settings().flinch || unit == nullptr || !isKind(unit, kSubmarine) || !sub_realism::isShaken(unit, gameTime())) return 0.0f;
    const auto* const cls = reinterpret_cast<const uint8_t*>(static_cast<const UnitClass*>(unit->cls));
    const int32_t classId = cls != nullptr ? *reinterpret_cast<const int32_t*>(cls + weapons::missile::kVehicleIdAt) : 0;             // Class.ID (VehicleClass +70h, motion.cpp classIdOf)
    const bool scope = sub_realism::atPeriscopeDepth(positionOf(unit).y, static_cast<const Submarine*>(unit)->periscopeDepth);
    if (!scope || sub_realism::firesBySonar(classId)) return 0.0f;
    const sub_realism::Numbers& n = sub_realism::numbers();
    const float most = sub_realism::spread(n.flinchDegrees, lengthOf(flat(velocityOf(unit))), scope, n);
    const float off = randomBetween(-most, most);
    sub_realism::tell(sub_realism::kEvFlinchShot, gameTime(), "boat %08X: torpedo off by %.1f deg (most %.1f)", sub_realism::addressBits(unit), off, most);
    return off * kDegree;
}
// the computer's crew aims this tube (torpedo_crew.h step: computerAims); its error is added there
inline bool crewAimsTube(const Gun* gun) {
    const Crew* const crew = gun->torpedoCrew;
    return crew != nullptr && crew->unit != nullptr && isComputerPlayer(crew->unit->controllingPlayer);
}
// a torpedo of the player's tubes: its heading is the course of its order (racks/launch.cpp makeTorpedo); none = it runs straight on
inline void spoilCourse(Gun* gun, Shot* shot) {
    constexpr float kNoHeading = 10000.0f;                                   // bombs.h
    if (!sub_realism::settings().flinch || shot->cls == nullptr || shot->cls->kind != kTorpedoShot || shot->body == nullptr || crewAimsTube(gun)) return;
    Torpedo* const torpedo = static_cast<Torpedo*>(static_cast<Entity*>(shot->body));
    if (torpedo->heading != kNoHeading) torpedo->heading += flinchError(gun->unit);
}
}  // namespace weapon_cpp::shell_fire
