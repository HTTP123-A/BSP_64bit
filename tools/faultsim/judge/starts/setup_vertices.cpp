#include "setup.h"
// DIFFS1219: readPosition (004768D0): a made-up stream nearly always has a packing the function does not know (+14 outside the jump table 476B44 / 476B68). The exe then multiplies three
// stack words nobody wrote (476AC6 reads [esp+4..C]); our C++ takes 0: a diff on values without a meaning, which hid a real one (53-bit rounding). Here: every packing the table knows (2 3 5 7 8 10 12 13 16), with a range and
// without one, real points, and D3DXFloat16To32Array (A4C2AE) writing its three floats.
// readNormal (0070FDB0) alike, with the packings of its own table (710058). One made-up range address of its 53-bit cases lay in the code of the judge itself: "different" after every link.
namespace ori {
namespace vx {
template <int N> static void points(x32::Cpu& c, u32 self, u32 place, const u32 (&known)[N]) {              // place: {offset, packing, range} of the numbers in the stream
    c.ecx = self;                                                                            // not one of the pool objects: an explored change had put one here
    const u32 stride = 4 * (3 + random(6)), bytes = object(0x1000), point = random(8);       // the three-in-one word is read at 4 x the byte place: 4 * (44 * 7 + 16) < 0x1000
    set(self + 8, bytes); set(self + 0xC, stride); set(self + place, 4 * random(4)); set(self + place + 4, known[random(N)]);
    for (u32 i = 0; i < 0x1000; i += 4) set(bytes + i, random(2) ? 2000.0f * ((int)random(2001) - 1000) / 1000.0f : (float)(int)random(64));
    const u32 ranges = empty(4 * 32); for (u32 i = 0; i < 32; ++i) set(ranges + 4 * i, 50.0f * ((int)random(2001) - 1000) / 1000.0f);
    set(self + place + 8, random(4)); set(self + 0x50, random(5) ? ranges : 0u);
    for (u32 i = 0; i < 3; ++i) fill(0xA4C2AE, 1, 4 * i, fb(((int)random(2001) - 1000) / 100.0f));
    arg(1) = empty(0x10); arg(2) = point;
}
static void position(x32::Cpu& c, u32 self) {
    static const u32 kKnown[] = {2, 3, 5, 7, 8, 10, 12, 13, 16}; points(c, self, 0x10, kKnown);
    if (random(8)) return;                                                   // a packing the function does not know: its three words are nobody's, so the range here multiplies them by 0
    const u32 ranges = empty(4 * 32); for (u32 i = 0; i < 32; ++i) set(ranges + 4 * i, i % 8 < 4 ? 0.0f : 50.0f * ((int)random(2001) - 1000) / 1000.0f);
    static const u32 kUnknown[] = {0, 1, 4, 6, 9, 11, 14, 15, 17, 40}; set(self + 0x14, kUnknown[random(10)]); set(self + 0x50, ranges);
}
static void normal(x32::Cpu& c, u32 self) { static const u32 kKnown[] = {2, 4, 5, 7, 8, 10, 12, 13, 16}; points(c, self, 0x1C, kKnown); }
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static Many m1({0x004768D0}, position), m2({0x0070FDB0}, normal);
}
}
