#include "setup.h"
// zerocase1219 19.12: the fixed-block pools of the particle system. Rows that give a block back (giveCurve B00090 -> 924420 with ecx = pool F8D344, the second pool 109CE94)
// ran 0 real cases: 924420 locks the pool (CRITICAL_SECTION at +0C), reads the page of the block from the pages array [pool + 28] at index [block + 0C], pushes the block's
// slot (block - page) >> 4 on the page's free list (+800, u16) and counts it (+900, u16). The judge's pools are what .data holds before the game made them: pages array 0,
// so every case faults at 924440 (address 900) whatever the row does. Here both pools get a pages array of 1024 entries (the made-up page index of a block is 0..8, -1,
// a pool word or < 1000) pointing at a few pages with an empty free list, and a lowest-free index; the block itself stays made-up (row's own fields).
namespace ori {
namespace zp {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static void pool(u32 g) {
    const u32 n = 1024, pages = empty(4 * n), k = 1 + random(3); u32 page[3];
    for (u32 i = 0; i < k; ++i) { page[i] = empty(0x904); setByte(page[i] + 0x900, random(4)); }
    for (u32 i = 0; i < n; ++i) set(pages + 4 * i, page[i % k]);
    set(g + 0x28, pages); set(g + 0x2C, n); set(g + 0x34, random(4));
}
static void pools(x32::Cpu&, u32) {
    pool(0xF8D344); pool(0x109CE94);
    // the blocks these rows give back are the world's made-up pool objects (12 of 0x400 bytes at ARENA): their page index word +0C is a made-up word, a pool address in 1 of 5
    // (index * 4 passes the array: 'faults at 924420, address 4D80xxxx'). A block of a fixed pool always holds the index of its page: 0..3 here.
    for (u32 i = 0; i < 12; ++i) set(ARENA + 0x400 * i + 0x0C, random(4));
}
static Many m1({0x00AF8A40, 0x00AFA100, 0x00B00090, 0x00B00FB0, 0x00B01D60, 0x00B02C40, 0x00B05940, 0x00B07730, 0x00B088B0, 0x00B0A4E0}, pools);
}
}
