// fake_renderer.h (crit5_1219): the renderer object of the exe at [F8D394] with a fake Direct3D 9 device in it (fakedev.cpp: learn() = device at [[F8D394] + 1A10], mark at +12 = 'd3D9',
// vtable of 119 slots whose words are b + stride * (17 + i); the stubs lie in unmapped guest memory, every call to one ends in ext() -> fd_call()).
#pragma once
#include "setup.h"
namespace ori {
inline u32 fake_renderer(u32 size = 0x2400) {
    const u32 stubs = 0x06400000u, stride = 16, first = 17, slots = 119, MARK = 0x39443364u;
    const u32 r = empty(size), vt = empty(4 * slots), d = empty(64);
    set(r, VTAB);   // the renderer's own virtual methods (bind texture +130, draw +13C/+140 ...): the judge's made-up slots, answered and compared like every made-up callee
    for (u32 i = 0; i < slots; ++i) set(vt + 4 * i, stubs + stride * (first + i));
    set(d, vt); set(d + 4, 1u); set(d + 12, MARK);
    set(r + 0x1A10, d); set(0xF8D394, r);
    return r;
}
}
