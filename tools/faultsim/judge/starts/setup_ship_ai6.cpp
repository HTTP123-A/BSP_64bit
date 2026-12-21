#include <cmath>
#include "unit_parts.h"

namespace ori::ship_ai6 {
static u32 squadron() {
    const u32 group = crew_entity(0x2000, 1, 0, 0, 0);
    set(group + 0x35C, object(0x1000));
    setByte(group + 0x369, random(2));
    set(group + 0x3CC, 1);
    set(group + 0x3D0, crew_entity(0x2000, 1, 20, 100, 50));
    set(group + 0x404, 0u); keep(group + 0x3CC, 0x20); keep(group + 0x404, 4);   // 21.12 (B10.107 9F6C80 9F8160 9F8470): a squadron the game could have: one plane, no home; the owner of SquadronRecord checks both, the filler was refused
    return group;
}
static u32 director() {
    const u32 d = empty(0x800);
    set(d, VTAB);
    set(d + 0x30, random(3));
    setByte(d + 0x3C, random(2));
    setByte(d + 0x3D, random(2));
    return d;
}
static void orders(x32::Cpu& c, u32) {
    const u32 t = c.ecx = object(64);
    set(t + 4, director());
    set(t + 8, squadron());
    for (u32 offset : {12u, 20u, 28u}) {
        set(t + offset, VTAB);
        set(t + offset + 4, t);
    }
    set(t + 44, t);
    set(t + 48, t + 20);
    set(t + 52, 0);
    for (u32 offset : {40u, 60u, 61u, 62u}) setByte(t + offset, random(2));
    arg(1) = fb(0.1f);
    answer(0x71BE40, random(2) ? 0xE08F28 : 0);
    answer(0x521EA0, 0);
}
static u32 target() {
    const u32 unit = crew_entity(0x2000, 2, crew_f(500), crew_f(100), crew_f(500));
    setByte(unit + 0x5D, !random(5));
    return unit;
}
static void aim(x32::Cpu& c, u32) {
    const u32 t = c.ecx = empty(116);
    set(t, VTAB);
    const u32 unit = random(3) ? target() : 0;
    set(t + 20, random(2) ? unit : 0);
    set(t + 24, unit);
    for (u32 i = 28; i < 116; i += 4) set(t + i, crew_f(5));
    setByte(t + 64, unit != 0);
    setByte(t + 65, random(2));
    set(t + 96, 0.01f * random(220));
    arg(1) = random(2) ? target() : 0;
    answer(slot(256), t + 84);
    answer(slot(72), t + 84);
}
static void makeOrders(x32::Cpu& c, u32) { c.ecx = object(64); arg(1) = director(); arg(2) = squadron(); }
static void endOrders(x32::Cpu& c, u32 self) { orders(c, self); arg(1) = 0; }
// The director has a running order: each kind the functions compare with, as objects of their own, and a target or a place.
static u32 pick(std::initializer_list<u32> values) { return values.begin()[random(u32(values.size()))]; }
static void sendTo(u32 goal, u32 unit) { setByte(goal, unit != 0); setByte(goal + 1, random(4) != 0); set(goal + 4, unit); for (u32 at : {8u, 16u}) set(goal + at, crew_f(800)); set(goal + 12, 0.0f); }
static void ordered(x32::Cpu& c, u32 self, std::initializer_list<u32> kinds) {
    orders(c, self);
    for (u32 order = 0xE08F18; order <= 0xE08FA0; order += 8) set(order, VTAB);
    const u32 t = c.ecx, d = *(u32*)(uintptr_t)(t + 4), group = *(u32*)(uintptr_t)(t + 8), unit = random(6) ? target() : 0, state = random(8) ? 1 + random(2) : 0;
    set(d + 0x30, state); set(d + 0x54, pick(kinds)); set(d + 0x188, pick(kinds));
    sendTo(d + 0x58, unit); sendTo(d + 0x18C, unit); sendTo(d + 0x17C - 0x18, 0);
    set(d + 0x1A4, 0); setByte(0xE17BF2, random(2));
    if (unit) { setByte(unit + 0x5E, !random(6)); set(unit + 0x54, 1 + random(2)); set(unit + 0x3CC, random(4)); for (u32 i = 0; i < 3; ++i) set(unit + 0x3D0 + 4 * i, target()); }
    const u32 leader = *(u32*)(uintptr_t)(group + 0x3D0); set(leader + 0x1B0, random(2) ? 8 : random(10)); set(leader + 0x184, random(3) ? 0 : 1); setByte(leader + 0xC24, random(2)); set(group + 0x370, random(4)); set(group + 0x54, 1);
    const u32 knowledge = empty(0x12A0); u32 last = knowledge + 0xDE8; const u32 count = random(5);
    for (u32 side = 0; side < 3; ++side) set(0xF874BC + 4 * side, knowledge);
    for (u32 i = 0; i < count; ++i) { const u32 contact = empty(0x10), record = empty(0x10); set(last, contact); last = contact + 4; set(contact + 8, record); set(record + 4, random(8) ? target() : 0u); }
    answer(slot(0xC), pick({0, 1, 1, 2, 3}));
    if (random(3)) answer(slot(0x140), 0);
    if (random(3) == 0) answer(slot(0x174), 0xE08F90);
}
static const std::initializer_list<u32> kAnyOrder = {0xE08F18, 0xE08F20, 0xE08F28, 0xE08F30, 0xE08F38, 0xE08F38, 0xE08F48, 0xE08F50, 0xE08F58, 0xE08F58, 0xE08F68, 0xE08F80, 0xE08F88, 0xE08F90, 0xE08FA0, 0xE08FA0};
static void running(x32::Cpu& c, u32 self) { ordered(c, self, kAnyOrder); arg(1) = fb(0.1f); }
static void onTheWay(x32::Cpu& c, u32 self) { ordered(c, self, {0xE08F68, 0xE08F80, 0xE08F88, 0xE08F58}); }
static void pickOne(x32::Cpu& c, u32 self) { running(c, self); c.ecx += 44; }
static void guarded(x32::Cpu& c, u32 self) { onTheWay(c, self); c.ecx += 28; arg(1) = target(); }
static void nearGuard(x32::Cpu& c, u32 self) {
    onTheWay(c, self); const u32 goal = arg(1) = empty(24); sendTo(goal, random(2) ? target() : 0u); arg(2) = fb(1.25f);
}
static void error(x32::Cpu& c, u32 self) {
    aim(c, self);
    arg(1) = object(12);
    for (u32 i = 0; i < 12; i += 4) set(arg(1) + i, crew_f(5));
}
static void update(x32::Cpu& c, u32 self) { aim(c, self); arg(1) = fb(0.1f); }
static void endAim(x32::Cpu& c, u32) { c.ecx = empty(116); arg(1) = 0; }
static void archive(x32::Cpu& c, u32 self) { aim(c, self); arg(1) = VTAB; arg(2) = empty(4); set(arg(2), 1 + random(3)); arg(3) = empty(256); set(arg(3), VTAB); answer(slot(12), 1); answer(slot(16), 1); }
static void load(x32::Cpu& c, u32 self) {                                    // three places, the wait, then the unit
    archive(c, self); c.ecx = empty(116);
    for (u32 i = 0; i < 4; ++i) fill(slot(16), 4, 0, fb(crew_f(5)), i);
    fill(slot(16), 4, 0, random(4) ? target() : 0u, 4);
}

static void registry(x32::Cpu& c, u32) {
    const u32 r = c.ecx = empty(20);
    const u32 count = 1 + random(12), first = empty(128);
    set(r + 8, first);
    set(r + 12, first + 8 * count);
    set(r + 16, first + 128);
    for (u32 i = 0; i < count; ++i) {
        set(first + 8 * i, text("move"));
        set(first + 8 * i + 4, object(64));
    }
    arg(1) = random(2) ? *(u32*)(uintptr_t)(first + random(count) * 8 + 4) : object(64);
}
static void addState(x32::Cpu& c, u32 self) { registry(c, self); arg(1) = text("wait"); arg(2) = object(64); }
static void stateArchive(x32::Cpu& c, u32 self) {
    registry(c, self);
    const u32 state = arg(1);
    arg(1) = object(8);
    set(arg(1) + 4, state);
    arg(2) = object(128);
    fill(slot(16), 4, 0, 0);
}
static void emptyRegistry(x32::Cpu& c, u32) { c.ecx = empty(20); arg(1) = 0; }

static void filter(x32::Cpu& c, u32 self) {
    orders(c, self);
    c.ecx += 28;
    arg(1) = target();
}
static void makeFilter(x32::Cpu& c, u32 self) {
    orders(c, self);
    arg(1) = c.ecx;
    c.ecx += 28;
}
static void attack(x32::Cpu& c, u32 self) { orders(c, self); arg(1) = target(); arg(2) = random(2); }
static void search(x32::Cpu& c, u32) {
    const u32 t = c.ecx = empty(64), d = director(), unit = target();
    set(t + 4, d);
    set(t + 8, unit);
    set(t + 12, d);
    set(t + 36, unit);
    set(t + 52, 1.0f);
    set(t + 56, crew_f(1));
    set(t + 60, crew_f(5));
    set(d + 0x24C, unit);
    arg(1) = fb(0.1f);
}
// the tick of a ship that looks for targets: a director with or without an order, enemies its side knows
static void ticks(x32::Cpu& c, u32 self) {
    ordered(c, self, {0u, 0u, 0xE08F68, 0xE08F60, 0xE08F28}); const u32 d = *(u32*)(uintptr_t)(c.ecx + 4), table = d;
    search(c, self); const u32 t = c.ecx, unit = *(u32*)(uintptr_t)(t + 8), best = random(3) ? target() : 0u;
    set(t + 4, table); set(t + 12, table); set(unit + 0x24C, table); setByte(d + 0x3D, random(6) != 0); setByte(d + 0x23C, random(2));
    set(t + 56, 0.05f * (int(random(6)) - 3)); set(t + 60, random(2) ? 3.4028235e+38f : crew_f(1)); setByte(t + 0x30, random(2)); set(unit + 0x184, random(6) ? 0 : 1); set(unit + 0x284, 0);
    set(t + 0x28, best); set(t + 0x2C, crew_f(1)); if (best && random(4) == 0) sendTo(d + 0x18C, best);
    if (random(2)) answer(slot(0x2C), random(2) ? best : 0u);
    if (random(2)) answer(0x9F5D30, 0);
}
static void makeSearch(x32::Cpu& c, u32 self) { search(c, self); arg(1) = *(u32*)(uintptr_t)(c.ecx + 4); }
static void endSearch(x32::Cpu& c, u32 self) { search(c, self); arg(1) = 0; }
// a search of forbidden zones that still holds: outlines (pieces a -> b, the land on the left) ahead of the ship, and a question for a free bearing
static u32 outline(float x, float z, float size, u32 nextList) {
    const u32 pieces = 3 + random(5), first = empty(int(pieces * 0x20)); const bool closed = random(2) != 0; const float turn = 0.1f * int(random(63));
    const auto corner = [&](u32 i, bool up) { const float at = turn + 6.2831853f * float(i % pieces) / float(pieces); return up ? z + size * std::sin(at) : x + size * std::cos(at); };
    for (u32 i = 0; i < pieces; ++i) {
        const u32 piece = first + i * 0x20; const bool last = i + 1 == pieces;
        set(piece, corner(i, false)); set(piece + 4, corner(i, true)); set(piece + 8, corner(i + 1, false)); set(piece + 12, corner(i + 1, true));
        set(piece + 0x10, !last ? piece + 0x20 : closed ? first : 0u); set(piece + 0x14, i ? piece - 0x20 : closed ? first + (pieces - 1) * 0x20 : 0u);
        set(piece + 0x18, last ? nextList : 0u); setByte(piece + 0x1C, last);
    }
    return first;
}
static void bearing(x32::Cpu& c, u32) {
    const u32 zones = c.ecx = empty(0x20), ask = arg(1) = empty(0x24);
    const float heading = 0.1f * int(random(63)), reach = 200.0f + 100.0f * int(random(20)), dx = std::cos(heading), dz = std::sin(heading);
    u32 list = 0;
    for (u32 i = 1 + random(3); i-- > 0;) {
        const float far_ = reach * 0.1f * int(2 + random(10)), aside = reach * 0.05f * (int(random(11)) - 5);
        list = outline(dx * far_ - dz * aside, dz * far_ + dx * aside, reach * 0.05f * int(1 + random(9)), list);
    }
    setByte(zones, 1); set(zones + 4, -9000.0f); set(zones + 8, -9000.0f); set(zones + 12, 9000.0f); set(zones + 16, 9000.0f);
    set(zones + 0x14, 2); set(zones + 0x18, list); set(zones + 0x1C, 2);
    set(ask + 8, dx); set(ask + 12, dz); set(ask + 0x10, random(4) ? 5.0f * int(random(20)) : 0.0f); set(ask + 0x14, random(4) ? 5.0f * int(random(20)) : 0.0f);
    set(ask + 0x18, reach); set(ask + 0x20, 2);
}
struct Many {
    Many(std::initializer_list<u32> rows, Setup fn) {
        for (u32 row : rows) g_hand = new HandSetup{row, fn, g_hand};
    }
};
static Many filters({0x009F7150, 0x009F72A0, 0x009F7BA0}, filter), atGuard({0x009F7F40}, guarded), makeGuard({0x009F7210}, makeFilter);
static Many choose({0x009F7810}, pickOne), command({0x009F6D60}, attack), guard({0x009F7FE0}, nearGuard);
static Many tickSearch({0x009F5DA0}, ticks), createSearch({0x009F6A20}, makeSearch), destroySearch({0x009F6170}, endSearch);
static Many useOrders({0x009F6DD0}, orders), choosesFilter({0x009F6C80}, onTheWay), runs({0x009F7C90, 0x009F8160, 0x009F8470}, running);
static Many freeBearing({0x009DC2E0}, bearing);
static Many createOrders({0x009F7590}, makeOrders), destroyOrders({0x009F7620}, endOrders);
static Many useAim({0x009FA260, 0x009FA350, 0x009FB190, 0x009FB200, 0x009FB5E0}, aim);
static Many setError({0x009FA380}, error), tick({0x009FADA0}, update), destroyAim({0x009FB3C0}, endAim);
static Many saveAim({0x009FACC0}, archive), loadAim({0x009FB3E0}, load);
static Many findState({0x00411350, 0x004113C0, 0x00411430}, registry), appendState({0x00411E70}, addState);
static Many archiveState({0x00411170, 0x00411450}, stateArchive), lifetime({0x004116D0, 0x00411810, 0x00411E20}, emptyRegistry);
}  // namespace ori::ship_ai6
