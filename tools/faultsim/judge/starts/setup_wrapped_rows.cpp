#include "ship_parts.h"
// 25.12: starts of rows of the table modules (src/game/*/<name>_game32.cpp), judged since judge/wraps.py. A made-up object has random words where the game has a count, a list or the helm's step
// number: the row then ran over all memory or our owner refused the import, and every case was red for the start, not for the code.
namespace ori {
namespace wrapped {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static u32 numbers(u32 count, float most) { const u32 a = object(4 * count + 16); for (u32 i = 0; i < count; ++i) set(a + 4 * i, crew_f(most)); return a; }
static u32 aShipWithScrews() {                                               // a ship with its helm, propeller points and spray effects
    const u32 ship = object(0x1400); shipWords(ship); helmWords(ship + kHelmAt);
    const u32 kind = *(u32*)(uintptr_t)(ship + 0x538), count = random(5);
    set(kind + 0x650, numbers(3 * 4, 30.0f)); set(kind + 0x654, count);
    for (u32 i = 0; i < 4; ++i) { set(ship + 0xA00 + 4 * i, random(4) ? object(0x100) : 0u); set(ship + 0xB44 + 4 * i, random(4) ? object(0x100) : 0u); }
    set(ship + 0xA10, crew_f(0.6f));
    const u32 game = object(0x2400); set(0xE188A8, game); set(game + 0x19F0, object(0x400));   // the sea
    return ship;
}
static u32 aNode() { return random(5) ? object(0x100) : 0u; }
static void spray(x32::Cpu& c, u32) { c.ecx = aShipWithScrews(); arg(1) = fb(between(0.0f, 0.1f)); }
static void screws(x32::Cpu& c, u32 self) {
    spray(c, self); const u32 ship = c.ecx, kind = *(u32*)(uintptr_t)(ship + 0x538);
    setByte(ship + 0x61, random(2)); set(ship + 0xFDC, crew_f(1.0f)); set(ship + 0xFC4, crew_f(1.0f)); set(ship + 0x1030, between(0.0f, 20.0f)); set(ship + 0x1088, crew_f(0.8f));
    set(kind + 0x69C, between(0.0f, 5.0f)); set(kind + 0x6A0, between(0.0f, 2.0f));
    for (u32 i = 0; i < 4; ++i) { set(ship + 0x106C + 4 * i, aNode()); set(ship + 0x108C + 4 * i, crew_f(20.0f)); if (i < 3) set(ship + 0x107C + 4 * i, aNode()); }
}
static Many s1({0x00834A70}, spray); static Many s2({0x00834E90}, screws);

static void cloth(x32::Cpu& c, u32) {                                        // FlagCloth: width +3C, height +40, forces +18, normals +1C
    const u32 flag = object(0x400), wide = 2 + random(5), high = 2 + random(5), points = wide * high; c.ecx = flag;
    set(flag + 4, points); set(flag + 0x3C, wide); set(flag + 0x40, high); set(flag + 0x18, numbers(3 * points, 1.0f)); set(flag + 0x1C, numbers(3 * points, 1.0f));
    for (u32 i = 0; i < 3; ++i) set(flag + 0x20 + 4 * i, crew_f(10.0f));
    for (u32 at = 0x44; at < 0x68; at += 4) set(flag + at, between(0.01f, 2.0f));
    arg(1) = numbers(3 * points, 5.0f); arg(2) = numbers(3 * points, 3.0f);
}
static Many s3({0x00709EF0}, cloth);
}
}
