// fx_particle.h - NativeParticleModel / ParticleEmitter (0xAF0000..0xB0FFFF). Port theo listing capstone (asm\).
#pragma once
#include "fx_core.h"

namespace fx {

// 0xAF73A0 BSP_NativeParticleModel_SubmitRender: thiscall(ctx, a1, a2, a3 khong dung), ret 10h.
FX_FN(f_af73a0) {
    (void)edx;
    const u32 self = ecx, ctx = a[0];
    const u32 cam = e.r32(ctx + 8);
    const u32 mode = e.r32(cam + 0x198);
    if (mode == 2) return CallRet{0, 0.0};
    if (mode == 1 && e.r8(e.r32(self + 0x18C) + 0x7A) == 0) return CallRet{0, 0.0};
    if (e.r8(e.r32(self + 0x18C) + 0x70) == 1 && mode != 3) return CallRet{0, 0.0};
    if (e.r8(call_i(e, 0x51F6B0, 0, {}) + 5) != 0) return CallRet{0, 0.0};
    const u32 sph = call_i(e, vfn(e, self, 0x48), self, {});
    const u32 cls = call_i(e, 0xB71530, cam, {sph});
    if (cls == 0xAAA) return CallRet{0, 0.0};
    if (!(ld(e.rf(self + 0x1D8)) > 0.0035000001080334187)) return CallRet{0, 0.0};   // fcompi + jbe
    const u32 el = call_i(e, 0xB732C0, e.r32(self + 0x1B4), {0});
    if (e.r32(el + 0x10) != 0)
        call_v(e, 0xB72F80, e.r32(self + 0x1B4), {ctx, self, 0x3F800000u, 0x44AAA000u, 0});   // 1.0f, 1365.0f
    if (e.r8(call_i(e, 0x51F520, 0, {}) + 4) != 0) {
        const u32 rnd = e.r32(0xF8D394);
        const u32 rvt = e.r32(rnd);
        const u32 sph2 = call_i(e, vfn(e, self, 0x48), self, {});
        call_v(e, e.r32(rvt + 0xC8), rnd, {sph2, cam, cls});
    }
    return CallRet{0, 0.0};
}

// 0xAF6BE0 BSP_ParticleModel_Complete: thiscall(), ret; tra al (eax giu bit cao nhu exe).
FX_FN(f_af6be0) {
    (void)edx; (void)a;
    const u32 self = ecx;
    u32 eax = call_i(e, 0x51F6B0, 0, {});
    if (e.r8(eax + 4) != 0) return CallRet{(eax & ~0xFFu) | 1u, 0.0};
    if (e.r8(self + 0x1A5) == 0) return CallRet{eax & ~0xFFu, 0.0};
    eax = e.r32(self + 0x198);
    u32 it = e.r32(self + 0x194);
    const u32 end = it + eax * 4;
    for (; it != end; it += 4) {
        const u32 em = e.r32(it);
        if (e.r32(em + 0x10) == 0) continue;
        eax = call_i(e, 0xAFF690, em, {});
        if (e.r32(eax + 0x1C) != 0) return CallRet{eax & ~0xFFu, 0.0};
    }
    const bool z = e.r32(e.r32(self + 0x190) + 0x14) == 0;
    return CallRet{(eax & ~0xFFu) | (z ? 1u : 0u), 0.0};
}

}  // namespace fx
