#include "setup.h"
// zerocase1219 19.12: the fixed-block pools of the particle system. Rows that give a block back (giveCurve B00090 -> 924420 with ecx = pool F8D344, the second pool 109CE94)
// ran 0 real cases: 924420 locks the pool (CRITICAL_SECTION at +0C), reads the page of the block from the pages array [pool + 28] at index [block + 0C], pushes the block's
// slot (block - page) >> 4 on the page's free list (+800, u16) and counts it (+900, u16). The judge's pools are what .data holds before the game made them: pages array 0,
// so every case faults at 924440 (address 900) whatever the row does.
// S4 20.12 (Step 2a): the pool of the curves, F8D344, is a 64-bit owner now (own/effects/curve_pool.h); its twin (own/effects/curve_pool_twin.cpp) refuses what the game never holds.
// So its start is a pool the game could hold: 0..3 blocks of 128 places (the list with its room, each block's free stack with 0..3 places on it and the number of its block in every
// place), the first block with a free place named, and places in use as the curves the rows give back. The rows that give curves back get, in each word of their object that the
// exe's code gives to B00090 (read from the machine code: mov reg, [esi+OFFSET] ... call AFFDF0 / B00090), a null or such a place, each place once (a place given back twice is
// no state of the game: the exe pushes it on the free stack twice, the owner refuses the second one). The rows whose `this` is a curve (B00090) get a place in ecx.
// Both pools use the same block layout.
namespace ori {
namespace zp {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static u32 inUse[3 * 128], inUseCount, nextInUse;
static void fixedPool(u32 g, u32 fewest) {                                  // fewest = 0: a pool the game has just made, with no block yet
    const u32 blocks = fewest + random(4 - fewest), room = blocks + random(3), none = 0xFFFFFFFFu;
    const u32 items = empty(4 * room < 16 ? 16 : 4 * room);
    u32 first = none; inUseCount = 0; nextInUse = 0;
    for (u32 j = 0; j < blocks; ++j) {
        const u32 slab = empty(0x904), free = random(4);
        bool onStack[128] = {};
        for (u32 f = 0; f < free; ++f) {
            u32 place; do place = random(128); while (onStack[place]);
            onStack[place] = true;
            setByte(slab + 0x800 + 2 * f, place); setByte(slab + 0x801 + 2 * f, 0);
        }
        setByte(slab + 0x900, free); setByte(slab + 0x901, 0);
        bool any = false;
        for (u32 place = 0; place < 128; ++place) {
            set(slab + 16 * place + 0xC, j);                                 // the number of its block, behind the 12 bytes of the curve
            if (!onStack[place] && (random(8) == 0 || (!any && place == 127))) { inUse[inUseCount++] = slab + 16 * place; any = true; }
        }
        if (!any) {
            u32 place = 0;
            while (onStack[place]) ++place;
            inUse[inUseCount++] = slab + 16 * place;
        }
        if (first == none && free > 0) first = j;
        set(items + 4 * j, slab);
    }
    for (u32 i = inUseCount; i > 1; --i) { const u32 j = random(i), t = inUse[i - 1]; inUse[i - 1] = inUse[j]; inUse[j] = t; }   // in a random order
    set(g + 0x28, items); set(g + 0x2C, blocks); set(g + 0x30, room); set(g + 0x34, first);
}
static u32 livePlace() { return nextInUse < inUseCount ? inUse[nextInUse++] : 0; }   // each place once; a null word when there are no more
static void curvesAt(u32 self, std::initializer_list<u32> offsets) { for (u32 off : offsets) set(self + off, random(5) ? livePlace() : 0u); }
// the words of the object that the row (and the base destructors it calls on the same object) gives to B00090: machine code of each row, followed through the calls with ecx = this (20.12)
#define BASE 0x1C, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x5C                  // B00FB0: the particle kind's own curves
#define EMITTER 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38                                 // AFA100: the emitter's
static void kind(u32 self, std::initializer_list<u32> offsets) { fixedPool(0xF8D344, 1); curvesAt(self, offsets); }
static void destroyObject(x32::Cpu&, u32 self)   { kind(self, {BASE, 0x80, 0x84}); }                                    // AF8A40, AF8BB0
static void destroyEmitter(x32::Cpu&, u32 self)  { kind(self, {EMITTER}); }                                             // AFA100, AFA350
static void destroyParticle(x32::Cpu&, u32 self) { kind(self, {BASE}); }                                                // B00FB0, B01130
static void destroyArea(x32::Cpu&, u32 self)     { kind(self, {EMITTER, 0x80, 0x84, 0x88, 0x8C}); }                     // B01D60, B01EA0
static void destroySphere(x32::Cpu&, u32 self)   { kind(self, {EMITTER, 0x80, 0x84, 0x88}); }                           // B02C40, B02FB0
static void destroyCone(x32::Cpu&, u32 self)     { kind(self, {EMITTER, 0x80, 0x84, 0x88, 0x8C, 0x90}); }               // B039F0, B03B40
static void destroyAxial(x32::Cpu&, u32 self)    { kind(self, {BASE, 0x8C, 0x90}); }                                    // B05940, B008C0, B05CE0
static void destroyThree(x32::Cpu&, u32 self)    { kind(self, {BASE, 0x80, 0x84, 0x88}); }                              // B07730, B088B0, B008E0, B00900, B07C60, B089C0
static void destroyTracer(x32::Cpu&, u32 self)   { kind(self, {BASE, 0x8C, 0x94, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD4, 0xD8, 0xDC, 0xE0, 0xE4}); }   // B0A4E0, B0A820
static void curveGivesItself(x32::Cpu& c, u32)   { fixedPool(0xF8D344, 1); c.ecx = livePlace(); }
static void poolOnly(x32::Cpu&, u32)             { fixedPool(0xF8D344, 0); }
static Many m1({0x00AF8A40, 0x00AF8BB0}, destroyObject), m2({0x00AFA100, 0x00AFA350}, destroyEmitter), m3({0x00B00FB0, 0x00B01130}, destroyParticle), m4({0x00B01D60, 0x00B01EA0}, destroyArea),
            m5({0x00B02C40, 0x00B02FB0}, destroySphere), m6({0x00B039F0, 0x00B03B40}, destroyCone), m7({0x00B05940, 0x00B008C0, 0x00B05CE0}, destroyAxial),
            m8({0x00B07730, 0x00B088B0, 0x00B008E0, 0x00B00900, 0x00B07C60, 0x00B089C0}, destroyThree), m9({0x00B0A4E0, 0x00B0A820}, destroyTracer), m10({0x00B00090, 0x00AF81C0}, curveGivesItself),
            // the rows that make or take a curve: a valid pool is all they need
            m11({0x00B004A0, 0x00AFBF60, 0x00AF8400, 0x00AF8BD0, 0x00AF9D00, 0x00B00980, 0x00B02210, 0x00B02FD0, 0x00B03EC0, 0x00B064A0, 0x00B07D60, 0x00B08AC0, 0x00B0AD50}, poolOnly);
}
}

