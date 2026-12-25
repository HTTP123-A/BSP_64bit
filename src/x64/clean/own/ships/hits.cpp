// hits.cpp - a ship is hit: what the shell does to the hull, to the parts near it, fire and leaks, and what the others are told.
#include "../shared/owners.h"
#include "ship_calls.h"
#include "../shared/exe_fields.h"
#include "own/shared/mission_end.h"
#include "damage_model.h"
#include "class_name.h"
#include "../weapons/under_keel.h"
#include "assault.h"
#include "own/ships/sub_realism.h"
#include "../shared/limits.h"
#include "../fx/hull_decals.h"
#include "own/weapons/gunnery_log.h"
#include <cmath>

namespace ships {
namespace {
constexpr s32 kHullPiece = 13;                                               // ? a part that can break off
constexpr Kind kDepthCharge{44};
constexpr float kBreaksFrom = 100.0f, kRollsFrom = 500.0f;                   // mass of the ship
template <class M> void sendMade(const Unit* unit, const M* message) { send(unit, *reinterpret_cast<const Message*>(message), kToAll); }

void hitPiece(Ship* ship, const Hit* hit, s32 section, float damage) {
    if (damage <= 0.0f || ship->shipClass->mass < kBreaksFrom) return;
    Vec3 push{};
    if (hit->shooter) {
        Vec3 room;
        push = *vcall<const Vec3*, exe::slot::entity::velocityOf>(hit->shooter.get(), &room);         // it goes the way of the shell
    }
    thiscall<void, ::game::exe::fn::ship::hitPiece>(ship->body.get(), section, &push, damage);
}
void showImpact(Ship* ship, const Hit* hit, float damage) {
    constexpr float kMost = 63.0f;                                           // six bits of the message
    if (ship->is(Kind::Submarine)) return;
    const s32 size = static_cast<s32>(std::clamp(damage / 10.0f, 0.0f, kMost));
    if (size <= 0) return;
    Vec3 local;
    thiscall<void*, ::game::exe::fn::ship::showImpact>(&hit->place, &local, thiscall<const void*, ::game::exe::fn::entity::inverseOf>(ship));
    u32 message[16];
    sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::hullImpactEffectConstruct>(message, size, &local));
}
float byDifficulty(const Ship* ship, float damage) {                         // for the side of the player
    const Game* const game = owners::game<Ref<Game>>().get();
    const bool isAlone = game->sessionMode == 0;
    if (isAlone && ship->side != (&game->players[0])[game->localPlayer]->side) return damage;
    constexpr s32 kOfNetworkGames = 2;
    const auto* const list = reinterpret_cast<const Ref<const float>*>(cdecl_<const u8*, ::game::exe::fn::score::settings>() + offsetof(exe_fields::ScoreSettings, damageFactors));   // first, last
    const s32 place = isAlone ? game->difficulty : kOfNetworkGames;
    return place >= 0 && place < list[1].get() - list[0].get() ? list[0].get()[place] * damage : damage;   // the game asks the length, too (82708B)
}
void rollFromTorpedo(Ship* ship, const Hit* hit) {                           // it heels over, away from the side that was hit
    if (!hit->shooter->is(Kind::Torpedo) || ship->shipClass->mass <= kRollsFrom || isGuest()) return;
    const float damage = thiscall<float, ::game::exe::fn::ship::rollFromTorpedo>(hit, 0.0f);
    Vec3 room;
    const Vec3 way = *vcall<const Vec3*, exe::slot::entity::velocityOf>(hit->shooter.get(), &room);
    const float length = std::sqrt(dot(way, way));
    const Vec3 forward = *reinterpret_cast<const Vec3*>(thiscall<const u8*, ::game::exe::fn::object::fieldAt8Accessor>(bodyOf(ship)->physics.get()) + offsetof(exe_fields::PhysicsBody, forward));
    const float cross = forward.z * (way.x / length) - forward.x * (way.z / length);
    const float side = cross < 0.0f ? -1.0f : cross > 0.0f ? 1.0f : 0.0f;
    const float roll = side * settings().torpedoRoll * damage * std::pow(ship->shipClass->mass, 1.0f / settings().torpedoRollPower);
    u32 message[16];
    sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::addHullTorqueConstruct>(message, forward.x * roll, forward.y * roll, forward.z * roll));
}
// ours [damage_model] fire_cap (slice 4, damage_model.h fireToAdd): the seconds of fire this hit may add. The ship's pool (Repair +34h, read by
// 939F70) and what hits of this same moment added (their messages may not have arrived yet)
struct FireNote { float time, base, added; };
std::mutex fireLock;
std::unordered_map<uintptr_t, FireNote> fireNotes;
const ::game::mission_end::Registered kFireEnd("fire cap", nullptr, +[] {
    { std::lock_guard g(fireLock); fireNotes.clear(); }
    auto& book = ::gunnery_log::book();
    std::lock_guard guard(book.lock);
    ::gunnery_log::reset(book);
});
float cappedFire(Ship* ship, float one) {
    const int cap = damage_model::settings().fireCap;
    if (!damage_model::settings().enabled || cap <= 0) return one;
    const float now = gameTime(), burning = thiscall<float, ::game::exe::fn::shared::fn_939F70>(&ship->repair);
    std::lock_guard g(fireLock);
    FireNote& n = fireNotes[reinterpret_cast<uintptr_t>(ship)];
    if (n.time != now) n = {now, burning, 0.0f};
    const float add = static_cast<float>(damage_model::fireToAdd(std::max(burning, n.base + n.added), one, cap));
    n.added += add;
    damage_model::noteFire(static_cast<u32>(reinterpret_cast<uintptr_t>(ship)), now, std::max(burning, n.base + n.added));   // the AI's choice of shell (shell_fire.h)
    static std::atomic<int> logged{0};
    if (add < one && logged.fetch_add(1) < damage_model::settings().logHits)
        x32::glog("damage model: fire cap %d on %.0f t: burning %.0f s, a fire %.0f s -> adds %.0f s", cap, ship->shipClass->mass, std::max(burning, n.base + n.added - add), one, add);
    return add;
}
void burnOrLeak(Ship* ship, Hit* hit, const void* ammunition, float damage, const damage_model::Effects& effects) {
    enum : s32 { kA = 0, kB = 1 };                                           // ? fire and water: B always, A by chance
    const auto tell = [ship](s32 which, float value) {
        u32 message[16];
        sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::setFireOrWaterDamageConstruct>(message, which, value, 1));
    };
    hit->valueB = vcall<float, exe::slot::ammunition::valueB>(ammunition) * static_cast<float>(effects.leak);   // x1 without [damage_model]
    tell(kB, hit->valueB);
    const float chance = damage > 0.0f ? vcall<float, exe::slot::ammunition::failureChance>(ammunition) * static_cast<float>(effects.fire) : 0.0f;
    if (chance <= randomBetween(0.0f, 1.0f)) return;
    hit->valueA = cappedFire(ship, vcall<float, exe::slot::ammunition::valueA>(ammunition));
    if (hit->valueA > 0.0f) tell(kA, hit->valueA);
}
// ours [damage_model] flash (slice 4): a shell burst inside a barbette or a main turret rolls the nearest magazine's own failure (Explosion) too,
// with flash x the damage: the game's chance of that section (factor x amount / threshold) decides, as for a hit in the magazine itself
void flashMagazine(Ship* ship, Hit* hit, float amount) {
    namespace dm = damage_model;
    const BuildingClass* const cls = ship->shipClass.get();
    if (!(amount > 0.0f) || !cls->sections) return;
    const s32 count = static_cast<s32>(cls->sectionsEnd.get() - cls->sections.get());
    const Vec3 local = transformed(hit->place, ship->inverse);              // fresh: judgeShell made it for this hit
    const int i = dm::nearestSection(cls->sections.get(), count, dm::kMagazinePart, local.x, local.z);
    if (i < 0) return;
    const DamageSection& magazine = cls->sections.get()[i];
    const s32 part = hit->part, section = hit->section;
    hit->part = magazine.part, hit->section = magazine.section;
    thiscall<void, ::game::exe::fn::shipSystems::rollComponentFailure>(&ship->repair, hit, amount);
    hit->part = part, hit->section = section;
    static std::atomic<int> logged{0};
    if (logged.fetch_add(1) < dm::settings().logHits)
        x32::glog("damage model: flash from part %d section %d to the magazine section %d (%.0f m along) on %.0f t, amount %.0f", part, section, magazine.section,
                  magazine.place.z, cls->mass, amount);
}
void hitHull(Ship* ship, Hit* hit, const damage_model::Effects& effects) {
    const float armour = hit->place.y < 0.0f ? vcall<float, exe::slot::shipClass::underwaterArmour>(ship->shipClass.get()) : ship->armour;                // under water another one counts
    const float through = thiscall<float, ::game::exe::fn::ship::rollFromTorpedo>(hit, armour);
    if (hit->part == kHullPiece) hitPiece(ship, hit, hit->section, through);
    const float damage = byDifficulty(ship, through);
    ship->sinceHit = 0.0f;
    if (hit->shooter) {
        const void* const ammunition = vcall<const void*, exe::slot::entity::origin>(hit->shooter.get());
        rollFromTorpedo(ship, hit);
        if (ammunition) burnOrLeak(ship, hit, ammunition, damage, effects);
    }
    if (damage > 0.0f) thiscall<void, ::game::exe::fn::shipSystems::rollComponentFailure>(&ship->repair, hit, damage * static_cast<float>(effects.failure));   // something may fail
    if (damage > 0.0f && effects.flash > 0.0) flashMagazine(ship, hit, damage * static_cast<float>(effects.flash));
    if (ship == owners::playerObject<Ref<Unit>>().get())
        if (Unit* const attacker = thiscall<Unit*, ::game::exe::fn::ship::hitHull>(hit)) {
            constexpr u32 kShipScreen = offsetof(exe_fields::View, shipScreen), kHitMarks = offsetof(exe_fields::ShipScreen, hitMarks);
            auto* const screen = reinterpret_cast<const Ref<u8>*>(reinterpret_cast<const u8*>(owners::view<Ref<Hud>>().get()) + kShipScreen)->get();
            thiscall<void, ::game::exe::fn::hitMarks::add>(screen + kHitMarks, &attacker->place());
        }
    if (damage > 0.0f) showImpact(ship, hit, damage);
}
void hitParts(Ship* ship, const Hit* hit) {
    for (s32 i = 0; i < hit->partCount; ++i) {
        const SplashPart& part = hit->parts.get()[i];
        const float damage = thiscall<float, ::game::exe::fn::ship::hitParts>(hit, ship->armour, i);
        if (part.part == kHullPiece) hitPiece(ship, hit, part.section, damage);
        if (damage > 0.0f) showImpact(ship, hit, damage);
    }
}
// ---- ours ([damage_model], damage_model.h): the hull damage of a shell by where and how it hits. The face of the hull from the place
// (and the game's hit-mesh part), the armour of the class from its kind and tonnes, angle of fall and speed from the historical range of
// the distance flown (scale plan), the angle to the side from the shell's way; then (damage - armour) x the factor of the outcome.
namespace dm = damage_model;
dm::ShipType shipTypeOf(Ship* ship) {
    if (ship->is(Kind::Submarine)) return dm::kSubmarine;
    if (ship->is(static_cast<Kind>(13))) return dm::kBattleship;                // isKind numbers as weapons/shell_fire.h
    if (ship->is(static_cast<Kind>(9))) return dm::kCarrier;
    if (ship->is(static_cast<Kind>(10))) return dm::kCruiser;
    return dm::kOtherShip;
}
// the VehicleClass id of the ship's class (class_name.h)
s32 classIdOf(const Ship* ship) {
    return class_name::rowOf(ship->shipClass.get(), ship->shipClass.address, [] { return cdecl_<const void*, ::game::exe::fn::mission::unitClasses>(); });
}
// the unit that fired a shot (the shot's launcher, as the flight of a shell below), nullptr = none
Unit* launcherOf(Unit* shot) {
    const auto* origin = vcall<const u8*, exe::slot::entity::origin>(shot);
    return origin ? const_cast<Unit*>(reinterpret_cast<const Ref<Unit>*>(origin + offsetof(exe_fields::ShotOrigin, shooter))->get()) : nullptr;
}
// [realism] torpedo_underkeel (weapons/under_keel.h): the smart torpedo of a post-war launcher that meets the hull low (it ran at keel depth,
// weapons/bombs.h) bursts under the keel: the bubble bends the hull girder, so its factor replaces the torpedo bulkhead one (a bulkhead does not
// stop it), most in the middle third, and the flooding and the shock (failure roll) grow with it. A submarine is hit head on: no change here.
bool judgeUnderKeel(Ship* ship, Hit* hit, float armour, float localZ, float halfLength, float keelLocalY, dm::Effects* effects) {
    namespace uk = under_keel;
    if (!uk::settings().underKeel || ship->is(Kind::Submarine)) return false;
    Unit* const launcher = launcherOf(hit->shooter.get());
    if (!launcher || !launcher->is(static_cast<Kind>(6))) return false;                    // isKind 6: a ship
    const uk::Warhead w = uk::warheadOf(classIdOf(static_cast<Ship*>(launcher)));
    if (w == uk::kNoWarhead || uk::tuned().warhead[w] <= 0.0) return false;
    const double keelDepth = -(static_cast<double>(ship->place().y) + keelLocalY), hitDepth = -static_cast<double>(hit->place.y);
    if (!uk::isUnderKeel(hitDepth, keelDepth, uk::tuned())) return false;
    const uk::Hull hull = uk::hullOf(false, ship->is(static_cast<Kind>(13)), ship->is(static_cast<Kind>(9)), ship->is(static_cast<Kind>(10)), ship->shipClass->mass);
    const uk::Section section = uk::sectionOf(localZ / halfLength);
    const double factor = uk::factor(hull, section, w, uk::tuned());
    const uk::Effects e = uk::effectsOf(hull, section, w, uk::tuned());
    const float before = hit->hullDamage;
    hit->hullDamage = dm::scaledHullDamage(before, armour, factor);
    *effects = dm::Effects{e.failure, e.leak, 1.0};
    static std::atomic<int> logged{0};
    if (logged.fetch_add(1) < uk::settings().log)
        x32::glog("under keel: %s torpedo under %.0f t (%s) %s, %.1f of %.1f m deep -> x%.2f, hull %.0f -> %.0f (armour %.0f), leak x%.2f, failure x%.2f",
                  uk::kWarheadNames[w], ship->shipClass->mass, uk::kHullNames[hull], uk::kSectionNames[section], hitDepth, keelDepth, factor, before,
                  hit->hullDamage, armour, e.leak, e.failure);
    return true;
}
// slice 3: a torpedo by the torpedo bulkhead of the class and where it hits (amidships = the citadel, the middle 60 %)
dm::Effects judgeTorpedo(Ship* ship, Hit* hit, float armour, float localZ, float halfLength, float keelLocalY) {
    dm::Effects effects{};
    if (judgeUnderKeel(ship, hit, armour, localZ, halfLength, keelLocalY, &effects)) return effects;
    if (!dm::settings().torpedoes) return effects;
    if (dm::settings().classRows) classIdOf(ship);
    const char* name = "rule";
    const dm::Scheme scheme = dm::schemeOf(ship->shipClass.address, shipTypeOf(ship), ship->shipClass->mass, dm::settings().classRows, &name);
    const bool amidships = std::fabs(localZ) <= 0.6f * halfLength;
    double kg = 0.0;                                                         // slice 5: the warhead of its bullet class (the shot record +4);
    if (dm::settings().warhead && !ship->is(Kind::Submarine))                // a submarine's pressure hull breaks under any of them: as the game
        if (const u8* const origin = vcall<const u8*, exe::slot::entity::origin>(hit->shooter.get()))
            kg = dm::warheadKgOf(dm::torpedoBulletOf(reinterpret_cast<const Ref<const u8>*>(origin + 4)->address));
    const double bulkhead = dm::torpedoFactor(scheme.tds, amidships), factor = bulkhead * dm::warheadFactor(kg);
    const float before = hit->hullDamage;
    hit->hullDamage = dm::scaledHullDamage(before, armour, factor);
    static std::atomic<int> logged{0};
    if (logged.fetch_add(1) < dm::settings().logHits)
        x32::glog("damage model: torpedo %.0f kg on %.0f t %s, bulkhead %.0f mm %s x%.2f -> x%.2f, hull %.0f -> %.0f (armour %.0f)", kg, ship->shipClass->mass, name,
                  scheme.tds, amidships ? "amidships" : "ends", bulkhead, factor, before, hit->hullDamage, armour);
    return effects;
}
// slice 4 ([damage_model] mounts): the mount of the gun this hit came through (scene/device_relay_hit.cpp), none for a hit on the hull
dm::Mount mountOf(const Ship* ship) {
    const dm::Relay& relay = dm::relayed();
    if (!dm::settings().mounts || relay.gun == nullptr || relay.ship != static_cast<const void*>(ship)) return dm::kNoMount;
    const Device* const gun = static_cast<const Device*>(static_cast<const Unit*>(relay.gun));
    if (!const_cast<Device*>(gun)->is(Kind::Gun) || !gun->weapon) return dm::kNoMount;
    return dm::mountOfGunKind(gun->weapon->type);
}
dm::Effects judgeShell(Ship* ship, Hit* hit, float armour) {
    if (!dm::settings().enabled || !hit->shooter || hit->section == -1) return {};
    Unit* const shot = hit->shooter.get();
    const bool torpedo = shot->is(Kind::Torpedo);
    if (!shot->is(Kind::Bullet) && !torpedo) return {};
    const void* const shotClass = reinterpret_cast<const Ref<const s32>*>(reinterpret_cast<const u8*>(shot) + offsetof(exe_fields::Shot, bulletClass))->get();   // the bullet class
    dm::Known shell;
    if (!torpedo && (!shotClass || !dm::known(shotClass, &shell))) return {};
    if (!ship->inverseIsFresh) {
        refreshNow(ship);
        ship->inverseIsFresh = 1;
        invert(&ship->inverse, &ship->world);
    }
    const Box& box = ship->shipClass->model->box;
    const Vec3 local = transformed(hit->place, ship->inverse);
    const float halfBeam = 0.5f * (box.high.x - box.low.x), halfLength = 0.5f * (box.high.z - box.low.z);
    if (!(halfBeam > 0.5f) || !(halfLength > 2.0f)) return {};
    if (torpedo) return judgeTorpedo(ship, hit, armour, local.z - 0.5f * (box.low.z + box.high.z), halfLength, box.low.y);
    // the historical range of the distance flown (from the unit that fired, else the shell's way down) and the angle to the side
    Vec3 room;
    const Vec3 way = *vcall<const Vec3*, exe::slot::entity::velocityOf>(shot, &room);
    const Vec3 wayHere = transformed(plus(hit->place, way, 0.01f), ship->inverse);
    const Vec3 localWay = {wayHere.x - local.x, wayHere.y - local.y, wayHere.z - local.z};
    const double across = std::fabs(localWay.x), flat = std::hypot(double{localWay.x}, double{localWay.z});
    const double side = flat > 1e-6 ? std::acos(std::min(1.0, across / flat)) : 0.25 * dm::kPi;
    dm::Flight flight{0.7, flat > 1e-6 ? std::atan2(-double{localWay.y}, flat) : 0.2};
    const auto* origin = vcall<const u8*, exe::slot::entity::origin>(shot);
    if (const Unit* const owner = origin ? reinterpret_cast<const Ref<Unit>*>(origin + offsetof(exe_fields::ShotOrigin, shooter))->get() : nullptr) {
        const Vec3 from = const_cast<Unit*>(owner)->place();
        const double metres = std::hypot(double{hit->place.x} - from.x, double{hit->place.z} - from.z) * dm::settings().historyPerEngineMetre;
        flight = shell.table.at(metres);
    }
    const float x = local.x - 0.5f * (box.low.x + box.high.x), z = local.z - 0.5f * (box.low.z + box.high.z);
    if (dm::settings().classRows) classIdOf(ship);
    const char* name = "rule";
    const dm::Scheme scheme = dm::schemeOf(ship->shipClass.address, shipTypeOf(ship), ship->shipClass->mass, dm::settings().classRows, &name);
    dm::Face face = dm::faceOf(hit->part, x, z, hit->place.y, halfBeam, halfLength, std::max(0.0, flight.fall));
    if (dm::settings().zones) face = dm::zoneOf(face, x, z, hit->place.y, halfBeam, halfLength, scheme);
    dm::Comp comp = dm::compOf(hit->part);
    double plate = dm::plateOf(scheme, face);
    const dm::Mount mount = mountOf(ship);                                   // slice 4: the hit came through a gun of this ship
    if (mount != dm::kNoMount) {
        const dm::MountZone zone = dm::mountZone(mount, scheme, dm::model(), name);   // name: the class's scheme (its historical row) or "rule"
        face = zone.face, plate = zone.plate, comp = dm::kNoComp;           // the gun's own mesh parts are not the hull's
    }
    double u1, u2;
    dm::rollsOf(hit->place.x, hit->place.y, hit->place.z, &u1, &u2);
    const dm::Result r = dm::resolve(shell.shell, plate, face, comp, flight.vRatio, std::max(0.0, flight.fall), side, 2.0 * halfBeam, scheme.deck, u1, u2);
    const float before = hit->hullDamage;
    hit->hullDamage = dm::scaledHullDamage(before, armour, r.factor);
    static std::atomic<int> logged{0};
    if (logged.fetch_add(1) < dm::settings().logHits)
        x32::glog("damage model: %.0f t %s part %d %s/%s mount %s, %s %.0f mm v %.2f fall %.1f side %.0f plate %.0f -> %s x%.2f, hull %.0f -> %.0f (armour %.0f)",
                  ship->shipClass->mass, name, hit->part, dm::kFaceNames[face], dm::kCompNames[comp], dm::kMountNames[mount], dm::kKindNames[shell.shell.kind],
                  shell.shell.calibre, flight.vRatio, flight.fall * 180.0 / dm::kPi, side * 180.0 / dm::kPi, plate, dm::kOutcomeNames[r.outcome], r.factor,
                  before, hit->hullDamage, armour);
    if (!dm::settings().effects) return {};
    dm::Effects e = dm::effectsOf(r.outcome, face, comp);
    if (!dm::settings().flash || (mount != dm::kNoMount && mount != dm::kHeavyMount)) e.flash = 0.0;   // a secondary mount: its own small magazine
    return e;
}
// ours ([assault] losses, assault.h): a gun on the shore hits a landing craft: deadly for this craft (q x the gun's health) or a scratch
void judgeAssault(Ship* ship, Hit* hit, float armour) {
    const assault::Settings& s = assault::settings();
    if (!s.losses || !hit->shooter || hit->section == -1 || !hit->shooter->is(Kind::Bullet)) return;
    if (!assault::isCraft(s, dm::classIdIn(reinterpret_cast<const u8*>(ship->shipClass.get())))) return;
    const auto* origin = vcall<const u8*, exe::slot::entity::origin>(hit->shooter.get());
    Unit* const gun = origin ? reinterpret_cast<const Ref<Unit>*>(origin + offsetof(exe_fields::ShotOrigin, shooter))->get() : nullptr;                    // the unit that fired
    if (!gun || gun->side == ship->side) return;
    if (!gun->is(static_cast<Kind>(assault::kFort)) && !gun->is(static_cast<Kind>(assault::kHeadquarters)) && !gun->is(static_cast<Kind>(assault::kCoastGun))) return;
    const float health = thiscall<float, ::game::exe::fn::entity::health>(gun);
    const bool isDeadly = assault::deadly(s, ship->shipClass.address ^ static_cast<u32>(reinterpret_cast<uintptr_t>(ship)), static_cast<u32>(reinterpret_cast<uintptr_t>(gun)), health);
    const float before = hit->hullDamage;
    hit->hullDamage = assault::craftHullDamage(s, before, armour, isDeadly);
    static std::atomic<int> logged{0};
    if (logged.fetch_add(1) < 60)
        x32::glog("assault: craft class %d hit by shore unit (health %.2f): %s, hull %.0f -> %.0f (armour %.0f)",
                  dm::classIdIn(reinterpret_cast<const u8*>(ship->shipClass.get())), health, isDeadly ? "deadly" : "scratch", before, hit->hullDamage, armour);
}
// ours [realism] sub_shells (sub_realism.h 2.): the ShotClass kind of a shell (a Shell keeps its class at +174h, as damage.cpp isHeavyShell reads
// it); 0 = no shell. Bombs, torpedoes and depth charges are bullets too, but keep their class elsewhere
struct ShellOfShot { union { FIELD(0x174, Ref<const s32>, shellClass); }; };   // the class, its kind at +8h
s32 shellKindOf(const Unit* shot) {
    if (shot == nullptr || !shot->is(Kind::Bullet) || shot->is(Kind::Bomb)) return 0;
    const s32* const shotClass = reinterpret_cast<const ShellOfShot*>(shot)->shellClass.get();
    return shotClass ? shotClass[2] : 0;
}
// metres of the hull top of a boat below the surface; NaN without a class
float hullTopDepthOf(Unit* boat) {
    const BuildingClass* const kind = static_cast<Ship*>(boat)->shipClass.get();
    return kind ? sub_realism::hullTopDepth(boat->place().y, kind->height) : std::nanf("");
}
// ours [damage_fx] hull_decals (fx/hull_decals.h): the mark this hit leaves on the hull, for the renderer. Kind and calibre from the damage model's
// shell data when it has the class (AP / APHE: a hole, SAP / HE: a scorch), else a scorch sized by the hit's damage; torpedo and bomb by their unit
static_assert(offsetof(Ship, repair) == hull_decals::kRepairAt, "hull_decals asks fn_939F70 of the Repair at unit + kRepairAt");
void markHull(Ship* ship, const Hit* hit) {
    if (!hull_decals::settings().enabled || !hit->shooter || ship->is(Kind::Submarine)) return;
    Unit* const shot = hit->shooter.get();
    uint8_t kind = hulldecal::kHE;
    float calibre = 0.0f;
    if (shot->is(Kind::Torpedo)) kind = hulldecal::kTorpedo;
    else if (shot->is(Kind::Bomb)) kind = hulldecal::kBomb;
    else if (shot->is(Kind::Bullet)) {
        const void* const shotClass = reinterpret_cast<const Ref<const s32>*>(reinterpret_cast<const u8*>(shot) + offsetof(exe_fields::Shot, bulletClass))->get();   // as judgeShell (fix23: damage_model keys by class pointer)
        dm::Known shell;
        if (shotClass && dm::known(shotClass, &shell)) {
            calibre = static_cast<float>(shell.shell.calibre);
            if (shell.shell.kind == dm::kAP || shell.shell.kind == dm::kAPHE) kind = hulldecal::kAP;
        }
    } else return;
    Vec3 room;
    const Vec3 way = *vcall<const Vec3*, exe::slot::entity::velocityOf>(shot, &room);
    const Box& box = ship->shipClass->model->box;
    const float place[3] = {hit->place.x, hit->place.y, hit->place.z}, along[3] = {way.x, way.y, way.z};
    hull_decals::onHit(static_cast<u32>(reinterpret_cast<uintptr_t>(ship)), place, along, kind, calibre, hit->hullDamage, hit->valueA > 0.0f, box.high.x - box.low.x);
}
// ours [realism] gunnery_log (weapons/gunnery_log.h): a ship's shell hit a ship of the other side
void logGunnery(const Ship* ship, const Hit* hit) {
    if (!gunnery_log::isOn() || !hit->shooter || !sub_realism::isGunShell(shellKindOf(hit->shooter.get()))) return;
    const auto* origin = vcall<const u8*, exe::slot::entity::origin>(hit->shooter.get());
    Unit* const by = origin ? const_cast<Unit*>(reinterpret_cast<const Ref<Unit>*>(origin + offsetof(exe_fields::ShotOrigin, shooter))->get()) : nullptr;
    if (!by || !by->is(Kind::Ship) || by->side == ship->side) return;
    const auto& cls = gunnery_log::seenAs<gunnery_log::ClassOfShip>(static_cast<Ship*>(by)->shipClass.get());
    const bool cruiser = by->is(static_cast<Kind>(realism::kCruiserKind));
    const gunnery_log::Shooter shooter{by->side, realism::typeOf(by->is(static_cast<Kind>(realism::kDestroyerKind)), cruiser, cruiser && cls.isHeavyCruiser != 0, by->is(static_cast<Kind>(realism::kBattleShipKind))),
                                       0, cls.id};
    const float range = gunnery_log::seenAs<gunnery_log::ClassOfShell>(reinterpret_cast<const ShellOfShot*>(hit->shooter.get())->shellClass.get()).range;
    const float longest = gunnery_log::seenAs<gunnery_log::GunsOfUnit>(by).artilleryRange;
    const Vec3 from = by->place();
    gunnery_log::hit(shooter, gameTime(), std::hypot(hit->place.x - from.x, hit->place.z - from.z), range, realism::mainBattery(range, longest), hit->hullDamage);
}
void takeHit(Ship* ship, Hit* hit) {
    if (hit->shooter && hit->shooter->is(kDepthCharge) && !ship->is(Kind::Submarine)) return;
    if (sub_realism::settings().shells && ship->is(Kind::Submarine) && sub_realism::isGunShell(shellKindOf(hit->shooter.get()))) {   // ours [realism] sub_shells
        const float share = sub_realism::shellDamageShare(hullTopDepthOf(ship), sub_realism::numbers());
        if (!(share > 0.0f)) return;                                         // too deep for a shell: no hit
        hit->hullDamage *= share;                                            // the raw damage: the armour still counts after it
        hit->splashDamage *= share;
    }
    if (sub_realism::settings().flinch && ship->is(Kind::Submarine) && !isGuest()) sub_realism::shake(ship, gameTime());   // ours [realism] sub_flinch
    const float armourHere = hit->place.y < 0.0f ? vcall<float, exe::slot::shipClass::underwaterArmour>(ship->shipClass.get()) : ship->armour;
    const dm::Effects effects = judgeShell(ship, hit, armourHere);
    judgeAssault(ship, hit, armourHere);
    logGunnery(ship, hit);
    if (hit->section != -1) hitHull(ship, hit, effects);
    markHull(ship, hit);                                                      // ours [damage_fx] hull_decals (after hitHull: its fire is known)
    hitParts(ship, hit);
    thiscall<void, ::game::exe::fn::unitInstance::applyHitRecord>(ship, hit);                                     // the health
}

