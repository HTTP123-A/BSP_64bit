// births.cpp - new shots, guns, racks, planes and boats, and the classes that describe them.
// A thing of the game has several tables of functions, one for each part it is built from. A birth runs the birth of the kind below it, then puts in its own tables and first values.
#include <cstring>
#include "../../shared/containers.h"
#include "../../shared/memory.h"

namespace weapons::births {
using namespace game;
namespace calls {
constexpr u32 kNewOrdnance = 0x77EED0, kNewStep = 0x875890, kNewWeaponPart = 0x87B670, kNewGun = 0x72E510, kNewBullet = 0x6E7B00;
constexpr u32 kNewPlane = 0x7CFD20, kNewShip = 0x81ED40, kSetVehicleClass = 0x9553D0;
constexpr u32 kNewDeviceClass = 0x87C640, kNewShotClass = 0x6E8320, kNewPlaneClass = 0x7D1E50, kNewShipClass = 0x963380;
constexpr u32 kRandomBetween = 0xBD2F10;
constexpr u32 kWatcherTable = 0xCE75CC, kOwnerWatcherTable = 0xCF938C, kTargetWatcherTable = 0xCE3CF0, kSquadronWatcherTable = 0xCF6514, kShotTable = 0xCF93B0, kShotDecisionTable = 0xCFDEA0;
constexpr u32 kNextDummy = 0xE19ABC;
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
    putShotTables(bomb, {{0xCF9438, 0xCF941C, 0xCF9414, 0xCF9410, 0xCF9408, 0xCF95E0}, 0xCF93F0}, 42);
    at<u8>(bomb, 0x458) = 0;                                              // ?
    at<u8>(bomb, 0x459) = 1;                                              // visible
    at<float>(bomb, 0x45C) = -1.0f;
    at<s32>(bomb, 0x460) = -1;
    setRef(at<ShotPart>(bomb, 0x310).entity, static_cast<void*>(bomb));
    return bomb;
}
Object* newDepthCharge(Object* charge, u32 parent) {
    newBomb(charge, parent);
    putShotTables(charge, {{0xCFBA80, 0xCFBA64, 0xCFBA5C, 0xCFBA58, 0xCFBA50, 0xCFBA10}, 0xCFB9F8}, 44);
    return charge;
}
Object* newTorpedo(Object* torpedo, u32 parent) {
    newBomb(torpedo, parent);
    putShotTables(torpedo, {{0xD0C3E8, 0xD0C3CC, 0xD0C3C4, 0xD0C3C0, 0xD0C3B8, 0xD0C378}, 0xD0C35C}, 43);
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
    putShotTables(dummy, {{0xCFC910, 0xCFC8F4, 0xCFC8EC, 0xCFC8E8, 0xCFC8E0, 0xCFC8A0}, 0xCFC888}, 45);
    at<Watcher>(dummy, 0x468).construct(calls::kOwnerWatcherTable);
    at<Watcher>(dummy, 0x488).construct(calls::kTargetWatcherTable);
    s32& next = global<s32>(calls::kNextDummy);                           // numbers 0 .. 250, then again from 0
    at<s32>(dummy, 0x484) = next;
    next = next >= 250 ? 0 : next + 1;
    return dummy;
}
Object* newDummyKamikaze(Object* plane, u32 parent) {
    newDummy(plane, parent);
    putShotTables(plane, {{0xCFC698, 0xCFC67C, 0xCFC674, 0xCFC670, 0xCFC668, 0xCFC628}, 0xCFC610}, 47);
    return plane;
}
Object* newFlakShell(Object* shell) {
    call(calls::kNewBullet, shell);
    at<u32>(shell, 0) = 0xCFD5D0;
    at<u32>(shell, 0x10) = 0xCFD5B8;
    at<u32>(shell, 0x24) = 0xCFD5B0;
    at<u32>(shell, 0x170) = 0xCFD570;
    at<u32>(shell, 0x244) = 0xCFD554;
    at<s32>(shell, 0xC4) = 50;
    at<float>(shell, 0x284) = kNever;                                     // seconds until it bursts
    at<u8>(shell, 0x288) = 0;
    at<u32>(shell, 0x294) = 0;
    return shell;
}

// ---- guns and racks
Object* newGunBase(Object* gun, u32 parent) {
    call(calls::kNewWeaponPart, gun, {parent});
    putTables(gun, {0xCFDC58, 0xCFDC40, 0xCFDC38, 0xCFDC34, 0xCFDC2C, 0xCFDC14}, 30);
    return gun;
}
Object* newGun(Object* gun, u32 parent) {
    newGunBase(gun, parent);
    putTables(gun, {0xCFE0A8, 0xCFE08C, 0xCFE084, 0xCFE080, 0xCFE078, 0xCFE060}, 32);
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
    putTables(gun, {0xCFE308, 0xCFE2F0, 0xCFE2E8, 0xCFE2E4, 0xCFE2DC, 0xCFE2C4}, 33);
    return gun;
}
Object* newTurningGun(Object* gun, u32 parent) {
    newGun(gun, parent);
    putTables(gun, {0xCFBD20, 0xCFBD08, 0xCFBD00, 0xCFBCFC, 0xCFBCF4, 0xCFBCDC}, 34);
    at<u8>(gun, 0x490) = 0;
    for (u32 offset : {0x4BC, 0x4C0, 0x4C4, 0x4C8}) at<float>(gun, offset) = 0.0f;                                      // angles last heard from the other computer
    at<s32>(gun, 0x4CC) = -1;                                             // nothing heard yet
    return gun;
}
Object* newRapidTurningGun(Object* gun, u32 parent) {
    newTurningGun(gun, parent);
    putTables(gun, {0xCFE548, 0xCFE530, 0xCFE528, 0xCFE524, 0xCFE51C, 0xCFE504}, 35);
    return gun;
}
Object* newSingleTurningGun(Object* gun, u32 parent) {
    newTurningGun(gun, parent);
    putTables(gun, {0xCFBF58, 0xCFBF3C, 0xCFBF34, 0xCFBF30, 0xCFBF28, 0xCFBF10}, 36);
    return gun;
}
Object* newDepthChargeRack(Object* rack, u32 parent) {
    newSingleTurningGun(rack, parent);
    putTables(rack, {0xCFC190, 0xCFC178, 0xCFC170, 0xCFC16C, 0xCFC164, 0xCFC14C}, 39);
    at<u8>(rack, 0x4D8) = 0;
    return rack;
}
Object* newBombRack(Object* rack, u32 parent) {
    newGun(rack, parent);
    putTables(rack, {0xCF96A8, 0xCF9690, 0xCF9688, 0xCF9684, 0xCF967C, 0xCF9664}, 37);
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
    putTables(rack, {0xCF9918, 0xCF9900, 0xCF98F8, 0xCF98F4, 0xCF98EC, 0xCF98D4}, 38);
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
    putTables(catapult, {0xCFAAB8, 0xCFAA9C, 0xCFAA94, 0xCFAA90, 0xCFAA88, 0xCFAA70}, 40);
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
    return newPlane(plane, parent, {{0xD06638, 0xD06620, 0xD06618, 0xD06614, 0xD0660C, 0xD065F4}, 0xD065F0, 0xD065B0}, 16, 7);
}
Object* newDiveBomber(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{0xD19D28, 0xD19D10, 0xD19D08, 0xD19D04, 0xD19CFC, 0xD19CE4}, 0xD19CE0, 0xD19CA0}, 18, 8);
}
Object* newTorpedoBomber(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{0xD1A000, 0xD19FE8, 0xD19FE0, 0xD19FDC, 0xD19FD4, 0xD19FBC}, 0xD19FB8, 0xD19F78}, 17, 9);
}
Object* newKamikaze(Object* plane, u32 parent) {
    return newPlane(plane, parent, {{0xD1A2D8, 0xD1A2C0, 0xD1A2B8, 0xD1A2B4, 0xD1A2AC, 0xD1A294}, 0xD1A290, 0xD1A250}, 23, 12);
}
Object* newTorpedoBoat(Object* boat, u32 parent) {
    call(calls::kNewShip, boat, {parent});
    putUnitTables(boat, {{0xD0C648, 0xD0C630, 0xD0C628, 0xD0C624, 0xD0C61C, 0xD0C604}, 0xD0C600, 0xD0C5FC}, 14);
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
    at<u32>(cls, 0) = 0xCE4534;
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
Object* newFlakClass(Object* cls) { newShotClassOf<0xCFA53C, 16>(cls); at<s32>(cls, 0xD4) = -1; return cls; }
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
