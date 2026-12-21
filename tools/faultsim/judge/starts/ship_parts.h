// ship_parts.h (W1 20.12): a ship and the parts of it that have a 64-bit owner (own/ships: repair, leaks, wake, helm), with what the import of an owner asks for: lists with an order,
// arrays as long as the count says. The numbers are of the size the game has them in; the rest of the ship stays made-up.
#pragma once
#include "exe_call.h"
#include "unit_parts.h"
namespace ori {
constexpr u32 kShipBytes = 0x1300, kHelmAt = 0x838, kHelmBytes = 0x168, kRepairAt = 0xA20, kWakeAt = 0xBD0, kLeaksAt = 0x10D4, kRepairBytes = 0x78, kLeaksBytes = 0x40, kWakeBytes = 0x3DC;
inline float between(float low, float high) { return low + (high - low) * random(1001) / 1000.0f; }
// The judge's made-up object at `self`, long enough for `bytes` (what the judge learned about its words is kept).
inline u32 longEnough(u32 self, u32 bytes) {
    u32 have = 0;
    for (const Obj& o : g_obj) if (o.va == self) have = o.size;
    if (have >= bytes) return self;
    const u32 body = object(bytes);
    if (have) std::memcpy((void*)(uintptr_t)body, (const void*)(uintptr_t)self, have);
    return body;
}
inline void shipWords(u32 ship) {                                            // an entity with a place, a class and a life
    set(ship, VTAB); set(ship + 0x3C, 0u); setByte(ship + 0x5C, random(8) != 0); setByte(ship + 0x5D, random(8) == 0); setByte(ship + 0x60, random(8) == 0);
    setByte(ship + 0xC8, 1); crew_matrix(ship + 0xCC, crew_f(300.0f), crew_f(5.0f), crew_f(300.0f)); setByte(ship + 0x10C, 1); crew_matrix(ship + 0x110, 0, 0, 0);
    const u32 kind = object(0x900); set(ship + 0x538, kind);
    set(kind + 0x48, 1000.0f); set(kind + 0xA0, between(20.0f, 250.0f)); set(kind + 0xA4, between(5.0f, 30.0f)); set(kind + 0xB0, between(100.0f, 60000.0f)); setByte(kind + 0xD0, random(4) != 0);
}
inline u32 aShip() { const u32 ship = object(kShipBytes); shipWords(ship); return ship; }
// {allocator, first, last, room}: `count` of `room` places of `each` bytes, in the game's heap (a row may let them go)
inline u32 list(u32 at, u32 count, u32 room, u32 each) {
    const u32 first = room ? exe_new(room * each) : 0;
    set(at, 0u); set(at + 4, first); set(at + 8, first + count * each); set(at + 12, first + room * each);
    return first;
}
inline void exeString(u32 at, const char* t) { const u32 n = (u32)std::strlen(t), a = exe_new(n + 1); for (u32 i = 0; i <= n; ++i) setByte(a + i, (u8)t[i]); set(at, n); set(at + 4, a); }
inline void repairWords(u32 repair, u32 ship) {
    static const char* const names[] = {"EngineJam", "SteeringJam", "Explosion", "destroyed"};
    set(repair, ship);
    const u32 effects = list(repair + 4, 20, 20, 4);
    for (u32 i = 0; i < 3; ++i) if (random(2)) { const u32 effect = object(0x80); set(effect + 4, 2u); set(effects + 4 * random(20), effect); }
    const u32 count = random(4), failures = list(repair + 0x14, count, count + random(3), 16);
    for (u32 i = 0; i < count; ++i) { set(failures + 16 * i, random(9)); exeString(failures + 16 * i + 4, names[random(4)]); set(failures + 16 * i + 12, between(0.0f, 5.0f)); }
    set(repair + 0x24, random(6)); for (u32 at = 0x28; at < 0x34; at += 4) set(repair + at, between(0.1f, 3.0f)); for (u32 at = 0x34; at < 0x44; at += 4) set(repair + at, random(3) ? between(0.0f, 20.0f) : 0.0f);
    setByte(repair + 0x44, random(2)); setByte(repair + 0x45, random(2)); setByte(repair + 0x46, random(2));
}
inline void leakWords(u32 leaks, u32 ship) {
    const u32 count = 6, places = exe_new(12 * count);
    set(leaks + 0x10, ship); set(leaks + 0x14, count);
    for (u32 at : {0x18u, 0x1Cu}) { const u32 values = exe_new(4 * count); set(leaks + at, values); for (u32 i = 0; i < count; ++i) set(values + 4 * i, random(3) ? between(0.0f, 30.0f) : 0.0f); }
    set(leaks + 0x20, places); for (u32 i = 0; i < 3 * count; ++i) set(places + 4 * i, i % 3 == 1 ? 0.0f : crew_f(100.0f));
    set(leaks + 4, between(7.0f, 80.0f)); set(leaks + 8, between(1.0f, 50.0f)); set(leaks + 0xC, between(100.0f, 5000.0f)); setByte(leaks + 0x24, random(2));
    set(leaks + 0x28, random(4) ? between(0.0f, 100.0f) : 0.0f); set(leaks + 0x2C, random(4) ? between(0.0f, 60.0f) : 0.0f);
    set(leaks + 0x30, between(0.05f, 1.0f)); set(leaks + 0x34, between(5.0f, 100.0f)); set(leaks + 0x38, between(50.0f, 400.0f)); set(leaks + 0x3C, between(20.0f, 90.0f));
    set(0xE1AECC, between(0.5f, 3.0f));                                       // the exponent of the curve: initLeaks makes it from the settings
}
// 40 points of 24 bytes at +8 {place, heading, distance, turn}, a ring behind a ship that sails along z; current at +3C8, +3CC the last piece gets shorter, +3D0 an offset that fades
inline void wakeWords(u32 wake) {
    const u32 current = random(40); const float x = crew_f(300.0f), z = crew_f(300.0f);
    set(wake + 4, exe_new(0x1C));
    for (u32 i = 0; i < 40; ++i) {
        const u32 point = wake + 8 + 24 * ((current + 40 - i) % 40);
        set(point, x + crew_f(3.0f)); set(point + 4, 0.0f); set(point + 8, z - 50.0f * i); set(point + 12, between(0.0f, 6.28f)); set(point + 16, i ? 50.0f : between(0.0f, 50.0f)); set(point + 20, crew_f(0.5f));
    }
    set(wake + 0x3C8, current); setByte(wake + 0x3CC, random(2));
    for (u32 at = 0x3D0; at < 0x3DC; at += 4) set(wake + at, random(2) ? crew_f(20.0f) : 0.0f);
}
// the orders to the engine and the rudder: a ring of 10 (32 bytes each), the one in use at +140, the last written at +144
inline void orderWords(u32 at) { for (u32 i = 0; i < 2; ++i) set(at + 4 * i, crew_f(1.0f)); }
inline void helmWords(u32 helm) {
    for (u32 i = 0; i < 80; ++i) if (*(u32*)(uintptr_t)(helm + 4 * i) > 1) set(helm + 4 * i, crew_f(2.0f));
    for (u32 i = 0; i < 10; ++i) { setByte(helm + 32 * i + 8, random(2)); setByte(helm + 32 * i + 0x1C, random(2)); }
    set(0xE0B51C, random(10));                                               // how many steps a late order may go back
    set(helm + 0x140, random(10)); set(helm + 0x144, random(10)); for (u32 at : {0x148u, 0x14Cu, 0x15Cu, 0x160u}) set(helm + at, crew_f(1.0f));
    setByte(helm + 0x150, random(2)); setByte(helm + 0x164, random(2)); set(helm + 0x154, between(0.1f, 5.0f)); set(helm + 0x158, between(0.1f, 5.0f));
}
}
