#include "setup.h"
// valid lua_State in ecx and global_State at +10 with gcstate 0..4 (A6CF67..A6CFB3), small empty stringtable, mainthread, empty uvhead, and valid estimate/gcpause (A6CFBA..A6CFC5)
SETUP(0xA6CF60) {
    const u32 L = empty(0x100), g = empty(0x140);
    c.ecx = L;
    setByte(L + 4, 8u); setByte(L + 5, 0u); set(L + 0x10, g);
    const u32 nb = 1u + random(4), w = 1u + random(2), st = random(5);
    set(g + 0x00, empty(nb * 4)); set(g + 0x08, nb);
    setByte(g + 0x14, w); setByte(g + 0x15, st);
    set(g + 0x18, st == 2 ? random(nb) : 0u);
    set(g + 0x20, g + 0x1C);
    set(g + 0x44, 1000u + random(100000));
    set(g + 0x48, 1000u + random(100000));
    set(g + 0x50, 100u + random(200));
    if (random(2)) {
        const u32 s = empty(0x20);
        setByte(s + 4, 4u); setByte(s + 5, w);
        set(g + 0x60, s); set(g + 0x68, 4u);
    }
    set(g + 0x70, L);
    set(g + 0x88, g + 0x78); set(g + 0x8C, g + 0x78);
}
