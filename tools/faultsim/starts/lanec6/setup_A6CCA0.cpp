#include "setup.h"
// valid global_State in edi with a circular UpVal list at +78/+8C (A6CCA2..A6CCD5) and collectable Lua objects (tt 4..6) for reallymarkobject (A6CCCB)
SETUP(0xA6CCA0) {
    const u32 g = empty(0x140), head = g + 0x78, n = random(6);
    c.edi = g;
    u32 prev = head;
    for (u32 i = 0; i < n; ++i) {
        const u32 uv = empty(0x28), tv = empty(0x10);
        setByte(uv + 5, random(3) ? 0u : (1u + random(7)));
        set(uv + 8, tv);
        const u32 tt = random(4) ? (4u + random(3)) : random(4);
        set(tv + 8, tt);
        if (tt >= 4) {
            const u32 o = empty(0x100);
            setByte(o + 4, tt);
            setByte(o + 5, random(3) ? (1u + random(2)) : 0u);
            set(tv, o);
        }
        set(prev + 0x14, uv); set(uv + 0x10, prev); prev = uv;
    }
    set(prev + 0x14, head); set(head + 0x10, prev);
}
