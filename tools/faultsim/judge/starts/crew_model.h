// crew_model.h (crit5_1219b): a computer gun crew of the game with the unit it sits on, its gun, the gun's class / ammunition / shot, the target and the muzzle node, built from the C++ twin
// (own/weapons/gunners.h, aiming.h, game_types.h): enough that the crew step 00902920 (bulletCrewStep) and 009030C0 (shellCrewStep) run their aim code on the exe and on the C++ side the same.
// All pointers are made by the judge's arena (object()); the entities are "fresh" (world matrix and its inverse valid, identity axes), so the exe's refresh / inverse code does not run.
#pragma once
#include "setup.h"
namespace ori {
inline float crew_f(float lim) { return lim * ((int)random(2001) - 1000) / 1000.0f; }
inline void crew_matrix(u32 m, float x, float y, float z) { for (u32 i = 0; i < 16; ++i) set(m + 4 * i, 0.0f); set(m, 1.0f); set(m + 0x14, 1.0f); set(m + 0x28, 1.0f); set(m + 0x30, x); set(m + 0x34, y); set(m + 0x38, z); set(m + 0x3C, 1.0f); }
// an Entity (game_types.h): vtable, parent +3C, side +54, in the world +5C, dead +5D, dying +60, world fresh +C8 with matrix +CC, inverse fresh +10C with matrix +110
inline u32 crew_entity(u32 bytes, int side, float x, float y, float z) {
    const u32 e = object(bytes);
    set(e, VTAB); set(e + 0x3C, 0u); set(e + 0x54, side); setByte(e + 0x5C, 1); setByte(e + 0x5D, 0); setByte(e + 0x60, 0);
    setByte(e + 0xC8, 1); crew_matrix(e + 0xCC, x, y, z); setByte(e + 0x10C, 1); crew_matrix(e + 0x110, -x, -y, -z);
    return e;
}
struct CrewWorld { u32 unit, gun, target, node, shot; };
// the world around a crew: unit (own side 0, controlling player kNobody = the computer, a parent that lives), a gun on it, a target of the other side (nowhere near the unit), the timing singleton
inline CrewWorld crew_world(u32 crew, u32 gunAt, bool shell) {
    CrewWorld w{};
    const u32 parent = crew_entity(0x400, 0, 0, 0, 0);
    w.unit = crew_entity(0x800, 0, 0, 0, 0); set(w.unit + 0x3C, parent); set(w.unit + 0x1AC, 8u); set(w.unit + 0x634, random(8) ? 0u : 1u);
    w.target = crew_entity(0x1000, 1, crew_f(3000.0f), crew_f(300.0f), crew_f(3000.0f)); set(w.target + 0x3C, parent);
    if (random(8) == 0) setByte(w.target + 0x5D, 1);                                   // a dead target: the crew forgets it
    if (random(10) == 0) set(w.target + 0x54, 0);                                      // a friend: the crew forgets it
    const bool spin = random(3) == 0; for (u32 i = 0; i < 3; ++i) set(w.target + 0xAF8 + 4 * i, spin ? crew_f(1.0f) : 0.0f);   // plane: turning
    const float vmul = random(4) == 0 ? 0.0f : 30.0f; for (u32 i = 0; i < 3; ++i) fill(slot(0x34), 1, 4 * i, fb(crew_f(vmul)));   // velocityOf(target / unit), vtable slot +34
    for (u32 i = 0; i < 3; ++i) fill(slot(0x100), 1, 4 * i, fb(crew_f(10.0f)));                           // pointOnHull(target, &point ...), vtable slot +100: a point near the target's middle (a made-up callee leaves the out vector unwritten: stack garbage on each side)
    // gun
    w.gun = crew_entity(0x500, 0, crew_f(20.0f), crew_f(10.0f), crew_f(20.0f)); set(w.gun + 0x3F0, w.unit);
    const u32 cls = object(0x100), ammo = object(0x48); w.shot = object(0x100);
    setByte(cls + 0x95, random(3) == 0); set(cls + 0x74, ammo); set(cls + 0x88, 0.5f); set(cls + 0x8C, 0.5f);
    set(w.gun + 0x3F4, cls); set(w.gun + 0x3F8, ammo); set(ammo + 0x34, w.shot);
    set(w.shot + 0x50, random(5) == 0 ? 1.5f : 100.0f + 800.0f * random(1000) / 1000.0f);                   // speed (below 2: a gun that does not lead)
    set(w.shot + 0x58, random(2) ? 0.0f : 200.0f * random(1000) / 1000.0f);                                 // minRange
    set(w.shot + 0x60, 500.0f + 15000.0f * random(1000) / 1000.0f);                                         // range
    w.node = empty(0x200); set(w.node, VTAB); set(w.node + 0x5C, 2u); set(w.node + 0x30, 0u);              // the muzzle node: world fresh, place +120
    for (u32 i = 0; i < 3; ++i) set(w.node + 0x120 + 4 * i, crew_f(20.0f));
    set(w.gun + 0x3CC, w.node);
    // the mount the gun sits in (orderAngles 85ABA0: mountOf(gun) = [[unit + 538] + 94][gun + 38C], count at +98; 7F5FC0 reads its list of allowed angle ranges {+3C data, +40 count of 20 byte entries}: none = all allowed)
    const u32 ucls = empty(0x200), mounts = empty(16), mount = empty(0x80); set(mounts, mount); set(ucls + 0x94, mounts); set(ucls + 0x98, 1u); set(w.unit + 0x538, ucls); set(w.gun + 0x38C, 0u);
    set(w.gun + 0x480, crew_f(3.0f)); set(w.gun + 0x484, crew_f(1.0f)); set(w.gun + 0x488, crew_f(3.0f)); set(w.gun + 0x48C, crew_f(1.0f)); set(w.gun + 0x494, crew_f(3.0f)); set(w.gun + 0x498, crew_f(1.0f));
    set(w.gun + 0x474, shell ? crew_f(50.0f) : 0.0f); setByte(w.gun + 0x454, 0); setByte(w.gun + 0x490, 0); set(w.gun + 0x358, 0u);
    // the timing singleton of getSingleton 424C40 (+750 / +754 error against computer / player, +758 / +75C lead time)
    const u32 timing = empty(0x800); set(timing + 0x750, 0.5f + 0.01f * random(100)); set(timing + 0x754, 0.5f + 0.01f * random(100)); set(timing + 0x758, 0.01f * random(100)); set(timing + 0x75C, 0.01f * random(100)); set(0xF8753C, timing);
    // the crew: vtable of made-up slots (+38 forget the target, +44 the target), level, the ordered target {isUnit +38, unit +3C}, unit +50, gun, a skill class +30 (+4 = seconds) and a rest timer +54
    if (shell) { const u32 st = empty(32 * 8 + 32); for (u32 i = 0; i < 8; ++i) { set(st + 32 * i + 0xC, 0.5f * random(10)); set(st + 32 * i + 0x10, 0.5f + 0.1f * random(20)); set(st + 32 * i + 0x14, 0.5f + 0.1f * random(20)); set(st + 32 * i + 0x18, 0.01f * random(100)); } set(0xE1999C, st); }   // newError table (rows of 32 bytes)
    set(crew, VTAB); set(crew + 0x34, random(6)); setByte(crew + 0x38, random(12) ? 1 : 0); setByte(crew + 0x39, 0); set(crew + 0x3C, w.target); set(crew + 0x50, w.unit); set(crew + gunAt, w.gun);
    const u32 skill = empty(0x40); set(skill + 4, 1.0f + random(5)); set(crew + 0x30, skill); set(crew + 0x54, crew_f(3.0f));
    answer(slot(0x44), random(10) ? w.target : 0u);
    return w;
}
}
