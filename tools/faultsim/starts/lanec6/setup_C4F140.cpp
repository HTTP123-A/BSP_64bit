#include "setup.h"
#include <cmath>
// valid LCPSolver2 in arg(1) and positive dt in arg(2) with params (+0), row block (+EA7C..EABC), 0..4 manifolds (+EA68), unit contact normals, and positive invMass/invInertia bodies (C4F146..C4FA5D)
SETUP(0xC4F140) {
    const u32 s = empty(0xEC00), params = empty(0x40), n = random(5);
    arg(1) = s;
    const float dt = 0.01f + (float)random(30) * 0.002f;
    u32 dtBits = 0; std::memcpy(&dtBits, &dt, 4); arg(2) = dtBits;
    set(s, params);
    set(params + 0x18, 0.2f); set(params + 0x20, 0.8f);
    set(params + 0x28, 0.1f); set(params + 0x2C, 1u + random(100));
    const u32 list = empty(8), arr = empty(n * 4 + 4);
    set(list, arr); set(list + 4, n); set(s + 0xEA68, list);
    const u32 k = 4u, buf = empty(k * 0x394u);
    u32 p = buf;
    set(s + 0xEA80, p); p += 192u * k; set(s + 0xEA84, p); p += 192u * k;
    set(s + 0xEA9C, p); p += 192u * k; set(s + 0xEAA0, p); p += 192u * k;
    set(s + 0xEA8C, p); p += 16u * k;  set(s + 0xEAA8, p); p += 16u * k;
    set(s + 0xEA90, p); p += 16u * k;  set(s + 0xEA94, p); p += 16u * k;
    set(s + 0xEAAC, p); p += 16u * k;  set(s + 0xEA88, p); p += 4u * k;
    set(s + 0xEAA4, p); p += 4u * k;   set(s + 0xEA7C, p); p += 4u * k;
    set(s + 0xEA98, p); p += 4u * k;   set(s + 0xEAB0, p); p += 4u * k;
    set(s + 0xEAB4, p); p += 16u * k;  set(s + 0xEAB8, p); p += 16u * k;
    set(s + 0xEABC, p);
    u32 bodies[4];
    for (u32 i = 0; i < 4; ++i) {
        const u32 b = empty(0x70), ms = empty(0x90);
        set(b + 4, ms); set(b + 0x08, 1.0f); set(b + 0x18, 1.0f); set(b + 0x28, 1.0f);
        for (u32 a = 0; a < 3; ++a) set(b + 0x2C + a * 4, ((int)random(20) - 10) * 0.5f);
        setByte(b + 0x50, random(3) == 0 ? 1u : 0u);
        for (u32 a = 0; a < 6; ++a) set(ms + a * 4, random(3) ? ((int)random(20) - 10) * 0.5f : 0.0f);
        const float im = 0.5f + (float)random(10) * 0.1f;
        set(ms + 0x50, im); set(ms + 0x60, im); set(ms + 0x70, im); set(ms + 0x80, im);
        bodies[i] = b;
    }
    for (u32 i = 0; i < n; ++i) {
        const u32 m = empty(0xE0), nc = random(5);
        set(arr + i * 4, m);
        set(m + 0x00, 0.3f + (float)random(5) * 0.1f);
        set(m + 0x04, 0.1f + (float)random(5) * 0.1f);
        set(m + 0xC8, nc);
        set(m + 0xCC, bodies[random(4)]); set(m + 0xD0, bodies[random(4)]);
        for (u32 j = 0; j < nc; ++j) {
            const u32 ct = m + 8 + j * 48, ax = random(3);
            float nv[3] = {((int)random(11) - 5) * 0.1f, ((int)random(11) - 5) * 0.1f, ((int)random(11) - 5) * 0.1f};
            nv[ax] = random(2) ? 1.0f : -1.0f;
            const float invL = 1.0f / std::sqrt(nv[0] * nv[0] + nv[1] * nv[1] + nv[2] * nv[2]);
            for (u32 a = 0; a < 3; ++a) set(ct + a * 4, nv[a] * invL);
            for (u32 a = 0; a < 6; ++a) set(ct + 0x0C + a * 4, ((int)random(11) - 5) * 0.2f);
            set(ct + 0x24, ((int)random(10) - 5) * 0.1f);
            set(ct + 0x28, ((int)random(10) - 5) * 0.1f);
            set(ct + 0x2C, ((int)random(20) - 5) * 0.02f);
        }
    }
}
