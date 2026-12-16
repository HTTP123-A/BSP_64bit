#include "setup.h"
// valid 0x4C-byte destination range [arg1, arg2) of 0..7 entries and finite-float 0x4C-byte source arg3 so the fill loop terminates cleanly (74A760..74A7F8)
SETUP(0x74A760) {
    const u32 n = random(8);
    const u32 dst = empty(n ? n * 0x4C : 0x4C);
    const u32 src = empty(0x4C);
    set(src, random(10000));
    for (u32 i = 1; i < 19; ++i) set(src + i * 4, float(int(random(2000)) - 1000) * 0.125f);
    arg(1) = dst;
    arg(2) = dst + n * 0x4C;
    arg(3) = src;
}
