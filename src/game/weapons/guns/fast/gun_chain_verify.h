// gun_chain_verify.h - [fast_guns] enabled=2: what the fast path would do, compared with what the old path did.
#pragma once
#include "gun_chain.h"

namespace fg {
inline bool Near(const float* a, const float* b, int n, float tol) {
    for (int i = 0; i < n; ++i)
        if (bits(a[i]) != bits(b[i]) && !(std::fabs(a[i] - b[i]) <= tol)) return false;
    return true;
}
// does `world` (16 floats) hold local * parent.world? A parent that is not valid now cannot be asked: true
inline bool WorldMatches(u32 node, const float* o) {
    const u32 p = U(node + 0x30);
    float w[16]; float big = 1.0f;
    if (!p) CopyM44(w, node + 0xB0);
    else if (!(B(p + 0x5C) & 2)) return true;
    else {
        ComposeAffine(w, node + 0xB0, p + 0xF0);
        for (int i = 0; i < 3; ++i) big = (std::max)(big, (std::max)(std::fabs(R(p + 0x120 + 4 * i)), std::fabs(R(node + 0xE0 + 4 * i))));
    }
    for (int i = 0; i < 4; ++i)
        if (!Near(w + 4 * i, o + 4 * i, 3, i == 3 ? big * 2e-5f : 2e-5f)) return false;
    return true;
}
inline bool WorldMatches(u32 node, u32 world) { return WorldMatches(node, reinterpret_cast<const float*>(static_cast<uintptr_t>(world))); }   // a guest matrix
struct Verify {
    struct Node { u32 a = 0; Skip s = WRITE; Rows rows; float local[16], world[16]; } n[2];
    u32 gun; float dt; Rec r;
    u8 barrel[32 * 0x14]; u32 nb;
    Verify(u32 gun_, float dt_) : gun(gun_), dt(dt_) {
        ++g.st.guns;
        RecInit(r, gun);
        Trig(gun, r);
        const u32 b = U(gun + 0x3D4);
        nb = (std::min)(static_cast<u32>(Count(b, U(gun + 0x3D8), 0x14)), 32u);
        if (nb) memcpy(barrel, reinterpret_cast<void*>(b), nb * 0x14);
        for (u32 i = 0; i < nb; ++i) StepBarrel(reinterpret_cast<uintptr_t>(barrel) + 0x14 * i, gun, dt);
        const u32 ny = U(gun + 0x3BC), np = U(gun + 0x3C8);
        if (0.0f >= dt || !ny || r.sy != r.sy || r.sp != r.sp) return;   // NaN angle: nothing to compare
        Take(n[0], ny, np ? YawRows(r) : BothRows(r), !np);
        if (np) Take(n[1], np, PitchRows(r), false);
    }
    void Take(Node& x, u32 a, const Rows& rows, bool w1) {
        x.a = a; x.rows = rows; x.s = Judge(a, rows.a, rows.b, rows.c, w1);
        memcpy(x.local, &R(a + 0xB0), 64); memcpy(x.world, &R(a + 0xF0), 64);
        ++g.st.nodes;
        if (x.s == SAME_DIRTY) ++g.st.skipDirty; else if (x.s == SAME_VALID) ++g.st.skipValid;
    }
    const char* Check() {                    // after the old path; nullptr = as predicted
        ++g.st.checked;
        const char* bad = nullptr;
        if (nb && memcmp(barrel, reinterpret_cast<void*>(U(gun + 0x3D4)), nb * 0x14)) bad = "barrel record";
        for (const Node& x : n) {
            if (!x.a) continue;
            if (!Near(reinterpret_cast<const float*>(&x.rows), &R(x.a + 0xB0), 12, 1e-6f)) bad = "node rotation";
            if (x.s == WRITE || memcmp(x.local, &R(x.a + 0xB0), 64)) {   // translation changed by a recoiling barrel on the same node: not our skip
                if (x.s != WRITE && memcmp(x.local, &R(x.a + 0xB0), 48)) bad = "skipped node";
                continue;
            }
            if (x.s == SAME_VALID && !WorldMatches(x.a, x.world)) bad = "stale world";
        }
        if (bad) ++g.st.bad;
        return bad;
    }
};
}  // namespace fg
