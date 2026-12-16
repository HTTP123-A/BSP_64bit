// births.cpp - new shots, guns, racks, planes and boats, and the classes that describe them.
// A thing of the game has several tables of functions, one for each part it is built from. A birth runs the birth of the kind below it, then puts in its own tables and first values.
#include <cstring>
#include "../../shared/containers.h"
#include "../../shared/memory.h"
#include "../../exe/addresses.h"
#include "../object_kinds.h"

namespace weapons::births {
using namespace game;
namespace vt = game::exe::vtable;                                         // class tables (exe.tsv): Bomb, Bomb_at10 = the table at +0x10 ...
namespace calls {
constexpr u32 kNewOrdnance = game::exe::fn::ordnance::construct, kNewStep = game::exe::fn::step::construct, kNewWeaponPart = game::exe::fn::weaponPart::construct, kNewGun = game::exe::fn::gun::construct, kNewBullet = game::exe::fn::bullet::construct;
constexpr u32 kNewPlane = game::exe::fn::plane::construct, kNewShip = game::exe::fn::ship::construct, kSetVehicleClass = game::exe::fn::unit::setVehicleClass;
constexpr u32 kNewDeviceClass = game::exe::fn::deviceClass::construct, kNewShotClass = game::exe::fn::shotClass::makeBullet, kNewPlaneClass = game::exe::fn::planeClass::construct, kNewShipClass = game::exe::fn::shipClass::construct;
constexpr u32 kRandomBetween = game::exe::fn::random::between;
constexpr u32 kWatcherTable = game::exe::vtable::EntityWatcherB, kOwnerWatcherTable = game::exe::vtable::TargetWatcher, kTargetWatcherTable = game::exe::vtable::EntityWatcherC, kSquadronWatcherTable = game::exe::vtable::SquadronWatcher, kShotTable = game::exe::vtable::ShotPart, kShotDecisionTable = game::exe::vtable::ShotDecision;
constexpr u32 kNextDummy = game::exe::var::nextDummy;
}  // namespace calls
namespace {
constexpr float kNever = 3.40282347e+38f;
struct Object { u8 bytes[0x1200]; };                                      // anything; the longest one is a torpedo boat
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }

// ---- tables
struct ThingTables { u32 main, at10, at24, at170, at1E4, at310; };
void putTables(void* thing, const ThingTables& tables, s32 kind) {
    at<u32>(thing, 0) = tables.main;
    at<u32>(thing, 0x10) = tables.at10;
    at<u32>(thing, 0x24) = tables.at24;
    at<u32>(thing, 0x170) = tables.at170;
    at<u32>(thing, 0x1E4) = tables.at1E4;
    at<u32>(thing, 0x310) = tables.at310;
    at<s32>(thing, 0xC4) = kind;
}
struct Watcher {                                                          // hears of the end of another thing
    u32 table, links[3];
    u8 isActive, unknown11[3];
    Ref<void> target;
    void construct(u32 itsTable) { table = itsTable; links[0] = links[1] = links[2] = 0; isActive = 1; target.address = 0; }
};
static_assert(sizeof(Watcher) == 0x18);

// ---- shots
struct ShotPart {                                                         // in every shot: how it flies
    u32 table;
    Ref<void> cls;
    Vec3 velocity;
    s32 state, unknown18, unknown1C;
    u8 unknown20, unknown21, unknown22[2];
    Counted<CountedObject> waterTrail, airTrail;
    Vec3 trailPlace, push;
    u8 isInWater, unknown45, unknown46[0x5C - 0x46];
    u8 unknown5C, unknown5D[0x90 - 0x5D];
    u8 unknown90, unknown91[7];
    Watcher target;
    u16 unknownB0, unknownB2;
    Watcher owner;
    Ref<void> entity;
    float damageFactor;
};
static_assert(offsetof(ShotPart, waterTrail) == 0x24 && offsetof(ShotPart, isInWater) == 0x44 && offsetof(ShotPart, target) == 0x98 && offsetof(ShotPart, owner) == 0xB4 && sizeof(ShotPart) == 0xD4);
ShotPart* newShotPart(ShotPart* shot) {
    shot->table = calls::kShotTable;
    shot->waterTrail.address = shot->airTrail.address = 0;                // what lies there is old memory, nothing to let go
    shot->target.construct(calls::kOwnerWatcherTable);
    shot->owner.construct(calls::kOwnerWatcherTable);
    shot->unknownB0 = 0;
    shot->entity.address = 0;
    shot->state = 19;                                                     // ?
    shot->unknown18 = shot->unknown1C = -1;
    shot->unknown20 = shot->unknown21 = shot->isInWater = shot->unknown5C = shot->unknown90 = 0;
    shot->unknown45 = 1;
    shot->trailPlace = {0, 0, 0};
    shot->damageFactor = 1.0f;
    return shot;
}
struct OrdnanceTables { ThingTables thing; u32 step; };
void putShotTables(void* shot, const OrdnanceTables& tables, s32 kind) {
    putTables(shot, tables.thing, kind);
    at<u32>(shot, 0x3E4) = tables.step;
}
Object* newBomb(Object* bomb, u32 parent) {
    call(calls::kNewOrdnance, bomb, {parent});
    newShotPart(&at<ShotPart>(bomb, 0x310));
    call(calls::kNewStep, &at<u8>(bomb, 0x3E4), {bomb, 0});
    putShotTables(bomb, {{vt::Bomb, vt::Bomb_at10, vt::Bomb_at24, vt::Bomb_at170, vt::Bomb_at1E4, vt::Bomb_at310}, vt::Bomb_step}, kinds::kBomb);
    at<u8>(bomb, 0x458) = 0;                                              // ?
    at<u8>(bomb, 0x459) = 1;                                              // visible
    at<float>(bomb, 0x45C) = -1.0f;
    at<s32>(bomb, 0x460) = -1;
    setRef(at<ShotPart>(bomb, 0x310).entity, static_cast<void*>(bomb));
    return bomb;
}
Object* newDepthCharge(Object* charge, u32 parent) {
    newBomb(charge, parent);
    putShotTables(charge, {{vt::DepthCharge, vt::DepthCharge_at10, vt::DepthCharge_at24, vt::DepthCharge_at170, vt::DepthCharge_at1E4, vt::DepthCharge_at310}, vt::DepthCharge_step}, kinds::kDepthCharge);
    return charge;
}
Object* newTorpedo(Object* torpedo, u32 parent) {
    newBomb(torpedo, parent);
    putShotTables(torpedo, {{vt::Torpedo, vt::Torpedo_at10, vt::Torpedo_at24, vt::Torpedo_at170, vt::Torpedo_at1E4, vt::Torpedo_at310}, vt::Torpedo_step}, kinds::kTorpedo);
    at<Watcher>(torpedo, 0x4E4).construct(calls::kWatcherTable);
    at<Watcher>(torpedo, 0x4FC).construct(calls::kTargetWatcherTable);
    at<float>(torpedo, 0x514) = 1.0f;
    at<float>(torpedo, 0x518) = -callFloat(calls::kRandomBetween, 1, {0, 1.0f});                                        // not all look for targets in the same step ?
    at<u8>(torpedo, 0x458) = 0;
    at<u8>(torpedo, 0x468) = 0;
    at<float>(torpedo, 0x47C) = -2.5f;                                    // depth
    at<float>(torpedo, 0x488) = 0.0f;
    at<Vec3>(torpedo, 0x48C) = {1.0f, 1.0f, 1.0f};
    at<float>(torpedo, 0x498) = 0.0f;
    at<u8>(torpedo, 0x49C) = 0;
    setRef(at<Ref<void>>(torpedo, 0x3DC), static_cast<void*>(torpedo));
    return torpedo;
}
Object* newDummy(Object* dummy, u32 parent) {                             // stands for another thing until that is there: a target, a mine ?
    newBomb(dummy, parent);
    putShotTables(dummy, {{vt::Dummy, vt::Dummy_at10, vt::Dummy_at24, vt::Dummy_at170, vt::Dummy_at1E4, vt::Dummy_at310}, vt::Dummy_step}, kinds::kDummy);
    at<Watcher>(dummy, 0x468).construct(calls::kOwnerWatcherTable);
    at<Watcher>(dummy, 0x488).construct(calls::kTargetWatcherTable);
    constexpr s32 kLastDummyNumber = 250;                                 // numbers 0 .. 250, then again from 0
    s32& next = global<s32>(calls::kNextDummy);
    at<s32>(dummy, 0x484) = next;
    next = next >= kLastDummyNumber ? 0 : next + 1;
    return dummy;
}
Object* newDummyKamikaze(Object* plane, u32 parent) {
    newDummy(plane, parent);
    putShotTables(plane, {{vt::DummyKamikaze, vt::DummyKamikaze_at10, vt::DummyKamikaze_at24, vt::DummyKamikaze_at170, vt::DummyKamikaze_at1E4, vt::DummyKamikaze_at310}, vt::DummyKamikaze_step}, kinds::kDummyKamikaze);
    return plane;
}
Object* newFlakShell(Object* shell) {
    call(calls::kNewBullet, shell);
    at<u32>(shell, 0) = vt::FlakShell;
    at<u32>(shell, 0x10) = vt::FlakShell_at10;
    at<u32>(shell, 0x24) = vt::FlakShell_at24;
    at<u32>(shell, 0x170) = vt::FlakShell_at170;
    at<u32>(shell, 0x244) = vt::FlakShell_at244;
    at<s32>(shell, 0xC4) = 50;
    at<float>(shell, 0x284) = kNever;                                     // seconds until it bursts
    at<u8>(shell, 0x288) = 0;
    at<u32>(shell, 0x294) = 0;
    return shell;
}

// ---- guns and racks
Object* newGunBase(Object* gun, u32 parent) {
    call(calls::kNewWeaponPart, gun, {parent});
    putTables(gun, {vt::GunBase, vt::GunBase_at10, vt::GunBase_at24, vt::GunBase_at170, vt::GunBase_at1E4, vt::GunBase_at310}, kinds::kGunBase);
    return gun;
}
Object* newGun(Object* gun, u32 parent) {
    newGunBase(gun, parent);
    putTables(gun, {vt::Gun, vt::Gun_at10, vt::Gun_at24, vt::Gun_at170, vt::Gun_at1E4, vt::Gun_at310}, kinds::kGun);
    at<s32>(gun, 0x324) = 3;                                              // ?
    for (u32 offset : {0x358, 0x3A8, 0x3AC, 0x3B0, 0x3C0, 0x3D4, 0x3D8, 0x3DC, 0x3E4, 0x3E8, 0x3EC, 0x3F4, 0x414, 0x418, 0x41C, 0x420, 0x42C, 0x430, 0x434, 0x438, 0x444, 0x47C}) at<u32>(gun, offset) = 0;
    at<u32>(gun, 0x424) = calls::kShotDecisionTable;                      // the part that decides whether a shot is worth it
    setRef(at<Ref<void>>(gun, 0x428), static_cast<void*>(gun));
    at<s32>(gun, 0x3FC) = at<s32>(gun, 0x440) = -1;
    at<s32>(gun, 0x43C) = 1;                                              // guns in the group
    at<u8>(gun, 0x454) = at<u8>(gun, 0x470) = 0;                          // trigger, looped effect
    at<Watcher>(gun, 0x458).construct(calls::kWatcherTable);
    at<float>(gun, 0x474) = at<float>(gun, 0x478) = 0.0f;
    return gun;
}
Object* newFixedGun(Object* gun, u32 parent) {
    newGun(gun, parent);
    putTables(gun, {vt::FixedGun, vt::FixedGun_at10, vt::FixedGun_at24, vt::FixedGun_at170, vt::FixedGun_at1E4, vt::FixedGun_at310}, kinds::kFixedGun);
    return gun;
}
Object* newTurningGun(Object* gun, u32 parent) {
    newGun(gun, parent);
    putTables(gun, {vt::TurningGun, vt::TurningGun_at10, vt::TurningGun_at24, vt::TurningGun_at170, vt::TurningGun_at1E4, vt::TurningGun_at310}, kinds::kTurningGun);
    at<u8>(gun, 0x490) = 0;
    for (u32 offset : {0x4BC, 0x4C0, 0x4C4, 0x4C8}) at<float>(gun, offset) = 0.0f;                                      // angles last heard from the other computer
    at<s32>(gun, 0x4CC) = -1;                                             // nothing heard yet
    return gun;
}
Object* newRapidTurningGun(Object* gun, u32 parent) {
    newTurningGun(gun, parent);
    putTables(gun, {vt::RapidTurningGun, vt::RapidTurningGun_at10, vt::RapidTurningGun_at24, vt::RapidTurningGun_at170, vt::RapidTurningGun_at1E4, vt::RapidTurningGun_at310}, kinds::kRapidTurningGun);
    return gun;
}
Object* newSingleTurningGun(Object* gun, u32 parent) {
    newTurningGun(gun, parent);
    putTables(gun, {vt::SingleTurningGun, vt::SingleTurningGun_at10, vt::SingleTurningGun_at24, vt::SingleTurningGun_at170, vt::SingleTurningGun_at1E4, vt::SingleTurningGun_at310}, kinds::kSingleTurningGun);
    return gun;
}
Object* newDepthChargeRack(Object* rack, u32 parent) {
    newSingleTurningGun(rack, parent);
    putTables(rack, {vt::DepthChargeRack, vt::DepthChargeRack_at10, vt::DepthChargeRack_at24, vt::DepthChargeRack_at170, vt::DepthChargeRack_at1E4, vt::DepthChargeRack_at310}, kinds::kDepthChargeRack);
    at<u8>(rack, 0x4D8) = 0;
    return rack;
}
Object* newBombRack(Object* rack, u32 parent) {
    newGun(rack, parent);
    putTables(rack, {vt::BombRack, vt::BombRack_at10, vt::BombRack_at24, vt::BombRack_at170, vt::BombRack_at1E4, vt::BombRack_at310}, kinds::kBombRack);
    at<float>(rack, 0x480) = -1.0f;
    at<s32>(rack, 0x484) = at<s32>(rack, 0x488) = 1;                      // rounds, rounds when full
    at<float>(rack, 0x48C) = at<float>(rack, 0x490) = 30.0f;              // seconds to load
    at<float>(rack, 0x494) = 0.0f;
    at<u8>(rack, 0x498) = at<u8>(rack, 0x4F8) = 0;
    return rack;
}
Object* newMultipleBombRack(Object* rack, u32 parent) {
    constexpr int kPlaces = 40;
    constexpr float kNotLoading = -99.0f;
    newBombRack(rack, parent);
    putTables(rack, {vt::MultipleBombRack, vt::MultipleBombRack_at10, vt::MultipleBombRack_at24, vt::MultipleBombRack_at170, vt::MultipleBombRack_at1E4, vt::MultipleBombRack_at310}, kinds::kMultipleBombRack);
    for (int i = 0; i < kPlaces; ++i) {
        (&at<float>(rack, 0x5B4))[i] = kNotLoading;
        (&at<u8>(rack, 0x654))[i] = 0;
    }
    at<s32>(rack, 0x67C) = 0;                                             // rounds that hang there
    at<float>(rack, 0x680) = 0.0f;
    return rack;
}
Object* newCatapult(Object* catapult, u32 parent) {
    newGun(catapult, parent);
    putTables(catapult, {vt::Catapult, vt::Catapult_at10, vt::Catapult_at24, vt::Catapult_at170, vt::Catapult_at1E4, vt::Catapult_at310}, kinds::kCatapult);
    at<s32>(catapult, 0x480) = at<s32>(catapult, 0x484) = 0;              // planes in stock
    at<u8>(catapult, 0x488) = at<u8>(catapult, 0x489) = 0;
    at<float>(catapult, 0x48C) = 0.0f;
    at<s32>(catapult, 0x490) = -1;                                        // no launch
    at<Watcher>(catapult, 0x494).construct(calls::kSquadronWatcherTable);
    for (u32 offset = 0x4AC; offset <= 0x4D4; offset += 4) at<float>(catapult, offset) = 0.0f;                          // angles, sledge
    return catapult;
}

// ---- planes and boats
struct UnitTables { ThingTables thing; u32 at38C, at72C; };
void putUnitTables(void* unit, const UnitTables& tables, s32 kind) {
    putTables(unit, tables.thing, kind);
    at<u32>(unit, 0x38C) = tables.at38C;
    at<u32>(unit, 0x72C) = tables.at72C;
}
Object* newPlane(Object* plane, u32 parent, const UnitTables& tables, s32 kind, s32 role) {
    call(calls::kNewPlane, plane, {parent, 0});
    putUnitTables(plane, tables, kind);
    at<s32>(plane, 0xAAC) = role;                                         // ?
    return plane;
}
Object* newLevelBomber(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{vt::LevelBomber, vt::LevelBomber_at10, vt::LevelBomber_at24, vt::LevelBomber_at170, vt::LevelBomber_at1E4, vt::LevelBomber_at310}, vt::LevelBomber_at38C, vt::LevelBomber_at72C}, kinds::kLevelBomber, 7);
}
Object* newDiveBomber(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{vt::DiveBomber, vt::DiveBomber_at10, vt::DiveBomber_at24, vt::DiveBomber_at170, vt::DiveBomber_at1E4, vt::DiveBomber_at310}, vt::DiveBomber_at38C, vt::DiveBomber_at72C}, kinds::kDiveBomber, 8);
}
Object* newTorpedoBomber(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{vt::TorpedoBomber, vt::TorpedoBomber_at10, vt::TorpedoBomber_at24, vt::TorpedoBomber_at170, vt::TorpedoBomber_at1E4, vt::TorpedoBomber_at310}, vt::TorpedoBomber_at38C, vt::TorpedoBomber_at72C}, kinds::kTorpedoBomber, 9);
}
Object* newKamikaze(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{vt::Kamikaze, vt::Kamikaze_at10, vt::Kamikaze_at24, vt::Kamikaze_at170, vt::Kamikaze_at1E4, vt::Kamikaze_at310}, vt::Kamikaze_at38C, vt::Kamikaze_at72C}, kinds::kKamikaze, 12);
}
Object* newTorpedoBoat(Object* boat, u32 parent) {
    call(calls::kNewShip, boat, {parent});
    putUnitTables(boat, {{vt::TorpedoBoat, vt::TorpedoBoat_at10, vt::TorpedoBoat_at24, vt::TorpedoBoat_at170, vt::TorpedoBoat_at1E4, vt::TorpedoBoat_at310}, vt::TorpedoBoat_at38C, vt::TorpedoBoat_at72C}, kinds::kTorpedoBoat);
    return boat;
}