namespace ori::zp {
constexpr u32 weakPool = 0x109CE94;
static void weakStart(x32::Cpu&, u32) { fixedPool(weakPool, 0); }
static u32 liveSlot(u32 owner) {
    fixedPool(weakPool, 1);
    const u32 slot = livePlace();
    set(slot, 0xD190B8);
    set(slot + 4, 1u + random(2));
    set(slot + 8, owner);
    return slot;
}
static void weakGive(x32::Cpu& c, u32) { c.ecx = liveSlot(0); set(c.ecx + 4, 0); }
static void weakDelete(x32::Cpu& c, u32 self) { weakGive(c, self); arg(1) = random(2); }
static void weakEnd(x32::Cpu&, u32 self) { set(self + 8, liveSlot(self)); }
void startSeaWeakOwner(x32::Cpu& c, u32 sea) { weakEnd(c, sea + 4); }
static Many give({0x924D30}, weakGive), deleting({0x925470}, weakDelete), end({0x925540}, weakEnd);
static Many take({0x924D20, 0x925490, 0xBA6C40, 0xBA6FB0}, weakStart);
static Many through({
    0x42A830, 0x432750, 0x487380, 0x489F30, 0x4DE610, 0x502480, 0x6E7B00, 0x6E7DE0,
    0x748A40, 0x748B70, 0x78DBA0, 0x78DCF0, 0x80D690, 0x80D700, 0x925780, 0x925BD0,
    0x925CE0, 0x925F00, 0x926420, 0x926700, 0x928630, 0x9287B0, 0x929E50, 0x92A040,
    0x93CCC0, 0xA31730, 0xA32460, 0xAC59A0, 0xADD290, 0xAE9870, 0xAE9930,
    0xB4F560, 0xB72430, 0xB724E0, 0xB72580, 0xBA1400, 0xBA2E60, 0xBA3A60, 0xBA42A0,
    0xBA43B0, 0xBA6F70, 0xBA7530, 0xBB0C90, 0xBB0E30, 0xBBDFF0, 0xBBE1A0, 0xC5E849,
    0xC61CB0, 0xC7F9D0, 0xC85C20, 0xC8F9A8,
}, weakStart);
// ADD1B0 (the end of a height field): ADBF80 walks the grid of +38 x +3C handles at +40; with made-up sizes nearly every case faulted at ADBFA0. A small grid of nulls and
// counted objects, as the game holds it; the rest of the object stays made-up.
static void heightField(x32::Cpu&, u32 self) {
    fixedPool(weakPool, 0);
    const u32 wide = random(4), deep = random(4), grid = wide * deep ? empty(4 * wide * deep + 16) : 0;
    for (u32 i = 0; i < wide * deep; ++i) if (random(3)) { const u32 patch = object(0x100); set(patch + 4, 1u + random(2)); set(grid + 4 * i, patch); }
    set(self + 0x38, wide); set(self + 0x3C, deep); set(self + 0x40, grid);
    set(self + 0x5C, empty(0x200));                                         // the renderer of the terrain (AD7B90 walks its lists at +58 and +68): no patch waits in it
    for (u32 at : {0x30u, 0x34u, 0x60u, 0x64u}) { const u32 held = random(3) ? object(0x100) : 0; if (held) set(held + 4, 1u + random(2)); set(self + at, held); }
    for (u32 at : {0x20u, 0x54u}) string(self + at, random(2) ? "terrain" : "");
    for (u32 at : {0x44u, 0xC4u}) { set(self + at, empty(64)); set(self + at + 4, random(5)); set(self + at + 8, 8); }   // lists: items, count, room
}
static Many heights({0xADD1B0}, heightField);
}