x32::Rep rows[] = {
    {0x826F10, "ship_hits", "takeHit", GAME_MEMBER(takeHit)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships

// ours [realism] sub_flinch (sub_realism.h 3.): the submarines of the world near a burst or splash. Few boats: the list of their kind is short
void sub_realism::shakeNear(float x, float y, float z) {
    using ships::Kind;
    const ships::Game* const game = owners::game<ships::Ref<ships::Game>>().get();
    if (!settings().flinch || game == nullptr || game->world.get() == nullptr || ships::isGuest()) return;
    const float now = ships::gameTime();
    for (const ships::UnitNode* node = ships::world()->lists[static_cast<ships::s32>(Kind::Submarine)].last.get(); node; node = node->previous.get()) {
        ships::Unit* const boat = node->unit.get();
        if (boat == nullptr) continue;
        const ships::Vec3& at = boat->place();
        if (isNear(at.x - x, at.y - y, at.z - z, numbers())) shake(boat, now);
    }
}

// ours [realism] sub_shells (sub_realism.h 2.): the game's sweep as the step 84BF00 makes it (one line, what the shooter's own shots fly through,
// the record set to the shot), then the submarine that the first thing met is or belongs to
namespace ships {
namespace {
struct SweepLines { struct Line { Vec3 from, to; } lines[::game::limits::kFlightLinesPerTest]; s32 count; };   // the game's FlightLines (shared/limits.h)
static_assert(sizeof(SweepLines) == 0xC4);
}  // namespace
}  // namespace ships
void* sub_realism::boatBelow(const float* from, const float* to, const void* shooter, void* shot, void* found) {
    using ships::Kind;
    if (!settings().shells || from == nullptr || to == nullptr || found == nullptr || shot == nullptr || ships::isGuest()) return nullptr;
    ships::thiscall<void, ::game::exe::fn::hit::setShot>(found, shot);
    ships::SweepLines way{};
    way.lines[0] = {{from[0], from[1], from[2]}, {to[0], to[1], to[2]}};
    way.count = 1;
    const void* const notThese = shooter ? ships::vcall<const void*, ::game::exe::slot::entity::notHitBy>(shooter) : nullptr;
    if (!ships::thiscall<bool, ::game::exe::fn::hit::meetsObject>(ships::cdecl_<void*, ::game::exe::fn::hit::space>(), &way, notThese, found)) return nullptr;
    for (ships::Unit* unit = static_cast<const ships::Ref<ships::Unit>*>(found)->get(); unit; unit = unit->parent.get()) {
        if (!unit->is(Kind::Submarine)) continue;
        const float depth = ships::hullTopDepthOf(unit);
        return depth > 0.0f && shellReaches(depth, numbers()) ? unit : nullptr;    // a surfaced boat: the game's splash
    }
    return nullptr;
}
void sub_realism::letGoHit(void* found) { if (found) ships::thiscall<void, ::game::exe::fn::hit::letGo>(found); }
