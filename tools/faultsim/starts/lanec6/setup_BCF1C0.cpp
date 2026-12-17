#include "setup.h"
// laneC7: zlib build_tree(s = esi, desc = arg 1) on a VALID deflate state: frequencies of 1..elems symbols, stat_desc with max_length <= 15 (MAX_BITS),
// extra_bits/extra_base arrays, static_tree 0 or a valid tree. Made-up max_length > 15 made the exe's gen_codes (BCF140) write next_code[len] past its
// 16-word stack array (saved ebx/ebp/edi of the caller changed) - a state deflate can never have (trees.c: max_length is 7 or 15).
SETUP(0xBCF1C0) {
    const u32 s = empty(0x1800); c.esi = s;
    static const u32 kinds[3][3] = {{286, 15, 257}, {30, 15, 0}, {19, 7, 0}};   // literal/length, distance, bit-length trees: elems, max_length, extra_base
    const u32 k = random(3), elems = kinds[k][0], maxLen = kinds[k][1];
    const u32 tree = empty((2 * elems + 1) * 4 + 8), desc = empty(12), stat = empty(0x14);
    const u32 used = 1 + random(random(2) ? 3 : elems);                        // 1..3 symbols (the max_code < 2 path) or many
    for (u32 i = 0; i < used; ++i) { const u32 n = random(elems); setByte(tree + n * 4, 1 + random(200)); }
    const u32 extraBits = empty(elems * 4), extraBase = kinds[k][2];
    for (u32 i = 0; i < elems; ++i) set(extraBits + i * 4, random(4) == 0 ? random(6) : 0u);
    u32 stree = 0;
    if (random(2)) { stree = empty(elems * 4 + 8); for (u32 i = 0; i < elems; ++i) set(stree + i * 4, (5u + random(4)) << 16); }   // Len in the high half
    set(stat, stree); set(stat + 4, extraBits); set(stat + 8, extraBase); set(stat + 0xC, elems); set(stat + 0x10, maxLen);
    set(desc, tree); set(desc + 4, 0u); set(desc + 8, stat);
    arg(1) = desc;
}
