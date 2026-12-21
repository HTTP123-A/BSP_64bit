// damage.cpp - what a hit costs, and the health of everything that has health.
#include "../shared/owners.h"
#include "own/ships/role_state.h"   // the last hit lives in the owner of the role owner layer
#include "ship_calls.h"
#include "repair_orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
// ---- a hit: damage minus armour, times the factor of the shooter
struct Force { float damage, factor; };
Force forceOf(const Hit* hit, float damage) {
    const Unit* const shooter = hit->shooter.get();
    if (!shooter) return {damage, 1.0f};
    const float factor = vcall<float, exe::slot::entity::crewAccuracy>(shooter);                        // ? accuracy of the crew
    const auto* origin = vcall<const u8*, exe::slot::entity::origin>(shooter);
    const auto* owner = origin ? reinterpret_cast<const Ref<void>*>(origin + 0xAC)->get() : nullptr;         // the unit that fired
    return {owner ? damage * modifier(kDamageModifier, owner) : damage, factor};
}
float hullDamage(const Hit* hit, float armour) {
    const Force force = forceOf(hit, hit->hullDamage);
    return (force.damage - armour) * force.factor;
}
float partDamage(const Hit* hit, float armour, s32 part) {
    const Force force = forceOf(hit, hit->splashDamage);
    float share = 1.0f - hit->parts.get()[part].distance / hit->radius;
    if (hit->isFullDamage && share > 0.0f) share = 1.0f;
    return std::max(0.0f, share * force.damage - armour) * force.factor;
}
float worstPart(const Hit* hit, s32* worst, float armour) {                  // worst = -1: the hit does nothing
    *worst = -1;
    float most = 0.0f;
    for (s32 i = 0; i < static_cast<s32>(hit->partCount); ++i)
        if (const float one = partDamage(hit, armour, i); one > most) { most = one; *worst = i; }
    return most;
}
float mostPartDamage(const Hit* hit, float armour) { s32 worst; return worstPart(hit, &worst, armour); }

struct HitSource { s32 kind; Ref<Unit> shot; };                              // kind 1: shot is known
bool isHeavyShell(const void*, const HitSource* source) {
    if (source->kind != 1 || !source->shot->is(Kind::Bullet)) return false;
    const auto* const shotClass = reinterpret_cast<const Ref<const s32>*>(reinterpret_cast<const u8*>(source->shot.get()) + 0x174)->get();
    const s32 type = shotClass[2];
    return (type >= 4 && type <= 7) || type == 9 || type == 10;
}

// ---- health
struct HealthMessage : Message {
    s32 value;                                                               // 0 .. 255
    explicit HealthMessage(s32 v) : Message(210, ::game::exe::vtable::HealthMessage), value(v) {}
};
HealthMessage* constructHealthMessage(HealthMessage* message, s32 value) { return new (message) HealthMessage(value); }
void setHealth(Living* unit, float value) {
    if (unit->health == value) return;
    unit->health = value < 0.0f ? 0.0f : std::min(value, unit->fullHealth);
    if (unit->health > unit->fullHealth - 1.0f) units::roleOf(unit).lastHit.credit = -1;   // whole again: no attacker since
    if (isGuest()) return;
    healthChanged(unit);
    if (!isHost()) return;
    const s32 sent = std::clamp(static_cast<s32>(health(unit) * 256.0f), 0, 255);
    if (unit->healthSent == sent) return;
    unit->healthSent = sent;
    send(unit, HealthMessage(sent), MessageWay{4});
}
void setHealthOf255(Living* unit, u32 value) { thiscall<void, ::game::exe::fn::fort::setMasterHealth>(unit, static_cast<float>(value) / 255.0f * unit->fullHealth); }
void heal(Living* unit) { thiscall<void, ::game::exe::fn::fort::setMasterHealth>(unit, unit->fullHealth); }
// below 0: a repair. A share of the health can be protected by the mission
void applyDamage(Living* unit, float amount) {
    if (isGuest() || unit->isRemoved) return;
    const float before = unit->health;
    if (amount > 0.0f) {
        if (before <= 0.0f) return;
        if (unit->invincible > 0.0f) {
            const float safe = unit->invincible * unit->fullHealth;
            if (before <= safe) return;
            amount = std::min(amount, before - safe);
        }
    }
    thiscall<void, ::game::exe::fn::fort::setMasterHealth>(unit, before - amount);
    if (before != unit->health) reportHealth(unit, unit->health < before ? "damage" : "repair", before / unit->fullHealth, unit->health / unit->fullHealth);
}
void repairBy(Living* unit, float amount) { thiscall<void, ::game::exe::fn::ship::applyDamage>(unit, -amount); }
void resetCondition(Ship* ship) {
    heal(ship);
    ship->enginePower = ship->steeringPower = 1.0f;
    ship->engineIsJammed = ship->steeringIsJammed = 0;
}
void releaseModels(Living* unit) {                                           // it leaves the screen for good
    if (viewedUnit(unit)) {                                                 // 8797B5: the game asks twice, the second answer against the unit under control
        const Unit* const controlled = owners::controlledUnit<Ref<Unit>>().get();
        if (viewedUnit(unit) == controlled) endControl();
    }
    releaseModel(unit);
    deleteObject<4>(reinterpret_cast<Ref<void>&>(unit->wholeBody));
}

