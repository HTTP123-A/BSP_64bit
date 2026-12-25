#include "setup.h"
// 25.12: CameraPath_SampleLocalCubic (007AFE80): a path of 3..8 points (+8 first, +C last, +24 lap) whose points begin where the one before ends, as 7AF150 lays them out: each end is the
// sum start + length in 24 bits. The moment asked for is often exactly such an end, of the last point too: scene traffic on a lap asks for that. Our C++ added the two numbers exactly, ran past
// the last point and stopped the game (B20.13, C000000D at 00BF671F); 20,000 made-up cases never asked for an end, so the gate called the row equal.
SETUP(0x007AFE80) {
    const u32 n = 3 + random(6), list = empty(4 * n), out = empty(0x10), tangent = empty(0x10); float start = 0.0f, ask = 0.0f; const u32 which = random(2) ? n - 1 : random(n);
    for (u32 i = 0; i < n; ++i) {
        const u32 key = empty(0x20); const float length = 1.0f + 0.0001f * random(2000000);
        for (u32 k = 0; k < 6; ++k) set(key + 4 * k, 0.37f * random(20000) - 3700.0f);
        set(key + 0x18, start); set(key + 0x1C, length); set(list + 4 * i, key);
        const volatile float end = start + length; if (i == which) ask = random(4) ? float(end) : start + length * 0.125f * random(8);
        start = end;
    }
    set(self + 8, list); set(self + 0xC, list + 4 * n); setByte(self + 0x24, random(2)); set(self + 0x28, start);
    arg(1) = fb(ask); arg(2) = out; arg(3) = random(3) ? tangent : 0u; arg(4) = random(2);
}
