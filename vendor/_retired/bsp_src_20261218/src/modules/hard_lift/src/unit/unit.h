// unit.h - hard_lift group unit (namespace hl::unit). CHUA THU trong game.
// x87 math: R = float (PC24, device thread) | double (PC53, workers). One rounding per x87 op, `fstp dword` = (float).
// Children outside the group stay in the exe (call_* / e.call / vc). Virtual calls: vc(e, obj, vtoff, {args}, kind).
#pragma once
#include "hl_core.h"
namespace hl {
namespace unit {

template <class R> inline R L_(float v) { return (R)v; }   // fld dword
template <class R> inline float S_(R v) { return (float)v; } // fstp dword

// virtual thiscall obj->vt[off](args...)
template <class E> inline CallRet vc(E& e, u32 obj, u32 off, std::initializer_list<u32> a, int kind) {
    return e.call(vfn(e, obj, off), obj, a.begin(), (int)a.size(), kind);
}

// 0070D060 BSP_UnitGroup_MemberAt (thiscall, ret 4): members are 0x34-byte records from +0x18, returns record.+0x18
// (imul is 32-bit wrapping like the exe).
template <class E>
u32 member_at_70d060(E& e, u32 self, u32 idx) { return e.r32(idx * 0x34u + self + 0x18u); }

// ------------------------------------------------------------------------------------------------ 004705C0
// BSP_HitRecord_PartDamage (thiscall ecx = HitRecord, args (float scaled, int part), ret 8, ST0 = float).
//   ws = shot ? shot->vt[58h]() : 1;  base = rec+28h, * ProductForUnit(1, owner) when shot->vt[108h]()->+ACh and the
//   modifiers gate ([E0C978h] && [[F88C30h]+94h]) ; f = 1 - parts[i].dist / radius (1 when ignore-falloff and f > 0)
//   v = max(f*base - scaled, 0) * ws.
template <class R, class E>
float part_damage_4705c0(E& e, u32 rec, u32 scaled, u32 idx) {
    float ws = 1.0f;
    if (e.r32(rec + 4)) {
        const u32 s = e.r32(rec + 4);
        ws = (float)vc(e, s, 0x58, {}, RET_ST0).st0;
    }
    float base = e.rf(rec + 0x28);
    if (e.r32(rec + 4)) {
        const u32 s = e.r32(rec + 4);
        u32 o = vc(e, s, 0x108, {}, RET_EAX).eax;
        if (o) {
            const u32 u = e.r32(o + 0xAC);
            if (u) {
                float m;
                if (e.r8(0xE0C978) && e.r32(e.r32(0xF88C30) + 0x94)) {
                    const u32 mods = e.r32(0xF88C30);
                    m = (float)call_d(e, 0x8E6430, mods, {1u, u});
                } else {
                    m = 1.0f;
                }
                base = S_<R>(L_<R>(m) * L_<R>(base));
            }
        }
    }
    const u32 parts = e.r32(rec + 0x3C);
    const float dist = e.rf((idx << 4) + parts + 0xCu);
    const R q = L_<R>(dist) / L_<R>(e.rf(rec + 0x24));
    float f = S_<R>((R)1 - q);
    if (e.r8(rec + 0x2C) && f > 0.0f) f = 1.0f;
    const R t = L_<R>(f) * L_<R>(base);
    float v = S_<R>(t - L_<R>(fb(scaled)));
    if (!(v > 0.0f)) v = 0.0f;           // fcompi v, 0 ; jbe -> xmm0 = +0 (NaN too)
    return S_<R>(L_<R>(v) * L_<R>(ws));
}

// unit+5Ch(20h) owner flag -> ProductForUnit(2, unit+3F0h | unit) when the modifiers gate is on ([F88C30h]+A0h), else 1
template <class E>
inline float hit_modifier(E& e, u32 unit) {
    if ((u8)vc(e, unit, 0x5C, {0x20u}, RET_EAX).eax) {
        const u32 own = e.r32(unit + 0x3F0);
        if (e.r8(0xE0C978) && e.r32(e.r32(0xF88C30) + 0xA0)) {
            const u32 mods = e.r32(0xF88C30);
            return (float)call_d(e, 0x8E6430, mods, {2u, own});
        }
        return 1.0f;
    }
    if (e.r8(0xE0C978) && e.r32(e.r32(0xF88C30) + 0xA0)) {
        const u32 mods = e.r32(0xF88C30);
        return (float)call_d(e, 0x8E6430, mods, {2u, unit});
    }
    return 1.0f;
}

// ------------------------------------------------------------------------------------------------ 008777D0
// BSP_UnitInstance_ApplyHitRecord (thiscall ecx = unit, arg rec, ret 4, AL = 1).
//   hull pass (rec+34h != -1): armour = (unit->vt5C(6) && rec+0Ch < 0) ? [unit+354h]->vt24() : unit+368h,
//     h = 0x470510(rec, modifier * armour); h > 0 -> rec+48h = h, unit->vt1AC(h).
//   part pass: for each PartHit (16 B at rec+3Ch, count rec+40h, part != -1) armour by kind (4 -> vt24) * modifier,
//     PartDamage (C++ port above, the exe runs the real 0x4705C0); best > 0 -> rec+48h = best, unit->vt1AC(best).
template <class R, class E>
u32 apply_hit_8777d0(E& e, u32 unit, u32 rec) {
    if (e.r32(rec + 0x34) != 0xFFFFFFFFu) {
        float a;
        if ((u8)vc(e, unit, 0x5C, {6u}, RET_EAX).eax && 0.0f > e.rf(rec + 0xC)) {
            const u32 o = e.r32(unit + 0x354);
            a = (float)vc(e, o, 0x24, {}, RET_ST0).st0;
        } else {
            a = e.rf(unit + 0x368);
        }
        const float m = hit_modifier(e, unit);
        a = S_<R>(L_<R>(m) * L_<R>(a));
        const float h = (float)call_d(e, 0x470510, rec, {bitsf(a)});
        if (h > 0.0f) {
            e.wf(rec + 0x48, h);
            vc(e, unit, 0x1AC, {bitsf(h)}, RET_VOID);
        }
    }
    float best = fb(0xFF7FFFFFu);    // [D7A244h] -FLT_MAX
    i32 idx = -1;
    for (i32 i = 0; i < (i32)e.r32(rec + 0x40); ++i) {
        const u32 p = e.r32(rec + 0x3C) + (u32)i * 0x10u;
        if (e.r32(p + 4) == 0xFFFFFFFFu) continue;
        float a;
        if (e.r32(p) == 4) {
            const u32 o = e.r32(unit + 0x354);
            a = (float)vc(e, o, 0x24, {}, RET_ST0).st0;
        } else {
            a = e.rf(unit + 0x368);
        }
        const float m = hit_modifier(e, unit);
        const float a2 = S_<R>(L_<R>(m) * L_<R>(a));
        const float pd = part_damage_4705c0<R>(e, rec, bitsf(a2), (u32)i);
        if (pd > best) {
            best = pd;
            idx = i;
        }
    }
    if (idx > -1 && best > 0.0f) {
        e.wf(rec + 0x48, best);
        vc(e, unit, 0x1AC, {bitsf(best)}, RET_VOID);
    }
    return 1;
}

// ------------------------------------------------------------------------------------------------ 0092E8C0
// BSP_UnitController_ApplySteering (thiscall ecx = ctrl, args (float target, float dt), ret 8).
//   StepTowards(ctrl+80h, target, dt/2); w = body angular velocity (0xC31F20) in body axes (rows of [body+8]);
//   yaw target Y2 = PropTurnAssist(-YawRateFromRudder(rudder)); anti-capsize (unit->vt5C(0Eh)): roll a = asin(m7),
//   |a| > 15 deg -> wx -= (k*15deg - a) * dt*10; wy steps toward Y2 by 2*dt; SetAngularVelocity(world).
constexpr u32 kAsinC = 0x3E860A92u;       // [D05AA8h] 0.2617994f
constexpr double kAsinK = 0.2617993950843811;   // [D19628h]
template <class R, class E>
void steering_92e8c0(E& e, u32 ctrl, u32 a0, u32 a1) {
    const float dt = fb(a1);
    const float half = S_<R>(L_<R>(dt) * (R)0.5);
    call_v(e, 0x42AC60, ctrl + 0x80, {xcopy(a0), bitsf(half)});
    const u32 mp = call_i(e, 0xC32000, e.r32(ctrl + 0x2C), {});
    float M[9];
    for (int k = 0; k < 9; ++k) M[k] = e.rf(mp + 4u * k);
    const u32 mk = e.local_mark();
    const u32 w = e.local(16);
    const u32 out = e.local(16);
    call_i(e, 0xC31F20, e.r32(ctrl + 0x2C), {w});
    const float rud = e.rf(ctrl + 0x80);
    const double y = call_d(e, 0x811890, e.r32(ctrl + 0x1C), {xcopy(bitsf(rud))});
    const float Y = (float)(-y);
    const float Y2 = (float)call_d(e, 0x825DE0, e.r32(ctrl + 0x1C), {bitsf(Y)});
    const R w0 = L_<R>(e.rf(w)), w1 = L_<R>(e.rf(w + 4)), w2 = L_<R>(e.rf(w + 8));
    float wy = S_<R>((w1 * L_<R>(M[4]) + w0 * L_<R>(M[3])) + w2 * L_<R>(M[5]));
    const float wz = S_<R>((w1 * L_<R>(M[7]) + w0 * L_<R>(M[6])) + w2 * L_<R>(M[8]));
    float wx = S_<R>((w1 * L_<R>(M[1]) + w0 * L_<R>(M[0])) + w2 * L_<R>(M[2]));
    const u32 unit = e.r32(ctrl + 0x1C);
    if ((u8)vc(e, unit, 0x5C, {0xEu}, RET_EAX).eax) {
        const float a = (float)call_d(e, 0x42CF10, unit, {xcopy(bitsf(M[7]))});
        const float mag = (a > 0.0f) ? a : (-0.0f - a);
        if (mag > fb(kAsinC)) {
            const int k = (0.0f > a) ? -1 : ((a > 0.0f) ? 1 : 0);
            const float d = S_<R>((R)k * (R)kAsinK - L_<R>(a));
            const R dt10 = L_<R>(dt) * (R)10.0;
            wx = S_<R>(L_<R>(wx) - L_<R>(d) * dt10);
        }
    }
    const float two = S_<R>(L_<R>(dt) + L_<R>(dt));
    const float diff = S_<R>(L_<R>(wy) - L_<R>(Y2));
    const float ad = fb(bitsf(diff) & 0x7FFFFFFFu);
    if (two > ad) wy = Y2;
    else if (Y2 > wy) wy = S_<R>(L_<R>(wy) + L_<R>(two));
    else wy = S_<R>(L_<R>(wy) - L_<R>(two));
    const R X = L_<R>(wx), Yv = L_<R>(wy), Z = L_<R>(wz);
    const float p0 = S_<R>(L_<R>(M[0]) * X), p1 = S_<R>(L_<R>(M[1]) * X), p2 = S_<R>(X * L_<R>(M[2]));
    const float q0 = S_<R>(L_<R>(M[6]) * Z), q1 = S_<R>(L_<R>(M[7]) * Z), q2 = S_<R>(Z * L_<R>(M[8]));
    const float t0 = S_<R>(L_<R>(M[3]) * Yv), t1 = S_<R>(L_<R>(M[4]) * Yv), t2 = S_<R>(Yv * L_<R>(M[5]));
    const float s0 = S_<R>(L_<R>(t0) + L_<R>(q0)), s1 = S_<R>(L_<R>(t1) + L_<R>(q1)), s2 = S_<R>(L_<R>(t2) + L_<R>(q2));
    e.wf(out, S_<R>(L_<R>(s0) + L_<R>(p0)));
    e.wf(out + 4, S_<R>(L_<R>(s1) + L_<R>(p1)));
    e.wf(out + 8, S_<R>(L_<R>(s2) + L_<R>(p2)));
    call_v(e, 0xC37E20, e.r32(ctrl + 0x2C), {out});
    e.local_release(mk);
}

// ------------------------------------------------------------------------------------------------ 0084BF00
// BSP_Projectile_TraceSegmentAndImpact. Custom convention: CL = impact flag, EDX = passed through to OnImpact
// (its low byte replaced by the flag), 6 stack args (segs, shot, owner, classDesc, arg4 -> OnImpact, unused), ret 18h,
// EAX = OnImpact result / 2 / 0. SEH frame (fs:[0]) not reproduced (no observable effect besides fs:[0]).
// The exe frame is mirrored by one local block FB: FB+off == [esp+off] after the 4 register pushes, so the pointers
// handed to children (HitRecord FB+78h, impact block FB+5Ch, delta / water point FB+2Ch, chain pair FB+24h) keep the
// exe layout. _memset (0xBF79F0) of FB+5Ch..+CBh is done natively. 0x84B380 / 0x84B4B0 return ECX (`mov eax, ebx`):
// the port reads their {x, y, z, hit} result in FB+2Ch directly.
template <class R, class E>
u32 trace_84bf00(E& e, u32 ecx_in, u32 edx_in, const u32* A) {
    const u8 flagA = (u8)ecx_in;
    const u32 segs = A[0], shot = A[1], owner = A[2], cls = A[3], a4 = A[4];
    u32 ebp = 0, team = 0;
    u8 hasUnit = 0;
    if (shot) {
        const u32 u = e.r32(shot + 0xCC);
        if (u && (u8)vc(e, u, 0x5C, {0xFu}, RET_EAX).eax) {
            team = e.r32(u + 0x9D4);
            ebp = u;
            hasUnit = 1;
        }
    }
    const u32 mk = e.local_mark();
    const u32 B = e.local(0xD0);
    const float s0 = fb(xcopy(e.r32(segs))), s1 = fb(xcopy(e.r32(segs + 4))), s2 = fb(e.r32(segs + 8));
    const float s3 = fb(xcopy(e.r32(segs + 0xC))), s4 = fb(xcopy(e.r32(segs + 0x10))), s5 = fb(xcopy(e.r32(segs + 0x14)));
    e.wf(B + 0x2C, s0);
    e.wf(B + 0x34, s2);
    e.wf(B + 0x30, s1);
    e.wf(B + 0x50, s3);
    e.wf(B + 0x54, s4);
    e.wf(B + 0x58, s5);
    call_v(e, 0x470470, B + 0x78, {});
    {
        u8 z[0x70] = {0};
        e.wmem(B + 0x5C, z, 0x70);   // _memset(FB+5Ch, 0, 70h) (CRT, runs natively)
    }
    const float dx = S_<R>(L_<R>(s3) - L_<R>(s0));
    const float dy = S_<R>(L_<R>(s4) - L_<R>(s1));
    const float dz = S_<R>(L_<R>(s5) - L_<R>(s2));
    e.wf(B + 0x48, dx);
    e.w32(B + 0x60, owner);
    e.w32(B + 0x64, cls);
    e.wf(B + 0x40, dy);
    e.w32(B + 0x5C, shot);
    e.wf(B + 0x1C, dx);
    e.wf(B + 0x20, dy);
    e.wf(B + 0x2C, dx);
    e.wf(B + 0x4C, dz);
    e.wf(B + 0x30, dy);
    e.wf(B + 0x24, dz);
    e.wf(B + 0x34, dz);
    const float len = (float)call_d(e, 0x419440, B + 0x2C, {});
    const float inv = (len > 0.0f) ? S_<R>((R)1 / L_<R>(len)) : 0.0f;
    const float n0 = S_<R>(L_<R>(dx) * L_<R>(inv));
    const float n1 = S_<R>(L_<R>(dy) * L_<R>(inv));
    const float n2 = S_<R>(L_<R>(inv) * L_<R>(dz));
    e.wf(B + 0x6C, n0);
    e.wf(B + 0x70, n1);
    e.wf(B + 0x74, n2);
    call_v(e, 0x470350, B + 0x78, {e.r32(shot + 0xCC)});
    u32 ret = 0;
    const R qx = L_<R>(dx) * L_<R>(dx), qy = L_<R>(dy) * L_<R>(dy);
    const R qs = qy + qx;
    const float q = S_<R>(qs + L_<R>(dz) * L_<R>(dz));
    if ((double)q > 1.0000000116860974e-07) {
        u8 wHit = 0;
        if (vc(e, shot, 0x2C, {}, RET_EAX).eax != 0 && e.r8(cls + 0x74) == 0)
            call_edx(e, 0x84B4B0, B + 0x2C, segs, {}, RET_EAX);
        else
            call_edx(e, 0x84B380, B + 0x2C, segs, {}, RET_EAX);
        if (e.r8(B + 0x2C + 0xC)) wHit = 1;   // result {x, y, z} already in FB+2Ch (callee returns ECX)
        const u32 ra0 = e.r32(cls + 0xAC), ra1 = e.r32(cls + 0xB0);
        const double rr = call_d(e, 0xBD2F10, 1u, {xcopy(ra0), xcopy(ra1)});
        call_v(e, 0x428420, segs, {bitsf((float)rr)});
        const u32 filt = owner ? vc(e, owner, 0xB0, {}, RET_EAX).eax : 0u;
        const u32 sidx = call_i(e, 0x42E630, 0u, {});
        u8 bl = (u8)call_i(e, 0x98B370, sidx, {segs, filt, B + 0x78});
        u32 ent = e.r32(B + 0x78);
        if (team && bl && ent) {
            const u8 al = (u8)vc(e, ent, 0x5C, {0xFu}, RET_EAX).eax;
            ent = e.r32(B + 0x78);
            if (al && e.r32(e.r32(B + 0x64) + 8) == 0x11 && e.r32(ent + 0x9D4) == team) bl = 0;
            if (2.0f > e.rf(ebp + 0x908)) {
                const u32 a = e.r32(ebp + 0xBF4);
                if (a && (i32)e.r32(ebp + 0xC18) > 0 && e.r32(e.r32(a + 4) + 0x7C) == ent) {
                    bl = 0;
                    e.w32(ebp + 0xC18, 5);
                }
            }
        } else if (ebp && (i32)e.r32(ebp + 0xC18) > 0) {
            if ((u8)vc(e, ebp + 0x72C, 0x38, {}, RET_EAX).eax) e.w32(ebp + 0xC18, e.r32(ebp + 0xC18) - 1u);
        }
        u8 mp = 0;
        const u32 g = e.r32(0xE188A8);
        if (g && e.r32(g + 0x1FE4) == 2) {
            const u32 s = e.r32(B + 0x5C);
            if (s) {
                const u32 u = e.r32(s + 0xCC);
                if (u && (u8)vc(e, u, 0x5C, {0x2Au}, RET_EAX).eax) mp = 1;
            }
        }
        u32 sedx = edx_in;   // [FB+3Ch]
        if (bl && !mp) {
            bl = flagA;
            if (bl && e.r32(B + 0x78)) {
                const u32 hit = e.r32(B + 0x78);
                e.w32(B + 0x24, 1);
                e.w32(B + 0x28, e.r32(shot + 0xCC));
                call_v(e, 0x84AFD0, hit, {B + 0x24});
            }
            ret = call_edx(e, 0x84BC60, shot, (sedx & 0xFFFFFF00u) | bl, {sedx, B + 0x5C, 1u, a4}, RET_EAX).eax;
        } else if (wHit) {
            if (hasUnit) {
                bl = 0;
                sedx &= 0xFFFFFF00u;
                if (ebp && (e.r8(ebp + 0x60) || e.r8(ebp + 0x5D))) call_v(e, 0x7BC4E0, ebp, {});
            } else {
                bl = flagA;
            }
            if (vc(e, shot, 0x2C, {}, RET_EAX).eax == 0 && (u8)vc(e, shot, 0x30, {}, RET_EAX).eax) {
                e.w32(B + 0x80, e.r32(B + 0x2C));
                e.w32(B + 0x84, e.r32(B + 0x30));
                e.w32(B + 0x88, e.r32(B + 0x34));
                if (!mp) {
                    if (hasUnit) ret = 2;
                    else ret = call_edx(e, 0x84BC60, shot, (sedx & 0xFFFFFF00u) | bl, {sedx, B + 0x5C, 2u, a4}, RET_EAX).eax;
                }
            } else {
                if (vc(e, shot, 0x2C, {}, RET_EAX).eax) vc(e, shot, 0x24, {1u}, RET_VOID);
                else vc(e, shot, 0x28, {1u}, RET_VOID);
            }
        }
    }
    call_v(e, 0x4704B0, B + 0x78, {});
    e.local_release(mk);
    return ret;
}

}  // namespace unit
}  // namespace hl
