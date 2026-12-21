// weapon_bodies.h (W1 20.12): the bodies of the game that hold a gun or a shot, with the words by which the game knows them. Gun and Projectile have 64-bit owners (own/weapons/gun_bridge.cpp,
// projectile_bridge.cpp) whose import refuses everything that is no gun or no shot of a live body. A made-up object has a table of made-up functions, so EVERY case of their 98 rows was
// INVALID-INPUT. Here the made-up object gets what the exe's constructor writes into it: the tables of its class (body and parts) and the links back to the body; all else stays made-up.
// The tables are read off the exe's constructors (72E510, 730B80, 6FDDA0, 730E80, 6FDED0, 6FDFC0, 6E3C00, 6E42D0, 6EC640; 6E2670 .. 7CFD20), NOT taken from the C++: a class
// missing in the C++ shows as invalid input.
#pragma once
#include "exe_call.h"
#include "unit_parts.h"
namespace ori {
struct GunClassTables { u32 body, at10, at24, at170, at1E4, at310; };
constexpr GunClassTables kGunClasses[] = {
    {0xCFE0A8, 0xCFE08C, 0xCFE084, 0xCFE080, 0xCFE078, 0xCFE060},   // 0 a gun of its own class (72E510)
    {0xCFE308, 0xCFE2F0, 0xCFE2E8, 0xCFE2E4, 0xCFE2DC, 0xCFE2C4},   // 1 fixed
    {0xCFBD20, 0xCFBD08, 0xCFBD00, 0xCFBCFC, 0xCFBCF4, 0xCFBCDC},   // 2 turning
    {0xCFE548, 0xCFE530, 0xCFE528, 0xCFE524, 0xCFE51C, 0xCFE504},   // 3 rapid turning
    {0xCFBF58, 0xCFBF3C, 0xCFBF34, 0xCFBF30, 0xCFBF28, 0xCFBF10},   // 4 single turning
    {0xCFC190, 0xCFC178, 0xCFC170, 0xCFC16C, 0xCFC164, 0xCFC14C},   // 5 depth charge rack
    {0xCF96A8, 0xCF9690, 0xCF9688, 0xCF9684, 0xCF967C, 0xCF9664},   // 6 bomb rack
    {0xCF9918, 0xCF9900, 0xCF98F8, 0xCF98F4, 0xCF98EC, 0xCF98D4},   // 7 multiple bomb rack
    {0xCFAAB8, 0xCFAA9C, 0xCFAA94, 0xCFAA90, 0xCFAA88, 0xCFAA70},   // 8 catapult
};
constexpr u32 kGunBytes = 0x700, kShotDecision = 0xCFDEA0;
inline void gunIdentity(u32 gun, u32 kind) {
    const GunClassTables& t = kGunClasses[kind];
    set(gun, t.body); set(gun + 0x10, t.at10); set(gun + 0x24, t.at24); set(gun + 0x170, t.at170); set(gun + 0x1E4, t.at1E4); set(gun + 0x310, t.at310);
    set(gun + 0x424, kShotDecision); set(gun + 0x428, gun);
}
inline u32 oneOf(std::initializer_list<u32> kinds) { return kinds.begin()[random((u32)kinds.size())]; }
inline u32 anyGun(std::initializer_list<u32> kinds) { const u32 gun = object(kGunBytes); gunIdentity(gun, oneOf(kinds)); return gun; }

// [E1AEA0]: the world's list of counted objects {.., items, count, room}; the end of every entity takes its object +168 out of it (925780). Made-up runs have no world: the exe faults there.
inline void worldListWith(u32 entity) {
    const u32 world = empty(0x40), items = empty(32), count = 1 + random(4), place = random(count);
    for (u32 i = 0; i < count; ++i) set(items + 4 * i, i == place ? *(u32*)(uintptr_t)(entity + 0x168) : object(0x40));
    set(world + 4, items); set(world + 8, count); set(world + 12, 8u); set(0xE1AEA0, world);
}
// The entity enters a world of its own through the game's own function (9258F0): the world's lists {first, last, count} at [+4] (all) and [+8] (without a parent), and the list of its parent.
inline void enterWorld(u32 entity, u32 parent) {
    const u32 world = empty(0x40), place = empty(0x40); set(world + 4, empty(16)); set(world + 8, empty(16)); crew_matrix(place, 1.0f, 2.0f, 3.0f);
    if (parent) for (u32 at : {0x48u, 0x4Cu, 0x50u}) set(parent + at, 0u);
    exe_call(0x9258F0, entity, 0, {parent, world, place}); worldListWith(entity);
}
// A gun as the exe builds it (its own constructor, run before the case) with what its unit, its class and its ammunition give it: one that can pass canFire, fire, reload and end.
// 0 when the constructor does not return: the caller keeps the made-up object.
inline u32 builtGun(u32 kind, bool bare = false) {                             // bare: nothing but the constructor, for the rows that end it
    constexpr u32 kConstructors[] = {0x72E510, 0x730B80, 0x6FDDA0, 0x730E80, 0x6FDED0, 0x6FDFC0, 0x6E3C00, 0x6E42D0, 0x6EC640};
    const u32 gun = exe_new(kGunBytes); bool ok = false;
    exe_call(kConstructors[kind], gun, 0, {0u}, &ok);
    if (!ok) return 0;
    if (bare) { enterWorld(gun, 0); return gun; }
    const u32 unit = crew_entity(0x1300, 0, 0, 0, 0), cls = object(0x200), shot = object(0x200), ammunition = empty(2 * 0x48), barrels = 1 + random(3);
    const float seconds[] = {-1.0f, 0.0f, 0.05f, 2.0f};
    set(unit + 0x6F8, seconds[random(4)]); set(unit + 0x6FC, seconds[random(4)]); setByte(unit + 0x720, random(8) == 0); set(unit + 0x3C, 0u); enterWorld(gun, unit);
    setByte(gun + 0x5C, 1); setByte(gun + 0xC8, 1); crew_matrix(gun + 0xCC, crew_f(20.0f), random(6) ? 5.0f : -3.0f, crew_f(20.0f)); setByte(gun + 0x10C, 1); crew_matrix(gun + 0x110, 0, 0, 0);
    set(cls + 0x74, ammunition); set(cls + 0x78, 2u); set(cls + 0x80, random(10)); set(cls + 0xC8, 0u); set(cls + 0xA8, 0.0f);
    set(shot + 8, random(18)); set(shot + 0x50, 100.0f); set(shot + 0x58, 0.0f); set(shot + 0x60, 5000.0f);
    for (u32 i = 0; i < 2; ++i) { const u32 a = ammunition + 0x48 * i; set(a + 4, 0.01f); set(a + 0x28, 2.0f); set(a + 0x2C, 4.0f); set(a + 0x30, 0.1f); set(a + 0x34, i || random(8) ? shot : 0u); }
    const u32 places = empty(12 * barrels); set(cls + 0x9C, places); set(cls + 0xA0, places + 12 * barrels); set(cls + 0xA4, places + 12 * barrels);
    const u32 left = exe_new(4 * barrels), whole = exe_new(4 * barrels);
    for (u32 i = 0; i < barrels; ++i) { set(left + 4 * i, seconds[random(4)]); set(whole + 4 * i, 3.0f); }
    set(gun + 0x354, cls); set(gun + 0x3F4, cls); set(gun + 0x3F0, unit); set(gun + 0x3F8, ammunition); set(gun + 0x3FC, 0u); set(gun + 0x414, left); set(gun + 0x418, whole);
    set(gun + 0x448, barrels); set(gun + 0x44C, random(barrels)); set(gun + 0x450, seconds[random(4)]); setByte(gun + 0x454, random(2)); setByte(gun + 0x3B8, random(8) == 0);
    set(gun + 0x420, random(4)); set(gun + 0x478, seconds[random(4)]);
    const u32 node = empty(0x200); set(node, VTAB); set(node + 0x5C, 2u); crew_matrix(node + 0xF0, 1.0f, 2.0f, 3.0f); set(gun + 0x3BC, node); set(gun + 0x3C8, node); set(gun + 0x3CC, node);
    if (kind == 6 || kind == 7) {                                              // rounds that hang there, as objects
        const u32 rounds = random(4); u32 at = gun + 0x48;
        for (u32 i = 0; i < random(3); ++i) { const u32 part = crew_entity(0x600, 0, 0, 5.0f, 0); set(at, part); set(part + 0x44, 0u); set(part + 0x3C, gun); at = part + 0x44; }
        set(gun + 0x484, rounds); set(gun + 0x488, rounds + random(3)); setByte(gun + 0x498, random(2)); set(gun + 0x494, seconds[random(4)]); set(gun + 0x490, seconds[random(4)]);
        if (kind == 7) { for (u32 i = 0; i < rounds; ++i) set(gun + 0x514 + 4 * random(40), crew_entity(0x600, 0, 0, 5.0f, 0)); for (u32 i = 0; i < 3; ++i) set(gun + 0x5B4 + 4 * random(40), seconds[random(4)]); set(gun + 0x67C, rounds); set(gun + 0x680, random(2) ? 999.0f : seconds[random(4)]); set(gun + 0x684, rounds); }
    }
    if (kind == 8) { set(gun + 0x480, random(3)); setByte(gun + 0x488, random(2)); set(gun + 0x48C, crew_f(1.0f)); }
    if (kind >= 2 && kind <= 5) { for (u32 at : {0x480u, 0x484u, 0x488u, 0x48Cu, 0x494u, 0x498u}) set(gun + at, crew_f(1.0f)); setByte(gun + 0x4D4, random(2)); }
    return gun;
}

struct ShotBody { u32 offset, body, shot, bytes; };                          // the shot lies at body + offset
constexpr ShotBody kShotBodies[] = {
    {0x170, 0xCF9DF0, 0xCF9D90, 0x300}, {0x170, 0xCFD5D0, 0xCFD570, 0x300},  // 0 bullet, 1 flak shell
    {0x310, 0xCF9438, 0xCF95E0, 0x600}, {0x310, 0xCFBA80, 0xCFBA10, 0x600}, {0x310, 0xD0C3E8, 0xD0C378, 0x600},   // 2 bomb, 3 depth charge, 4 torpedo
    {0x310, 0xCFC910, 0xCFC8A0, 0x600}, {0x310, 0xCFC698, 0xCFC628, 0x600}, {0x310, 0xCFCB48, 0xCFCAD8, 0x600}, {0x310, 0xCFD018, 0xCFCFA8, 0x600},   // 5..8 dummies: plain, kamikaze, submarine, target
    {0x310, 0xD05060, 0xD04FF0, 0x600}, {0x310, 0xD090E8, 0xD09078, 0x600}, {0x310, 0xD0D130, 0xD0D0C0, 0x600},   // 9 paratrooper, 10 rocket, 11 mine
    {0x72C, 0xD05F20, 0xD06130, 0x1200}, {0x72C, 0xD00070, 0xCFFFE8, 0x1200}, {0x72C, 0xD00308, 0xD00280, 0x1200}, {0x72C, 0xD0BA80, 0xD0B9F8, 0x1200},   // 12 plane, 13..15 recon planes
    {0x72C, 0xD06920, 0xD06898, 0x1200}, {0x72C, 0xD06638, 0xD065B0, 0x1200}, {0x72C, 0xD19D28, 0xD19CA0, 0x1200}, {0x72C, 0xD1A000, 0xD19F78, 0x1200}, {0x72C, 0xD1A2D8, 0xD1A250, 0x1200},   // 16 fighter, 17..19 bombers, 20 kamikaze
};
inline void shotIdentity(u32 body, const ShotBody& kind) { set(body, kind.body); set(body + kind.offset, kind.shot); set(body + kind.offset + 0xCC, body); }   // +CC: the entity the shot belongs to
// a shot as the exe builds it; 0 when the constructor of its base (bullet 6E7B00, bomb 6E2670, plane 7CFD20) does not return
inline u32 builtShot(const ShotBody& kind) {
    const u32 body = exe_new(kind.bytes); bool ok = false;
    if (kind.offset == 0x72C) { const u32 tuning = empty(0x6D0); for (u32 i = 1; i < 0x6D0 / 4; ++i) set(tuning + 4 * i, 0.1f * (1 + random(50))); set(0xF87440, tuning); }   // the numbers of the planes: the game reads them from a script (7E2A20)
    if (kind.offset == 0x170) exe_call(0x6E7B00, body, 0, {}, &ok); else if (kind.offset == 0x310) exe_call(0x6E2670, body, 0, {0u}, &ok); else exe_call(0x7CFD20, body, 0, {0u, 0u}, &ok);
    if (!ok) return 0;
    enterWorld(body, 0); shotIdentity(body, kind);
    const u32 shot = body + kind.offset; for (u32 i = 0; i < 6; ++i) set(shot + 0x78 + 4 * i, crew_f(1.0f)); setByte(shot + 0x90, random(2)); setByte(shot + 0x21, random(2)); set(shot + 0x94, random(2) ? 1.0f : 0.0f);
    return body;
}

// The judge's made-up object at `self`, inside a new object of `bytes` at `offset`: what the judge learned about the words of `self` is kept. At offset 0 an object that is large enough stays.
inline u32 bodyAround(u32 self, u32 offset, u32 bytes) {
    u32 have = 0;
    for (const Obj& o : g_obj) if (o.va == self) have = o.size;
    if (!offset && have >= bytes) return self;
    const u32 body = object(bytes), keep = std::min(have, bytes - offset);
    if (keep) std::memcpy((void*)(uintptr_t)(body + offset), (const void*)(uintptr_t)self, keep);
    return body;
}
}
