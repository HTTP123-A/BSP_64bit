// orders.cpp - script functions that give orders: ships (Navigator...), planes (Pilot...), weapons (Unit..., ...Enable), targets.
#include "call.h"
#include "calls.h"
#include "own/ai/attack_ctl_level.h"

namespace x32 { bool rep_on(const char* module, u32 va); }

namespace script {
namespace {
// Order functions take (unit, unit or place) and only differ in the kind of the order.
template <Order order> void orderAt(Call& call) {
    if (const Unit* const unit = call.object(0)) give(unit, order, call.target(1));
}
template <Order order> void orderWithoutTarget(Call& call) {
    if (const Unit* const unit = call.object(0)) give(unit, order, CommandTarget{});
}
// Order(unit, name of the order [, unit or place])
void giveByName(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const Command* const command = call.read(1, [](const LuaObject* o) { return commandByName(lua_cpp::toText(o)); });
    give(unit, command, call.has(2) ? call.target(2) : CommandTarget{});
}

// ---- ships
// NavigatorStop and the like end an order; these change how the ship follows one.
void navigatorEnable(Call& call) {
    if (const Ship* const ship = call.object<Ship>(0)) ship->orders->enabled = call.boolean(1);
}
void navigatorAllowMaxDepth(Call& call) {
    if (const Ship* const ship = call.object<Ship>(0)) ship->driver->mayDiveDeep = call.boolean(1);
}
void navigatorForceMoveCloseToTarget(Call& call) {
    if (const Ship* const ship = call.object<Ship>(0)) ship->driver->keepsItsDistance = !call.boolean(1);
}
void navigatorSetAvoidShipCollision(Call& call) {
    if (const Ship* const ship = call.object<Ship>(0)) avoidShips(ship->director.get(), call.boolean(1));
}
void navigatorSetAvoidLandCollision(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    const bool on = call.boolean(1);
    avoidLand(ship->director.get(), on);
    if (!on) ignoreLand(parts(ship));
}
void navigatorSetTorpedoEvasion(Call& call) {
    if (const Ship* const ship = call.object<Ship>(0)) avoidTorpedoes(ship->director.get(), call.boolean(1));
}
void navigatorLandAttackerStop(Call& call) { landingCraftKeepGoing() = !call.boolean(0); }

// ---- along a path
enum PathUse : int32_t { kOnce = 1 };                                        // ? 2 = round trip, 3 = and back
enum PathStart : int32_t { kAtNearestPoint = 5 };                            // ?
struct PathMessage : Message {
    uint8_t unknown1C = 0, unknown1D[3];
    uint16_t path, unknown22;                                                // number of the path
    int32_t use, start;
    PathMessage(const Unit* path_, int32_t use_, int32_t start_) : Message(91, ::game::exe::vtable::MsgMoveOnPath), path(static_cast<uint16_t>(path_->number)), use(use_), start(start_) {}
};
Unit* pathArgument(Call& call, int32_t k) {
    const CommandTarget target = call.target(k);
    return target.isUnit != 0 ? unitIn(target) : nullptr;
}
void moveOnPath(Call& call, Unit* unit) {
    const Unit* const path = pathArgument(call, 1);
    if (path != nullptr) send(unit, PathMessage(path, call.integer(2, kOnce), call.integer(3, kAtNearestPoint)), kUsual);
}
// PilotMoveOnPath(squadron, path [, use [, start]])
void pilotMoveOnPath(Call& call) {
    if (Unit* const unit = call.object(0)) moveOnPath(call, unit);
}
// NavigatorMoveOnPath(ship, path [, use [, start [, metres per second]]])
void navigatorMoveOnPath(Call& call) {
    Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    moveOnPath(call, ship);
    ShipDriver* const driver = ship->driver.get();
    driver->speedLimit = std::max(0.0f, call.number(4, ship->shipClass->cruiseSpeed));
    driver->speedLimitSetAt = gameTime();
}

// ---- planes
// PilotRetreat(squadron): to the middle of the nearest border zone
void pilotRetreat(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const BorderZone* const zone = nearestBorderZone(unit->place(), unit->side);
    if (zone == nullptr) return;
    CommandTarget target{};
    target.isPlace = 1;
    target.place.x = (zone->cornerA.x + zone->cornerB.x + zone->cornerC.x + zone->cornerD.x) * 0.25f;
    target.place.z = (zone->cornerA.z + zone->cornerB.z + zone->cornerC.z + zone->cornerD.z) * 0.25f;
    give(unit, Order::Retreat, target);
}
void pilotStopCloseToShip(Call& call) {
    Unit* const unit = call.object(0);
    if (unit != nullptr && firstCommand(weapons(unit)) == commandOf(Order::CloseToShip)) stopAttack(unit);
}
// ours, attack_ctl=1 (own/ai/attack_ctl_level.h, the row at 7EE8F0): a class that bombs level and never dives (B5N Kate, B6N Jill, TBD,
// the flying boats: attack_ctl_table.h kLevelClasses), asked of a squadron's first plane (+3D0, as the exe's 7EE8F0) or of the plane
struct SquadronView { uint8_t unknown000[0x3CC]; int32_t planeCount; uint32_t firstPlane; };   // its planes (count, the first place)
static_assert(offsetof(SquadronView, firstPlane) == 0x3D0);
struct PlaneView { uint8_t unknown000[0x538]; uint32_t planeClass; };
struct PlaneClassView { uint8_t unknown00[0x70]; uint32_t id; };                                    // the class number (vehicleclasses.lua)
bool bombsLevel(const Unit* unit) {
    static const bool on = x32::rep_on("attack_ctl", 0);
    if (!on) return false;
    uint32_t plane = game::addressOf(unit);
    if (unit->is(Kind::Squadron)) {
        const bool any = static_cast<int32_t>(x32::m32(plane + offsetof(SquadronView, planeCount))) > 0;
        plane = any ? x32::m32(plane + offsetof(SquadronView, firstPlane)) : 0;
    } else if (!unit->is(Kind::Plane)) return false;
    const uint32_t cls = plane ? x32::m32(plane + offsetof(PlaneView, planeClass)) : 0;
    return cls && attack_ctl::bombsLevel(x32::m32(cls + offsetof(PlaneClassView, id)));
}
// PilotBomb(squadron, target): the way of bombing that its planes are made for (the exe: level for kind LevelBomber, else the dive; ours:
// level for the classes of bombsLevel, too)
void pilotBomb(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    give(unit, canRam(unit) ? Order::Ram : unit->is(Kind::LevelBomber) || bombsLevel(unit) ? Order::LevelBomb : Order::DiveBomb, call.target(1));
}
// PilotMoveToRange(plane, target [, metres]): the order is done within that distance
// After the order the exe makes the world matrix of the plane fresh three times over (8A472F..8A475A: places it does not use)
void pilotMoveToRange(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    CommandTarget target = call.target(1);
    if (call.count() == 3) target.radius = call.number(2);
    give(unit, Order::Move, target);
    for (int32_t i = 0; i < 3; ++i) (void)unit->matrix();
}
// PilotGunFire(squadron, target): a dogfight with planes, otherwise an attack on what is below
void pilotGunFire(Call& call) {
    const Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr) return;
    const CommandTarget target = call.target(1);
    const Unit* const enemy = target.isUnit != 0 ? unitIn(target) : nullptr;
    if (enemy == nullptr) return;
    Order way = Order::Dogfight;
    if (!enemy->is(Kind::Squadron) && !enemy->is(Kind::Plane)) way = squadron->planes[0]->is(Kind::GunPlane) ? Order::Strafe : Order::StrafeWithTurrets;
    give(squadron, way, target);
}
struct AttackRunMessage : Message {
    uint8_t unknown1C = 0, unknown1D[3];
    uint8_t starts = 1, unknown21[3];
    AttackRunMessage() : Message(188, ::game::exe::vtable::HudOrder) {}
};
void pilotStartAttackRun(Call& call) {
    if (const Unit* const unit = call.object(0)) send(unit, AttackRunMessage(), kUsual);
}

// ---- weapons
// ArtilleryEnable(unit, on) and the same for the other weapons
template <void (*enable)(WeaponDirector*, bool)> void weaponSwitch(Call& call) {
    const Unit* const unit = call.object(0);
    WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    if (director != nullptr) enable(director, call.boolean(1));
}
template <void (*work)(WeaponDirector*)> void directorWork(Call& call) {
    const Unit* const unit = call.object(0);
    WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    if (director != nullptr) work(director);
}
template <void (*set)(WeaponDirector*, int32_t)> void directorNumber(Call& call) {
    const Unit* const unit = call.object(0);
    WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    if (director != nullptr) set(director, call.integer(1));
}
// SetWeaponDirectorTargetEnable(unit, weapon, on) or (unit, weapon, target, on)
void setWeaponDirectorTargetEnable(Call& call) {
    Unit* const unit = call.pointed(0);
    if (unit == nullptr) return;
    const bool oneTarget = call.count() == 4;
    allowTarget(field<Ref<void>>(unit, 0x6DC).get(), call.integer(1), oneTarget ? call.integer(2) : -1, call.boolean(oneTarget ? 3 : 2));
}
void forceFireDepthCharge(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    for (Unit* part = unit->firstPart.get(); part != nullptr; part = part->nextPart.get()) {
        auto* const rack = static_cast<Device*>(part);
        if (part->is(Kind::DepthChargeRack) && rack->weapon->type == kDepthCharges) dropDepthCharge(rack);
    }
}
// NavigatorForceTorpedo(ship [, only one])
void navigatorForceTorpedo(Call& call) {
    const Unit* const ship = call.object(0);
    if (ship == nullptr) return;
    const bool onlyOne = call.boolean(1, false);
    for (Unit* part = ship->firstPart.get(); part != nullptr; part = part->nextPart.get()) {
        auto* const tube = static_cast<Device*>(part);
        if (!part->is(Kind::Gun) || tube->weapon->type != kTorpedoTube) continue;
        fireOnce(tube);
        if (onlyOne) return;
    }
}
// HitTarget(plane, weapon, target, place, place, seconds, flag)
void hitTarget(Call& call) {
    Plane* const plane = call.object<Plane>(0);
    Unit* const target = call.object(2);
    if (plane != nullptr && target != nullptr) aimPlaneAt(plane, static_cast<int32_t>(call.number(1)), target, call.vector(3), call.vector(4), call.number(5), call.boolean(6));
}

// ---- targets
// a thing in the world that stands for a place, so that weapons can shoot at it
Unit* markAt(const Vec3& place) {
    void* const memory = allocate(kEntityBytes);
    if (memory == nullptr) return nullptr;
    std::memset(memory, 0, kEntityBytes);
    Unit* const mark = constructMark(memory);
    placeInWorld(mark, world(), kNoTurn);
    mark->worldIsFresh = 1;
    mark->inverseIsFresh = 0;
    mark->world.place = place;
    mark->side = 2;                                                          // neutral
    return mark;
}
// SetFireTarget(unit, unit, place or nil)
void setFireTargetOf(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    Unit* const target = call.isNil(1) ? nullptr : call.isUnit(1) ? call.object(1) : markAt(call.vector(1));
    if (WeaponDirector* const director = weapons(unit)) setFireTarget(director, target);
}
void getFireTarget(Call& call) {
    const Unit* const unit = call.object(0);
    const WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    call.pushUnit(director != nullptr ? fireTarget(director) : nullptr);
}
// GetPrimaryTarget(unit): the unit or the place it is sent to, nil without one
void getPrimaryTarget(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr || !unit->is(Kind::Networked)) return call.pushNil();
    CommandTarget target{};
    describeTarget(unit, &target);
    if (target.isUnit != 0) return call.pushUnit(unitOf(target));
    if (target.isPlace != 0) return call.pushVector(std::bit_cast<Vec3>(target.place));
    call.pushNil();
}
// UnitGetAttackTarget(unit): what it shoots at, or else what its order is about
void unitGetAttackTarget(Call& call) {
    const Unit* const unit = call.object(0);
    const WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    const Unit* target = nullptr;
    if (director != nullptr && hasTarget(director)) {
        target = fireTarget(director);
    } else if (const Command* const command = director != nullptr ? activeCommand(director) : nullptr) {
        const int32_t kind = targetKind(command);
        if (kind == kAtUnit || kind == kAtUnitToo) target = orderedUnit(director);
    }
    call.pushUnit(target != nullptr && target->isDead == 0 ? target : nullptr);
}

