// births.cpp - new shots, guns, racks, planes and boats, and the classes that describe them.
// A thing of the game has several tables of functions, one for each part it is built from. A birth runs the birth of the kind below it, then puts in its own tables and first values.
#include <cstring>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/containers.h"
#include "../../shared/memory.h"
#include "../../shared/views.h"
#include "../../exe/addresses.h"
#include "../object_kinds.h"

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons::births {
using namespace game;
namespace vt = game::exe::vtable;                                         // class tables (exe.tsv): Bomb, Bomb_at10 = the table at +0x10 ...
namespace {
constexpr float kNever = 3.40282347e+38f;
struct Object { u8 bytes[0x1200]; };                                      // anything; the longest one is a torpedo boat
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
template <class View> View& as(void* object) { return *static_cast<View*>(object); }

// ---- tables
struct Thing { union {                                                    // every thing of the game: its parts, each with a class table, and its kind
    u32 table;
    FIELD(0x10, u32, tableAt10); FIELD(0x24, u32, tableAt24); FIELD(0xC4, s32, kind); FIELD(0x170, u32, typeTable); FIELD(0x1E4, u32, sensedPartTable);
    FIELD(0x310, u32, partTableAt310); FIELD(0x38C, u32, unitTableAt38C); FIELD(0x72C, u32, unitTableAt72C);
}; };
struct ThingTables { u32 main, at10, at24, at170, at1E4, at310; };
void putTables(void* thing, const ThingTables& tables, s32 kind) {
    Thing& t = as<Thing>(thing);
    t.table = tables.main;
    t.tableAt10 = tables.at10;
    t.tableAt24 = tables.at24;
    t.typeTable = tables.at170;
    t.sensedPartTable = tables.at1E4;
    t.partTableAt310 = tables.at310;
    t.kind = kind;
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
    shot->table = exe::vtable::ShotPart;
    shot->waterTrail.address = shot->airTrail.address = 0;                // what lies there is old memory, nothing to let go
    shot->target.construct(exe::vtable::TargetWatcher);
    shot->owner.construct(exe::vtable::TargetWatcher);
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
struct Bomb { union {                                                     // the ordnance that every bomb, torpedo and dummy is built on
    FIELD(0x310, ShotPart, flight); FIELD(0x3DC, Ref<void>, self); FIELD(0x3E4, u32, stepTable);
    FIELD(0x458, u8, unknown458); FIELD(0x459, u8, isVisible); FIELD(0x45C, float, unknown45C); FIELD(0x460, s32, rackPlace);                // rackPlace ? the rack hears it back
}; };
struct Torpedo { union {
    FIELD(0x468, u8, unknown468); FIELD(0x47C, float, depth); FIELD(0x488, float, unknown488); FIELD(0x48C, Vec3, unknown48C); FIELD(0x498, float, unknown498);
    FIELD(0x49C, u8, unknown49C); FIELD(0x4E4, Watcher, target); FIELD(0x4FC, Watcher, unknownWatcher); FIELD(0x514, float, unknown514); FIELD(0x518, float, searchClock);
}; };
struct Dummy { union { FIELD(0x468, Watcher, target); FIELD(0x484, s32, number); FIELD(0x488, Watcher, unknownWatcher); }; };
struct FlakShell { union {
    FIELD(0x244, u32, partTableAt244); FIELD(0x284, float, burstSeconds); FIELD(0x288, u8, unknown288); FIELD(0x294, u32, unknown294);
}; };
struct OrdnanceTables { ThingTables thing; u32 step; };
void putShotTables(void* shot, const OrdnanceTables& tables, s32 kind) {
    putTables(shot, tables.thing, kind);
    as<Bomb>(shot).stepTable = tables.step;
}
Object* newBomb(Object* bomb, u32 parent) {
    call(exe::fn::ordnance::construct, bomb, {parent});
    Bomb& b = as<Bomb>(bomb);
    newShotPart(&b.flight);
    call(exe::fn::step::construct, &b.stepTable, {bomb, 0});
    putShotTables(bomb, {{vt::Bomb, vt::Bomb_at10, vt::Bomb_at24, vt::Bomb_at170, vt::Bomb_at1E4, vt::Bomb_at310}, vt::Bomb_step}, kinds::kBomb);
    b.unknown458 = 0;                                                     // ?
    b.isVisible = 1;
    b.unknown45C = -1.0f;
    b.rackPlace = -1;
    setRef(b.flight.entity, static_cast<void*>(bomb));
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
    Torpedo& t = as<Torpedo>(torpedo);
    t.target.construct(exe::vtable::EntityWatcherB);
    t.unknownWatcher.construct(exe::vtable::EntityWatcherC);
    t.unknown514 = 1.0f;
    t.searchClock = -callFloat(exe::fn::random::between, 1, {0, 1.0f});                                                     // not all look for targets in the same step ?
    as<Bomb>(torpedo).unknown458 = 0;
    t.unknown468 = 0;
    t.depth = -2.5f;                                                      // metres
    t.unknown488 = 0.0f;
    t.unknown48C = {1.0f, 1.0f, 1.0f};
    t.unknown498 = 0.0f;
    t.unknown49C = 0;
    setRef(as<Bomb>(torpedo).self, static_cast<void*>(torpedo));
    return torpedo;
}
Object* newDummy(Object* dummy, u32 parent) {                             // stands for another thing until that is there: a target, a mine ?
    newBomb(dummy, parent);
    putShotTables(dummy, {{vt::Dummy, vt::Dummy_at10, vt::Dummy_at24, vt::Dummy_at170, vt::Dummy_at1E4, vt::Dummy_at310}, vt::Dummy_step}, kinds::kDummy);
    Dummy& d = as<Dummy>(dummy);
    d.target.construct(exe::vtable::TargetWatcher);
    d.unknownWatcher.construct(exe::vtable::EntityWatcherC);
    constexpr s32 kLastDummyNumber = 250;                                 // numbers 0 .. 250, then again from 0
    s32& next = global<s32>(exe::var::nextDummy);
    d.number = next;
    next = next >= kLastDummyNumber ? 0 : next + 1;
    return dummy;
}
Object* newDummyKamikaze(Object* plane, u32 parent) {
    newDummy(plane, parent);
    putShotTables(plane, {{vt::DummyKamikaze, vt::DummyKamikaze_at10, vt::DummyKamikaze_at24, vt::DummyKamikaze_at170, vt::DummyKamikaze_at1E4, vt::DummyKamikaze_at310}, vt::DummyKamikaze_step}, kinds::kDummyKamikaze);
    return plane;
}
Object* newFlakShell(Object* shell) {
    call(exe::fn::bullet::construct, shell);
    constexpr s32 kFlakShellKind = 50;
    Thing& t = as<Thing>(shell);
    FlakShell& f = as<FlakShell>(shell);
    t.table = vt::FlakShell;
    t.tableAt10 = vt::FlakShell_at10;
    t.tableAt24 = vt::FlakShell_at24;
    t.typeTable = vt::FlakShell_at170;
    f.partTableAt244 = vt::FlakShell_at244;
    t.kind = kFlakShellKind;
    f.burstSeconds = kNever;                                              // seconds until it bursts
    f.unknown288 = 0;
    f.unknown294 = 0;
    return shell;
}

// ---- guns and racks
struct SentAngles { float nowYaw, nowPitch, wantedYaw, wantedPitch; };     // last heard from the other computer
using LoadingSeconds = float[40]; using PlaceUsed = u8[40]; using CatapultAngles = float[11];
struct Gun { union {
    FIELD(0x154, String, name); FIELD(0x324, s32, unknown324); FIELD(0x354, Ref<struct Class>, classAgain); FIELD(0x358, s32, failure);
    FIELD(0x3A8, u32, unknown3A8); FIELD(0x3AC, u32, unknown3AC); FIELD(0x3B0, u32, unknown3B0); FIELD(0x3C0, u32, mesh);
    FIELD(0x3D4, u32, barrelsFirst); FIELD(0x3D8, u32, barrelsLast); FIELD(0x3DC, u32, barrelsEnd);
    FIELD(0x3E4, u32, loadedEffectsFirst); FIELD(0x3E8, u32, loadedEffectsLast); FIELD(0x3EC, u32, loadedEffectsEnd);
    FIELD(0x3F4, Ref<struct Class>, cls); FIELD(0x3FC, s32, ammunitionIndex);
    FIELD(0x414, u32, reloadLeft); FIELD(0x418, u32, reloadTime); FIELD(0x41C, u32, shotOrder); FIELD(0x420, u32, shotOrderSteps);
    FIELD(0x424, u32, shotDecisionTable); FIELD(0x428, Ref<void>, shotDecisionOwner);                                    // the part that decides whether a shot is worth it
    FIELD(0x42C, u32, unknown42C); FIELD(0x430, u32, pendingFirst); FIELD(0x434, u32, pendingCount); FIELD(0x438, u32, unknown438);
    FIELD(0x43C, s32, groupSize); FIELD(0x440, s32, tracerPattern); FIELD(0x444, u32, patternPlace);
    FIELD(0x454, u8, triggerHeld); FIELD(0x458, Watcher, target); FIELD(0x470, u8, hasLoopedEffect); FIELD(0x474, float, lastShotTime);
    FIELD(0x478, float, triggerPause); FIELD(0x47C, u32, steadyFire); FIELD(0x490, u8, blocked); FIELD(0x4BC, SentAngles, sent); FIELD(0x4CC, s32, sentStep);
    FIELD(0x4D8, u8, unknown4D8);
}; };
struct BombRack { union {
    FIELD(0x480, float, unknown480); FIELD(0x484, s32, rounds); FIELD(0x488, s32, roundsWhenFull); FIELD(0x48C, float, loadSeconds); FIELD(0x490, float, loadSecondsFull);
    FIELD(0x494, float, unknown494); FIELD(0x498, u8, unknown498); FIELD(0x4F8, u8, unknown4F8);
    FIELD(0x5B4, LoadingSeconds, loading); FIELD(0x654, PlaceUsed, placeUsed); FIELD(0x67C, s32, hanging); FIELD(0x680, float, unknown680);   // multiple racks: 40 places
}; };
struct Catapult { union {
    FIELD(0x480, s32, stock); FIELD(0x484, s32, stockAgain); FIELD(0x488, u8, unknown488); FIELD(0x489, u8, unknown489); FIELD(0x48C, float, unknown48C);
    FIELD(0x490, s32, launch); FIELD(0x494, Watcher, squadron); FIELD(0x4AC, CatapultAngles, anglesAndSledge);
}; };
Object* newGunBase(Object* gun, u32 parent) {
    call(exe::fn::weaponPart::construct, gun, {parent});
    putTables(gun, {vt::GunBase, vt::GunBase_at10, vt::GunBase_at24, vt::GunBase_at170, vt::GunBase_at1E4, vt::GunBase_at310}, kinds::kGunBase);
    return gun;
}
Object* newGun(Object* gun, u32 parent) {
    newGunBase(gun, parent);
    putTables(gun, {vt::Gun, vt::Gun_at10, vt::Gun_at24, vt::Gun_at170, vt::Gun_at1E4, vt::Gun_at310}, kinds::kGun);
    Gun& g = as<Gun>(gun);
    g.unknown324 = 3;                                                     // ?
    g.failure = 0;
    g.unknown3A8 = g.unknown3AC = g.unknown3B0 = g.mesh = 0;
    g.barrelsFirst = g.barrelsLast = g.barrelsEnd = g.loadedEffectsFirst = g.loadedEffectsLast = g.loadedEffectsEnd = 0;                  // two empty lists
    g.cls.address = 0;
    g.reloadLeft = g.reloadTime = g.shotOrder = g.shotOrderSteps = 0;
    g.unknown42C = g.pendingFirst = g.pendingCount = g.unknown438 = g.patternPlace = g.steadyFire = 0;
    g.shotDecisionTable = exe::vtable::ShotDecision;
    setRef(g.shotDecisionOwner, static_cast<void*>(gun));
    g.ammunitionIndex = g.tracerPattern = -1;
    g.groupSize = 1;                                                      // guns in the group
    g.triggerHeld = g.hasLoopedEffect = 0;
    g.target.construct(exe::vtable::EntityWatcherB);
    g.lastShotTime = g.triggerPause = 0.0f;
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
    Gun& g = as<Gun>(gun);
    g.blocked = 0;
    g.sent = {};
    g.sentStep = -1;                                                      // nothing heard yet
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
    as<Gun>(rack).unknown4D8 = 0;
    return rack;
}
Object* newBombRack(Object* rack, u32 parent) {
    newGun(rack, parent);
    putTables(rack, {vt::BombRack, vt::BombRack_at10, vt::BombRack_at24, vt::BombRack_at170, vt::BombRack_at1E4, vt::BombRack_at310}, kinds::kBombRack);
    constexpr float kLoadSeconds = 30.0f;
    BombRack& r = as<BombRack>(rack);
    r.unknown480 = -1.0f;
    r.rounds = r.roundsWhenFull = 1;
    r.loadSeconds = r.loadSecondsFull = kLoadSeconds;
    r.unknown494 = 0.0f;
    r.unknown498 = r.unknown4F8 = 0;
    return rack;
}
Object* newMultipleBombRack(Object* rack, u32 parent) {
    constexpr int kPlaces = 40;
    constexpr float kNotLoading = -99.0f;
    newBombRack(rack, parent);
    putTables(rack, {vt::MultipleBombRack, vt::MultipleBombRack_at10, vt::MultipleBombRack_at24, vt::MultipleBombRack_at170, vt::MultipleBombRack_at1E4, vt::MultipleBombRack_at310}, kinds::kMultipleBombRack);
    BombRack& r = as<BombRack>(rack);
    for (int i = 0; i < kPlaces; ++i) {
        r.loading[i] = kNotLoading;
        r.placeUsed[i] = 0;
    }
    r.hanging = 0;                                                        // rounds that hang there
    r.unknown680 = 0.0f;
    return rack;
}
Object* newCatapult(Object* catapult, u32 parent) {
    newGun(catapult, parent);
    putTables(catapult, {vt::Catapult, vt::Catapult_at10, vt::Catapult_at24, vt::Catapult_at170, vt::Catapult_at1E4, vt::Catapult_at310}, kinds::kCatapult);
    Catapult& c = as<Catapult>(catapult);
    c.stock = c.stockAgain = 0;                                           // planes in stock
    c.unknown488 = c.unknown489 = 0;
    c.unknown48C = 0.0f;
    c.launch = -1;                                                        // no launch
    c.squadron.construct(exe::vtable::SquadronWatcher);
    for (float& value : c.anglesAndSledge) value = 0.0f;
    return catapult;
}

// ---- planes and boats
struct UnitTables { ThingTables thing; u32 at38C, at72C; };
void putUnitTables(void* unit, const UnitTables& tables, s32 kind) {
    putTables(unit, tables.thing, kind);
    as<Thing>(unit).unitTableAt38C = tables.at38C;
    as<Thing>(unit).unitTableAt72C = tables.at72C;
}
struct Plane { union { FIELD(0x354, Ref<struct Class>, classAgain); FIELD(0x538, Counted<struct Class>, unitClass); FIELD(0xAAC, s32, role); }; };
Object* newPlane(Object* plane, u32 parent, const UnitTables& tables, s32 kind, s32 role) {
    call(exe::fn::plane::construct, plane, {parent, 0});
    putUnitTables(plane, tables, kind);
    as<Plane>(plane).role = role;                                         // ?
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
    call(exe::fn::ship::construct, boat, {parent});
    putUnitTables(boat, {{vt::TorpedoBoat, vt::TorpedoBoat_at10, vt::TorpedoBoat_at24, vt::TorpedoBoat_at170, vt::TorpedoBoat_at1E4, vt::TorpedoBoat_at310}, vt::TorpedoBoat_at38C, vt::TorpedoBoat_at72C}, kinds::kTorpedoBoat);
    return boat;
}

// ---- a class makes a thing of its kind
struct Class : CountedObject { u8 unknown08[0x54 - 8]; Ref<const char> name; };
template <auto BIRTH, u32 BYTES> Object* make(Class* cls, u32 parent) {   // guns and racks: they know their class in two places
    Object* device = static_cast<Object*>(allocate(BYTES));
    std::memset(device, 0, BYTES);
    BIRTH(device, parent);
    setRef(as<Gun>(device).cls, cls);
    setRef(as<Gun>(device).classAgain, cls);
    return device;
}
template <auto BIRTH, u32 BYTES> Object* makeNamed(Class* cls, u32 parent) {
    Object* device = make<BIRTH, BYTES>(cls, parent);
    as<Gun>(device).name.assign(cls->name ? cls->name.get() : "");
    return device;
}
template <auto BIRTH> Object* makePlane(Class* cls, u32 parent) {
    constexpr u32 kPlaneBytes = 3732;
    Object* plane = static_cast<Object*>(allocate(kPlaneBytes));
    std::memset(plane, 0, kPlaneBytes);
    BIRTH(plane, parent);
    as<Plane>(plane).unitClass.set(cls);
    setRef(as<Plane>(plane).classAgain, cls);
    return plane;
}
Object* makeTorpedoBoat(Class* cls, u32 parent) {
    constexpr u32 kBoatBytes = 4496;
    Object* boat = static_cast<Object*>(allocate(kBoatBytes));
    std::memset(boat, 0, kBoatBytes);
    newTorpedoBoat(boat, parent);
    call(exe::fn::unit::setVehicleClass, boat, {cls});
    setRef(as<Plane>(boat).classAgain, cls);                              // the same place in every unit
    return boat;
}

// ---- new classes
struct GunClass { union {
    FIELD(0x70, u32, unknown70); FIELD(0x74, u32, ammunition); FIELD(0x78, u32, unknown78); FIELD(0x7C, u32, unknown7C); FIELD(0x80, s32, category);
    FIELD(0x9C, u32, muzzlesFirst); FIELD(0xA0, u32, muzzlesLast); FIELD(0xA4, u32, muzzlesEnd);
    FIELD(0xBC, u32, barrelPlacesFirst); FIELD(0xC0, u32, barrelPlacesLast); FIELD(0xC4, u32, barrelPlacesEnd);
}; };
struct ShotClass { union { FIELD(8, s32, shotKind); FIELD(0xD4, s32, unknownD4); }; };
struct VehicleClass { union { FIELD(0x6C, u32, partTableAt6C); }; };
Object* newGunClass(Object* cls) {
    call(exe::fn::deviceClass::construct, cls);
    as<Thing>(cls).table = game::exe::vtable::GunClass;
    GunClass& c = as<GunClass>(cls);
    c.unknown70 = c.ammunition = c.unknown78 = c.unknown7C = 0;
    c.muzzlesFirst = c.muzzlesLast = c.muzzlesEnd = c.barrelPlacesFirst = c.barrelPlacesLast = c.barrelPlacesEnd = 0;                    // two empty lists
    return cls;
}
constexpr s32 kBombRackCategory = 10;
template <u32 TABLE> Object* newGunClassOf(Object* cls) { newGunClass(cls); as<Thing>(cls).table = TABLE; return cls; }
template <u32 TABLE> Object* newRackClassOf(Object* cls) { newGunClassOf<TABLE>(cls); as<GunClass>(cls).category = kBombRackCategory; return cls; }
template <u32 TABLE, s32 SHOT_KIND> Object* newShotClassOf(Object* cls) {
    call(exe::fn::shotClass::makeBullet, cls);
    as<Thing>(cls).table = TABLE;
    as<ShotClass>(cls).shotKind = SHOT_KIND;
    return cls;
}
template <u32 TABLE, s32 SHOT_KIND, u32... EMPTY> Object* newShotClassWith(Object* cls) {                               // EMPTY: fields that begin with 0
    newShotClassOf<TABLE, SHOT_KIND>(cls);
    ((at<u32>(cls, EMPTY) = 0), ...);
    return cls;
}
Object* newFlakClass(Object* cls) { newShotClassOf<game::exe::vtable::FlakClass, 16>(cls); as<ShotClass>(cls).unknownD4 = -1; return cls; }
template <u32 BASE, u32 TABLE, u32 TABLE6C> Object* newVehicleClassOf(Object* cls) {
    call(BASE, cls);
    as<Thing>(cls).table = TABLE;
    as<VehicleClass>(cls).partTableAt6C = TABLE6C;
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
    ROW(0x951DE0, "newLevelBomberClass", newVehicleClassOf<exe::fn::planeClass::construct, 0xD1A4F8, 0xD1A4F4>), ROW(0x951B40, "newDiveBomberClass", newVehicleClassOf<exe::fn::planeClass::construct, 0xD19C70, 0xD19C6C>),
    ROW(0x951C20, "newTorpedoBomberClass", newVehicleClassOf<exe::fn::planeClass::construct, 0xD19F4C, 0xD19F48>), ROW(0x951D00, "newKamikazeClassOfPlanes", newVehicleClassOf<exe::fn::planeClass::construct, 0xD1A224, 0xD1A220>),
    ROW(0x963E40, "newTorpedoBoatClass", newVehicleClassOf<exe::fn::shipClass::construct, 0xD1AE78, 0xD1AE74>),
};
extern "C" const x32::Fn k3a_00442B90 = (entryOf<x32::CC_THISCALL, &newGunClass>()); extern "C" void k3_00442B90(x32::Cpu& c) { k3a_00442B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00442EC0 = (entryOf<x32::CC_THISCALL, &newGunClassOf<::game::exe::var::rdata::rdata_CE4648>>()); extern "C" void k3_00442EC0(x32::Cpu& c) { k3a_00442EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E22D0 = (entryOf<x32::CC_THISCALL, &newShotPart>()); extern "C" void k3_006E22D0(x32::Cpu& c) { k3a_006E22D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FE950 = (entryOf<x32::CC_THISCALL, &newDummyKamikaze>()); extern "C" void k3_006FE950(x32::Cpu& c) { k3a_006FE950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D7720 = (entryOf<x32::CC_THISCALL, &newLevelBomber>()); extern "C" void k3_007D7720(x32::Cpu& c) { k3a_007D7720(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::births
extern "C" const x32::Fn k3a_006E2670 = &x32::FnT<decltype(&::weapons::births::newBomb)>::adapt<x32::CC_THISCALL, &::weapons::births::newBomb>; extern "C" void k3_006E2670(x32::Cpu& c) { k3a_006E2670(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006FF3F0 = &x32::FnT<decltype(&::weapons::births::newDummy)>::adapt<x32::CC_THISCALL, &::weapons::births::newDummy>; extern "C" void k3_006FF3F0(x32::Cpu& c) { k3a_006FF3F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00442C50 = &x32::FnT<decltype(&::weapons::births::newRackClassOf<13518176>)>::adapt<x32::CC_THISCALL, &::weapons::births::newRackClassOf<13518176>>; extern "C" void k3_00442C50(x32::Cpu& c) { k3a_00442C50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00442CE0 = &x32::FnT<decltype(&::weapons::births::newRackClassOf<13518236>)>::adapt<x32::CC_THISCALL, &::weapons::births::newRackClassOf<13518236>>; extern "C" void k3_00442CE0(x32::Cpu& c) { k3a_00442CE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00442F50 = &x32::FnT<decltype(&::weapons::births::newGunClassOf<13518460>)>::adapt<x32::CC_THISCALL, &::weapons::births::newGunClassOf<13518460>>; extern "C" void k3_00442F50(x32::Cpu& c) { k3a_00442F50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00951B40 = &x32::FnT<decltype(&::weapons::births::newVehicleClassOf<8199760,13737072,13737068>)>::adapt<x32::CC_THISCALL, &::weapons::births::newVehicleClassOf<8199760,13737072,13737068>>; extern "C" void k3_00951B40(x32::Cpu& c) { k3a_00951B40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00951C20 = &x32::FnT<decltype(&::weapons::births::newVehicleClassOf<8199760,13737804,13737800>)>::adapt<x32::CC_THISCALL, &::weapons::births::newVehicleClassOf<8199760,13737804,13737800>>; extern "C" void k3_00951C20(x32::Cpu& c) { k3a_00951C20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00951D00 = &x32::FnT<decltype(&::weapons::births::newVehicleClassOf<8199760,13738532,13738528>)>::adapt<x32::CC_THISCALL, &::weapons::births::newVehicleClassOf<8199760,13738532,13738528>>; extern "C" void k3_00951D00(x32::Cpu& c) { k3a_00951D00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00951DE0 = &x32::FnT<decltype(&::weapons::births::newVehicleClassOf<8199760,13739256,13739252>)>::adapt<x32::CC_THISCALL, &::weapons::births::newVehicleClassOf<8199760,13739256,13739252>>; extern "C" void k3_00951DE0(x32::Cpu& c) { k3a_00951DE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00963E40 = &x32::FnT<decltype(&::weapons::births::newVehicleClassOf<9843584,13741688,13741684>)>::adapt<x32::CC_THISCALL, &::weapons::births::newVehicleClassOf<9843584,13741688,13741684>>; extern "C" void k3_00963E40(x32::Cpu& c) { k3a_00963E40(c); }   // K3 direct target (batch 6: adapter of this module)
