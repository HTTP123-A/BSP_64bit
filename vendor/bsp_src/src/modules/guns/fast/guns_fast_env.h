// guns_fast_env.h - ham FAST day du (09/12), cung chu ky Env voi ban khop bit -> DLL x86 goi tung nong (F1) hoac host.
// Goi cung ham con exe nhu ban khop bit, TRU cac ham thuan da doc asm (inline): 0x42B2F0 Vec3Length, 0x415690
// ClampInPlace; va goi getter 1 lan thay vi 2 (vt5C(0xF) va 0x424C40 GameTiming trong 0x901C20).
// Phan tinh di qua kernel SoA (guns_fast_kernels.cpp) voi n = 1 -> cung duong roi ve khop bit.
#pragma once
#include "guns_fast.h"

namespace guns_fast {

// fn 1
template <class E>
inline void wrap_angle_fast(E& e, u32 a) { e.wf(a, vwrap(F1{e.rf(a)}).v); }   // khong fmod (Cody-Waite, co nhanh)
inline float sub_wrapped_fast(float a, float b) { return sub_wrapped_v(F1{a}, F1{b}).v; }
inline float add_wrapped_fast(float a, float b) { return add_wrapped_v(F1{a}, F1{b}).v; }

// fn 30 / 31 goi tung nong: kernel SoA 1 lan cham hon ban khop bit (do o fast_bench: 93 ns vs 24 ns) vi phai tinh ca 2
// nhanh + can sai so -> duong tung nong DUNG ban khop bit. Loi chi co khi gom lo (intercept_time_n / intercept_point_n).
template <class E>
inline u32 intercept_time_fast(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out1, u32 out2) {
    return solve_intercept_time_8fb8d0(e, p1, p2, s, vel, out1, out2);
}
template <class E>
inline bool intercept_point_fast(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out) {
    return solve_intercept_point_8fbb00(e, p1, p2, s, vel, out);
}
// ban kernel 1 lan (de so / dung khi can): gom tu bo nho -> intercept_time_n(n = 1)
template <class E>
inline u32 intercept_time_fast_k(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out1, u32 out2) {
    float a[10] = {e.rf(p1), e.rf(p1 + 4), e.rf(p1 + 8), e.rf(p2), e.rf(p2 + 4), e.rf(p2 + 8), s,
                   e.rf(vel), e.rf(vel + 4), e.rf(vel + 8)};
    float t1 = e.rf(out1), t2 = e.rf(out2);
    u8 ret = 0, wr = 0;
    ItimeSoA d{&a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &a[9], &t1, &t2, &ret, &wr};
    intercept_time_n(d, 1, pc_mode());
    if (wr & 1) e.wf(out1, t1);
    if (wr & 2) e.wf(out2, t2);
    return ret;
}

// fn 32 goi tung nong: GIU ma khop bit, nhung ham con thuan chay tai cho thay vi goi exe:
//   0x42B2F0 Vec3Length (x87 + _CIsqrt, 3 lan/goi), 0x415690 ClampInPlace, 0x424C40 GameTiming (getter, 2 lan -> 1).
// Ket qua bang ban khop bit (ngu nghia ham con doc tu asm, lane_env.h). Lo SoA cho host: intercept_solution_n.
template <class E>
struct InlineCallEnv {
    E& e;
    u32 tim = 0;
    u8 r8(u32 a) { return e.r8(a); }
    u16 r16(u32 a) { return e.r16(a); }
    u32 r32(u32 a) { return e.r32(a); }
    float rf(u32 a) { return e.rf(a); }
    void w8(u32 a, u8 v) { e.w8(a, v); }
    void w16(u32 a, u16 v) { e.w16(a, v); }
    void w32(u32 a, u32 v) { e.w32(a, v); }
    void wf(u32 a, float v) { e.wf(a, v); }
    u32 local_mark() { return e.local_mark(); }
    void local_release(u32 m) { e.local_release(m); }
    u32 local(u32 n) { return e.local(n); }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {
        if (target == X_Vec3Length) return CallRet{0, (double)vec3len_pc(e.rf(ecx), e.rf(ecx + 4), e.rf(ecx + 8))};
        if (target == X_ClampInPlace) {
            e.wf(ecx, clamp_415690(e.rf(ecx), e.rf(edx), e.rf(args[0])));
            return CallRet{0, 0.0};
        }
        if (target == X_GameTiming) {
            if (!tim) tim = e.call(target, ecx, args, n, kind, edx).eax;
            return CallRet{tim, 0.0};
        }
        return e.call(target, ecx, args, n, kind, edx);
    }
};
template <class E>
inline void intercept_solution_fast(E& e, u32 p, u32 tgt, float speed, u32 own_vel, u32 out, u32 out_d) {
    InlineCallEnv<E> f{e};
    intercept_solution_901c20(f, p, tgt, speed, own_vel, out, out_d);
}

// fn 10 goi tung nong: dung trinh tu ma khop bit 0x85AD80, chi thay 5 lan WrapAngle (fmod/_CIfmod) bang vwrap (co nhanh)
// va SubWrapped bang vong lap 2 buoc (bang exe khi |v| <= 15). Lo SoA cho host: aim_prepare_n / aim_apply_n.
template <class E>
inline void step_aim_fast(E& e, u32 self, float dt) {
    const u32 unit = e.r32(self + 0xE0);
    if (e.r8(unit + 0x5D) != 0 || e.r8(self + 0xA8) != 0) return;
    auto wrap = [&](u32 a) { e.wf(a, vwrap(F1{e.rf(a)}).v); };
    const u32 yaw = self + 0x170, pitch = self + 0x174, tyaw = self + 0x184, tpitch = self + 0x188;
    e.wf(yaw, e.rf(self + 0x178));
    e.wf(pitch, e.rf(self + 0x17C));
    wrap(tyaw);
    wrap(tpitch);
    const u32 cls = e.r32(self + 0xE4);
    { const float r = e.rf(cls + 0x88); if (!(0.0f < r || r != r)) e.wf(yaw, e.rf(tyaw)); }
    { const float r = e.rf(cls + 0x8C); if (!(0.0f < r || r != r)) e.wf(pitch, e.rf(tpitch)); }
    const float d1 = fabs_bits(sub_wrapped_fast(e.rf(tyaw), e.rf(yaw)));
    const float d2 = fabs_bits(sub_wrapped_fast(e.rf(tpitch), e.rf(pitch)));
    if (kAimEps > d1 && kAimEps > d2) return;
    const u32 vec = e.r32(e.r32(self + 0xE0) + 0x538) + 0x94;
    const i32 idx = (i32)e.r32(self + 0x7C);
    if (idx >= (i32)e.r32(vec + 4)) call_v(e, X_PtrArrayResize, vec, {(u32)(idx + 1)});
    const u32 slot = e.r32(vec) + (u32)idx * 4;
    const u32 mark = e.local_mark();
    const u32 out = e.local(8);
    call_v(e, X_ArcRoutedStepDeltas, e.r32(slot),
           {bitsf(e.rf(yaw)), bitsf(e.rf(pitch)), bitsf(e.rf(tyaw)), bitsf(e.rf(tpitch)), out, out + 4});
    auto clamp_step = [&](float d, float rate) -> float {
        const float lim = rate * dt;
        if (!(fabs_bits(d) > lim)) return d;
        i32 sg;
        if (0.0f > d) sg = -1;
        else sg = (d > 0.0f) ? 1 : 0;
        const float rs = rate * (float)sg;
        return rs * dt;
    };
    const u32 owner = self - 0x310;
    float step1 = clamp_step(e.rf(out), e.rf(e.r32(self + 0xE4) + 0x88));
    if ((call_i(e, vfn(e, owner, 0x5C), owner, {0x23u}) & 0xFF) == 0)
        step1 = interp_clamped_419010(0.0f, 0.5f, kAimSlowArc, 1.0f, d1) * step1;
    const float old_yaw = e.rf(yaw);
    e.wf(yaw, old_yaw + step1);
    wrap(yaw);
    float step2 = clamp_step(e.rf(out + 4), e.rf(e.r32(self + 0xE4) + 0x8C));
    if ((call_i(e, vfn(e, owner, 0x5C), owner, {0x23u}) & 0xFF) == 0)
        step2 = interp_clamped_419010(0.0f, 0.5f, kAimSlowArc, 1.0f, d2) * step2;
    e.wf(pitch, e.rf(pitch) + step2);
    wrap(pitch);
    const u32 ok = call_i(e, X_FindTraverseWindow, e.r32(slot), {bitsf(e.rf(yaw)), bitsf(e.rf(pitch))});
    if (ok == 0) e.wf(yaw, old_yaw);
    e.local_release(mark);
}

// fn 33: dau ham = ban khop bit (goi ham con, nhanh nhieu ngam RNG); duoi (lech ngam, kep, goc, quyet ban) = 2 kernel.
template <class E>
inline u32 lead_aim_tick_fast(E& e, u32 self, float dt) {
    const u32 handle = self + 0x38;
    {
        const u32 h = call_i(e, X_HandleGet, handle, {});
        const u32 o50 = e.r32(self + 0x50);
        bool ok = false;
        if (h != 0) {
            bool bl = true;
            if (e.r8(h + 0x5D) == 0 && o50 != 0) {
                const u32 x = e.r32(o50 + 0x3C);
                if (x != 0 && e.r8(x + 0x5D) == 0 &&
                    call_fc(e, X_TeamHostile, e.r32(o50 + 0x54), e.r32(h + 0x54), {}, RET_EAX) != 0)
                    bl = false;
            }
            ok = !bl;
        }
        if (!ok) call_v(e, vfn(e, self, 0x38), self, {0u});
    }
    call_v(e, X_LeadPreTick, self, {bitsf(dt), e.r32(self + 0x5C)});
    {
        const u32 o = e.r32(self + 0x50);
        const u32 kind = e.r32(o + 0x1AC);
        if (kind != 8 && (call_i(e, X_KindAllowed, o, {kind}) & 0xFF) == 0) return 0;
    }
    if (e.r32(self + 0x5C) == 0) return 0;
    if (call_i(e, vfn(e, self, 0x44), self, {}) == 0) return 0;

    const u32 mark = e.local_mark();
    const u32 dist = e.local(4), ang = e.local(8), aim = e.local(12), own = e.local(12), gp = e.local(12);
    u32 obj = 0;
    {
        const u32 o = e.r32(self + 0x50);
        if (o != 0 && (call_i(e, vfn(e, o, 0x5C), o, {5u}) & 0xFF) != 0) obj = o;
    }
    u32 gun = e.r32(self + 0x5C);
    if (e.r8(e.r32(gun + 0x3F4) + 0x95) != 0 && obj != 0) {
        const u32 ammo = e.r32(e.r32(gun + 0x3F8) + 0x34);
        const u32 ov = call_i(e, vfn(e, obj, 0x34), obj, {own});
        const u32 tgt = call_i(e, vfn(e, self, 0x44), self, {});
        const float spd = e.rf(ammo + 0x50);
        const u32 pos = call_i(e, X_EntityPosPtr, e.r32(self + 0x5C), {});
        call_fc(e, X_InterceptSolution, pos, tgt, {bitsf(spd), ov, aim, dist}, RET_VOID);
    } else {
        const u32 ammo = e.r32(e.r32(gun + 0x3F8) + 0x34);
        if (e.r8(gun + 0xC8) == 0) call_v(e, X_EntityRefreshPos, gun, {});
        const u32 tgt = call_i(e, vfn(e, self, 0x44), self, {});
        call_fc(e, X_InterceptSolution, gun + 0xFC, tgt, {bitsf(e.rf(ammo + 0x50)), kZeroVec3, aim, dist}, RET_VOID);
    }
    auto node_pos = [&](u32 o) {
        const u32 node = e.r32(e.r32(self + 0x5C) + 0x3CC);
        if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_ObjWorldUpdate, node, {});
        e.wf(o + 0, e.rf(node + 0x120));
        e.wf(o + 4, e.rf(node + 0x124));
        e.wf(o + 8, e.rf(node + 0x128));
    };
    node_pos(gp);
    {
        const u32 rot = call_i(e, X_RotOf, e.r32(e.r32(self + 0x5C) + 0x3F0), {});
        call_fc(e, X_AimAngles, aim, gp, {rot, ang}, RET_VOID);
    }
    // ---- nhieu ngam (hiem, 3-8 s/lan): giu nguyen ma khop bit
    const float c = e.rf(self + 0x60) - dt;
    e.wf(self + 0x60, c);
    if (0.0f > c) {
        float err = 0.0f;
        const float r = interp_clamped_419010(0.0f, 1.0f, 6.0f, 0.2f, (float)(i32)e.r32(self + 0x34));
        e.wf(self + 0x60, (float)(call_d(e, X_RandRange, 1u, {bitsf(3.0f), bitsf(8.0f)}) * (double)r));
        u32 ent = e.r32(kAimTablePtr) + (e.r32(self + 0x34) << 4);
        if (e.rf(ent + 0xC) > 0.0f) {
            const u32 tgt = call_i(e, vfn(e, self, 0x44), self, {});
            const u32 sz = e.local(12), zr = e.local(12), ang2 = e.local(8), gp2 = e.local(12);
            e.wf(sz + 0, 0.8f); e.wf(sz + 4, 0.5f); e.wf(sz + 8, 0.8f);
            e.wf(zr + 0, 0.0f); e.wf(zr + 4, 0.0f); e.wf(zr + 8, 0.0f);
            call_v(e, vfn(e, tgt, 0x100), tgt, {own, sz, zr, bitsf(-1.0f), bitsf(1.0f), bitsf(1.0f), bitsf(1.0f)});
            const u32 t2 = call_i(e, vfn(e, self, 0x44), self, {});
            const u32 q = call_i(e, X_Ent42D7E0, t2, {});
            call_fc(e, X_ApplyOffset, aim, own, {q}, RET_VOID);
            e.wf(aim + 4, e.rf(aim + 4) + 1.0f);
            node_pos(gp2);
            const u32 rot = call_i(e, X_RotOf, e.r32(e.r32(self + 0x5C) + 0x3F0), {});
            call_fc(e, X_AimAngles, aim, gp2, {rot, ang2}, RET_VOID);
            ent = e.r32(kAimTablePtr) + (e.r32(self + 0x34) << 4);
            const float r1 = sub_wrapped_438b10(e.rf(ang2 + 4), e.rf(ang + 4));
            const float r2 = sub_wrapped_438b10(e.rf(ang2 + 0), e.rf(ang + 0));
            err = add_wrapped_438aa0(r2, r1) * e.rf(ent + 0xC);
        }
        const double rr = call_d(e, X_RandRange, 1u, {bitsf(0.0f), bitsf(e.rf(ent + 0x14))});
        if (pc_mode() == PC53) err = (float)((rr * (double)kPi) / 180.0 + (double)err);
        else err = ((float)rr * kPi) / 180.0f + err;
        if (call_i(e, X_HandleGet, handle, {}) != 0) {
            const u32 h2 = call_i(e, X_HandleGet, handle, {});
            if ((call_i(e, vfn(e, h2, 0x5C), h2, {6u}) & 0xFF) != 0) {
                const u32 h3 = call_i(e, X_HandleGet, handle, {});
                if ((call_i(e, X_HandleRoleAi, h3, {0u}) & 0xFF) != 0)
                    err = err / e.rf(call_i(e, X_GameTiming, 0, {}) + 0x750);
                else
                    err = err / e.rf(call_i(e, X_GameTiming, 0, {}) + 0x754);
            }
        }
        const float rx = call_f(e, X_RandRange2, 1u, {bitsf(0.0f), bitsf(err)});
        const float ry = call_f(e, X_RandRange2, 1u, {bitsf(0.0f), bitsf(err)});
        const float dx = rx - e.rf(self + 0x64);
        const float dy = ry - e.rf(self + 0x68);
        const float cd = e.rf(self + 0x60);
        e.wf(self + 0x6C, dx / cd);
        e.wf(self + 0x70, dy / cd);
    }
    // ---- duoi: kernel lead_prepare (1 lan)
    float ox = e.rf(self + 0x64), oy = e.rf(self + 0x68), rx = e.rf(self + 0x6C), ry = e.rf(self + 0x70);
    float cool = e.rf(self + 0x60), dd = e.rf(dist), yw = e.rf(ang), pt = e.rf(ang + 4), a0, a1, lim;
    LeadPrepSoA lp{&ox, &oy, &rx, &ry, &cool, &dd, &yw, &pt, &a0, &a1, &lim};
    lead_prepare_n(lp, 1, dt);
    e.wf(self + 0x64, ox); e.wf(self + 0x68, oy); e.wf(self + 0x6C, rx); e.wf(self + 0x70, ry); e.wf(self + 0x60, cool);
    // ---- quyet ban
    u8 fire = 0;
    gun = e.r32(self + 0x5C);
    const u32 holder = e.r32(gun + 0x3F8);
    if (holder != 0 && e.r32(holder + 0x34) != 0 && (call_i(e, X_GunAimTo, gun, {bitsf(a0), bitsf(a1)}) & 0xFF) != 0) {
        const u32 g2 = e.r32(self + 0x5C);
        const float rk = e.rf(e.r32(e.r32(g2 + 0x3F8) + 0x34) + 0x60) * 0.9f;
        const float g480 = e.rf(g2 + 0x480), g484 = e.rf(e.r32(self + 0x5C) + 0x484);
        const u32 x = e.r32(e.r32(self + 0x5C) + 0x3F0);
        const u8 okb = 1, cap = (x != 0 && (e.r8(x + 0x634) & 1) != 0) ? 1 : 0;
        LeadDecideSoA ld{&okb, &rk, &dd, &g480, &g484, &a0, &a1, &cap, &fire};
        lead_decide_n(ld, 1, pc_mode());
    }
    {
        const u32 t = call_i(e, vfn(e, self, 0x44), self, {});
        if (t != 0) call_i(e, vfn(e, t, 0x5C), t, {2u});
    }
    const u32 g3 = e.r32(self + 0x5C);
    const u32 arg = (bitsf(lim) & 0xFFFFFF00u) | fire;
    e.local_release(mark);
    return call_i(e, vfn(e, g3, 0x1E8), g3, {arg});
}

}  // namespace guns_fast
