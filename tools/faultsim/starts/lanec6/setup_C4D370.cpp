#include "setup.h"
#include <cmath>
// valid 2D CCW polygon ring in esi (3..7 verts, occasionally concave dart) for ear search (C4D380..C4D431) and output vector at +24/+28/+2C exercising realloc and fast paths (C4D44B..C4D58B)
SETUP(0xC4D370) {
    const u32 r = empty(0x40), n = 3u + random(5);
    c.esi = r;
    const u32 vp = empty(4), verts = empty(n * 8), nxt = empty(n * 4), prv = empty(n * 4);
    set(vp, verts); set(r, n); set(r + 4, random(n)); set(r + 8, vp);
    set(r + 0x0C, nxt); set(r + 0x10, n); set(r + 0x14, n);
    set(r + 0x18, prv); set(r + 0x1C, n); set(r + 0x20, n);
    for (u32 i = 0; i < n; ++i) {
        const float a = 6.2831853f * (float)i / (float)n;
        set(verts + i * 8, std::cos(a)); set(verts + i * 8 + 4, std::sin(a));
        set(nxt + i * 4, (i + 1u) % n); set(prv + i * 4, (i + n - 1u) % n);
    }
    if (n >= 5u && random(2)) { set(verts, -0.5f); set(verts + 4, 0.0f); }
    if (random(2)) {
        set(r + 0x24, 0u); set(r + 0x28, 0u); set(r + 0x2C, 0u);
    } else {
        const u32 cnt = random(4), cap = cnt + 3u + random(4);
        set(r + 0x24, empty(cap * 4)); set(r + 0x28, cnt); set(r + 0x2C, cap);
    }
}
