#include "setup.h"
// valid DynSap in ecx with small consistent proxy lists (+AC/+F4 and +148/+190, C54DB7..C54F93), active/free pair lists (+34..+58, C5521D..C55254), and 3-axis endpoint arrays (+4/+8/+10/+1C, C55374..C55A3D)
SETUP(0xC54DA0) {
    const u32 sap = empty(0x200), n1 = random(4), n2 = random(4), total = n1 + n2, major = random(3);
    c.ecx = sap;
    u32 boxes[6];
    for (u32 i = 0; i < total; ++i) {
        const u32 b = empty(0x50);
        float lo[3], hi[3];
        for (u32 a = 0; a < 3; ++a) { lo[a] = ((int)random(5) - 2) * 0.5f; hi[a] = lo[a] + 1.0f; }
        lo[major] = (float)i * 4.0f; hi[major] = lo[major] + 2.0f;
        setByte(b + 0x1C, random(2));
        if (i == 1u && random(2)) {
            lo[major] = 1.0f; hi[major] = 3.0f;
            const u32 mode = random(3);
            if (mode == 0u) { setByte(boxes[0] + 0x1C, 1u); setByte(b + 0x1C, 1u); }
            else if (mode == 1u) { lo[(major + 1u) % 3u] = 10.0f; hi[(major + 1u) % 3u] = 12.0f; }
            else { lo[(major + 2u) % 3u] = -12.0f; hi[(major + 2u) % 3u] = -10.0f; }
        }
        for (u32 a = 0; a < 3; ++a) { set(b + 4 + a * 4, lo[a]); set(b + 0x10 + a * 4, hi[a]); }
        boxes[i] = b;
    }
    set(sap + 0xF4, n1);
    set(sap + 0xAC, n1 ? boxes[0] : sap + 0xB0);
    for (u32 i = 0; i < n1; ++i) set(boxes[i] + 0x40, i + 1u < n1 ? boxes[i + 1u] : sap + 0xB0);
    set(sap + 0x190, n2);
    set(sap + 0x148, n2 ? boxes[n1] : sap + 0x14C);
    for (u32 i = 0; i < n2; ++i) set(boxes[n1 + i] + 0x40, i + 1u < n2 ? boxes[n1 + i + 1u] : sap + 0x14C);
    set(sap + 0x34, sap + 0x38);
    const u32 na = random(3);
    set(sap + 0x58, na);
    if (!na) {
        set(sap + 0x44, sap + 0x48);
    } else {
        u32 prev = 0;
        for (u32 i = 0; i < na; ++i) {
            const u32 pn = empty(0x10);
            if (i == 0) set(sap + 0x44, pn); else set(prev + 0x0C, pn);
            prev = pn;
        }
        set(prev + 0x0C, sap + 0x48);
    }
    set(sap + 0x198, 0u);
    const u32 nEp = total * 2u;
    for (u32 a = 0; a < 3; ++a) {
        const u32 ep = empty(nEp * 8 + 8);
        set(sap + a * 12 + 4, ep); set(sap + a * 12 + 8, nEp);
        for (u32 i = 0; i < total; ++i) {
            set(ep + (2u * i) * 8 + 4, boxes[i] | 1u);
            set(ep + (2u * i + 1u) * 8 + 4, boxes[i]);
        }
    }
}