// ---- a class makes a thing of its kind
struct Class : CountedObject { u8 unknown08[0x54 - 8]; Ref<const char> name; };
template <auto BIRTH, u32 BYTES> Object* make(Class* cls, u32 parent) {   // guns and racks: they know their class in two places
    Object* device = static_cast<Object*>(allocate(BYTES));
    std::memset(device, 0, BYTES);
    BIRTH(device, parent);
    setRef(at<Ref<Class>>(device, 0x3F4), cls);
    setRef(at<Ref<Class>>(device, 0x354), cls);
    return device;
}
template <auto BIRTH, u32 BYTES> Object* makeNamed(Class* cls, u32 parent) {
    Object* device = make<BIRTH, BYTES>(cls, parent);
    at<String>(device, 0x154).assign(cls->name ? cls->name.get() : "");
    return device;
}
template <auto BIRTH> Object* makePlane(Class* cls, u32 parent) {
    constexpr u32 kPlaneBytes = 0xE94;
    Object* plane = static_cast<Object*>(allocate(kPlaneBytes));
    std::memset(plane, 0, kPlaneBytes);
    BIRTH(plane, parent);
    at<Counted<Class>>(plane, 0x538).set(cls);
    setRef(at<Ref<Class>>(plane, 0x354), cls);
    return plane;
}
Object* makeTorpedoBoat(Class* cls, u32 parent) {
    constexpr u32 kBoatBytes = 0x1190;
    Object* boat = static_cast<Object*>(allocate(kBoatBytes));
    std::memset(boat, 0, kBoatBytes);
    newTorpedoBoat(boat, parent);
    call(calls::kSetVehicleClass, boat, {cls});
    setRef(at<Ref<Class>>(boat, 0x354), cls);
    return boat;
}