const Row kRows[] = {
    ROW(0x89A660, "Order", giveByName),
    ROW(0x8A2BC0, "NavigatorMoveToPos", orderAt<Order::Move>),
    ROW(0x8A2D70, "NavigatorDirectMoveToRange", orderAt<Order::Move>),
    ROW(0x8A2F20, "NavigatorMoveToRange", orderAt<Order::Move>),
    ROW(0x8A30D0, "NavigatorAttackMove", orderAt<Order::AttackMove>),
    ROW(0x894440, "SubmarineAttack", orderAt<Order::AttackMove>),
    ROW(0x8A4590, "PilotMoveToRange", pilotMoveToRange),
    ROW(0x8A47B0, "PilotLand", orderAt<Order::Land>),
    ROW(0x8A4960, "PilotCloseToShip", orderAt<Order::CloseToShip>),
    ROW(0x8A5310, "PilotTorpedo", orderAt<Order::Torpedo>),
    ROW(0x8A7400, "NavigatorStop", orderWithoutTarget<Order::Stop>),
    ROW(0x8A75C0, "NavigatorCruise", orderWithoutTarget<Order::Cruise>),
    ROW(0x8A7780, "PilotStop", orderWithoutTarget<Order::Stop>),
    ROW(0x8A7940, "PilotClearOrders", orderWithoutTarget<Order::Clear>),
    ROW(0x8A7060, "NavigatorEnable", navigatorEnable),
    ROW(0x8A32C0, "NavigatorAllowMaxDepth", navigatorAllowMaxDepth),
    ROW(0x8A3460, "NavigatorForceMoveCloseToTarget", navigatorForceMoveCloseToTarget),
    ROW(0x8A3970, "NavigatorSetAvoidShipCollision", navigatorSetAvoidShipCollision),
    ROW(0x8A3B10, "NavigatorSetAvoidLandCollision", navigatorSetAvoidLandCollision),
    ROW(0x8A3CD0, "NavigatorSetTorpedoEvasion", navigatorSetTorpedoEvasion),
    ROW(0x8A2A50, "NavigatorLandAttackerStop", navigatorLandAttackerStop),
    ROW(0x8A3600, "NavigatorMoveOnPath", navigatorMoveOnPath),
    ROW(0x8A7200, "NavigatorForceTorpedo", navigatorForceTorpedo),
    ROW(0x8A3E70, "PilotMoveOnPath", pilotMoveOnPath),
    ROW(0x8A4300, "PilotRetreat", pilotRetreat),
    ROW(0x8A4B10, "PilotStopCloseToShip", pilotStopCloseToShip),
    ROW(0x8A4F00, "PilotBomb", pilotBomb),
    ROW(0x8A50D0, "PilotGunFire", pilotGunFire),
    ROW(0x8A5870, "PilotStartAttackRun", pilotStartAttackRun),
    ROW(0x89C590, "ArtilleryEnable", weaponSwitch<enableArtillery>),
    ROW(0x89C740, "AAEnable", weaponSwitch<enableFlak>),
    ROW(0x89C8F0, "TorpedoEnable", weaponSwitch<enableTorpedoes>),
    ROW(0x89CAA0, "DCEnable", weaponSwitch<enableDepthCharges>),
    ROW(0x8A67E0, "UnitFreeAttack", directorWork<freeAttack>),
    ROW(0x8A6950, "UnitFreeFire", directorWork<freeFire>),
    ROW(0x8A6490, "UnitSetFireStance", directorNumber<setFireStance>),
    ROW(0x8A6C30, "UnitSetPlayerCommandsEnabled", directorNumber<allowPlayerOrders>),
    ROW(0x8945F0, "SetWeaponDirectorTargetEnable", setWeaponDirectorTargetEnable),
    ROW(0x89B9D0, "ForceFireDepthCharge", forceFireDepthCharge),
    ROW(0x892F70, "HitTarget", hitTarget),
    ROW(0x89A8B0, "SetFireTarget", setFireTargetOf),
    ROW(0x89C360, "GetFireTarget", getFireTarget),
    ROW(0x8A9460, "GetPrimaryTarget", getPrimaryTarget),
    ROW(0x8A6DE0, "UnitGetAttackTarget", unitGetAttackTarget),
};
}  // namespace
SCRIPT_MODULE(script_orders, kRows)
}  // namespace script
