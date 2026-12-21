#include "unit_parts.h"

namespace ori::game_edge {
// The game object with the box of its map and its four lists of border zones (+7134, 0Ch each: head node, count), each zone a record of 44h with its width first.
static u32 game() {
    const u32 g = object(0x7200);
    const float west = -crew_f(9000) - 1000.0f, north = crew_f(9000) + 1000.0f;
    set(g + 0x711C, west); set(g + 0x7120, 0.0f); set(g + 0x7124, north);
    set(g + 0x7128, -west + crew_f(500)); set(g + 0x712C, 0.0f); set(g + 0x7130, -north + crew_f(500));
    for (u32 side = 0; side < 4; ++side) {
        const u32 list = g + 0x7134 + 12 * side, head = empty(12), count = random(4);
        u32 last = head;
        for (u32 i = 0; i < count; ++i) {
            const u32 node = empty(12), zone = empty(0x44);
            set(zone, 100.0f + 10.0f * random(200));
            set(node + 4, last); set(last, node); set(node + 8, zone); last = node;
        }
        set(last, head); set(head + 4, last);
        set(list + 4, head); set(list + 8, count);
    }
    set(0xE188A8, g);
    return g;
}
static u32 corner(float x, float z) { const u32 p = empty(12); set(p, x); set(p + 4, 0.0f); set(p + 8, z); return p; }
SETUP(0x4CA760) {
    c.ecx = game();
    const float west = -crew_f(9000) - 1000.0f, north = crew_f(9000) + 1000.0f;
    arg(1) = corner(west, north);
    arg(2) = corner(-west + crew_f(500), -north + crew_f(500));
}
}  // namespace ori::game_edge
