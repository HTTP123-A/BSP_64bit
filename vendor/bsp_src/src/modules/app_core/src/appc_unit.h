// appc_unit.h - app_core: UnitInstance per-frame timers (+ the small RefPtr / vector helpers it inlines).
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
#pragma once
#include <cmath>
#include "appc_env.h"
#include "appc_frame.h"

namespace appc {

// 008762A0 vector<16-byte record>::at (thiscall vec, (i), ret 4): checked (0xBF6713) like the exe.
template <class E>
u32 vec16_at_8762a0(E& e, u32 v, u32 i) {
    const u32 c = e.r32(v + 4);
    if (!c || i >= (u32)((i32)(e.r32(v + 8) - c) >> 4)) invalid_param(e);
    return i * 16u + e.r32(v + 4);
}

// 00440490 RefPtr copy-construct (thiscall slot, (src*), ret 4): refcount at obj+4 (InterlockedIncrement).
template <class E>
u32 refptr_copy_440490(E& e, u32 slot, u32 src) {
    e.w32(slot, 0);
    const u32 p = e.r32(src);
    if (p) {
        e.w32(slot, p);
        e.xinc(p + 4);
    }
    return slot;
}
// 00440A30 BSP_RefPtrSlot_Release (thiscall slot): InterlockedDecrement, 0 -> vcall 0 (no stack arg), slot = 0.
template <class E>
void refptr_release_440a30(E& e, u32 slot) {
    const u32 p = e.r32(slot);
    if (!p) return;
    if (e.xdec(p + 4) == 0) call_v(e, vfn(e, p, 0), p, {});
    e.w32(slot, 0);
}
// 004845D0 BSP_RetainedReference_Assign (thiscall slot, (src*), ret 4)
template <class E>
u32 refptr_assign_4845d0(E& e, u32 slot, u32 src) {
    const u32 n = e.r32(src);
    const u32 o = e.r32(slot);
    if (o == n) return slot;
    e.w32(slot, n);
    if (n) e.xinc(n + 4);
    if (o && e.xdec(o + 4) == 0) call_v(e, vfn(e, o, 0), o, {});
    return slot;
}
// 00414D10 BSP_Vector3f_TransformAffinePointViaScratch (ecx = out, edx = point, (matrix), ret 4) -> out
template <class E>
u32 transform_point_414d10(E& e, u32 out, u32 pt, u32 m) {
    const u32 mk = e.local_mark();
    const u32 t = e.local(12);
    call_v(e, ::game::exe::fn::ship::showImpact, pt, {t, m});
    e.w32(out, e.r32(t));
    e.w32(out + 4, e.r32(t + 4));
    e.w32(out + 8, e.r32(t + 8));
    e.local_release(mk);
    return out;
}

// 00956600 BSP_UnitInstance_UpdateTimers (thiscall UnitInstance*, (float dt), ret 4)
// Calls kept in the exe: GetHealth 923BE0, GetWorldMatrix 42D7E0, TransformAffinePoint 4142E0, RefreshWorld 414DB0,
// vcall 34h, PointAnnouncement 49C940, PointEffect_Create 8689C0 (ecx = out RefPtr, edx = parent, 5 stack args; it
// returns ecx -> the port uses the out slot), EffectHandle_RequestStop 866B70, B78670, AnimatorRegistry_GetFloat
// B77480 (B6DC90 = tail jump to it with ecx = [ecx+130h]), vcall 24h, Math_ClampInPlace 415690,
// Game_GetEffectiveGameMode 4BCA50, SceneNode_SetVisibilityFactor B6DA70, refcount destroy vcall 0.
// By-value RefPtr argument of 8689C0: copy-constructed (440490, refcount +1) into a local and its 4 bytes passed by
// value (RefPtr = one pointer, no self reference -> same as constructing it in the argument slot; the callee releases
// the slot it gets). CRT fmod 0xBF857A (fprem, exact for float operands) -> std::fmod.
template <class R, class E>
void unit_update_timers_956600(E& e, u32 s, u32 dtb) {
    const R dt = (R)fbits(dtb);
    const float v728 = e.rf(s + 0x728);
    e.wf(s + 0x524, st<R>(dt + (R)e.rf(s + 0x524)));
    if (v728 > 0.0f) {
        const float t = st<R>((R)v728 - dt);
        if (0.0f > t) e.w32(s + 0x728, 0); else e.wf(s + 0x728, t);
    }
    const float t2 = st<R>((R)e.rf(s + 0x6D8) - dt);
    e.wf(s + 0x6D8, t2);
    const u32 mk = e.local_mark();
    if (0.0f > t2) {
        const u32 p = e.r32(s + 0x354);
        if (p && e.r32(p + 0xC) && ((i32)(e.r32(p + 0x10) - e.r32(p + 0xC)) >> 4) != 0) {
            e.w32(s + 0x6D8, ::game::exe::floatBits(0.2f));   // 0.2f (0xCE54A0)
            const u32 c = e.r32(p + 0xC);
            const i32 cnt = c ? ((i32)(e.r32(p + 0x10) - c) >> 4) : 0;
            const i32 lim = (i32)e.r32(p + 0x2C);
            const float hf = (float)call_d(e, ::game::exe::fn::entity::health, s, {});
            if (e.rf(s + 0x364) > hf) {
                const u32 pos = e.local(12), tout = e.local(12), l44 = e.local(4);
                const u32 l14 = e.local(4), out24 = e.local(4), slot = e.local(4);
                for (i32 i = 0; i < cnt; ++i) {
                    const u32 off = (u32)i * 16u;
                    u32 b = e.r32(s + 0x354);
                    u32 c2 = e.r32(b + 0xC);
                    if (!c2 || (u32)i >= (u32)((i32)(e.r32(b + 0x10) - c2) >> 4)) invalid_param(e);
                    float thr = e.rf(off + e.r32(b + 0xC));
                    if (!(thr >= hf)) continue;                      // fcompi; jb (less or unordered)
                    b = e.r32(s + 0x354);
                    c2 = e.r32(b + 0xC);
                    if (!c2 || (u32)i >= (u32)((i32)(e.r32(b + 0x10) - c2) >> 4)) invalid_param(e);
                    thr = e.rf(off + e.r32(b + 0xC));
                    if (!(e.rf(s + 0x364) > thr)) continue;
                    u32 rec = vec16_at_8762a0(e, e.r32(s + 0x354) + 8, (u32)i);
                    const i32 ei = (i32)e.r32(rec + 8);
                    if (ei < lim && ei >= 0) {
                        const u32 pt = e.r32(e.r32(s + 0x354) + 0x28) + (u32)ei * 12u;
                        const u32 m = call_i(e, ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, s, {});
                        const u32 o = transform_point_414d10(e, tout, pt, m);
                        e.w32(pos, e.r32(o));
                        e.w32(pos + 4, e.r32(o + 4));
                        e.w32(pos + 8, e.r32(o + 8));
                    } else {
                        if (!e.r8(s + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, s, {});
                        e.w32(pos, e.r32(s + 0xFC));
                        e.w32(pos + 4, e.r32(s + 0x100));
                        e.w32(pos + 8, e.r32(s + 0x104));
                    }
                    rec = vec16_at_8762a0(e, e.r32(s + 0x354) + 8, (u32)i);
                    if ((i32)e.r32(rec + 4) >= 0) {
                        rec = vec16_at_8762a0(e, e.r32(s + 0x354) + 8, (u32)i);
                        const u32 a = e.r32(rec + 4);
                        const u32 r = call_i(e, vfn(e, s, 0x34), s, {l44});
                        call_v(e, ::game::exe::fn::other::BSP_PointAnnouncement_Create_Provisional, e.r32(e.r32(kGameSingleton) + 0x21D0), {pos, r, a});
                    }
                    rec = vec16_at_8762a0(e, e.r32(s + 0x354) + 8, (u32)i);
                    if (e.r32(rec + 0xC) == 0) continue;
                    e.w32(l14, 0);
                    const u32 parent = e.r32(s + 0x4A4);
                    rec = vec16_at_8762a0(e, e.r32(s + 0x354) + 8, (u32)i);
                    refptr_copy_440490(e, slot, rec + 0xC);
                    {
                        const u32 a5[5] = {e.r32(slot), pos, 0, 0, 0};
                        e.call(::game::exe::fn::planes::effectOnPart, out24, a5, 5, RET_EAX, parent);   // returns out24
                    }
                    refptr_assign_4845d0(e, l14, out24);
                    refptr_release_440a30(e, out24);
                    const u32 h = e.r32(l14);
                    if (h) {
                        e.w8(h + 9, 1);
                        call_v(e, ::game::exe::fn::effect::stop, h, {});
                    }
                    refptr_release_440a30(e, l14);
                }
                e.wf(s + 0x364, hf);
            }
        }
    }
    if (e.r8(s + 0x70C)) {
        const u32 b = e.r32(e.r32(e.r32(s + 0x360) + 0x160) + 0xC);
        const u32 c = e.r32(b + 0x130);
        if (c && e.r32(e.r32(c + 0x2C) + 0x10)) {
            u32 bp = 0;
            if (e.r32(s + 0x714)) bp = call_i(e, ::game::exe::fn::scene::movementNumber, e.r32(e.r32(b + 0x130) + 0x2C), {s + 0x714});
            const u32 g = x87copy(e.r32(::game::exe::var::gameTime));
            const u32 b2 = e.r32(e.r32(e.r32(s + 0x360) + 0x160) + 0xC);
            const float u = (float)call_d(e, ::game::exe::fn::models::BSP_AnimatorRegistry_GetFloat, e.r32(b2 + 0x130), {0});   // B6DC90
            const u32 vt = e.r32(b2);
            const float t = st<R>((R)fbits(g) - (R)e.rf(s + 0x710));
            const float m = (float)std::fmod((double)t, (double)u);
            call_v(e, e.r32(vt + 0x24), b2, {bp, bitsf(m), 1});
        }
    }
    const float a = e.rf(s + 0x2F4);
    const float b = e.rf(s + 0x2F8);
    if (b > a) {
        e.wf(s + 0x2F4, st<R>((R)a + dt * (R)0.5));
        const float v = e.rf(s + 0x2F4);
        if (0.0f > v) e.w32(s + 0x2F4, 0);
        else if (v > e.rf(s + 0x2F8)) e.w32(s + 0x2F4, x87copy(e.r32(s + 0x2F8)));
        else e.wf(s + 0x2F4, v);
    } else if (a > b) {
        e.wf(s + 0x2F4, st<R>((R)a - dt * (R)0.5));
        const u32 one = e.local(4);
        e.w32(one, 0x3F800000u);
        e.call(::game::exe::fn::other::BSP_Math_ClampInPlace, s + 0x2F4, &one, 1, RET_VOID, s + 0x2F8);
    }
    if (e.r32(s + 0x4A4)) {
        const u32 mode = call_i(e, ::game::exe::fn::session::gameMode, e.r32(kGameSingleton), {});
        u32 val;
        if (mode == 9) {
            if (e.r8(::game::exe::var::showsAll) || e.r8(s + 0x2F0)) val = 0x3F800000u;
            else val = e.rf(s + 0x2F4) > 0.5f ? 0x3F800000u : 0u;
        } else if (e.r8(e.r32(kGameSingleton) + 0x61D)) {
            val = 0x3F800000u;
        } else if (e.r8(::game::exe::var::showsAll) || e.r8(s + 0x2F0)) {
            val = 0x3F800000u;
        } else {
            val = x87copy(e.r32(s + 0x2F4));
        }
        call_v(e, ::game::exe::fn::node::setVisibility, e.r32(s + 0x4A4), {val, 0});
    }
    e.local_release(mk);
}

}  // namespace appc
