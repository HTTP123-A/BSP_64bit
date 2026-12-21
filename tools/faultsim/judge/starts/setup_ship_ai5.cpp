#include "setup.h"
#include <initializer_list>

namespace ori::gun_fight {
static float angle() { return (int(random(6281)) - 3140) * 0.001f; }

static u32 unit() {
    const u32 ship = empty(0x1400);
    set(ship, VTAB);
    setByte(ship + 0x5C, 1);
    setByte(ship + 0xC8, 1);
    set(ship + 0xFC, angle() * 200);
    set(ship + 0x104, angle() * 200);
    set(ship + 0x494, float(random(1200)));
    return ship;
}

static u32 ring() {
    const u32 at = empty(0x14AC), brain = empty(0xC00), ship = unit();
    set(at, brain);
    set(brain + 0xAA8, ship);
    set(brain + 0xB20, random(4) ? unit() : 0u);
    for (u32 i = 0; i < 3; ++i) set(brain + 0xB2C + 4 * i, angle() * 500);
    for (u32 i = 0; i < 60; ++i) {
        const u32 slot = at + 4 + i * 0x4C;
        set(slot, ship);
        set(slot + 4, at);
        set(slot + 8, angle());
    }
    return at;
}
static u32 heading() { return ring() + 4 + random(60) * 0x4C; }

static u32 threat() {
    const u32 at = empty(0x124), other = unit();
    set(at + 0x14, random(5) ? other : 0u);
    if (!random(4)) setByte(other + 0x5D, 1);
    set(at + 0x108, angle());
    return at;
}
static u32 curve() {
    const u32 at = empty(240), count = random(61);
    for (u32 i = 0; i < count; ++i) set(at + 4 * i, angle() * 100);
    return at;
}

static void target(x32::Cpu& c, u32) { c.ecx = ring(); }
static void goal(x32::Cpu& c, u32) { c.ecx = ring(); arg(1) = empty(12); }
static void nearby(x32::Cpu& c, u32) {
    c.ecx = threat();
    arg(1) = fb(angle() * 200); arg(2) = 0; arg(3) = fb(angle() * 200); arg(4) = fb(300.0f);
}
static void refresh(x32::Cpu& c, u32) {
    c.ecx = threat();
    arg(1) = fb(0.1f); arg(2) = fb(angle() * 200); arg(3) = 0; arg(4) = fb(angle() * 200); arg(5) = empty(0x44);
}
static void broadside(x32::Cpu& c, u32) { c.ecx = heading(); arg(1) = fb(angle()); }
static void arc(x32::Cpu& c, u32) {
    c.ecx = heading();
    const u32 aim = empty(16);
    set(aim, angle()); set(aim + 4, float(1 + random(500)) / 1000);
    set(aim + 8, angle()); set(aim + 12, angle());
    arg(1) = aim;
}
static void profile(x32::Cpu& c, u32) { c.ecx = curve(); }
static void sample(x32::Cpu& c, u32) { c.ecx = curve(); arg(1) = fb(float(int(random(3800)) - 400)); }

struct Many {
    Many(std::initializer_list<u32> rows, Setup start) {
        for (u32 row : rows) g_hand = new HandSetup{row, start, g_hand};
    }
};
static Many targetRows({0x009E5E00, 0x009E5E30}, target);
static Many goalRows({0x009E6120}, goal);
static Many nearbyRows({0x009E6170}, nearby);
static Many refreshRows({0x009E6240}, refresh);
static Many broadsideRows({0x009E6400}, broadside);
static Many arcRows({0x009E6870}, arc);
static Many profileRows({0x009523B0, 0x009523C0, 0x00952530, 0x00954940}, profile);
static Many sampleRows({0x00955A40}, sample);
}  // namespace ori::gun_fight
