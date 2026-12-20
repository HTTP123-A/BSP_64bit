#include "setup.h"
#include <cmath>
// JUDGE1219 20.12: the physics rows that take collision shapes. A made-up shape has a random kind (+8) and a table of made-up functions: the exe's row for balls reads the ball's
// fields whatever the kind says, our row asks the kind, and the exe's convex rows ask the made-up table (+C, the support point). Start here = shapes as own/physics/shapes.cpp builds them: the
// kind and the REAL table of the class, sizes of 1 .. 20 metres, right-angled poses near each other. Word 0x24 of a pose = the place.
namespace ori {
namespace shapes {
enum Kind { kBall = 0, kBrick = 1, kCylinder = 2 };
constexpr u32 kTable[3] = {0xD7A058, 0xD7A0C8, 0xD7A098};
static float number(float least, float most) { return least + (most - least) * (float)random(10000) / 10000.0f; }
static void pose(u32 at, float far) {                                         // turned about up, then about right
    const float a = number(-3.1f, 3.1f), b = random(3) ? number(-1.5f, 1.5f) : 0.0f, ca = std::cos(a), sa = std::sin(a), cb = std::cos(b), sb = std::sin(b);
    const float m[12] = {ca, 0.0f, -sa, sa * sb, cb, ca * sb, sa * cb, -sb, ca * cb, number(-far, far), number(-far, far), number(-far, far)};
    for (int i = 0; i < 12; ++i) set(at + 4 * i, m[i]);
}
static u32 shape(Kind kind, u32 body) {
    const u32 s = object(0x240); set(s, kTable[kind]); set(s + 4, body); set(s + 8, (u32)kind); pose(s + 0x34, 3.0f);
    for (int i = 0; i < 3; ++i) set(s + 0x210 + 4 * i, number(1.0f, 20.0f));
    return s;
}
static void vector(u32 at, float far) { for (int i = 0; i < 3; ++i) set(at + 4 * i, number(-far, far)); }
template <Kind KIND> static void ray(x32::Cpu&, u32) {                        // (hit, shape, start, end)
    const u32 body = object(0x200), start = object(0x10), end = object(0x10); pose(body + 8, 5.0f);
    vector(start, 40.0f); vector(end, 40.0f); arg(2) = shape(KIND, body); arg(3) = start; arg(4) = end;
}
template <Kind KIND> static void touch(x32::Cpu&, u32) {                      // (found, shape a, pose a, shape b, pose b)
    const u32 a = object(0x200), b = object(0x200); pose(a + 8, 10.0f); pose(b + 8, 10.0f);
    arg(2) = shape(KIND, a); arg(3) = a + 8; arg(4) = shape(KIND, b); arg(5) = b + 8;
}
// C35020: the solver is 0xEAA0 bytes long, a made-up object ends before its list of manifolds (+EA68: the exe faulted in all 1200 cases)
static void solver(x32::Cpu&, u32) {
    const u32 s = object(0xEAA0), list = object(0x10), manifolds = 1 + random(4), items = object(4 * manifolds), normals = object(0x80), others = object(0x80);
    for (u32 i = 0; i < manifolds; ++i) { const u32 m = object(0x100); set(m + 0xC8, random(5)); set(items + 4 * i, m); }
    for (u32 i = 0; i < 4 * manifolds; ++i) { set(normals + 4 * i, number(-50.0f, 50.0f)); set(others + 4 * i, number(-50.0f, 50.0f)); }
    set(list, items); set(list + 4, manifolds); set(s + 0xEA68, list); set(s + 0xEA8C, normals); set(s + 0xEA94, others); arg(1) = s;
}
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static Many r1({0x00C50740}, ray<kBall>), r2({0x00C50DD0}, ray<kBrick>), r3({0x00C44780}, ray<kCylinder>), r4({0x00C518D0}, touch<kBall>), r5({0x00C535E0}, touch<kCylinder>), r6({0x00C35020}, solver);
}
}
