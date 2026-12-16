#include "setup.h"
// valid DYN_SAPBroadPhaseManager2: pending count (+0x240, C40157) covering alloca (1..40) and malloc (64..79) paths (C40175..C401DE), dynamic/static proxy lists (+0x1e4/+0x130, C401E1..C40218), 3 sorted axis endpoint pools/lists (+0x04/+0x38/+0x6c, C40500..C40653), and active pair list (+0xa0..0xd0, C406B4..C407F0)
SETUP(0xC40140) {
    const u32 mode = random(20);
    const u32 count = mode == 0 ? 0u : (mode < 16 ? 1u + random(40) : 64u + random(16));
    const u32 preCount = random(4);
    const u32 staticMode = random(8);
    const float span = (float)(count * 2 + 8);
    u32 dynList[96], statList[96], pre[4], dynN = 0, statN = 0;
    float preMin[4][3], preMax[4][3];
    const u32 pendArr = count ? empty(4 * count) : 0u;
    for (u32 i = 0; i < preCount + count; ++i) {
        const u32 p = empty(0x50);
        set(p, empty(0x40));
        const float x0 = -0.5f * span + 0.5f * (float)random(count * 4 + 16) + 0.013f * (float)random(97);
        const float y0 = -4.0f + 0.5f * (float)random(16) + 0.013f * (float)random(97);
        const float z0 = -4.0f + 0.5f * (float)random(16) + 0.013f * (float)random(97);
        const float x1 = x0 + 0.25f + 0.5f * (float)random(7);
        const float y1 = y0 + 0.25f + 0.5f * (float)random(7);
        const float z1 = z0 + 0.25f + 0.5f * (float)random(7);
        set(p + 0x04, x0); set(p + 0x08, y0); set(p + 0x0c, z0);
        set(p + 0x10, x1); set(p + 0x14, y1); set(p + 0x18, z1);
        const u32 isStat = staticMode == 0 ? 0u : (staticMode == 1 ? 1u : (random(3) == 0 ? 1u : 0u));
        setByte(p + 0x1c, isStat);
        if (isStat) statList[statN++] = p; else dynList[dynN++] = p;
        if (i < preCount) {
            setByte(p + 0x38, 1u);
            pre[i] = p;
            preMin[i][0] = x0; preMin[i][1] = y0; preMin[i][2] = z0;
            preMax[i][0] = x1; preMax[i][1] = y1; preMax[i][2] = z1;
        } else {
            set(pendArr + 4 * (i - preCount), p);
        }
    }
    auto linkProxies = [](u32 headS, u32 tailS, u32 cntAt, const u32* a, u32 n) {
        set(headS - 0x10, 0u); set(headS - 0x0c, 0u); set(headS - 0x08, 0u); set(headS - 0x04, 0u);
        u32 prev = headS;
        for (u32 i = 0; i < n; ++i) { set(prev + 0x4c, a[i]); set(a[i] + 0x48, prev); prev = a[i]; }
        set(prev + 0x4c, tailS); set(tailS + 0x48, prev); set(tailS + 0x4c, 0u); set(headS + 0x48, 0u);
        set(cntAt, n);
    };
    linkProxies(self + 0xe4, self + 0x134, self + 0x184, statList, statN);
    linkProxies(self + 0x198, self + 0x1e8, self + 0x238, dynList, dynN);
    for (u32 ax = 0; ax < 3; ++ax) {
        const u32 A = self + 0x24 + ax * 0x34, h = A - 0x10;
        if (random(2)) { set(A - 0x20, 0u); set(A - 0x1c, 0u); set(A - 0x18, 0u); }
        else { set(A - 0x20, empty(16)); set(A - 0x1c, 0u); set(A - 0x18, 4u); }
        if (random(3) == 0) { const u32 f0 = empty(0x10), f1 = empty(0x10); set(f0 + 0x0c, f1); set(f1 + 0x0c, 0u); set(A - 0x14, f0); }
        else { set(A - 0x14, 0u); }
        float ev[8]; u32 et[8], m = 0;
        for (u32 i = 0; i < preCount; ++i) { ev[m] = preMin[i][ax]; et[m++] = pre[i] | 1u; ev[m] = preMax[i][ax]; et[m++] = pre[i]; }
        for (u32 i = 1; i < m; ++i) {
            const float kv = ev[i]; const u32 kt = et[i]; u32 j = i;
            while (j > 0 && ev[j - 1] > kv) { ev[j] = ev[j - 1]; et[j] = et[j - 1]; --j; }
            ev[j] = kv; et[j] = kt;
        }
        u32 prev = h;
        for (u32 i = 0; i < m; ++i) {
            const u32 ep = empty(0x10);
            set(ep, ev[i]); set(ep + 4, et[i]); set(ep + 8, prev); set(prev + 0x0c, ep);
            set((et[i] & ~1u) + ((et[i] & 1u) ? 0x20u : 0x2cu) + ax * 4, ep);
            prev = ep;
        }
        set(prev + 0x0c, A); set(A + 8, prev); set(A + 0x0c, 0u); set(h + 8, 0u); set(A + 0x10, m);
    }
    const u32 P = self + 0xc0, pH = P - 0x10, pairN = random(4);
    set(P - 0x20, 0u); set(P - 0x1c, 0u); set(P - 0x18, 0u); set(P - 0x14, 0u);
    u32 prev = pH;
    for (u32 i = 0; i < pairN; ++i) { const u32 nd = empty(0x20); set(prev + 0x0c, nd); set(nd + 8, prev); prev = nd; }
    set(prev + 0x0c, P); set(P + 8, prev); set(P + 0x0c, 0u); set(pH + 8, 0u); set(P + 0x10, pairN);
    set(self + 0x23c, pendArr); set(self + 0x240, count); set(self + 0x244, count);
}
