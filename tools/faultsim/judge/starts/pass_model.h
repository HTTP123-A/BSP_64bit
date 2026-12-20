// pass_model.h (crit5_1219): a MaterialPass (self), its packet {+4 section, +8 index owner, +C node, +10 camera} and the objects the two per-draw rows 00B43410 (ApplyStateAndDraw) and
// 00B44750 (BindGeometryAndDraw) read, built like the C++ twin (game/render/render_core/apply_state.cpp, bind_geometry.cpp). Returns the packet.
#pragma once
#include "setup.h"
#include "fake_renderer.h"
namespace ori {
inline u32 pass_model(u32 pass, bool streams) {
    fake_renderer();

    auto block = [&](u32 stride, u32 nvals) -> u32 {
        if (!random(5)) return 0u;
        const u32 b = empty(0x40), n = random(4), arr = empty(16 * 4 + 8);
        set(b + 4, 1u + random(3)); set(b + 8, arr); set(b + 0xC, n);
        for (u32 i = 0; i < n; ++i) { u32 e = arr + stride * i;
            if (stride == 12) { set(e, random(16)); set(e + 4, 1u + random(13)); set(e + 8, random(8)); }
            else { set(e, 7u + random(0xC0)); set(e + 4, random(4) ? random(6) : random(0x10000)); } }
        (void)nvals; return b; };
    set(pass + 0x18, block(8, 2)); set(pass + 0x20, block(12, 3));
    // owner: textures at +12 + 4 i (count short at +0x38), fallback texture +0x98, +0xC4 -> the pass owner's pair budget object
    const u32 owner = empty(0x100); set(owner + 0x38, random(4)); for (u32 i = 0; i < 4; ++i) set(owner + 12 + 4 * i, random(3) ? object(0x40) : 0u);
    set(owner + 0x98, object(0x40)); set(owner + 0xC4, empty(0x40)); set(pass + 0x14, owner);
    // textures of the pass: {index (negative = the owner's), vertex flag byte}
    const u32 nt = random(5), tarr = empty(8 * 6); set(pass + 0x24, tarr); set(pass + 0x28, nt);
    for (u32 i = 0; i < nt; ++i) { set(tarr + 8 * i, random(3) ? random(3) : ~random(3)); setByte(tarr + 8 * i + 4, random(2)); }
    // shaders
    set(pass + 0x54, random(3) ? object(0x40) : 0u); set(pass + 0x58, random(3) ? object(0x40) : 0u);
    // descs: every register byte FF (= none) except what the cases switch on; +0x74 = register count, +0x84 = texture mask
    for (u32 w : {0x70u, 0x74u}) { const u32 d = empty(0x100); for (u32 o : {8u, 9u, 0x20u, 0x21u, 0x30u, 0x32u, 0x33u, 0x34u, 0x35u, 0x36u, 0x37u}) setByte(d + o, 0xFF);
        setByte(d + 0x74, random(24)); set(d + 0x84, random(2) ? random(0x100) : 0u); set(d + 0x78, 0u); set(d + 0x7C, 0u); set(pass + w, d); }
    set(0xE13078, random(12)); set(pass + 0x6c, 0u); set(pass + 0x78, ~0u); set(pass + 0x7c, ~0u);
    // packet / section / material
    const u32 pk = empty(0x40), sec = empty(0x100), mat = empty(0x200), cam = empty(0x200);
    set(mat + 0x34, random(3)); for (u32 i = 0; i < 4; ++i) set(mat + 16 + 4 * i, random(3) ? object(0x40) : 0u);
    set(mat + 0x104, random(3) ? random(50) : 0xFFFFFFFFu); set(mat + 8, random(3) ? 0u : slot(0x20));
    set(sec + 8, random(8)); set(sec + 12, random(0x1000)); set(sec + 16, random(0x1000)); set(sec + 20, random(0x1000)); set(sec + 24, random(0x400)); set(sec + 0x20, mat); set(sec + 0x4c, 0u);
    set(cam + 0x198, random(3)); set(pk + 4, sec); set(pk + 8, empty(0x100)); set(pk + 12, empty(0x200)); set(pk + 16, cam);
    if (streams) {   // geometry: 1..3 vertex streams {vtable, .. +54 flags, +70 base vertex}, layout, instance count (+1C), indexed byte (+58), vertices (+10); the index owner (+8 of the packet) with +60 indices
        const u32 n = 1 + random(3); set(sec + 0x4C, n); set(sec + 0x1C, random(3) == 0 ? 1u + random(4) : 0u); setByte(sec + 0x58, random(2)); set(sec + 0x10, random(100)); set(sec + 0x50, empty(0x80));
        for (u32 i = 0; i < n; ++i) { const u32 st = empty(0x100); set(st, VTAB); set(st + 0x54, random(2) ? 0x40000001u : (random(2) ? 0x80000000u : random(8))); set(st + 0x70, random(50)); set(sec + 0x3C + 4 * i, st); }
        const u32 ib = empty(0x100), ix = empty(0x40); set(ix + 0x20, random(300)); set(ib + 0x60, random(4) ? ix : 0u); set(pk + 8, ib);
        set(owner + 0x13C, 0u); }
    // draw statistics manager
    const u32 man = empty(0x700); setByte(man + 0x681, random(3) == 0); set(0xF8D39C, man);
    return pk;
}
}
