// fx_effect.h - EffectManager / PointEffect (0x866xxx..0x868xxx). Port theo listing capstone (asm\*.asm).
#pragma once
#include "fx_core.h"

namespace fx {

// 0x867EE0 BSP_EffectManager_Update: thiscall(float dt, u32 a2), ret 8.
//   +10h/+14h: mang con tro effect (begin, count): AdvanceTransform cho moi phan tu != 0 (end tinh 1 lan).
//   DispatchEntries(dt, a2). Roi mang +10h lan 2: UpdateChildren tung phan tu; effect da xong (byte +9 != 0,
//   int +1Ch <= 0, byte +0Ah == 0, mang +0Ch/+10h toan 0) -> EraseUnordered(&it) (it khong tang, khong doc lai).
//   Cuoi: FlushPendingDeletes 0x8671A0.
FX_FN(f_867ee0) {
    (void)edx;
    const u32 self = ecx, dt = fpass(a[0]), a2 = a[1];
    {
        const u32 count = e.r32(self + 0x14);
        const u32 begin = e.r32(self + 0x10);
        const u32 end = begin + count * 4;
        for (u32 p = begin; p != end; p += 4) {
            const u32 c = e.r32(p);
            if (nz(c)) call_v(e, 0x867D00, c, {dt, a2});
        }
    }
    call_v(e, 0x866C60, self, {dt, a2});
    const u32 arr = self + 0x10;
    u32 it = e.r32(arr);
    u32 end = it + e.r32(arr + 4) * 4;
    while (it != end) {
        call_v(e, 0x867790, e.r32(it), {dt, a2});
        const u32 c = e.r32(it);
        bool erase = false;
        if (e.r8(c + 9) != 0 && (i32)e.r32(c + 0x1C) <= 0 && e.r8(c + 0xA) == 0) {
            u32 q = e.r32(c + 0xC);
            const u32 qend = q + e.r32(c + 0x10) * 4;
            erase = true;
            for (; q != qend; q += 4)
                if (nz(e.r32(q))) { erase = false; break; }
        }
        if (erase) {
            const u32 m = e.local_mark(), loc = e.local(4);
            e.w32(loc, it);
            call_v(e, 0x81B010, arr, {loc});
            e.local_release(m);
        } else {
            it += 4;
        }
        end = e.r32(arr) + e.r32(arr + 4) * 4;
    }
    call_v(e, 0x8671A0, self, {});
    return CallRet{0, 0.0};
}


// 0x866C60 BSP_EffectManager_DispatchEntries: thiscall(float dt, u32 a2), ret 8.
//   [F87608] = dt (movss, giu bit), [F8760C] = a2. Moi phan tu mang +1Ch/+20h: job = FrameJobPool+4,
//   job->vt[4](EffectJob_GetSingleton(), phan tu). Cuoi: (FrameJobPool+4)->vt[8](1).
FX_FN(f_866c60) {
    (void)edx;
    const u32 self = ecx, dt = spass(a[0]), a2 = a[1];
    const u32 count = e.r32(self + 0x20);
    e.w32(0xF8760C, a2);
    u32 it = e.r32(self + 0x1C);
    const u32 end = e.r32(self + 0x1C) + count * 4;
    e.w32(0xF87608, dt);
    for (; it != end; it += 4) {
        const u32 pool = call_i(e, 0x4C1130, 0, {});
        const u32 entry = e.r32(it);
        const u32 job = pool + 4;
        const u32 single = call_i(e, 0x8667F0, 0, {});
        call_v(e, vfn(e, job, 4), job, {single, entry});
    }
    const u32 pool = call_i(e, 0x4C1130, 0, {});
    call_v(e, e.r32(e.r32(pool + 4) + 8), pool + 4, {1});
    return CallRet{0, 0.0};
}

// tha tham chieu dem (InterlockedDecrement ve 0 -> vt[0] cua doi tuong)
template <class E> inline void release_ref(E& e, u32 obj) {
    if (call_i(e, e.r32(IAT_InterlockedDecrement), 0, {obj + 4}) == 0) call_v(e, e.r32(e.r32(obj)), obj, {});
}

// 0x867790 BSP_Effect_UpdateChildren: thiscall(float dt, u32 a2), ret 8. Khung SEH cua exe (try-level cho con tro
// tam) khong port: game khong nem ngoai le C++ qua day (xem HOOK_NOTES).
FX_FN(f_867790) {
    (void)edx;
    const u32 self = ecx, dt = fpass(a[0]), a2 = a[1];
    u32 slot2 = e.r32(e.r32(self + 0x84) + 8);
    u32 slot = e.r32(self + 0xC);
    const u32 end = slot + e.r32(self + 0x10) * 4;
    u32 k = 0;
    for (; slot != end; slot += 4, slot2 += 4, k += 4) {
        u32 c = e.r32(slot);
        if (nz(c)) {
            const u32 st = e.r32(c + 0x18);
            if (st != 1 && st != 4) call_v(e, vfn(e, c, 0x28), c, {dt, a2});
            c = e.r32(slot);
            bool go = true;
            if (e.r8(c + 0xC) != 0) go = (call_i(e, vfn(e, c, 8), c, {}) & 0xFF) != 0;
            if (go) {
                c = e.r32(slot);
                if (e.r8(c + 0xC) != 0) {
                    const u32 f = vfn(e, c, 0x30);
                    e.w8(c + 0xC, 0);
                    call_v(e, f, c, {});
                }
                call_v(e, 0x867320, self + 0x18, {slot});
                const u32 o = e.r32(slot);
                if (o != 0) {
                    release_ref(e, o);
                    e.w32(slot, 0);
                }
                e.w32(slot, 0);
            }
        }
        if (nz(e.r32(slot))) continue;
        if (e.r8(self + 8) != 0) continue;
        u32 src = e.r32(slot2);
        if ((call_i(e, vfn(e, src, 8), src, {}) & 0xFF) == 0) {
            const u32 s2 = e.r32(slot2);
            if (e.r8(s2 + 0x10) != 0) continue;
            if (e.r32(s2 + 0x14) != e.r32(self + 0x88)) continue;
        }
        src = e.r32(slot2);
        const u32 child = call_i(e, vfn(e, src, 0x18), src, {self});
        const u32 cell = e.r32(self + 0xC) + k;
        const u32 old = e.r32(cell);
        if (old != child) {
            e.w32(cell, child);
            if (child != 0) call_i(e, e.r32(IAT_InterlockedIncrement), 0, {child + 4});
            if (old != 0) release_ref(e, old);
        }
        if (child != 0) release_ref(e, child);
    }
    const u32 arr = self + 0x18;
    u32 it = e.r32(arr);
    u32 end2 = it + e.r32(self + 0x1C) * 4;
    while (it != end2) {
        u32 c = e.r32(it);
        call_v(e, vfn(e, c, 0x28), c, {dt, a2});
        c = e.r32(it);
        if ((call_i(e, vfn(e, c, 8), c, {}) & 0xFF) != 0) {
            const u32 m = e.local_mark(), loc = e.local(4);
            e.w32(loc, it);
            call_v(e, 0x867210, arr, {loc});
            e.local_release(m);
        } else {
            it += 4;
        }
        end2 = e.r32(arr) + e.r32(arr + 4) * 4;
    }
    if (fbits(a[0]) > 0.0f) e.w32(self + 0x88, e.r32(self + 0x88) + 1);    // comiss dt, 0.0 (SSE, bit goc)
    return CallRet{0, 0.0};
}

// 0x867D00 BSP_Effect_AdvanceTransform: thiscall(float dt, u32 a2 khong dung), ret 8.
FX_FN(f_867d00) {
    (void)edx;
    const u32 s = ecx;
    const float dtf = fbits(a[0]);
    if (e.r8(s + 0xA) != 0) call_v(e, 0x866F50, s, {});
    e.wf(s + 0x80, st32(xadd<PC>(ld(dtf), ld(e.rf(s + 0x80)))));
    if (nz(e.r32(s + 0x8C))) {
        const u32 node = e.r32(s + 0x8C);
        if (e.r8(node + 0x44) == 0) {
            if (!(e.r8(node + 0x5C) & 2)) call_v(e, 0xB6DB70, node, {});
            const u32 vt = e.r32(e.r32(s + 0x110));
            const u32 m = e.local_mark(), tmp = e.local(64);
            const u32 r = call_i(e, 0x413920, s + 0xD0, {tmp, node + 0xF0});
            call_v(e, e.r32(vt + 0x34), e.r32(s + 0x110), {r});
            e.local_release(m);
        } else {
            call_v(e, 0x42D9A0, s + 0x8C, {0});
            call_v(e, 0x867B10, s, {});
            e.w8(s + 9, 1);
        }
    }
    if (e.r32(s + 0x28) == 0 && e.r32(s + 0x2C) == 0) return CallRet{0, 0.0};
    const double sum = xadd<PC>(ld(e.rf(s + 0x48)), ld(dtf));
    const double lim = ld(e.rf(s + 0x4C));
    if (!(sum > lim)) {                         // fcomi + jbe: <=, hoac unordered
        e.wf(s + 0x48, st32(sum));
        return CallRet{0, 0.0};
    }
    e.w32(s + 0x30, fpass(e.r32(s + 0x3C)));
    e.w32(s + 0x34, fpass(e.r32(s + 0x40)));
    e.w32(s + 0x38, fpass(e.r32(s + 0x44)));
    const u32 node = e.r32(s + 0x110);
    if (!(e.r8(node + 0x5C) & 2)) call_v(e, 0xB6DB70, node, {});
    const u32 p0 = e.r32(node + 0x120), p1 = e.r32(node + 0x124), p2 = e.r32(node + 0x128);
    e.w32(s + 0x3C, p0);
    e.w32(s + 0x40, p1);
    e.w32(s + 0x44, p2);
    if ((i32)e.r32(s + 0x88) > 1 && dtf > 0.0f) {
        if (e.r32(s + 0x28) != 0) {
            const float v8 = st32(xsub<PC>(ld(e.rf(s + 0x3C)), ld(e.rf(s + 0x30))));
            const float vc = st32(xsub<PC>(ld(e.rf(s + 0x40)), ld(e.rf(s + 0x34))));
            const float v10 = st32(xsub<PC>(ld(e.rf(s + 0x44)), ld(e.rf(s + 0x38))));
            const float d = st32(xadd<PC>(ld(e.rf(s + 0x48)), ld(dtf)));
            const float q0 = st32(xdiv<PC>(ld(v8), ld(d)));
            const float q1 = st32(xdiv<PC>(ld(vc), ld(d)));
            const float q2 = st32(xdiv<PC>(ld(v10), ld(d)));
            e.wf(s + 0x5C, q0);
            e.wf(s + 0x60, q1);
            e.wf(s + 0x64, q2);
        }
        if (e.r32(s + 0x2C) != 0) {
            e.wf(s + 0x68, st32(xsub<PC>(ld(e.rf(s + 0x3C)), ld(e.rf(s + 0x30)))));
            e.wf(s + 0x6C, st32(xsub<PC>(ld(e.rf(s + 0x40)), ld(e.rf(s + 0x34)))));
            e.wf(s + 0x70, st32(xsub<PC>(ld(e.rf(s + 0x44)), ld(e.rf(s + 0x38)))));
        }
    }
    e.w32(s + 0x48, 0);
    return CallRet{0, 0.0};
}

// 0x8585D0 BSP_TraceLineEffectInstance_Update: thiscall(float dt, u32 a2 khong dung), ret 8.
FX_FN(f_8585d0) {
    (void)edx;
    const u32 self = ecx, dt = fpass(a[0]);
    const u32 node = e.r32(e.r32(self + 0x10) + 0x110);
    if (!(e.r8(node + 0x5C) & 2)) call_v(e, 0xB6DB70, node, {});
    const u32 m = e.local_mark(), v = e.local(12);
    e.w32(v, e.r32(node + 0x120));
    e.w32(v + 4, e.r32(node + 0x124));
    e.w32(v + 8, e.r32(node + 0x128));
    call_v(e, 0xAF2630, e.r32(self + 0x1C), {v, dt});
    e.local_release(m);
    call_v(e, 0xAF1EB0, e.r32(self + 0x1C), {dt});
    if (e.r8(e.r32(self + 0x10) + 9) != 0) e.w8(e.r32(self + 0x1C) + 0x194, 1);
    return CallRet{0, 0.0};
}

// 0x4842C0 BSP_PointEffect_SetWorldPoint: thiscall(const float* p), ret 4.
FX_FN(f_4842c0) {
    (void)edx;
    const u32 self = ecx, p = a[0];
    const u32 o = e.r32(self + 0x110);
    call_v(e, vfn(e, o, 0x30), o, {p});
    const u32 parent = e.r32(self + 0x8C);
    u32 src = p;
    const u32 m = e.local_mark();
    if (nz(parent)) {
        const u32 inv = call_i(e, 0xB6E0D0, parent, {});
        const u32 tmp = e.local(12);
        src = call_i(e, 0x4142E0, p, {tmp, inv});
    }
    e.w32(self + 0x100, fpass(e.r32(src)));
    e.w32(self + 0x104, fpass(e.r32(src + 4)));
    e.w32(self + 0x108, fpass(e.r32(src + 8)));
    e.local_release(m);
    return CallRet{0, 0.0};
}

// 0xAF0520 BSP_FoliageGroupManager_RebuildParticleFrame: stdcall(model), ret 4 (khong doc ecx).
FX_FN(f_af0520) {
    (void)edx; (void)ecx;
    call_v(e, 0xAF63A0, a[0], {e.r32(e.r32(0xF8C274) + 0x1C)});
    return CallRet{0, 0.0};
}


// 0x815370 BSP_EffectGroup_SetScalar: thiscall(float v), ret 4. Mang +0Ch/+10h (bo qua null) va +18h/+1Ch:
//   phan_tu->vt[14h](v). Moi mang tinh end mot lan.
FX_FN(f_815370) {
    (void)edx;
    const u32 self = ecx, v = fpass(a[0]);
    {
        u32 it = e.r32(self + 0xC);
        const u32 end = it + e.r32(self + 0x10) * 4;
        for (; it != end; it += 4) {
            const u32 c = e.r32(it);
            if (nz(c)) call_v(e, vfn(e, c, 0x14), c, {v});
        }
    }
    u32 it = e.r32(self + 0x18);
    const u32 end = it + e.r32(self + 0x1C) * 4;
    for (; it != end; it += 4) {
        const u32 c = e.r32(it);
        call_v(e, vfn(e, c, 0x14), c, {v});
    }
    return CallRet{0, 0.0};
}

// 0x8726C0 BSP_EffectSoundInstance_SetParameterFraction: thiscall(u32 id, float f), ret 8.
//   snd = +1Ch; snd->vt[28h](&r[3], id); v = (r[2]-r[1])*f + r[1] (x87, PC); snd->vt[2Ch](r[0], v).
FX_FN(f_8726c0) {
    (void)edx;
    const u32 self = ecx;
    const u32 snd = e.r32(self + 0x1C);
    if (!nz(snd)) return CallRet{0, 0.0};
    const u32 m = e.local_mark(), r = e.local(12);
    call_v(e, vfn(e, snd, 0x28), snd, {r, a[0]});
    const double hi = ld(e.rf(r + 8)), lo = ld(e.rf(r + 4));
    const u32 snd2 = e.r32(self + 0x1C);
    const u32 f = vfn(e, snd2, 0x2C);
    const u32 r0 = e.r32(r);
    const double v = xadd<PC>(xmul<PC>(xsub<PC>(hi, lo), ld(fbits(a[1]))), lo);
    e.local_release(m);
    call_v(e, f, snd2, {r0, bitsf(st32(v))});
    return CallRet{0, 0.0};
}

// 0x872F40 BSP_EffectSoundInstance_Update: thiscall(a0, a1 khong dung), ret 8.
//   snd(+1Ch)->vt[34h](vi tri node 3 float, van toc effect+5Ch 3 float) - 6 dword theo gia tri.
FX_FN(f_872f40) {
    (void)edx;
    const u32 self = ecx;
    const u32 snd = e.r32(self + 0x1C);
    if (!nz(snd)) return CallRet{0, 0.0};
    const u32 eff = e.r32(self + 0x10);
    const u32 v0 = fpass(e.r32(eff + 0x5C)), v1 = fpass(e.r32(eff + 0x60)), v2 = fpass(e.r32(eff + 0x64));
    const u32 node = e.r32(e.r32(self + 0x10) + 0x110);
    if (!(e.r8(node + 0x5C) & 2)) call_v(e, 0xB6DB70, node, {});
    const u32 f = vfn(e, snd, 0x34);
    const u32 p0 = fpass(e.r32(node + 0x120)), p1 = fpass(e.r32(node + 0x124)), p2 = fpass(e.r32(node + 0x128));
    call_v(e, f, snd, {p0, p1, p2, v0, v1, v2});
    return CallRet{0, 0.0};
}

// 0x872770 BSP_RegisteredModelEffect_SetValue1DC: thiscall(float v), ret 4 (movss, giu bit).
FX_FN(f_872770) {
    (void)edx;
    e.w32(e.r32(ecx + 0x1C) + 0x1DC, a[0]);
    return CallRet{0, 0.0};
}

// 0x872740 BSP_RegisteredModelEffect_Update: thiscall(float dt, model), ret 8.
//   ParticleModel_Update(+1Ch)(dt, edx_vao[31:8] | (model->+198h == 3)): byte thap la co, 3 byte cao = EDX cua noi goi.
FX_FN(f_872740) {
    const u32 flag = (edx & 0xFFFFFF00u) | (e.r32(a[1] + 0x198) == 3 ? 1u : 0u);
    call_v(e, 0xAF6DD0, e.r32(ecx + 0x1C), {fpass(a[0]), flag});
    return CallRet{0, 0.0};
}

// 0x53D9C0 BSP_PointEffect_SetWorldMatrix: thiscall(const float* m), ret 4.
FX_FN(f_53d9c0) {
    (void)edx;
    const u32 self = ecx, mtx = a[0];
    const u32 o = e.r32(self + 0x110);
    call_v(e, vfn(e, o, 0x34), o, {mtx});
    const u32 parent = e.r32(self + 0x8C);
    if (nz(parent)) {
        const u32 inv = call_i(e, 0xB6E0D0, parent, {});
        const u32 m = e.local_mark(), tmp = e.local(64);
        const u32 r = call_i(e, 0x413920, mtx, {tmp, inv});
        call_v(e, 0x4134F0, self + 0xD0, {r});
        e.local_release(m);
    } else {
        call_v(e, 0x4134F0, self + 0xD0, {mtx});
    }
    return CallRet{0, 0.0};
}

// 0x866B70 BSP_EffectHandle_RequestStop: thiscall(), ret. Khoa (IAT 0xCE2218/0xCE2210 = Enter/LeaveCriticalSection
// theo cap) quanh: +9 = 0; neu +8 != 0 thi +0Ah = 1.
FX_FN(f_866b70) {
    (void)edx; (void)a;
    const u32 self = ecx;
    const u32 mgr = call_i(e, 0x866440, 0, {});
    const u32 lk = e.r32(mgr + 4);
    if (lk != 0) {
        call_v(e, e.r32(0xCE2218), 0, {lk});
        e.w32(lk + 0x18, e.r32(lk + 0x18) + 1);
    }
    const u8 b8 = e.r8(self + 8);
    e.w8(self + 9, 0);
    if (b8 != 0) e.w8(self + 0xA, 1);
    if (lk != 0) {
        e.w32(lk + 0x18, e.r32(lk + 0x18) - 1);
        call_v(e, e.r32(0xCE2210), 0, {lk});
    }
    return CallRet{0, 0.0};
}

// 0x822770 BSP_UnitDamageSmoke_GrowSlots: thiscall(float f), ret 4.
//   n = ftol((cnt+1) * f) (x87 PC), n = min(n, cnt) (co dau); cap = vector 8 byte +0Ch/+14h;
//   n > cap (khong dau) -> 0x822560(+8)(n, {0, 0.0f}) (phan tu mau 8 byte theo gia tri).
FX_FN(f_822770) {
    (void)edx;
    const u32 self = ecx;
    const i32 cnt1 = (i32)(e.r32(self + 0x2C) + 1);
    const i32 n0 = ftol_sse(xmul<PC>((double)cnt1, ld(fbits(a[0]))));
    const i32 cnt = (i32)e.r32(self + 0x2C);
    const u32 n = (u32)(n0 < cnt ? n0 : cnt);
    const u32 b = e.r32(self + 0xC);
    const u32 cap = b == 0 ? 0u : (u32)((i32)(e.r32(self + 0x10) - b) >> 3);
    if (n > cap) call_v(e, 0x822560, self + 8, {n, 0u, 0u});
    return CallRet{0, 0.0};
}

}  // namespace fx