// ---- points on the hull
// a point outside the hull is moved towards the middle until it lies in the box of the model
Vec3* clampToHull(Ship* ship, Vec3* out, const Vec3* point) {
    if (!ship->inverseIsFresh) {
        refreshNow(ship);
        ship->inverseIsFresh = 1;
        invert(&ship->inverse, &ship->world);
    }
    const Vec3 local = transformed(*point, ship->inverse);
    const Box& box = ship->shipClass->model->box;
    const Vec3 half = {std::max(-box.low.x, box.high.x), box.high.y, std::max(-box.low.z, box.high.z)};
    float share = 1.0f;
    for (const auto& [size, at] : {std::pair{half.x, local.x}, {half.y, local.y}, {half.z, local.z}})
        if (std::fabs(at) > size) share = std::min(share, size / std::fabs(at));
    *out = transformed({local.x * share, local.y * share, local.z * share}, ship->matrix());
    return out;
}
// where a gunner aims: now and then at something that can fail (the chances say how likely each is), else somewhere on the hull, less at its ends
Vec3* pickAim(const Ship* ship, Vec3* out, const Vec3* spread, const Vec3* middle, float chance, float rudder, float magazine, float engine) {
    const Repair& r = ship->repair;
    if (chance > 0.0f && chance > randomBetween(0.0f, 1.0f)) {
        const auto& crew = vehicleRepair(ship);
        const auto weight = [&](float value, const RepairOrders::Spot& spot, HullPart part) { return value > 0.0f && spot.known && !thiscall<bool, ::game::exe::fn::ship::pickAim>(&r, part) ? value : 0.0f; };
        const float untilRudder = weight(rudder, crew.rudder, kRudder);
        const float untilMagazine = untilRudder + weight(magazine, crew.magazine, kMagazine);
        const float all = untilMagazine + weight(engine, crew.engine, kEngine);
        if (all > 0.0001f) {
            const float choice = randomBetween(0.0f, all - 0.0001f);
            const auto& spot = (untilRudder > choice ? crew.rudder : untilMagazine > choice ? crew.magazine : crew.engine);
            *out = {spot.x, spot.y, spot.z};
            return out;
        }
    }
    const BuildingClass& kind = *ship->shipClass.get();
    const float x = randomBetween(-spread->x, spread->x), y = randomBetween(0.0f, spread->y), z = randomBetween(-spread->z, spread->z);
    const float narrow = std::clamp(1.0f - (std::fabs(z) - 0.6f) / 0.4f * 0.9f, 0.1f, 1.0f);
    *out = {narrow * 0.5f * kind.width * x + middle->x, 0.25f * kind.height * y + middle->y, 0.5f * kind.length * z + middle->z};
    return out;
}

x32::Rep rows[] = {
    {0x470510, "ship_damage", "hullDamage", GAME_MEMBER(hullDamage)},
    {0x4705C0, "ship_damage", "partDamage", GAME_MEMBER(partDamage)},
    {0x4706D0, "ship_damage", "worstPart", GAME_MEMBER(worstPart)},
    {0x470740, "ship_damage", "mostPartDamage", GAME_MEMBER(mostPartDamage)},
    {0x8129E0, "ship_damage", "isHeavyShell", GAME_MEMBER(isHeavyShell)},
    {0x876D30, "ship_damage", "constructHealthMessage", GAME_MEMBER(constructHealthMessage)},
    {0x877B90, "ship_damage", "setHealth", GAME_MEMBER(setHealth)},
    {0x877CD0, "ship_damage", "setHealthOf255", GAME_MEMBER(setHealthOf255)},
    {0x878340, "ship_damage", "heal", GAME_MEMBER(heal)},
    {0x879070, "ship_damage", "applyDamage", GAME_MEMBER(applyDamage)},
    {0x879810, "ship_damage", "repairBy", GAME_MEMBER(repairBy)},
    {0x8797B0, "ship_damage", "releaseModels", GAME_MEMBER(releaseModels)},
    {0x80E410, "ship_damage", "resetCondition", GAME_MEMBER(resetCondition)},
    {0x816410, "ship_damage", "clampToHull", GAME_MEMBER(clampToHull)},
    {0x816650, "ship_damage", "pickAim", GAME_MEMBER(pickAim)},
};
extern "C" const x32::Fn k3a_004705C0 = GAME_MEMBER(partDamage); extern "C" void k3_004705C0(x32::Cpu& c) { k3a_004705C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470510 = GAME_MEMBER(hullDamage); extern "C" void k3_00470510(x32::Cpu& c) { k3a_00470510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004706D0 = GAME_MEMBER(worstPart); extern "C" void k3_004706D0(x32::Cpu& c) { k3a_004706D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00816410 = GAME_MEMBER(clampToHull); extern "C" void k3_00816410(x32::Cpu& c) { k3a_00816410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00877B90 = GAME_MEMBER(setHealth); extern "C" void k3_00877B90(x32::Cpu& c) { k3a_00877B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00877CD0 = GAME_MEMBER(setHealthOf255); extern "C" void k3_00877CD0(x32::Cpu& c) { k3a_00877CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008797B0 = GAME_MEMBER(releaseModels); extern "C" void k3_008797B0(x32::Cpu& c) { k3a_008797B0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
