#include "setup.h"
// S3b 20.12 (Step 2a, the puffs of a cloud kind as a native object): the rows that walk the list of puffs (BC3430 sort, BC3930 light, BC33B0 quads, BC3410 number, BC3100 count, BC4660 end) and the rows
// of a Cloud or a Sky that reach a kind (BBE640, BBE8B0, BC4D20, BBD310). On made-up states the list of the kind is garbage: a count above its room, an item that is the kind itself or a
// number; the twin import refuses it (INVALID-INPUT) and the rest of the cases are puffs that overlap the kind, whose table functions then write into it. The game never holds such a list.
// Here the list is one the game could hold: a count of 0..4, a room of count .. count + 2, each place a puff of its own (use count 1 or 2, its number is its place).
// BC3EF0 addPuff has the same start (its made-up room was bigger than the block: the export then grew a list to a room that is no game state). NOT given a start: BC40F0 scatterPuffs. Its raw made-up
// states are what finds the exe's wrap of count * 4 (rows1219: seed 5 case 201); a list whose room the block does not hold is INVALID-INPUT there.
namespace ori {
namespace zcl {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static u32 puffObject(u32 number) { const u32 puff = object(0x40); set(puff + 4, 1u + random(2)); set(puff + 8, number); return puff; }
static void list(u32 kind) {                                                // +1C items, +20 count, +24 room
    const u32 count = random(5), room = count + random(3);
    u32 items = 0;
    if (room) { items = empty(room * 4 < 16 ? 16 : room * 4); for (u32 i = 0; i < count; ++i) set(items + 4 * i, puffObject(i)); }
    set(kind + 0x1C, items); set(kind + 0x20, count); set(kind + 0x24, room);
}
static u32 cloudOf() { const u32 kind = object(0x200); list(kind); return kind; }
static void ofKind(x32::Cpu&, u32 kind) { list(kind); }
// BC3410: the only caller of the exe (the loop of the old BC4D20) asks for a place of the list; a place behind the count is a word of the old block, which the owner no longer has
static void ofKindAndPlace(x32::Cpu&, u32 kind) { list(kind); const u32 count = *(u32*)(uintptr_t)(kind + 0x20); arg(1) = random(count ? count : 1); }
// BC3EF0: the game's factory (a made-up virtual function) answers with a puff of its own; its answer was a made-up number, and the list got that number as a puff. The factory also
// stands for the real one (BC03C0), which writes nothing but the puff it makes
static void ofKindMakes(x32::Cpu&, u32 kind) { list(kind); answer(slot(0xC), puffObject(100 + random(10))); }
// BC54F0 constructs the render model of a cloud and is GIVEN its kind (the second stack word)
static void ofRenderModel(x32::Cpu&, u32) { arg(2) = cloudOf(); }
static void ofCloud(x32::Cpu&, u32 cloud) { set(cloud + 0x184, cloudOf()); }
static void ofSky(x32::Cpu&, u32 sky) {                                      // +18 items, +1C count, +20 room: each cloud has its kind
    const u32 count = random(3), room = count + random(2);
    u32 items = 0;
    if (room) { items = empty(room * 4 < 16 ? 16 : room * 4); for (u32 i = 0; i < count; ++i) { const u32 cloud = object(0x400); set(cloud + 0x184, cloudOf()); set(items + 4 * i, cloud); } }
    set(sky + 0x18, items); set(sky + 0x1C, count); set(sky + 0x20, room);
}
static Many m1({0x00BC3100, 0x00BC3430, 0x00BC3930, 0x00BC33B0, 0x00BC4660}, ofKind), m4({0x00BC3410}, ofKindAndPlace), m5({0x00BC3EF0}, ofKindMakes), m2({0x00BBE640, 0x00BBE8B0, 0x00BC4D20}, ofCloud), m6({0x00BC54F0}, ofRenderModel), m3({0x00BBD310}, ofSky);
}
}