// ---- new classes
Object* newGunClass(Object* cls) {
    call(calls::kNewDeviceClass, cls);
    at<u32>(cls, 0) = game::exe::vtable::GunClass;
    for (u32 offset : {0x70, 0x74, 0x78, 0x7C, 0x9C, 0xA0, 0xA4, 0xBC, 0xC0, 0xC4}) at<u32>(cls, offset) = 0;
    return cls;
}
constexpr s32 kBombRackCategory = 10;
template <u32 TABLE> Object* newGunClassOf(Object* cls) { newGunClass(cls); at<u32>(cls, 0) = TABLE; return cls; }
template <u32 TABLE> Object* newRackClassOf(Object* cls) { newGunClassOf<TABLE>(cls); at<s32>(cls, 0x80) = kBombRackCategory; return cls; }
template <u32 TABLE, s32 SHOT_KIND> Object* newShotClassOf(Object* cls) {
    call(calls::kNewShotClass, cls);
    at<u32>(cls, 0) = TABLE;
    at<s32>(cls, 8) = SHOT_KIND;
    return cls;
}
template <u32 TABLE, s32 SHOT_KIND, u32... EMPTY> Object* newShotClassWith(Object* cls) {                               // EMPTY: fields that begin with 0
    newShotClassOf<TABLE, SHOT_KIND>(cls);
    ((at<u32>(cls, EMPTY) = 0), ...);
    return cls;
}
Object* newFlakClass(Object* cls) { newShotClassOf<game::exe::vtable::FlakClass, 16>(cls); at<s32>(cls, 0xD4) = -1; return cls; }
template <u32 BASE, u32 TABLE, u32 TABLE6C> Object* newVehicleClassOf(Object* cls) {
    call(BASE, cls);
    at<u32>(cls, 0) = TABLE;
    at<u32>(cls, 0x6C) = TABLE6C;
    return cls;
}

