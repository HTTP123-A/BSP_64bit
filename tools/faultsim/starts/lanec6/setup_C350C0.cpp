#include "setup.h"
// valid LCPSolver2 in arg(1) with 0..5 manifolds at +EA68 (0..4 contacts at +C8, C350C8..C350EE) and finite impulse float arrays at +EAB4/+EAB8 (C350F0..C35116)
SETUP(0xC350C0) {
    const u32 s = empty(0xEC00), n = random(6);
    arg(1) = s;
    const u32 list = empty(8), arr = empty(n * 4 + 4);
    set(list, arr); set(list + 4, n); set(s + 0xEA68, list);
    const u32 impA = empty(n * 16 + 16), impB = empty(n * 16 + 16);
    set(s + 0xEAB4, impA); set(s + 0xEAB8, impB);
    for (u32 i = 0; i < n; ++i) {
        const u32 m = empty(0xD8);
        set(m + 0xC8, random(5));
        set(arr + i * 4, m);
        for (u32 j = 0; j < 4; ++j) {
            set(impA + (i * 4 + j) * 4, ((int)random(200) - 100) * 0.1f);
            set(impB + (i * 4 + j) * 4, ((int)random(200) - 100) * 0.1f);
        }
    }
}
