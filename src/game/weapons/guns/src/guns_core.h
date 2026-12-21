// guns_core.h - ban C++ cua phao/thap phao (B5). Viet tu disasm bsp_vanilla.exe (asm\*.asm).
// Moi ham: template<class E> tren Env (guns_env.h). Ten field theo offset; "self" = con tro ma exe dua vao ECX.
// Phep float theo dung thu tu exe (x87 PC24 = float SSE tung phep; hang double cua exe deu la so float).
#pragma once
#include "guns_env.h"

namespace guns {

// Hang so doc tu exe
constexpr double kTwoPiD = 6.2831854820251465;     // [0xCE3828] qword = (double)(float)2pi
constexpr float kTwoPi = 6.2831854820251465f;
constexpr float kNegPi = -3.1415927410125732f;     // [0xCE3D18]
constexpr float kPi = 3.1415927410125732f;         // [0xCE3D28]
constexpr float kAimEps = 0.0001745329354889691f;  // [0xCFAA48] 0.01 do
constexpr float kAimSlowArc = 0.1745329350233078f; // [0xCE3990] 10 do
constexpr u32 kGunFireMsgVtbl = ::game::exe::vtable::FireOnceMessage;
constexpr u32 kMsgBaseVtbl = ::game::exe::var::rdata::rdata_D02C68;
constexpr u32 kGameGlobal = ::game::exe::var::theGame;

// Ham exe chua port (goi qua e.call)
constexpr u32 X_SetBarrelReloadTimer = ::game::exe::fn::gun::setReload;  // thiscall(owner, barrel, t, 0)
constexpr u32 X_SessionSend = ::game::exe::fn::message::sendToHost;           // thiscall(owner, &msg, 1, 0)
constexpr u32 X_GunBaseTick = ::game::exe::fn::gun::updateRecoil;           // thiscall(gun, dt)
constexpr u32 X_TurningGunPostTick = ::game::exe::fn::turningGun::turnModel;    // thiscall(gun)
constexpr u32 X_NodeWorldMatrix = ::game::exe::fn::ship::movePeriscope;       // thiscall(node) -> mat*
constexpr u32 X_InvalidParam = ::game::exe::fn::crt::invalidParameter;          // _invalid_parameter_noinfo (vector[] ngoai bien)
constexpr u32 X_PtrArrayResize = ::game::exe::fn::mountArray::resize;        // thiscall(vec, n)
constexpr u32 X_ArcRoutedStepDeltas = ::game::exe::fn::scene::GunPlatform_ArcRoutedStepDeltas;   // thiscall(arc, curY, curP, tgtY, tgtP, &dY, &dP)
constexpr u32 X_FindTraverseWindow = ::game::exe::fn::weapons::BSP_GunPlatform_FindTraverseWindow;    // thiscall(arc, y, p) -> eax

// ------------------------------------------------------------------ la thuan (da port)
// 0x419010 BSP_Math_InterpClamped (stdcall RET 14h): ban cua harness vat ly (0 lech 50k mau)
// asm: t = (x-x0)/(x1-x0) va (y1-y0)*t + y0 nam trong thanh ghi; chi v FSTP dword [esp+0Ch] roi FLD lai -> tra float.
// R = float: PC24 (luong device). R = double: PC53 (luong worker, CW 027F goc) - khop 40/40 dong lech shadow 08/12.
template <class R>
inline float interp_clamped_419010_t(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;
    const R t = ((R)x - (R)x0) / ((R)x1 - (R)x0);
    const float v = (float)(((R)y1 - (R)y0) * t + (R)y0);
    const float hi = (y0 > y1) ? y0 : y1;
    const float lo = (y1 > y0) ? y0 : y1;
    if (lo > v) return lo;
    if (v > hi) return hi;
    return v;
}
inline float interp_clamped_419010(float x0, float y0, float x1, float y1, float x) {
    return pc_mode() == PC53 ? interp_clamped_419010_t<double>(x0, y0, x1, y1, x)
                             : interp_clamped_419010_t<float>(x0, y0, x1, y1, x);
}

// 0x605070 BSP_Math_WrapAngleInPlace: *a = fmod(*a, 2pi) roi dua ve (-pi, pi]
template <class E>
inline void wrap_angle_605070(E& e, u32 a) {
    const float x = e.rf(a);
    // _CIfmod (fprem) + FSTP dword. Dau cua so 0 = dau so bi chia (fmod IEEE): shadow laptop 08/12 do in=-0 ->
    // exe -0. Ban truoc ep +0 theo Unicorn, nhung do la loi fprem cua Unicorn (harness tranh -0, xem WrapAngle).
    const float r = (float)std::fmod((double)x, kTwoPiD);
    e.wf(a, r);                                             // 0x605089 FST [esi]
    if (kNegPi >= r) {                                      // FCOMPI: JB khi -pi < r hoac NaN
        e.wf(a, r + kTwoPi);
    } else if (r > kPi) {                                   // FCOMI: JBE khi r <= pi hoac NaN
        e.wf(a, r - kTwoPi);
    }
}

// 0x438B10 BSP_Math_SubtractWrappedAngle (stdcall RET 8): wrap(a - b), lap +-2pi (luu float moi vong)
inline float sub_wrapped_438b10(float a, float b) {
    float v = a - b;
    if (kNegPi >= v) {
        do { v = v + kTwoPi; } while (kNegPi >= v);
    } else {
        while (v > kPi) v = v - kTwoPi;
    }
    return v;
}

// 0x75B430 BSP_SessionMessage_ConstructBase(this=msg, opcode) RET 4
template <class E>
inline void msg_construct_75b430(E& e, u32 msg, u8 op) {
    e.w32(msg + 0x4, 3);
    e.w32(msg + 0x8, 0);
    e.w32(msg + 0xC, 0);
    e.w32(msg + 0x0, kMsgBaseVtbl);
    e.w8(msg + 0x10, op);
    const u32 g = e.r32(kGameGlobal);
    const i32 slot = (i32)e.r32(g + 0x18EC);
    if (slot >= 0 && slot <= 7)
        e.w32(msg + 0x14, e.r32(g + (u32)slot * 4 + 0x18CC));
    else
        e.w32(msg + 0x14, 0);
}

// Gui message GUN_FIRE (opcode 0ADh) - chung cho 0x72D252 va 0x84C5E3
template <class E>
inline void send_gun_fire_msg(E& e, u32 owner, u16 target_id) {
    const u32 mark = e.local_mark();
    const u32 msg = e.local(0x24);
    msg_construct_75b430(e, msg, 0xAD);
    e.w16(msg + 0x18, 0);
    e.w8(msg + 0x1A, 0);
    e.w32(msg + 0x4, 1);
    e.w8(msg + 0x1C, 0);
    e.w32(msg + 0x0, kGunFireMsgVtbl);
    e.w16(msg + 0x20, target_id);
    call_v(e, X_SessionSend, owner, {msg, 1u, 0u});
    e.local_release(mark);
}

// ------------------------------------------------------------------ 0x72AD40 BSP_Gun_AgePendingTimers
// this = gun+114h: {.., +0Ch begin (phan tu 12 byte, float het han o +8), +10h count}. RET 4.
template <class E>
inline void gun_age_pending_timers_72ad40(E& e, u32 self, float dt) {
    u32 p = e.r32(self + 0xC);
    if (p == p + e.r32(self + 0x10) * 12u) return;
    for (;;) {
        const float v = e.rf(p + 8) - dt;
        e.wf(p + 8, v);
        if (0.0f > v) {                                       // het han: chep phan tu cuoi vao, count--
            const u32 last = e.r32(self + 0xC) + e.r32(self + 0x10) * 12u - 12u;
            e.w32(p + 0, e.r32(last + 0));
            e.w32(p + 4, e.r32(last + 4));
            e.w32(p + 8, e.r32(last + 8));
            e.w32(self + 0x10, e.r32(self + 0x10) - 1u);
        } else {
            p += 12;
        }
        if (p == e.r32(self + 0xC) + e.r32(self + 0x10) * 12u) break;
    }
}

// ------------------------------------------------------------------ 0x72D130 BSP_Gun_FixedStepTick
// this = subobject gun (owner = this-310h). RET 4 (dt).
// gun reload timers (world_projectiles): true = the reload timers of this gun were counted down by the hook. Specialised in guns_game32.cpp only, for an env type nobody else uses.
template <class E> inline bool gun_countdown_hook(E&, u32 /*gun*/, float /*dt*/) { return false; }
template <class E>
inline void gun_fixed_step_tick_72d130(E& e, u32 self, float dt) {
    // dem nguoc giu effect (+110h), het thi xoa effect +10Ch qua vtable[0](1)
    i32 hold = (i32)e.r32(self + 0x110);
    if (hold > 0) {
        hold -= 1;
        e.w32(self + 0x110, (u32)hold);
        if (hold == 0) {
            const u32 fx = e.r32(self + 0x10C);
            if (fx != 0) {
                call_v(e, vfn(e, fx, 0), fx, {1u});
                e.w32(self + 0x10C, 0);
            }
        }
    }
    gun_age_pending_timers_72ad40(e, self + 0x114, dt);
    e.wf(self + 0x168, e.rf(self + 0x168) - dt);
    e.wf(self + 0x140, e.rf(self + 0x140) - dt);

    const u32 owner = self - 0x310;
    const u32 unit = e.r32(owner + 0x3F0);
    if (e.r8(unit + 0x720) != 0 || e.r8(owner + 0x3B8) != 0 || e.r8(owner + 0x5D) != 0) return;

    // nap dan tung nong: timer[i] >= 0 -> SetBarrelReloadTimer(i, timer - dt, 0)
    if (!gun_countdown_hook(e, owner, dt)) for (i32 i = 0; i < (i32)e.r32(self + 0x138); ++i) {
        const u32 arr = e.r32(self + 0x104);
        const float t = e.rf(arr + (u32)i * 4);
        if (t < 0.0f || t != t) continue;                    // COMISS ... JB (CF=1 ca khi NaN)
        const float nt = t - dt;
        call_v(e, X_SetBarrelReloadTimer, owner, {(u32)i, bitsf(nt), 0u});
    }

    if (e.r8(self + 0x144) == 0) return;                     // co ban
    const u32 tgt = e.r32(self + 0x15C);
    const u16 tid = tgt ? e.r16(tgt + 0x174) : (u16)0;
    send_gun_fire_msg(e, owner, tid);
}

// ------------------------------------------------------------------ 0x84C5B0 BSP_TurningGun_FixedStepTickWithFireSync
template <class E>
inline void turning_gun_fixed_step_84c5b0(E& e, u32 self, float dt) {
    gun_fixed_step_tick_72d130(e, self, dt);
    if (e.r8(self + 0x1C4) == 0) return;
    send_gun_fire_msg(e, self - 0x310, 0);
}

// ------------------------------------------------------------------ 0x727E30 BSP_Gun_FireIfReady
// this = gun (vtable o +0). vtbl[1D0h](1) = CanFire; vtbl[1D8h](0, 0.0f, 0.0f) = ban.
template <class E>
inline bool gun_fire_if_ready_727e30(E& e, u32 self) {
    const u32 ok = call_i(e, vfn(e, self, 0x1D0), self, {1u});
    if ((ok & 0xFF) == 0) return false;
    call_v(e, vfn(e, self, 0x1D8), self, {0u, bitsf(0.0f), bitsf(0.0f)});
    return true;
}

// ------------------------------------------------------------------ 0x84C4E0 BSP_STGun_FireIfReady
template <class E>
inline bool stgun_fire_if_ready_84c4e0(E& e, u32 self) {
    // through the exe entry: the game runs our gun::fires there (its gun lives in an owner), not the copy above
    if ((call_i(e, ::game::exe::fn::gun::fires, self, {}) & 0xFF) == 0) return false;
    e.w8(self + 0x4D4, 0);
    return true;
}

// ------------------------------------------------------------------ 0x6FE0D0 BSP_MSTGun_Tick (RET 4)
// this = subobject gun (owner = this-310h). Nhieu nong: het vong (index = so mount - 1) thi bao vtbl[1E8h](0).
template <class E>
inline void mstgun_tick_6fe0d0(E& e, u32 self, float dt) {
    turning_gun_fixed_step_84c5b0(e, self, dt);
    if (e.r8(self + 0x144) == 0) return;
    const u32 cls = e.r32(self + 0xE4);
    const u32 b = e.r32(cls + 0x9C);
    const i32 n = b ? vec_count(b, e.r32(cls + 0x98 + 8), 12) : 0;
    const u32 idx = e.r32(self + 0x13C);
    if (idx == (u32)(n - 1)) {
        const u32 owner = self - 0x310;
        call_v(e, vfn(e, owner, 0x1E8), owner, {0u});
        e.w8(self + 0x1C8, 0);
    } else if (idx != 0) {
        e.w8(self + 0x1C8, 1);
    }
}

// ------------------------------------------------------------------ 0x85AD80 BSP_TurningGun_StepAim (RET 4)
// Quay thap phao: +170h/+174h goc hien tai (yaw/pitch), +178h/+17Ch goc tu frame truoc,
// +184h/+188h goc dich; class (+E4h) +88h/+8Ch toc do quay (rad/s). Arc (+E0h)->+538h+94h [+7Ch] chon cung.
template <class E>
inline void turning_gun_step_aim_85ad80(E& e, u32 self, float dt) {
    const u32 unit = e.r32(self + 0xE0);
    if (e.r8(unit + 0x5D) != 0 || e.r8(self + 0xA8) != 0) return;
    const u32 yaw = self + 0x170, pitch = self + 0x174, tyaw = self + 0x184, tpitch = self + 0x188;
    e.wf(yaw, e.rf(self + 0x178));
    e.wf(pitch, e.rf(self + 0x17C));
    wrap_angle_605070(e, tyaw);
    wrap_angle_605070(e, tpitch);
    const u32 cls = e.r32(self + 0xE4);
    { const float r = e.rf(cls + 0x88); if (!(0.0f < r || r != r)) e.wf(yaw, e.rf(tyaw)); }      // toc do <= 0: nhay ngay
    { const float r = e.rf(cls + 0x8C); if (!(0.0f < r || r != r)) e.wf(pitch, e.rf(tpitch)); }

    const float d1 = fabs_bits(sub_wrapped_438b10(e.rf(tyaw), e.rf(yaw)));
    const float d2 = fabs_bits(sub_wrapped_438b10(e.rf(tpitch), e.rf(pitch)));
    if (kAimEps > d1 && kAimEps > d2) return;                // da toi dich (COMISS: NaN -> di tiep)

    // cung quay (arc) theo mount index
    const u32 vec = e.r32(e.r32(self + 0xE0) + 0x538) + 0x94;
    const i32 idx = (i32)e.r32(self + 0x7C);
    if (idx >= (i32)e.r32(vec + 4)) call_v(e, X_PtrArrayResize, vec, {(u32)(idx + 1)});
    const u32 slot = e.r32(vec) + (u32)idx * 4;

    const u32 mark = e.local_mark();
    const u32 out = e.local(8);                              // [S+10h] dYaw, [S+14h] dPitch
    call_v(e, X_ArcRoutedStepDeltas, e.r32(slot),
           {bitsf(e.rf(yaw)), bitsf(e.rf(pitch)), bitsf(e.rf(tyaw)), bitsf(e.rf(tpitch)), out, out + 4});

    auto clamp_step = [&](float d, float rate) -> float {
        // |d| > rate*dt -> rate * sign(d) * dt (sign 0 khi d == 0 nhung |d|>.. khong xay ra tru NaN)
        const float lim = rate * dt;
        if (!(fabs_bits(d) > lim)) return d;                 // FCOMPI JBE (NaN -> giu d)
        i32 s;
        if (0.0f > d) s = -1;
        else s = (d > 0.0f) ? 1 : 0;
        const float rs = rate * (float)s;                    // FIMUL
        return rs * dt;                                      // FMULP
    };

    const u32 owner = self - 0x310;
    float step1 = clamp_step(e.rf(out), e.rf(e.r32(self + 0xE4) + 0x88));
    if ((call_i(e, vfn(e, owner, 0x5C), owner, {0x23u}) & 0xFF) == 0)
        step1 = interp_clamped_419010(0.0f, 0.5f, kAimSlowArc, 1.0f, d1) * step1;   // gan dich thi cham lai
    const float old_yaw = e.rf(yaw);
    e.wf(yaw, old_yaw + step1);
    wrap_angle_605070(e, yaw);

    float step2 = clamp_step(e.rf(out + 4), e.rf(e.r32(self + 0xE4) + 0x8C));
    if ((call_i(e, vfn(e, owner, 0x5C), owner, {0x23u}) & 0xFF) == 0)
        step2 = interp_clamped_419010(0.0f, 0.5f, kAimSlowArc, 1.0f, d2) * step2;
    e.wf(pitch, e.rf(pitch) + step2);
    wrap_angle_605070(e, pitch);

    const u32 ok = call_i(e, X_FindTraverseWindow, e.r32(slot), {bitsf(e.rf(yaw)), bitsf(e.rf(pitch))});
    if (ok == 0) e.wf(yaw, old_yaw);                         // ra ngoai cung cho phep: giu yaw cu
    e.local_release(mark);
}

// ------------------------------------------------------------------ 0x85A270 BSP_TurningGun_Update (RET 4)
// Sau tick goc: day vi tri cac diem gan (+3D4h vector 20 byte) theo huong nong; mount (+3F4h)+B8h vector 12 byte.
template <class E>
inline void turning_gun_update_85a270(E& e, u32 self, float dt) {
    call_v(e, X_GunBaseTick, self, {bitsf(dt)});
    if (0.0f >= dt) return;                                  // COMISS JAE (NaN -> di tiep)
    u32 off20 = 0, off12 = 0;
    for (u32 i = 0;; ++i, off12 += 12, off20 += 20) {
        u32 b = e.r32(self + 0x3D4);
        if (b == 0) break;
        if (!(i < (u32)vec_count(b, e.r32(self + 0x3D8), 20))) break;
        const u32 mv = e.r32(self + 0x3F4) + 0xB8;
        const u32 mb = e.r32(mv + 4);
        if (mb == 0 || !(i < (u32)vec_count(mb, e.r32(mv + 8), 12))) call_v(e, X_InvalidParam, 0 /*ecx rac*/, {});
        const u32 mpos = e.r32(mv + 4) + off12;
        b = e.r32(self + 0x3D4);
        if (b == 0 || !(i < (u32)vec_count(b, e.r32(self + 0x3D8), 20))) call_v(e, X_InvalidParam, 0, {});
        const u32 att = e.r32(self + 0x3D4) + off20;
        if (e.r8(att + 0x10) == 0) continue;
        const u32 node = e.r32(att);
        const u32 mat = call_i(e, X_NodeWorldMatrix, node, {});
        const float s = e.rf(att + 4);
        const float ax = e.rf(mat + 0x20) * s;
        const float ay = e.rf(mat + 0x24) * s;
        const float az = s * e.rf(mat + 0x28);
        const u32 mark = e.local_mark();
        const u32 v = e.local(12);
        e.wf(v + 0, e.rf(mpos + 0) + ax);
        e.wf(v + 4, e.rf(mpos + 4) + ay);
        e.wf(v + 8, e.rf(mpos + 8) + az);
        call_v(e, vfn(e, node, 0x2C), node, {v});
        e.local_release(mark);
    }
    call_v(e, X_TurningGunPostTick, self, {});
}

}  // namespace guns
