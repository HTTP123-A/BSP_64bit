#include "setup.h"
// valid LCPSolver2 in esi with manifold count 0..15 at +EA68->+4 (C35160..C3517F), exercising both grow-from-null (C3519B..C351AF) and keep-buffer (C3518B) paths
SETUP(0xC35160) {
    const u32 s = empty(0xEC00), n = random(16), list = empty(8);
    c.esi = s;
    set(list + 4, n); set(s + 0xEA68, list);
    const u32 need = ((n + 3u) / 4u) * 4u * 0x394u;
    if (random(2)) {
        set(s + 0xEA78, 0u); set(s + 0xEA74, 0u);
    } else {
        set(s + 0xEA78, need + random(256));
        set(s + 0xEA74, empty(need ? need : 16u));
    }
}
