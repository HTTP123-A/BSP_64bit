#include "setup.h"
// 128-bucket edge hash map (arg 1, +200 count) of 24-byte nodes from 0xD04-byte pools in [0x109ED50] (+C00 free list, +D00 count, 0x109ED5C min index; 408355-4083FB)
SETUP(0x408340) {
    const u32 map = empty(0x204);
    const u32 np = 1 + random(4);
    const u32 pools = empty(np * 4);
    u32 pool[4], used[4] = {}, heads[0x80] = {};
    for (u32 i = 0; i < np; ++i) {
        pool[i] = empty(0xD04);
        set(pool[i] + 0xD00, random(64));
        set(pools + i * 4, pool[i]);
    }
    set(0x109ED4C, random(4));
    set(0x109ED50, pools);
    set(0x109ED5C, random(np + 1));
    const u32 n = random(16);
    set(map + 0x200, n);
    for (u32 i = 0; i < n; ++i) {
        const u32 p = random(np);
        const u32 node = pool[p] + (used[p]++) * 24;
        const u32 b = random(2) ? random(0x80) : random(4);
        set(node + 0x10, heads[b]);
        set(node + 0x14, p);
        heads[b] = node;
        set(map + b * 4, node);
    }
    arg(1) = map;
}
