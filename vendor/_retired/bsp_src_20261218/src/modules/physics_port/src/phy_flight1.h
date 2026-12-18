// phy_flight1.h - bay: buoc tu the, nhieu (wanderer), o dieu khien, khe ke hoach cua phi cong. Dich tu ma may bsp.exe.
#pragma once
#include "phy_math.h"

namespace phy {

// 007BEEE0 PlaneTickElement_CommitStepPose(ecx = plane+310h): vi tri the gioi (+608h) va ma tran the gioi (+614h) tu
// ma tran cuc bo +364h (x cha neu co); roi NAP LAI +364h tu ban luu (+1D0h neu co +1C8h, khong thi -29Ch).
// 4134F0 Matrix_Copy4x4X87 (dst = ecx), 413920 Matrix_Multiply4x4 (ecx = A, out, B) = A*B, 4142E0 point*M.
template <class E> void plane_commit_step_pose(E& e, u32 s) {
    u32 parent = e.r32(s - 0x2D4);
    if (parent) {
        u32 pm = world_pose(e, parent);
        wv(e, s + 0x608, xpoint(rv(e, s + 0x394), rm(e, pm)));
        parent = e.r32(s - 0x2D4);
        pm = world_pose(e, parent);
        wm(e, s + 0x614, mul(rm(e, s + 0x364), rm(e, pm)));
    } else {
        for (int i = 0; i < 3; ++i) e.w32(s + 0x608 + 4 * i, x87copy(e.r32(s + 0x394 + 4 * i)));
        for (int i = 0; i < 16; ++i) e.w32(s + 0x614 + 4 * i, x87copy(e.r32(s + 0x364 + 4 * i)));
    }
    const u32 src = e.r8(s + 0x1C8) == 0 ? s - 0x29C : s + 0x1D0;
    for (int i = 0; i < 16; ++i) e.w32(s + 0x364 + 4 * i, x87copy(e.r32(src + 4 * i)));
}

// 007D9F60 Plane_PublishStepPose_Unlocked(dyn, dt): ngoai suy tu the ve dt giay sau buoc co dinh.
template <class E> void plane_publish_step_pose(E& e, u32 dyn, float dt) {
    u32 pl = e.r32(dyn + 8);
    copy32(e, pl + 0x74, pl + 0x674, 16);
    if (dt == 0.0f) return;
    M4 m = rm(e, pl + 0x674);
    m = rot_ang_vel(m, rv(e, dyn + 0x24) * dt);
    // luot xoay theo do nghieng canh (yaw do roll)
    float c = std::cos(e.rf(pl + 0xC64)), s = std::sin(e.rf(pl + 0xC68));
    float md = modifier(e, 0xD, 0x124, pl);
    u32 cls = e.r32(dyn + 0xC);
    float yaw = -(s * c * e.rf(cls + 0x1C8) * interp(3.0f, 0.0f, 5.0f, 1.0f, e.rf(dyn + 0x7C)) * md * dt);
    M4 r = mul(m, rot_y(yaw));
    float g = e.rf(dyn + 0x8C);
    if (g > 0.0f) {                                                    // keo truc dung ve phap tuyen mat dat
        V3 up = xdir(rv(e, dyn + 0x80), r);
        float k = std::min(g * dt, 1.0f);
        set_row(r, 1, row(r, 1) + V3{(0.0f - up.x) * k, (1.0f - up.y) * k, (0.0f - up.z) * k});
        ortho_y_z(r);
    }
    V3 p = rv(e, dyn + 0x18) * dt + rv(e, pl + 0x6A4) + rv(e, pl + 0x810) * dt;
    if (e.r32(dyn + 0xFC) == 1 && e.r32(pl + 0xBF4) != 0) {            // dang lan tren duong bang
        u32 par = e.r32(pl + 0x3C);
        if (par) {
            u32 mk = e.local_mark();
            u32 wp = e.local(16), out = e.local(16);
            wv(e, wp, xpoint(p, rm(e, world_pose(e, par))));
            e.wf(out, 0.0f);
            call_v(e, ::game::exe::fn::planes::overRunwayAt, e.r32(pl + 0xBF4), {wp, out});         // OverRunway -> do cao so voi duong bang
            float h = e.rf(out) - (e.rf(cls + 0x1FC) + 0.01f);
            e.local_release(mk);
            if (h < 0.0f) {
                p.y -= h;
                u32 d2 = e.r32(dyn + 0x10);                            // 7D7D70 SetGroundContactUp
                e.wf(d2 + 0x98, 0.0f); e.wf(d2 + 0x9C, 1.0f); e.wf(d2 + 0xA0, 0.0f); e.w8(d2 + 0xA4, 1);
            }
        }
    }
    set_row(r, 3, p);
    wm(e, pl + 0x74, r);
}

// 007BB6E0 Plane_QuantizeControlAxes(plane, cmd): luong tu hoa 5 truc ve 8 bit (dong bo mang).
inline float quant_axis(float v) {
    int i = (int)(v * 127.0f + 128.5f);
    if (i >= 0xFF) return 1.0f;
    if (i <= 1) return -1.0f;
    return (float)(i - 0x80) / 127.0f;
}
template <class E> void plane_quantize_axes(E& e, u32 p, u32 cmd) {
    e.wf(p + 0x9E4, quant_axis(e.rf(cmd)));
    e.wf(p + 0x9E8, quant_axis(e.rf(cmd + 4)));
    e.wf(p + 0x9EC, quant_axis(e.rf(cmd + 8)));
    const bool kind17 = vcb(e, p, 0x5C, {0x17});
    const bool brake = e.r8(cmd + 0x14) != 0;
    const bool fuel = e.rf(p + 0xE84) > 0.0f;
    float v = 0.0f;
    if (!kind17 || e.r8(p + 0xC24) != 0) {
        if (!brake) {
            e.w8(p + 0x9F8, 0);
            e.w8(p + 0xE88, 0);
            v = quant_axis(e.rf(cmd + 0xC));
        } else {
            e.w8(p + 0x9F8, fuel && e.r8(p + 0xE88) == 0);
            v = 1.0f;
        }
    } else {
        if (brake && fuel) e.w8(p + 0x9F8, 1);
        else if (!fuel) e.w8(p + 0x9F8, 0);
        v = e.r8(p + 0x9F8) ? 1.0f : 0.0f;
    }
    e.wf(p + 0x9F0, v);
    e.wf(p + 0x9F4, quant_axis(e.rf(cmd + 0x10)));
    e.w8(p + 0x9FA, e.r8(p + 0x5D) == 0 ? e.r8(cmd + 0x16) : 0);
    e.w8(p + 0x9F9, e.r8(cmd + 0x15));
    if (e.r8(p + 0x61)) {
        e.w32(p + 0x9E8, e.r32(p + 0x8AC));
        e.w32(p + 0x9F4, 0);
        e.w32(p + 0x9F0, e.r32(p + 0x8DC));
        e.w32(p + 0x9EC, e.r32(p + 0x8C4));
        e.w32(p + 0x9E4, e.r32(p + 0x894));
    }
}

// 007BAAF0 PlaneControlState_Copy
template <class E> u32 plane_control_copy(E& e, u32 d, u32 s) {
    copy32(e, d, s, 9);
    e.w8(d + 0x24, e.r8(s + 0x24)); e.w8(d + 0x25, e.r8(s + 0x25)); e.w8(d + 0x26, e.r8(s + 0x26));
    copy32(e, d + 0x28, s + 0x28, 5);
    return d;
}

// 007BDF50 (state, out): ma tran tu Euler (+20/+24/+28) + vi tri (+2C). 467050 Matrix_SetRotationFromEuler(a, b, c).
template <class E> u32 plane_control_matrix(E& e, u32 s, u32 out) {
    wm(e, out, identity());
    call_v(e, ::game::exe::fn::matrix::setRotationFromEuler, out, {e.r32(s + 0x20), e.r32(s + 0x24), e.r32(s + 0x28)});
    copy32(e, out + 0x30, s + 0x2C, 3);
    return out;
}

// 007BE060 PlaneWanderer_FixedStep(w, dt): nhieu bay (rung do gio). w: +0 lech vi tri, +C van toc, +18 gia toc,
// +24 dong ho, +28/+2C nghieng hien tai/dich, +30 he so, +34 co bat, +38 may bay.
template <class E> void plane_wanderer_step(E& e, u32 w, float dt) {
    const V3 zero = rv(e, gZeroV3);
    if (net_role(e) != 0) {
        if (e.r8(w + 0x34) != 0) { e.w8(w + 0x34, 0); wv(e, w, zero); e.wf(w + 0x28, 0.0f); }
        return;
    }
    auto shrink = [](V3 v, float l, float k) { return v - V3{v.x / l, v.y / l, v.z / l} * k; };
    V3 acc = rv(e, w + 0x18);
    float la = len_thr(len2(acc));
    const u32 pl = e.r32(w + 0x38);
    bool active = e.r8(w + 0x34) != 0 || (e.r8(pl + 0x520) != 0 && e.r32(pl + 0x9D8) != 0);
    if (active) active = (call_i(e, e.r32(e.r32(pl + 0x72C) + 0x38), pl + 0x72C, {}) & 0xFF) != 0;
    if (!active) {
        if (la < 0.1f) { wv(e, w, zero); e.wf(w + 0x28, 0.0f); return; }
    } else {
        float t = e.rf(w + 0x24) - dt;
        e.wf(w + 0x24, t);
        if (t < 0.0f) {
            float amp = (call_i(e, ::game::exe::fn::planes::isParkBomber, pl, {}) & 0xFF) ? 1.0f : e.rf(::game::exe::var::planes::makeWandererValue16);
            float per = (call_i(e, ::game::exe::fn::planes::isParkBomber, pl, {}) & 0xFF) ? 1.0f : e.rf(::game::exe::var::planes::makeWandererValue17);
            e.wf(w + 0x24, (float)call_d(e, ::game::exe::fn::random::between, 1, {e.r32(::game::exe::var::planes::makeWandererValue9), e.r32(::game::exe::var::planes::makeWandererValue10)}) * per);
            V3 off = rv(e, w) * (1.0f / e.rf(::game::exe::var::planes::makeWandererValue11));
            // 439950 huong ngau nhien tren cau
            float z = (float)call_d(e, ::game::exe::fn::random::between, 1, {fu(-1.0f), fu(1.0f)});
            float th = (float)call_d(e, ::game::exe::fn::random::between, 1, {0, fu(6.28318548f)});
            float rr = std::sqrt(1.0f - z * z);
            V3 d = V3{rr * std::cos(th), rr * std::sin(th), z} - off;
            float ld = len_thr(len2(d));
            if (ld > 1.5f) d = d * (1.5f / ld);
            acc = acc + d * (e.rf(::game::exe::var::planes::makeWandererValue12) * amp);
            la = len_thr(len2(acc));
            float amax = e.rf(::game::exe::var::planes::makeWandererValue13);
            if (la > amax) { acc = acc * (amax / la); la = amax; }
            wv(e, w + 0x18, acc);
            float u = (float)call_d(e, ::game::exe::fn::random::between, 1, {0, fu(1.0f)});
            float th2 = e.rf(w + 0x30) * e.rf(::game::exe::var::planes::makeWandererValue7);
            float k = th2 > u ? interp(0.0f, 1.0f, th2, 0.2f, u) : interp(th2, 0.2f, 0.8f, 0.0f, u);
            if (k > 0.0f) {
                int odd = (int)(e.rf(w + 0x24) * 9999.0) % 2;
                e.wf(w + 0x2C, e.rf(::game::exe::var::planes::makeWandererValue5) * k * (odd ? 1.0f : -1.0f) + e.rf(w + 0x2C));
            }
        }
    }
    // giam gia toc
    if (la < 0.001f) acc = zero;
    else acc = shrink(acc, la, std::min(dt * e.rf(::game::exe::var::planes::makeWandererValue20), la));
    wv(e, w + 0x18, acc);
    // van toc
    const float k30 = e.rf(w + 0x30);
    V3 v = rv(e, w + 0xC) + acc * dt * k30;
    float lv = len_thr(len2(v));
    float vmax = e.rf(::game::exe::var::planes::makeWandererValue14);
    if (lv > vmax) { v = v * (vmax / lv); lv = vmax; }
    wv(e, w + 0xC, v);
    // he so theo toc do + do cao
    float a1 = interp(e.rf(::game::exe::var::planes::makeWandererValue3), 0.0f, e.rf(::game::exe::var::planes::makeWandererValue4), 1.0f, vcf(e, pl, 0x38));
    float f = interp(e.rf(::game::exe::var::planes::makeWandererValue), 0.0f, e.rf(::game::exe::var::planes::makeWandererValue2), 1.0f, e.rf(pl + 0x9B4)) * a1;
    auto big = [&] { return vcb(e, pl, 0x5C, {0x10}) || vcb(e, pl, 0x5C, {0x16}); };
    if (!big()) f /= e.rf(::game::exe::var::planes::makeWandererValue15);
    float q = e.r8(w + 0x34) ? 1.5f / (f + 0.5f) : 3.0f;
    if (lv < 0.001f) v = zero;
    else v = shrink(v, lv, std::min(q * k30 * dt * e.rf(::game::exe::var::planes::makeWandererValue21), lv));
    wv(e, w + 0xC, v);
    V3 pos = rv(e, w) + v * f * dt;
    wv(e, w, pos);
    float lp = len_thr(len2(pos));
    if (!big()) lp /= e.rf(::game::exe::var::planes::makeWandererValue18);
    if (lp < 0.001f) pos = zero;
    else {
        float r0 = e.rf(::game::exe::var::planes::makeWandererValue11);
        float k = interp(r0 * 0.7f, 1.0f, r0 * 3.0f, 5.0f, lp) * q * e.rf(::game::exe::var::planes::makeWandererValue22);   // q (esp+14h), khong phai f
        pos = shrink(pos, lp, std::min(k, lp) * dt);
    }
    wv(e, w, pos);
    e.wf(w + 0x30, 1.0f);
    if (call_i(e, ::game::exe::fn::unit::isLocalPlayersRole, pl, {1}) & 0xFF) e.wf(w + 0x2C, 0.0f);      // nguoi choi dang lai
    float cur = e.rf(w + 0x28), tgt = e.rf(w + 0x2C);
    if (cur != tgt) e.wf(w + 0x28, (tgt - cur) * dt * e.rf(::game::exe::var::planes::makeWandererValue8) + cur);
    float dec = e.rf(::game::exe::var::planes::makeWandererValue6) * dt;
    if (!big()) dec *= e.rf(::game::exe::var::planes::makeWandererValue19);
    float n = tgt > 0.0f ? tgt - dec : tgt + dec;
    if (tgt > 0.0f) e.wf(w + 0x2C, n < 0.0f ? 0.0f : n);
    else e.wf(w + 0x2C, n > 0.0f ? 0.0f : n);
}

// 007EF2C0 Squadron_WingmenWaitValue: min cua o +9C4[luong] >= 0 tren cac may bay theo (bo may bay dau).
template <class E> float squadron_wait_value(E& e, u32 sq) {
    i32 n = (i32)e.r32(sq + 0x3CC);
    if (n < 2 || e.r32(sq + 0x3E4) == 0) return 1.0f;
    float m = 1.0f;
    for (i32 i = 1; i < n; ++i) {
        float v = e.rf(e.r32(sq + 0x3D0 + 4 * i) + 0x9C4 + (u32)e.r8(::game::exe::var::pictureParity) * 8);
        if (v >= 0.0f && v <= m) m = v;
    }
    return m;
}
// 007EE150 PlaneSquadron_MaxMember908
template <class E> float squadron_max908(E& e, u32 sq) {
    float m = 0.0f;
    for (i32 i = 0, n = (i32)e.r32(sq + 0x3CC); i < n; ++i) {
        float v = e.rf(e.r32(sq + 0x3D0 + 4 * i) + 0x908);
        if (!(m > v)) m = v;                                           // fcompi/ja: NaN thay m
    }
    return m;
}
// 007EFFB0 PlaneSquadron_PromoteArmedLeader: may bay dau het bom -> dua may bay con bom len dau.
template <class E> u32 squadron_promote_armed(E& e, u32 sq) {
    if (!(call_i(e, ::game::exe::fn::planeSquadron::anyCanDropOrdnance, sq, {0}) & 0xFF)) return 0;
    if (call_i(e, ::game::exe::fn::planes::canDrop, e.r32(sq + 0x3D0), {0}) & 0xFF) return 0;
    for (i32 i = 1; i < (i32)e.r32(sq + 0x3CC); ++i) {
        u32 p = e.r32(sq + 0x3D0 + 4 * i);
        if (e.r8(p + 0xC25) == 0 && (i32)e.r32(p + 0xC20) < 1 && (call_i(e, ::game::exe::fn::planes::canDrop, p, {0}) & 0xFF)) {
            call_v(e, ::game::exe::fn::planes::askForLeader, sq, {e.r32(sq + 0x3D0 + 4 * i)});
            return 1;
        }
    }
    return 0;
}

// 0099B450 PilotBot_SeedPlanSlots: khe ke hoach = truc dang cam (9E4..9F4) cua may bay.
template <class E> void pilot_seed_slots(E& e, u32 b) {
    const u32 p = e.r32(b + 0x2F0);
    static const u32 src[5] = {0x9F0, 0x9E4, 0x9EC, 0x9E8, 0x9F4};
    for (int i = 0; i < 5; ++i) {
        u32 v = e.r32(p + src[i]), a = b + 0x274 + 12 * i;
        e.w32(a, v); e.w32(a + 4, v); e.w8(a + 8, 0);
    }
    e.w8(b + 0x26C, 0); e.w32(b + 0x270, 0);
    e.w32(b + 0x2C4, 0); e.w32(b + 0x2B4, e.r32(e.r32(b + 0x2F4) + 0x190)); e.w32(b + 0x2BC, 0);
    e.wf(b + 0x2E8, 1.0f); e.w8(b + 0x2B0, 0);
    e.w32(b + 0x2D8, 1); e.w32(b + 0x2CC, 1); e.w32(b + 0x2D0, 2); e.w32(b + 0x2D4, 1);
    e.wf(b + 0x2C8, 20.0f);
    e.w8(b + 0x2DC, 0); e.w8(b + 0x2E4, 0); e.w8(b + 0x2E5, 0);
    e.w32(b + 0x2EC, e.r32(::game::exe::var::data::data_E0E2EC));
}

// 0099BB40 PilotBot_SlewSlot (slot*, ...) con o exe. 0099BEE0 EvaluatePlanSlots -> goi 99BC00 roi chep 3 co.
template <class E> void pilot_eval_slots(E& e, u32 b, u32 out, u32 a, u32 c) {   // a, c = bit float
    call_v(e, ::game::exe::fn::planes::BSP_PilotBot_EvaluatePlanSlotAxes, b + 0x274, {out, x87copy(a), x87copy(c)});
    e.w8(out + 0x16, e.r8(b + 0x2DC)); e.w8(out + 0x15, e.r8(b + 0x2E5)); e.w8(out + 0x14, e.r8(b + 0x2E4));
}

// 0099B940 PilotAvoidBands_Search(bands, float* v): day gia tri ra khoi dai cam. false = dai phu ca [-1,1].
template <class E> bool bands_search(E& e, u32 b, float& v) {
    i32 n = (i32)e.r32(b + 0xC4);
    for (i32 i = 0; i < n; ++i) {
        float lo = e.rf(b + 8 * i + 4), hi = e.rf(b + 8 * i + 8);
        if (!(v > lo && hi > v)) continue;
        if (lo < -1.0f && hi > 1.0f) return false;
        v = (hi - v < v - lo) ? hi : lo;
        return true;
    }
    return true;
}
// 0099B790 PilotAvoidBands_Insert(bands, lo, hi): gop dai chong nhau, toi da 24 dai.
template <class E> void bands_insert(E& e, u32 b, float lo, float hi) {
    if (lo <= -1.0f) lo = -5.0f;
    if (hi >= 1.0f) hi = 5.0f;
    i32 n = (i32)e.r32(b + 0xC4), idx[24], k = 0;
    for (i32 i = 0; i < n; ++i) {
        float l = e.rf(b + 8 * i + 4), h = e.rf(b + 8 * i + 8);
        bool hit = false;
        if (lo >= l) { if (h >= lo) { lo = l; hit = true; } }
        else if (hi >= l) hit = true;
        if (hit) { if (h > hi) hi = h; if (k < 24) idx[k++] = i; }
    }
    if (k > 0) {
        e.wf(b + 8 * idx[0] + 4, lo); e.wf(b + 8 * idx[0] + 8, hi);
        if (k < 2) return;
        i32 last = (i32)e.r32(b + 0xC4) - 1;
        for (i32 j = 1; last > 0 && j < k; ++j) {
            for (i32 q = j; q < k;) { if (idx[q] == last) { --last; q = j; } else ++q; }
            u32 d = b + 8 * idx[j], s = b + 8 * last;
            e.w32(d + 4, e.r32(s + 4)); e.w32(d + 8, e.r32(s + 8));
            --last;
        }
        e.w32(b + 0xC4, e.r32(b + 0xC4) + 1 - k);
        return;
    }
    if (n < 24) {
        e.wf(b + 8 * n + 4, lo); e.wf(b + 8 * n + 8, hi);
        e.w32(b + 0xC4, n + 1);
    }
}

// 0099B1B0 Plane_CommandBandRepairIfControlled(plane) -> 7D7A40 ResetCommandTimer(plane+310h?) : xem HOOK_NOTES
template <class E> void reset_command_timer(E& e, u32 plan) {          // 007D7A40
    u32 p = e.r32(plan + 0x10);
    if (p) e.wf(p + 0xC8, 1.2f);
}

// 009F9ED0 (ctx, a, b) thiscall ret 8: goc = pi/2 - atan2(b, a) (_CIatan2(st1 = b, st0 = a)), boc ve (-pi, pi];
// khe pitch cua bot (+2BCh) = min(goc, gioi han +1E4h cua loai; NaN -> gioi han); +2D0h = 2. Tra ve eax = &gioi han.
template <class E> u32 pilot_command_pitch(E& e, u32 ctx, float a, float b) {
    float t = (float)std::atan2((double)b, (double)a);
    t = (float)(1.5707963705062866 - (double)t);
    if (0.0f > t) t = (float)((double)t + 6.2831854820251465);
    if ((double)t > 3.1415927410125732) t = (float)((double)t - 6.2831854820251465);
    u32 c = e.r32(ctx), t8 = e.r32(c + 8), bot = e.r32(c + 0x18);
    float lim = e.rf(t8 + 0x1E4);
    e.wf(bot + 0x2BC, lim > t ? t : lim);
    e.w32(bot + 0x2D0, 2);
    return t8 + 0x1E4;
}

// 007BCA50 Plane_OrdnanceIconKind
template <class E> u32 plane_ordnance_icon(E& e, u32 p) {
    u32 k = e.r32(p + 0x96C);
    if (k) return k;
    for (u32 c = e.r32(p + 0x48); c; c = e.r32(c + 0x44))
        if (vcb(e, c, 0x5C, {0x20}) && e.r32(e.r32(c + 0x3F4) + 0x80) == 10) return e.r32(e.r32(e.r32(c + 0x3F8) + 0x34) + 8);
    return 0;
}
// 007BB9A0 Plane_IsLocalInputEnabled (tra ve al)
template <class E> u32 plane_local_input(E& e, u32 p) {
    if (e.r8(p + 0xC0C) == 0 || !(e.rf(p + 0xAA0) <= 0.0f)) return 0;
    u32 a = e.r32(p + 0xDEC);
    if (e.r8(a + 0x44) != 0 && e.rf(a + 0x48) != 1.0f) return 0;
    u32 q = e.r32(p + 0x9D4);
    if (q && e.r8(q + 0x3B0) != 0) return 0;
    // L 12/12 (A19f crash read 0x900): exe calls 0x604A20 with ecx untouched = p (it reads [ecx+0x900]); was ecx 0
    return !(call_i(e, ::game::exe::fn::camera::BSP_InGameInterface_AllowsInput, p, {}) & 0xFF) && e.r8(p + 0x5D) == 0;
}


// 007F22E0 PlaneSquadron_FollowLeaderPose(arg bo qua) thiscall ret 4: ma tran phi doi (+74h) = pose the gioi may bay
// dau; vo hieu pose cay con (42ED50 cho moi con +48h/+44h); neu +308h != 0 va [F876A4] + 2 > +308h: +2F4h cua moi
// may bay = 0.
// exe ret 4: 1 tham so stack (dt?) ma ham KHONG doc (khung: push ecx/esi/ebp/edi, chi [esp+0Ch] cuc bo) -> nhan va bo qua.
template <class E> void squadron_follow_leader_pose(E& e, u32 sq, u32 /*arg0_khong_dung*/) {
    if (e.r32(sq + 0x3CC) == 0) return;
    u32 pm = world_pose(e, e.r32(sq + 0x3D0));
    for (int i = 0; i < 16; ++i) e.w32(sq + 0x74 + 4 * i, x87copy(e.r32(pm + 4 * i)));
    e.w8(sq + 0xC8, 0);
    e.w8(sq + 0x10C, 0);
    for (u32 c = e.r32(sq + 0x48); c; c = e.r32(c + 0x44)) call_v(e, ::game::exe::fn::entity::forgetWorld, c, {});
    const float v = e.rf(sq + 0x308);
    if (v == 0.0f) return;                                            // ucomiss: NaN di tiep
    if ((double)e.rf(::game::exe::var::gameTime) + 2.0 > (double)v)
        for (i32 i = 0; i < (i32)e.r32(sq + 0x3CC); ++i) e.wf(e.r32(sq + 0x3D0 + 4 * i) + 0x2F4, 0.0f);
}


// 006F2C30 CommandBuilding_FindNearestLandingSite: ecx = vi tri, edx = chu bi loai tru, stack (kind, int* status)
// ret 8 -> eax. Duyet danh sach san bay [[Game+19CCh]+16Ch] (+4 next, +8 site). status: 3 = khong co san,
// 2 = chi co san cua chu bi loai tru, 1 = co san ngoai ban kinh, 0 = trong ban kinh. Ban kinh (int) theo kind:
// 0 -> +7C8h, 1 -> +7A0h, khac -> +7C4h. Tra ve san gan nhat trong ban kinh.
template <class E> u32 find_nearest_landing_site(E& e, u32 pos, u32 excl, u32 kind, u32 status) {
    e.w32(status, 3);
    u32 best = 0;
    float bestd = 0.0f;
    for (u32 n = e.r32(e.r32(e.r32(gGame) + 0x19CC) + 0x16C); n; n = e.r32(n + 4)) {
        i32 st = (i32)e.r32(status);
        const u32 site = e.r32(n + 8);
        if (st >= 2) st = 2;
        e.w32(status, (u32)st);
        if (e.r32(site + 0x54) == excl) continue;
        if (st >= 1) st = 1;
        e.w32(status, (u32)st);
        world_pose(e, site);
        const float dx = (float)((double)e.rf(site + 0xFC) - e.rf(pos)), dy = (float)((double)e.rf(site + 0x100) - e.rf(pos + 4)),
                    dz = (float)((double)e.rf(site + 0x104) - e.rf(pos + 8));
        const float d2 = (float)((double)dx * dx + (double)dy * dy + (double)dz * dz);
        const float r = (float)(i32)e.r32(site + (kind == 0 ? 0x7C8 : kind == 1 ? 0x7A0 : 0x7C4));
        const float rr = (float)((double)r * r);
        if (d2 > rr) continue;
        e.w32(status, 0);
        if (!best || bestd > d2) { best = site; bestd = d2; }
    }
    return best;
}

// 008252C0 UnitInstance_UpdateEngineAudio(dt) thiscall ret 4: muc ga (+BC4h) tien ve |+980h| (0 neu +5Dh) voi toc do
// cai dat [settings + (+5E0h may bay kind E / +604h kind 8 / +5BCh) + 8] * dt (42AC60 StepTowards); day tham so am
// thanh: +BBC/+BB8 vcall +1Ch("D08688", muc ga), +BB4 vcall +1Ch("D09998", toc do truc / toc do tham chieu),
// +BC0 vcall +0Ch(0) khi +5Dh.
template <class E> void unit_update_engine_audio(E& e, u32 u, float dt) {
    const u32 set = call_i(e, ::game::exe::fn::settings::get, 0, {});
    if (e.r8(u + 0x9C4) == 0) return;
    u32 blk = vcb(e, u, 0x5C, {0xE}) ? set + 0x5E0 : (vcb(e, u, 0x5C, {8}) ? set + 0x604 : set + 0x5BC);
    const float rate = (float)((double)e.rf(blk + 8) * dt);
    const bool off = e.r8(u + 0x5D) != 0;
    const float tgt = off ? 0.0f : std::fabs(e.rf(u + 0x980));
    call_v(e, ::game::exe::fn::math::stepTowards, u + 0xBC4, {bitsf(tgt), bitsf(rate)});
    for (u32 o : {0xBBCu, 0xBB8u}) {
        u32 snd = e.r32(u + o);
        if (snd) call_v(e, vfn(e, snd, 0x1C), snd, {::game::exe::var::text::rpm, x87copy(e.r32(u + 0xBC4))});
    }
    if (u32 snd = e.r32(u + 0xBB4)) {
        float v = 0.0f;
        if (!off) {
            const float ref = (float)call_d(e, ::game::exe::fn::hullBody::referenceSpeed, u, {});
            const float spd = (float)call_d(e, ::game::exe::fn::body::axisSpeed, e.r32(u + 0x1018), {});
            v = (float)((double)spd * (1.0 / (double)ref));
        }
        snd = e.r32(u + 0xBB4);
        call_v(e, vfn(e, snd, 0x1C), snd, {::game::exe::var::text::param00, bitsf(v)});
    }
    if (u32 snd = e.r32(u + 0xBC0))
        if (off) call_v(e, vfn(e, snd, 0xC), snd, {0});
}


// 007ED450 PlaneSquadron_LeaderPosition(out) -> eax = out; vcall +34h(out) cua may bay dau.
template <class E> u32 squadron_leader_position(E& e, u32 sq, u32 out) {
    u32 l = e.r32(sq + 0x3D0);
    call_v(e, vfn(e, l, 0x34), l, {out});
    return out;
}


// 007C6500 PlaneTickElement_AdvancePose(dt) thiscall ret 4 (ecx = plane+310h). dt *= +30h neu > 0.
// Khong hoat dong (-2B4h == 0): vo hieu pose, vcall +D8h neu +194h. Hoat dong: chep lenh dieu khien (-2AFh),
// buoc be mat dieu khien (7DE2E0) cho 4 nhom, quay dong co (7DE540/7DE580), cong bo pose (7D8230 noi suy hoac
// 7D9F60 buoc), vo hieu pose cay con, vcall +1E0h roi +D8h.
template <class E> void plane_advance_pose(E& e, u32 s, float dt) {
    const float k = e.rf(s + 0x30);
    if (k > 0.0f) dt = (float)((double)k * dt);
    const u32 base = s - 0x310;
    auto invalidate = [&] {
        e.w8(base + 0xC8, 0);
        e.w8(base + 0x10C, 0);
        for (u32 c = e.r32(base + 0x48); c; c = e.r32(c + 0x44)) call_v(e, ::game::exe::fn::entity::forgetWorld, c, {});
    };
    if (e.r8(s - 0x2B4) == 0) {
        invalidate();
        if (e.r32(s + 0x194)) vc(e, base, 0xD8);
        return;
    }
    if (e.r8(s - 0x2AF)) {
        e.w32(s + 0x6D8, x87copy(e.r32(s + 0x59C)));
        e.wf(s + 0x6E4, 0.0f);
        e.w32(s + 0x6E0, x87copy(e.r32(s + 0x5CC)));
        e.w8(s + 0x6EA, (int8_t)e.r8(s + 0x6A0) > 0);
        e.w32(s + 0x6DC, x87copy(e.r32(s + 0x5B4)));
        e.w32(s + 0x6D4, x87copy(e.r32(s + 0x584)));
    }
    if (e.r8(s + 0x938)) {
        struct G { u32 cnt, arr, src; bool neg; };
        const G g[4] = {{0xAD8, 0xABC, 0x6D4, false}, {0xAD4, 0xAAC, 0x6D8, true}, {0xACC, 0xA8C, 0x6DC, true},
                        {0xAD0, 0xA9C, 0x6DC, false}};
        for (const G& q : g) {
            const i32 n = (i32)e.r32(s + q.cnt);
            for (i32 i = 0; i < n; ++i) {
                u32 v = q.neg ? bitsf(-0.0f - e.rf(s + q.src)) : x87copy(e.r32(s + q.src));
                call_v(e, ::game::exe::fn::render::BSP_PlaneControlSurface_StepDeflection, e.r32(s + q.arr + 4 * i), {v});
            }
        }
    }
    const u32 mode = e.r32(s + 0x5F0);
    if (mode != 1 && mode != 0) {
        call_v(e, ::game::exe::fn::planes::BSP_PlaneEngineList_SpinAll, s + 0x988, {bitsf(dt)});
        call_v(e, ::game::exe::fn::planes::BSP_PlaneEngineList_BlurBlendAll, s + 0x988, {});
    }
    const u32 h = e.r32(s + 0x6C4);
    if (h == 0 || (e.r8(s - 0x2AF) == 0 && e.r8(h + 0x61) == 0))
        call_v(e, e.r8(s + 0x210) ? ::game::exe::fn::planes::BSP_Plane_PublishInterpolatedPose : ::game::exe::fn::planes::BSP_Plane_PublishStepPose_Unlocked, s + 0x7A0, {bitsf(dt)});
    invalidate();
    vc(e, base, 0x1E0);
    vc(e, base, 0xD8);
}

}  // namespace phy
