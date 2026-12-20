#include "setup.h"
// DIFFS1219: readPosition (004768D0): a made-up stream nearly always has a packing the function does not know (+14 outside the jump table 476B44 / 476B68). The exe then multiplies three
// stack words nobody wrote (476AC6 reads [esp+4..C]); our C++ takes 0: a diff on values without a meaning, which hid a real one (53-bit rounding). Here: every packing the table knows (2 3 5 7 8 10 12 13 16), with a range and
// without one, real points, and D3DXFloat16To32Array (A4C2AE) writing its three floats.
SETUP(0x004768D0) {
    static const u32 kKnown[] = {2, 3, 5, 7, 8, 10, 12, 13, 16};
    const u32 stride = 4 * (3 + random(6)), bytes = object(0x1000), point = random(8);       // the three-in-one word is read at 4 x the byte place: 4 * (44 * 7 + 16) < 0x1000
    set(self + 8, bytes); set(self + 0xC, stride); set(self + 0x10, 4 * random(4)); set(self + 0x14, kKnown[random(9)]);
    for (u32 i = 0; i < 0x1000; i += 4) set(bytes + i, random(2) ? 2000.0f * ((int)random(2001) - 1000) / 1000.0f : (float)(int)random(64));
    const u32 ranges = empty(4 * 32); for (u32 i = 0; i < 32; ++i) set(ranges + 4 * i, 50.0f * ((int)random(2001) - 1000) / 1000.0f);
    set(self + 0x18, random(4)); set(self + 0x50, random(5) ? ranges : 0u);
    for (u32 i = 0; i < 3; ++i) fill(0xA4C2AE, 1, 4 * i, fb(((int)random(2001) - 1000) / 100.0f));
    arg(1) = empty(0x10); arg(2) = point;
}
