#include "setup.h"
// crit5_1219: TurningGun_Update (0085A270, hot row, 5/16 branches, equal): made-up guns run into the base tick 72B2D0, whose barrel node chain [this+3BC] has no end
// (505 of 1000 cases 'runs too long at B6DB70'), and never have a list of attachment points. Here: no animated parts for the base tick ([this+3C0] = 0, [this+360] = 0: the
// base tick and 43FF40 return early, they are their own rows), 0..3 attachment points {node, scale, .., active byte at +10} (20 bytes each, [this+3D4 .. 3D8]) and the mount's
// position vector (12 bytes each, [[this+3F4]+B8 ..]) with as many entries (sometimes fewer: the checked iterator's invalid-parameter path), nodes whose world matrix is fresh.
namespace ori {
static u32 scene_node() { const u32 n = empty(0x200); set(n, VTAB); set(n + 0x5C, 2u); set(n + 0x30, 0u); return n; }
}
SETUP(0x0085A270) {
    set(self + 0x3C0, 0u); set(self + 0x360, 0u);
    const u32 n = random(4), items = empty(20 * 4 + 8), mount = empty(0x200), pos = empty(12 * 5);
    for (u32 i = 0; i < n; ++i) { const u32 a = items + 20 * i; set(a, scene_node()); set(a + 4, 0.1f * random(30)); setByte(a + 0x10, random(4) != 0); }
    for (u32 i = 0; i < 15; ++i) set(pos + 4 * i, 100.0f * random(1000) / 1000.0f);
    const u32 m = random(8) ? n : random(n + 2);
    set(self + 0x3D4, n || random(2) ? items : 0u); set(self + 0x3D8, items + 20 * n); set(self + 0x3DC, items + 20 * n);
    set(mount + 0xB8, 0u); set(mount + 0xBC, pos); set(mount + 0xC0, pos + 12 * m); set(mount + 0xC4, pos + 12 * m); set(self + 0x3F4, mount);
    arg(1) = fb(random(8) ? 0.001f * (1 + random(60)) : 0.0f);
}