#define ROW(ADDRESS, NAME, ...) {ADDRESS, "weapon_births", NAME, entryOf<x32::CC_THISCALL, &__VA_ARGS__>()}
x32::Rep rows[] = {
    ROW(0x6E22D0, "newShotPart", newShotPart), ROW(0x6E2670, "newBomb", newBomb), ROW(0x6FC960, "newDepthCharge", newDepthCharge), ROW(0x856050, "newTorpedo", newTorpedo),
    ROW(0x6FE950, "newDummyKamikaze", newDummyKamikaze), ROW(0x70CAE0, "newFlakShell", newFlakShell),
    ROW(0x728960, "newGunBase", newGunBase), ROW(0x72E510, "newGun", newGun), ROW(0x730B80, "newFixedGun", newFixedGun), ROW(0x6FDDA0, "newTurningGun", newTurningGun),
    ROW(0x730E80, "newRapidTurningGun", newRapidTurningGun), ROW(0x6E3C00, "newBombRack", newBombRack), ROW(0x6E42D0, "newMultipleBombRack", newMultipleBombRack),
    ROW(0x6EC640, "newCatapult", newCatapult), ROW(0x6FDED0, "newSingleTurningGun", newSingleTurningGun), ROW(0x6FDFC0, "newDepthChargeRack", newDepthChargeRack), ROW(0x6FF3F0, "newDummy", newDummy),
    ROW(0x7D7720, "newLevelBomber", newLevelBomber), ROW(0x951B60, "newDiveBomber", newDiveBomber), ROW(0x951C40, "newTorpedoBomber", newTorpedoBomber),
    ROW(0x951D20, "newKamikaze", newKamikaze), ROW(0x857CD0, "newTorpedoBoat", newTorpedoBoat),

    ROW(0x6E08F0, "makeBombRack", make<newBombRack, 0x514>), ROW(0x6E0970, "makeMultipleBombRack", make<newMultipleBombRack, 0x688>), ROW(0x6EC860, "makeCatapult", make<newCatapult, 0x4D8>),
    ROW(0x731C80, "makeFixedGun", makeNamed<newFixedGun, 0x480>), ROW(0x731D50, "makeRapidTurningGun", makeNamed<newRapidTurningGun, 0x4D0>),
    ROW(0x731E20, "makeSingleTurningGun", makeNamed<newSingleTurningGun, 0x4D8>), ROW(0x6FE390, "makeDepthChargeRack", makeNamed<newDepthChargeRack, 0x4DC>),
    ROW(0x956240, "makeKamikaze", makePlane<newKamikaze>), ROW(0x956390, "makeDiveBomber", makePlane<newDiveBomber>), ROW(0x9564E0, "makeTorpedoBomber", makePlane<newTorpedoBomber>),
    ROW(0x857E20, "makeTorpedoBoat", makeTorpedoBoat),

    ROW(0x442B90, "newGunClass", newGunClass), ROW(0x442C50, "newBombRackClass", newRackClassOf<0xCE4560>), ROW(0x442CE0, "newMultipleBombRackClass", newRackClassOf<0xCE459C>),
    ROW(0x442EC0, "newSingleTurningGunClass", newGunClassOf<0xCE4648>), ROW(0x442F50, "newDepthChargeRackClass", newGunClassOf<0xCE467C>),
    ROW(0x6EA200, "newKamikazeClass", newShotClassOf<0xCFA478, 17>), ROW(0x6EA260, "newBombClass", newShotClassWith<0xCFA4B0, 9, 0xD4>),
    ROW(0x6EA330, "newRocketClass", newShotClassWith<0xCFA4DC, 18, 0xD4>), ROW(0x6EA3A0, "newDepthChargeClass", newShotClassWith<0xCFA508, 11, 0xD4, 0xE8>),
    ROW(0x6EA470, "newFlakClass", newFlakClass), ROW(0x6EA4F0, "newTorpedoClass", newShotClassWith<0xCFA56C, 10, 0xD4, 0xD8>),
    ROW(0x6EA720, "newParatrooperClass", newShotClassWith<0xCFA604, 15, 0xD4, 0xF0, 0xF4>), ROW(0x6EA7F0, "newDummyKamikazeClass", newShotClassWith<0xCFA63C, 13, 0xD4>),
    ROW(0x951DE0, "newLevelBomberClass", newVehicleClassOf<calls::kNewPlaneClass, 0xD1A4F8, 0xD1A4F4>), ROW(0x951B40, "newDiveBomberClass", newVehicleClassOf<calls::kNewPlaneClass, 0xD19C70, 0xD19C6C>),
    ROW(0x951C20, "newTorpedoBomberClass", newVehicleClassOf<calls::kNewPlaneClass, 0xD19F4C, 0xD19F48>), ROW(0x951D00, "newKamikazeClassOfPlanes", newVehicleClassOf<calls::kNewPlaneClass, 0xD1A224, 0xD1A220>),
    ROW(0x963E40, "newTorpedoBoatClass", newVehicleClassOf<calls::kNewShipClass, 0xD1AE78, 0xD1AE74>),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::births
