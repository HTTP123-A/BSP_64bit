// guns_aa.h - AA lead / intercept (fn 30..39) + flak (fn 40..49). Viet tu asm\008fb8d0, 008fbb00, 0070c370.
// Luu y PC24: trung gian x87 o thanh ghi lam tron 24 bit nhung giu mu 15 bit -> khop float SSE khi khong tran/
// duoi chuan. Fuzz giu |gia tri| hop ly (xem harness/cases_aa.py).
#pragma once
#include "guns_core.h"

namespace guns {

constexpr float kLeadEps = 9.999999747378752e-05f;    // [0xD7A268] qword (= (double)1e-4f), [0xD0D098] = -eps
constexpr float kFour = 4.0f;                          // [0xD7A328] qword 4.0

// ------------------------------------------------------------------ 0x8FB8D0 BSP_Math_SolveInterceptTime
// __fastcall(ecx = p1, edx = p2), stack (speed, vel*, out_t1*, out_t2*), RET 10h.
// d = p1 - p2; a = |v|^2 - s^2, b = v.d, c = |d|^2; disc = b^2 - 4ac.
// Tra 0 = khong co nghiem duong; 1 = chi *out1 (t1); 2 = ca *out2 (t2) >= 0.
// R = float: PC24; R = double: PC53 (luong worker). Doc asm 08/12: v2, b, c cong don trong thanh ghi roi FSTP;
// s*s FSTP [esp+18h] (float); a = v2 - s2 (1 phep); disc = b*b - (a*4)*c trong thanh ghi; t1/t2 = (sq +- b)/2a voi
// tu so trong thanh ghi; nhanh bac 1 t = c/b (1 phep). 0x8FBB00 khong co chuoi thanh ghi (moi phep FSTP ngay).
template <class R, class E>
inline u32 solve_intercept_time_8fb8d0_t(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out1, u32 out2) {
    const float dx = e.rf(p1 + 0) - e.rf(p2 + 0);
    const float dy = e.rf(p1 + 4) - e.rf(p2 + 4);
    const float dz = e.rf(p1 + 8) - e.rf(p2 + 8);
    const float vy = e.rf(vel + 4);
    const float vx = e.rf(vel + 0);
    const float vz = e.rf(vel + 8);
    const float v2 = (float)(((R)vy * vy + (R)vx * vx) + (R)vz * vz);
    const float s2 = s * s;
    const float a = v2 - s2;
    const float b = (float)(((R)vy * dy + (R)vx * dx) + (R)vz * dz);
    const float c = (float)(((R)dy * dy + (R)dx * dx) + (R)dz * dz);

    if (kLeadEps > a && a > -kLeadEps) {                 // |a| ~ 0: bac 1, t = c / b
        if (kLeadEps > b && b > -kLeadEps) return 0;
        const float t = c / b;
        e.wf(out1, (0.0f > t) ? 0.0f : t);
        return 1;
    }
    const float disc = (float)((R)b * b - ((R)a * (R)kFour) * c);
    if (0.0f > disc) return 0;
    const float sq = std::sqrt(disc);                    // _CIsqrt 0xBF7030 (lam tron dung -> = sqrtf)
    const float two_a = a + a;
    float t1, t2;
    if (a > 0.0f) {
        t1 = (float)(((R)sq + b) / two_a);
        e.wf(out1, t1);
        if (0.0f > t1) return 0;
        t2 = (float)(((R)b - sq) / two_a);
    } else {
        t1 = (float)(((R)b - sq) / two_a);
        e.wf(out1, t1);
        if (0.0f > t1) return 0;
        t2 = (float)(((R)b + sq) / two_a);
    }
    e.wf(out2, t2);
    return (0.0f > t2) ? 1u : 2u;
}
template <class E>
inline u32 solve_intercept_time_8fb8d0(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out1, u32 out2) {
    return pc_mode() == PC53 ? solve_intercept_time_8fb8d0_t<double>(e, p1, p2, s, vel, out1, out2)
                             : solve_intercept_time_8fb8d0_t<float>(e, p1, p2, s, vel, out1, out2);
}

// ------------------------------------------------------------------ 0x8FBB00 BSP_Math_SolveInterceptPoint
// __fastcall(ecx = p1, edx = p2), stack (speed, vel*, out_point*), RET 0Ch. out = p2 + vel * t,
// t = t2 neu SolveInterceptTime tra 2, t1 neu tra 1. Tra AL = 1 co diem, 0 khong.
// Exe ghi t1/t2 vao chinh o doi so speed/vel cua no; o day dung bien cuc bo (khoi tao bang gia tri cu).
template <class E>
inline bool solve_intercept_point_8fbb00(E& e, u32 p1, u32 p2, float s, u32 vel, u32 out) {
    const u32 mark = e.local_mark();
    const u32 tt = e.local(8);
    e.w32(tt + 0, bitsf(s));
    e.w32(tt + 4, vel);
    const u32 r = solve_intercept_time_8fb8d0(e, p1, p2, s, vel, tt + 0, tt + 4);
    bool ok = false;
    if (r == 1 || r == 2) {
        const float t = e.rf(r == 2 ? tt + 4 : tt + 0);
        const float x = e.rf(vel + 0) * t;
        const float y = e.rf(vel + 4) * t;
        const float z = t * e.rf(vel + 8);
        const float px = e.rf(p2 + 0) + x;
        const float py = e.rf(p2 + 4) + y;
        const float pz = e.rf(p2 + 8) + z;
        e.wf(out + 0, px);
        e.wf(out + 4, py);
        e.wf(out + 8, pz);
        ok = true;
    }
    e.local_release(mark);
    return ok;
}

// ------------------------------------------------------------------ 0x70C370 BSP_FlakProjectile_TickAdvance
// this = subobject dan flak (base entity = this-244h). RET 4 (dt). Ngoi no gan (proximity burst):
//   - het tuoi tho (cls+54h) -> no ngay (Detonate(0)).
//   - sau thoi gian kich hoat (cls+D8h), chua "khoa": quet danh sach entity (mgr+DE8h), loai 5 va (0Fh|0Eh|0Ch),
//     khoang cach^2 toi trung diem doan bay < min(R^2, 300^2) va gan nhat -> khoa muc tieu (+44h=1, +50h),
//     tinh diem don (0x901C20) -> fuse (+48h) = c4C + chieu cua (diem don - prev) len huong bay.
//   - da khoa: fuse tru quang duong moi tick; het fuse -> dat vi tri tren duong bay roi Detonate(1).
//   - chua khoa: theo doi khoang cach gan nhat (+40h); bat dau xa ra + random(0..K) < K2 -> Detonate(1).
//   - duoi: day ban kinh/va cham (0x84C430) va mat nuoc (0x4842C0, 0x53D9C0).
constexpr u32 X_BulletBaseTick = ::game::exe::fn::shot::shellStep;      // thiscall(this, dt)
constexpr u32 X_FlakDetonate = ::game::exe::fn::shot::flakBursts;        // thiscall(base, mode)
constexpr u32 X_EntityRefreshPos = ::game::exe::fn::entity::refreshWorld;    // thiscall(entity)  (cap nhat cache vi tri, co +C8h)
constexpr u32 X_Vec3Length = ::game::exe::fn::math::length;          // thiscall(vec*) -> st0
constexpr u32 X_EntityManager = ::game::exe::fn::entity::knowledgeOf;       // thiscall(owner) -> mgr*
constexpr u32 X_EntityPosPtr = ::game::exe::fn::entity::worldPosition;        // thiscall(entity) -> vec*
constexpr u32 X_InterceptSolution = ::game::exe::fn::crew::leadTarget;   // fastcall(ecx=pos*, edx=target) (speed, vel*, out_pt*, out_t*) RET 10h
constexpr u32 X_RandRange = ::game::exe::fn::random::between;           // fastcall(ecx=1) (lo, hi) RET 8 -> st0
constexpr u32 X_BulletSweep = ::game::exe::fn::hit::testHit;         // fastcall(cl, dl=1) 11 dword RET 2Ch
constexpr u32 X_ObjWorldUpdate = ::game::exe::fn::node::refreshWorld;      // thiscall(node)
constexpr u32 X_WaterTouch = ::game::exe::fn::shot::touchWater;          // thiscall(water, pos*)
constexpr u32 X_BuildSplashFrame = ::game::exe::fn::math::makeSquare;    // thiscall(frame*)
constexpr u32 X_WaterSplash = ::game::exe::fn::shot::splash;         // thiscall(water, frame*)
constexpr u32 kZeroVec = ::game::exe::var::nowhere;
constexpr float kFltMax = 3.4028234663852886e+38f; // [0xD7A248]
constexpr float kHalf = 0.5f;                      // [0xD7A280] qword
constexpr float kFlakMaxR2 = 90000.0f;             // [0xCFD508] (300 m)^2
constexpr float kFlakRecedeMinD2 = 2500.0f;        // [0xCFD50C] (50 m)^2
constexpr float kFlakRandHi = 100.0f;              // [0xCE3D08]
constexpr float kFlakRandBurst = 10.0f;            // [0xCE38B8] -> ~10% moi tick khi dang xa ra
constexpr float kWaterEps = 0.0010000000474974513f; // [0xD7A23C]

// R = float: PC24; R = double: PC53. Chuoi thanh ghi (asm 08/12): r2 = (len*0.5 + c70x2)^2 (0x70C51E..526),
// d2 cong don (0x70C5F5..611), proj = ny*qy + qx*nx + nz*qz (0x70C6A6..6C2). Con lai deu FSTP tung phep.
template <class R, class E>
inline void flak_tick_70c370_t(E& e, u32 self, float dt) {
    call_v(e, X_BulletBaseTick, self, {bitsf(dt)});
    const u32 base = self - 0x244;
    u32 cls = e.r32(self - 0xD0);
    const float dts = e.rf(cls + 0x5C) * dt;                       // [S+A8h] = dt * cls+5Ch
    const float age = e.rf(self - 0x80);
    auto refresh = [&](u32 ent) { if (e.r8(ent + 0xC8) == 0) call_v(e, X_EntityRefreshPos, ent, {}); };

    if (age > e.rf(cls + 0x54)) {                                  // het tuoi tho
        e.w32(self + 0x50, 0);
        call_v(e, X_FlakDetonate, base, {0u});
        return;
    }
    const u32 mark = e.local_mark();
    if (age > e.rf(cls + 0xD8) && !(dts == 0.0f)) {                // da kich hoat, UCOMISS/LAHF: chi bang 0 moi bo
        refresh(base);
        const float dx = e.rf(base + 0xFC) - e.rf(self - 0x68);
        const float dy = e.rf(base + 0x100) - e.rf(self - 0x64);
        const float dz = e.rf(base + 0x104) - e.rf(self - 0x60);
        const u32 v = e.local(12);                                 // [S+24h]
        e.wf(v + 0, dx); e.wf(v + 4, dy); e.wf(v + 8, dz);
        const float len = call_f(e, X_Vec3Length, v, {});
        const u8 had = e.r8(base + 0xC8);                          // cmp o 0x70C464, sau 0x42B2F0
        const float nx = dx / len, ny = dy / len, nz = dz / len;   // huong bay
        if (had == 0) call_v(e, X_EntityRefreshPos, base, {});
        const float sx = e.rf(base + 0xFC) + e.rf(self - 0x68);
        const float sy = e.rf(base + 0x100) + e.rf(self - 0x64);
        const float sz = e.rf(base + 0x104) + e.rf(self - 0x60);
        const float mx = sx * kHalf, my = sy * kHalf, mz = sz * kHalf;   // trung diem doan bay
        float best = kFltMax;                                      // [S+20h]

        if (e.r8(self + 0x44) == 0) {
            const float c70x2 = e.rf(cls + 0x70) + e.rf(cls + 0x70);
            const R rr = (R)len * (R)kHalf + (R)c70x2;
            const float r2 = (float)(rr * rr);                     // [S+10h]
            const u32 mgr = call_i(e, X_EntityManager, e.r32(self - 0x1F0), {});
            for (u32 node = e.r32(mgr + 0xDE8); node != 0; node = e.r32(node + 4)) {
                const u32 ent = e.r32(e.r32(node + 8) + 4);
                if (ent == 0) continue;
                if ((call_i(e, vfn(e, ent, 0x5C), ent, {5u}) & 0xFF) == 0) continue;
                if ((call_i(e, vfn(e, ent, 0x5C), ent, {0xFu}) & 0xFF) == 0 &&
                    (call_i(e, vfn(e, ent, 0x5C), ent, {0xEu}) & 0xFF) == 0 &&
                    (call_i(e, vfn(e, ent, 0x5C), ent, {0xCu}) & 0xFF) == 0) continue;
                refresh(ent);
                const float ex = e.rf(ent + 0xFC) - mx;
                const float ey = e.rf(ent + 0x100) - my;
                const float ez = e.rf(ent + 0x104) - mz;
                const float d2 = (float)(((R)ex * ex + (R)ey * ey) + (R)ez * ez);
                const float lim = (kFlakMaxR2 > r2) ? r2 : kFlakMaxR2;     // COMISS JBE: NaN -> 300^2
                if (!(lim > d2)) continue;
                if (!(best > d2)) continue;
                // khoa muc tieu gan nhat
                e.w8(self + 0x44, 1);
                e.w32(self + 0x50, ent);
                best = d2;
                const float spd = e.rf(e.r32(self - 0xD0) + 0x50);
                const u32 pos = call_i(e, X_EntityPosPtr, base, {});
                const u32 pt = e.local(12);                        // [S+54h]
                const u32 tt = e.local(4);                         // [S+A0h]
                call_fc(e, X_InterceptSolution, pos, ent, {bitsf(spd), kZeroVec, pt, tt}, RET_VOID);
                const float qx = e.rf(pt + 0) - e.rf(self - 0x68);
                const float qy = e.rf(pt + 4) - e.rf(self - 0x64);
                const float qz = e.rf(pt + 8) - e.rf(self - 0x60);
                const float proj = (float)(((R)ny * qy + (R)qx * nx) + (R)nz * qz);
                const float fuse = e.rf(self + 0x4C) + proj;
                e.wf(self + 0x48, fuse);
                if (0.0f > fuse) e.wf(self + 0x48, 0.0f);
            }
        }

        bool tail = true;
        if (e.r8(self + 0x44) != 0) {
            const float fuse = e.rf(self + 0x48);
            if (len < fuse || len != len || fuse != fuse) {        // FCOMI JB (CF=1 ca khi NaN)
                e.wf(self + 0x48, fuse - len);                     // chua toi diem no
            } else {                                               // no tren doan bay: pos = prev + n * fuse
                const float px = e.rf(self - 0x68) + fuse * nx;
                const float py = e.rf(self - 0x64) + ny * fuse;
                e.w8(base + 0xC8, 1);
                const float pz = e.rf(self - 0x60) + fuse * nz;
                e.w8(base + 0x10C, 0);
                e.wf(base + 0xFC, px);
                e.wf(base + 0x100, py);
                e.wf(base + 0x104, pz);
                call_v(e, X_FlakDetonate, base, {1u});
                e.local_release(mark);
                return;
            }
        }
        if (tail && kFlakMaxR2 > best) {
            const float prevbest = e.rf(self + 0x40);
            if (!(prevbest < best || prevbest != prevbest || best != best)) {
                e.wf(self + 0x40, best);                           // dang lai gan
            } else if (best > kFlakRecedeMinD2) {                  // dang xa ra
                const double r = call_d(e, X_RandRange, 1u, {bitsf(0.0f), bitsf(kFlakRandHi)});   // 0x70C7FC FCOMPI tren ST0 nguyen
                if ((double)kFlakRandBurst > r) {
                    call_v(e, X_FlakDetonate, base, {1u});
                    e.local_release(mark);
                    return;
                }
            }
        }
    }

    // ---- duoi 0x70C808: quet duong dan (va cham) + mat nuoc
    const u32 g = e.r32(::game::exe::var::theGame);
    const u8 notmode2 = (e.r32(g + 0x1FE4) == 2) ? 0 : 1;
    const u32 ebx = (base != 0) ? self - 0xD4 : 0;
    refresh(base);
    cls = e.r32(self - 0xD0);
    call_fc(e, X_BulletSweep, (cls & 0xFFFFFF00u) | notmode2, (base & 0xFFFFFF00u) | 1u,   // MOV CL/MOV DL
           {bitsf(e.rf(self - 0x68)), bitsf(e.rf(self - 0x64)), bitsf(e.rf(self - 0x60)),
            bitsf(e.rf(base + 0xFC)), bitsf(e.rf(base + 0x100)), bitsf(e.rf(base + 0x104)),
            ebx, e.r32(self - 0xC), cls, kZeroVec, self - 0x7C}, RET_VOID);
    const u32 water = e.r32(self - 0xAC);
    if (water == 0) { e.local_release(mark); return; }
    const u32 wn = e.r32(water + 0x110);
    if ((e.r8(wn + 0x5C) & 2) == 0) call_v(e, X_ObjWorldUpdate, wn, {});
    const u8 had = e.r8(base + 0xC8);
    const float wx = e.rf(wn + 0x120), wy = e.rf(wn + 0x124), wz = e.rf(wn + 0x128);
    if (had == 0) call_v(e, X_EntityRefreshPos, base, {});
    const float rx = e.rf(base + 0xFC) - wx;
    const float ry = e.rf(base + 0x100) - wy;
    const float rz = e.rf(base + 0x104) - wz;
    const float k = kWaterEps;
    if (!(fabs_bits(rx) > k) && !(fabs_bits(rz) > k)) { e.local_release(mark); return; }
    refresh(base);
    call_v(e, X_WaterTouch, e.r32(self - 0xAC), {base + 0xFC});
    const float d2 = (ry * ry + rx * rx) + rz * rz;
    if (!(d2 > kLeadEps)) { e.local_release(mark); return; }
    const u32 fr = e.local(0x40);                                  // [S+60h]
    for (u32 o = 0; o < 0x40; o += 4) e.wf(fr + o, 0.0f);
    e.wf(fr + 0x20, rx); e.wf(fr + 0x24, ry); e.wf(fr + 0x28, rz);
    e.wf(fr + 0x00, 1.0f); e.wf(fr + 0x14, 1.0f); e.wf(fr + 0x3C, 1.0f);   // [0xD7A24C]
    call_v(e, X_BuildSplashFrame, fr, {});
    refresh(base);
    e.wf(fr + 0x30, e.rf(base + 0xFC));
    e.wf(fr + 0x34, e.rf(base + 0x100));
    e.wf(fr + 0x38, e.rf(base + 0x104));
    call_v(e, X_WaterSplash, e.r32(self - 0xAC), {fr});
    e.local_release(mark);
}
template <class E>
inline void flak_tick_70c370(E& e, u32 self, float dt) {
    if (pc_mode() == PC53) flak_tick_70c370_t<double>(e, self, dt);
    else flak_tick_70c370_t<float>(e, self, dt);
}

// ------------------------------------------------------------------ 0x70C210 BSP_FlakProjectile_Detonate
// this = base entity, RET 4 (doi so khong dung). Sat thuong vung (random cls+B4h..B8h), effect no (cls+2Ch),
// cham nuoc, roi Kill(1).
constexpr u32 X_RadialDamage = ::game::exe::fn::shot::burstDamage;        // fastcall(ecx=pos*, edx=cls+70h) (dmg*, 1, owner, self) RET 10h
constexpr u32 X_PointEffect = ::game::exe::fn::effect::startAtPlace;         // fastcall(ecx=out*, edx=mgr) (clsptr, pos*, 0, 0) RET 10h
constexpr u32 X_EntityKill = ::game::exe::fn::entity::remove;          // thiscall(ent, 1) RET 4
constexpr u32 kIatInterlockedInc = ::game::exe::var::imports::interlockedIncrement;    // [IAT] InterlockedIncrement (stdcall)
constexpr u32 kIatInterlockedDec = ::game::exe::var::imports::interlockedDecrement;    // [IAT] InterlockedDecrement

template <class E>
inline void flak_detonate_70c210(E& e, u32 self) {
    auto refresh = [&]() { if (e.r8(self + 0xC8) == 0) call_v(e, X_EntityRefreshPos, self, {}); };
    refresh();
    u32 cls = e.r32(self + 0x174);
    const u32 mark = e.local_mark();
    const u32 slot = e.local(4);                                   // [S+0Ch]: dmg roi handle effect
    const float dmg = call_f(e, X_RandRange, 1u, {e.r32(cls + 0xB4), e.r32(cls + 0xB8)});
    const u8 had = e.r8(self + 0xC8);
    e.wf(slot, dmg);
    const u32 owner = e.r32(self + 0x238);
    if (had == 0) call_v(e, X_EntityRefreshPos, self, {});
    const u32 pos = self + 0xFC;
    call_fc(e, X_RadialDamage, pos, e.r32(self + 0x174) + 0x70, {slot, 1u, owner, self}, RET_VOID);
    cls = e.r32(self + 0x174);
    if (e.r32(cls + 0x2C) != 0) {
        refresh();
        const u32 mgr = e.r32(e.r32(kGameGlobal) + 0x19EC);
        const u32 sp = e.local(4);                                 // smart ptr truyen theo gia tri
        e.w32(sp, 0);
        const u32 ec = e.r32(e.r32(self + 0x174) + 0x2C);
        if (ec != 0) {
            e.w32(sp, ec);
            e.call(e.r32(kIatInterlockedInc), 0, std::initializer_list<u32>{ec + 4}.begin(), 1, RET_EAX);
        }
        call_fc(e, X_PointEffect, slot, mgr, {e.r32(sp), pos, 0u, 0u}, RET_VOID);
        u32 h = e.r32(slot);
        if (h != 0) {
            e.w8(h + 9, 1);
            h = e.r32(slot);
        }
        if (h != 0) {
            const u32 one = h + 4;
            if (e.call(e.r32(kIatInterlockedDec), 0, &one, 1, RET_EAX).eax == 0)
                call_v(e, vfn(e, h, 0), h, {});
        }
    }
    if (e.r32(self + 0x198) != 0) {
        refresh();
        call_v(e, X_WaterTouch, e.r32(self + 0x198), {pos});
    }
    call_v(e, X_EntityKill, self, {1u});
    e.local_release(mark);
}

// ------------------------------------------------------------------ 0x901C20 GunBot_InterceptSolution
// __fastcall(ecx = p (vi tri sung), edx = tgt entity), stack (speed, own_vel*, out*, out_d*), RET 10h.
// speed < 2: out = vi tri tgt. Nguoc lai: V = van toc tgt (vt34) [kind 0xF va |w|^2 > 0.001: V = (V + V*R(w))/2],
// V -= own_vel, kind 6 (mat dat) -> V.y = 0; giai |D + V t| = s t (bac 2; tiep tuyen nho -> bac 1), kep t vao
// [0,12], t += g758 + g75c * len/1000; out = P + V t. *out_d = |out - p|.
constexpr u32 X_MatRotByAngVel = ::game::exe::fn::other::BSP_Matrix_RotateByAngularVelocity;   // fastcall(ecx=M1*, edx=M2*) (vec4 by value) RET 10h
constexpr u32 X_VecMulMat = ::game::exe::fn::ship::showImpact;        // thiscall(ecx=v*) (out*, M*) RET 8
constexpr u32 X_ClampInPlace = ::game::exe::fn::other::BSP_Math_ClampInPlace;     // fastcall(ecx=x*, edx=lo*) (hi*) RET 4
constexpr u32 X_GameTiming = ::game::exe::fn::settings::get;       // tra eax = doi tuong (+758h, +75Ch)
constexpr float kIsecMinSpeed = 2.0f;          // [0xCE3958]
constexpr float kIsecAngEps = 0.001f;          // [0xD7A23C]
constexpr float kIsecTanEps = 0.01f;           // [0xD7A238]
constexpr float kIsecMaxT = 12.0f;             // [0xCEB4B8]

template <class E>
inline void intercept_solution_901c20(E& e, u32 p, u32 tgt, float speed, u32 own_vel, u32 out, u32 out_d);
// R = float: PC24. R = double: PC53 (luong worker; shadow LG 08/12 22:40: 37 dong fn=32 pc=53 lech 1 ulp).
// Chuoi giu trong thanh ghi x87 (doc asm 08/12): m2a, vr, v2 (cong don), vt2 = v2 - vr*vr, t = len/(s - vr),
// so s*s > 1.5*v2, a = v2 - s*s, disc = b*b - (4a)*float(len*len) (len*len FSTP [24h]), t1/t2 = (nb +- sq)/2a,
// T = g75c*(len/1000) + t. Moi FSTP dword con lai = (float).
template <class R, class E>
inline void intercept_solution_901c20_t(E& e, u32 p, u32 tgt, float speed, u32 own_vel, u32 out, u32 out_d) {
    const u32 mark = e.local_mark();
    auto refresh = [&]() { if (e.r8(tgt + 0xC8) == 0) call_v(e, X_EntityRefreshPos, tgt, {}); };
    const u32 vtmp = e.local(12);                                  // [S+28h]
    if (kIsecMinSpeed > speed) {
        refresh();
        e.wf(out + 0, e.rf(tgt + 0xFC));
        e.wf(out + 4, e.rf(tgt + 0x100));
        e.wf(out + 8, e.rf(tgt + 0x104));
        e.wf(vtmp + 0, e.rf(out + 0) - e.rf(p + 0));
        e.wf(vtmp + 4, e.rf(out + 4) - e.rf(p + 4));
        e.wf(vtmp + 8, e.rf(out + 8) - e.rf(p + 8));
        e.wf(out_d, call_f(e, X_Vec3Length, vtmp, {}));
        e.local_release(mark);
        return;
    }
    const u32 v = e.local(12);                                     // [S+34h]
    const u32 d = e.local(12);                                     // [S+40h]
    const u32 m1 = e.local(0x40);                                  // [S+54h]
    const u32 m2 = e.local(0x40);                                  // [S+94h]
    const u32 tp = e.local(4), lo = e.local(4), hi = e.local(4);   // [S+8], [S+14h], [S+0Ch]
    call_v(e, vfn(e, tgt, 0x34), tgt, {v});
    if ((call_i(e, vfn(e, tgt, 0x5C), tgt, {0xFu}) & 0xFF) != 0) {
        const u32 o = ((call_i(e, vfn(e, tgt, 0x5C), tgt, {0xFu}) & 0xFF) != 0) ? tgt : 0u;
        const float ax = e.rf(o + 0xAF8), ay = e.rf(o + 0xAFC), az = e.rf(o + 0xB00);
        const float m2a = (float)(((R)ay * ay + (R)ax * ax) + (R)az * az);
        if (m2a > kIsecAngEps) {
            for (u32 k = 0; k < 0x40; k += 4) { e.wf(m1 + k, 0.0f); e.wf(m2 + k, 0.0f); }
            for (u32 k = 0; k < 0x40; k += 0x14) { e.wf(m1 + k, 1.0f); e.wf(m2 + k, 1.0f); }
            call_fc(e, X_MatRotByAngVel, m1, m2, {bitsf(ax), bitsf(ay), bitsf(az), bitsf(1.0f)}, RET_VOID);
            call_v(e, X_VecMulMat, v, {vtmp, m1});
            const float sx = e.rf(vtmp + 0) + e.rf(v + 0);
            const float sy = e.rf(vtmp + 4) + e.rf(v + 4);
            const float sz = e.rf(v + 8) + e.rf(vtmp + 8);
            e.wf(v + 0, sx * 0.5f);
            e.wf(v + 4, sy * 0.5f);
            e.wf(v + 8, sz * 0.5f);
        }
    }
    const float vx = e.rf(v + 0) - e.rf(own_vel + 0);
    float vy = e.rf(v + 4) - e.rf(own_vel + 4);
    const float vz = e.rf(v + 8) - e.rf(own_vel + 8);
    e.wf(v + 0, vx);
    e.wf(v + 4, vy);
    e.wf(v + 8, vz);
    if ((call_i(e, vfn(e, tgt, 0x5C), tgt, {6u}) & 0xFF) != 0) { vy = 0.0f; e.wf(v + 4, 0.0f); }
    refresh();
    const float px = e.rf(tgt + 0xFC), py = e.rf(tgt + 0x100), pz = e.rf(tgt + 0x104);
    e.wf(d + 0, px - e.rf(p + 0));
    e.wf(d + 4, py - e.rf(p + 4));
    e.wf(d + 8, pz - e.rf(p + 8));
    const float len = call_f(e, X_Vec3Length, d, {});
    float ox = px, oy = py, oz = pz;
    if (len > 1.0f) {
        float t = 0.0f;
        const float nx = e.rf(d + 0) / len, ny = e.rf(d + 4) / len, nz = e.rf(d + 8) / len;
        const float vr = (float)(((R)nx * vx + (R)ny * vy) + (R)nz * vz);
        const float v2 = (float)(((R)vy * vy + (R)vx * vx) + (R)vz * vz);
        const float vt2 = (float)((R)v2 - (R)vr * vr);
        if (kIsecTanEps > vt2) {                                   // gan nhu bay thang toi/xa: bac 1
            t = (float)((R)len / ((R)speed - vr));
            if (0.0f > t) t = 0.0f;
        } else {
            const R s2 = (R)speed * speed;
            if (s2 > (R)v2 * (R)1.5) {
                const float a = (float)((R)v2 - s2);
                const float b = (float)(((R)len + len) * vr);
                const float l2 = (float)((R)len * len);
                const float disc = (float)((R)b * b - ((R)a * (R)4.0) * l2);
                float t1 = 0.0f, t2 = 0.0f;
                if (!(disc < 0.0f || disc != disc)) {
                    const float sq = (float)std::sqrt((double)disc);
                    const float nb = -b;
                    const float a2 = a + a;
                    t1 = (float)(((R)nb + sq) / a2);
                    t2 = (float)(((R)nb - sq) / a2);
                }
                t = t1;
                if (0.0f > t1) t = t2;
                else if (!(t2 < 0.0f || t2 != t2) && t1 > t2) t = t2;
                if (0.0f > t) t = 0.0f;
            }
        }
        e.wf(tp, t);
        e.wf(hi, kIsecMaxT);
        e.wf(lo, 0.0f);
        call_fc(e, X_ClampInPlace, tp, lo, {hi}, RET_VOID);
        const float g758 = e.rf(call_i(e, X_GameTiming, 0, {}) + 0x758);
        t = g758 + e.rf(tp);
        const float g75c = e.rf(call_i(e, X_GameTiming, 0, {}) + 0x75C);
        const float T = (float)((R)g75c * ((R)len / (R)1000.0) + t);
        const float fx = vx * T, fy = T * vy, fz = T * vz;
        ox = fx + px;
        oy = fy + py;
        oz = fz + pz;
    }
    e.wf(out + 0, ox);
    e.wf(out + 4, oy);
    e.wf(out + 8, oz);
    e.wf(vtmp + 0, e.rf(out + 0) - e.rf(p + 0));
    e.wf(vtmp + 4, e.rf(out + 4) - e.rf(p + 4));
    e.wf(vtmp + 8, e.rf(out + 8) - e.rf(p + 8));
    e.wf(out_d, call_f(e, X_Vec3Length, vtmp, {}));
    e.local_release(mark);
}

template <class E>
inline void intercept_solution_901c20(E& e, u32 p, u32 tgt, float speed, u32 own_vel, u32 out, u32 out_d) {
    if (pc_mode() == PC53) intercept_solution_901c20_t<double>(e, p, tgt, speed, own_vel, out, out_d);
    else intercept_solution_901c20_t<float>(e, p, tgt, speed, own_vel, out, out_d);
}

// 0x438AA0 BSP_Math_AddWrappedAngle (stdcall RET 8): wrap(a + b), lap +-2pi (luu float moi vong). Ban sao 438B10.
inline float add_wrapped_438aa0(float a, float b) {
    float v = a + b;
    if (kNegPi >= v) {
        do { v = v + kTwoPi; } while (kNegPi >= v);
    } else {
        while (v > kPi) v = v - kTwoPi;
    }
    return v;
}

// ------------------------------------------------------------------ 0x902920 GunBot_LeadAimTick
// thiscall(bot, dt) RET 4; ket thuc bang tail-jmp gun->vt1E8(dword) voi byte thap = co ban, 3 byte cao = bit cua
// lim (25/dist) da ghi de len o doi so dt. Luong: kiem muc tieu -> 8FBCE0 -> InterceptSolution -> goc ngam ->
// het cooldown thi tinh lai nhieu ngam (random) -> cong lech ngam, kep theo 25/dist -> gun->AimTo -> quyet ban.
constexpr u32 X_HandleGet = ::game::exe::fn::crew::orderedTarget;        // thiscall(handle) -> obj*
constexpr u32 X_TeamHostile = ::game::exe::fn::entity::areHostile;      // fastcall(ecx, edx) -> eax
constexpr u32 X_LeadPreTick = ::game::exe::fn::crew::rest;      // thiscall(bot, dt, gun) RET 8
constexpr u32 X_KindAllowed = ::game::exe::fn::entity::isComputerPlayer;      // thiscall(obj, kind) RET 4 -> AL
constexpr u32 X_RotOf = ::game::exe::fn::entity::inverseOf;            // thiscall(x) -> rot*
constexpr u32 X_AimAngles = ::game::exe::fn::weapons::BSP_GunBot_WorldDirectionToGunAngles;        // fastcall(ecx=aim*, edx=pos*) (rot*, out2f*) RET 8
constexpr u32 X_Ent42D7E0 = ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix;        // thiscall(tgt) -> eax
constexpr u32 X_ApplyOffset = ::game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch;      // fastcall(ecx=aim*, edx=v*) (x) RET 4
constexpr u32 X_GunAimTo = ::game::exe::fn::turningGun::orderAngles;         // thiscall(gun, yaw, pitch) RET 8 -> AL
constexpr u32 X_RandRange2 = ::game::exe::fn::random::bell;       // fastcall(ecx=1) (lo, hi) RET 8 -> st0
constexpr u32 X_HandleRoleAi = ::game::exe::fn::entity::computerHolds;     // thiscall(obj, 0) RET 4 -> AL
constexpr u32 kAimTablePtr = ::game::exe::var::skills::bullet;       // [ ] -> bang 16 byte/muc (+0Ch he so loi goc, +14h do random)
constexpr u32 kZeroVec3 = ::game::exe::var::nowhere;          // vec3 0 tinh
constexpr float kFireArc = 0.0872664675116539f;   // [0xCF0098] 5 do

template <class E>
inline u32 lead_aim_tick_902920(E& e, u32 self, float dt) {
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
    const u32 dist = e.local(4);                                   // [T+14h]
    const u32 ang = e.local(8);                                    // [T+18h] yaw, pitch
    const u32 aim = e.local(12);                                   // [T+38h]
    const u32 own = e.local(12);                                   // [T+44h]
    const u32 gp = e.local(12);                                    // [T+2Ch] vi tri sung
    const u32 lo = e.local(4);                                     // [T+10h]
    const u32 lim = e.local(4);                                    // [T+54h] (o doi so dt)
    e.wf(lim, dt);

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

    auto node_pos = [&](u32 out) {
        const u32 node = e.r32(e.r32(self + 0x5C) + 0x3CC);
        if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_ObjWorldUpdate, node, {});
        e.wf(out + 0, e.rf(node + 0x120));
        e.wf(out + 4, e.rf(node + 0x124));
        e.wf(out + 8, e.rf(node + 0x128));
    };
    node_pos(gp);
    {
        const u32 rot = call_i(e, X_RotOf, e.r32(e.r32(self + 0x5C) + 0x3F0), {});
        call_fc(e, X_AimAngles, aim, gp, {rot, ang}, RET_VOID);
    }

    // ---- cooldown nhieu ngam
    const float c = e.rf(self + 0x60) - dt;
    e.wf(self + 0x60, c);
    if (0.0f > c) {
        float err = 0.0f;                                          // [T+10h]
        const float r = interp_clamped_419010(0.0f, 1.0f, 6.0f, 0.2f, (float)(i32)e.r32(self + 0x34));
        // 0x902B61: FMUL qword [interp] ngay tren ST0 cua RandRange roi FSTP (PC53: ST0 53 bit) -> dung ST0 nguyen.
        e.wf(self + 0x60, (float)(call_d(e, X_RandRange, 1u, {bitsf(3.0f), bitsf(8.0f)}) * (double)r));
        u32 ent = e.r32(kAimTablePtr) + (e.r32(self + 0x34) << 4);
        if (e.rf(ent + 0xC) > 0.0f) {
            const u32 tgt = call_i(e, vfn(e, self, 0x44), self, {});
            const u32 sz = e.local(12), zr = e.local(12), ang2 = e.local(8), gp2 = e.local(12);
            e.wf(sz + 0, 0.8f); e.wf(sz + 4, 0.5f); e.wf(sz + 8, 0.8f);   // [T+20h]
            e.wf(zr + 0, 0.0f); e.wf(zr + 4, 0.0f); e.wf(zr + 8, 0.0f);   // [T+2Ch]
            call_v(e, vfn(e, tgt, 0x100), tgt,
                   {own, sz, zr, bitsf(-1.0f), bitsf(1.0f), bitsf(1.0f), bitsf(1.0f)});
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
        // 0x902CF5..D07: rr*pi(qword)/180(qword) + err trong thanh ghi, FSTP cuoi.
        const double rr = call_d(e, X_RandRange, 1u, {bitsf(0.0f), bitsf(e.rf(ent + 0x14))});
        if (pc_mode() == PC53) {
            err = (float)((rr * (double)kPi) / 180.0 + (double)err);
        } else {
            err = ((float)rr * kPi) / 180.0f + err;
        }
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

    // ---- cong lech ngam, kep |lech| <= 25/dist
    const u32 off = self + 0x64;
    const float sx = e.rf(self + 0x6C) * dt;
    const float sy = dt * e.rf(self + 0x70);
    e.wf(off + 0, e.rf(off + 0) + sx);
    e.wf(off + 4, sy + e.rf(off + 4));
    e.wf(lim, 25.0f / e.rf(dist));
    for (u32 k = 0; k < 8; k += 4) {
        const float x = e.rf(off + k);
        const float ax = (x > 0.0f) ? x : (-0.0f - x);
        if (ax > e.rf(lim)) {
            e.wf(lo, -0.0f - e.rf(lim));
            call_fc(e, X_ClampInPlace, off + k, lo, {lim}, RET_VOID);
            e.wf(self + 0x60, 1.0f);
            const float vx = e.rf(off + 0) * -0.5f;
            const float vy = -0.5f * e.rf(off + 4);
            e.wf(self + 0x6C, vx);
            e.wf(self + 0x70, vy);
        }
    }
    const float a0 = add_wrapped_438aa0(e.rf(ang + 0), e.rf(off + 0));
    e.wf(ang + 0, a0);
    float a1 = add_wrapped_438aa0(e.rf(ang + 4), e.rf(off + 4));
    if (0.0f > a1) a1 = a1 * 0.5f;
    e.wf(ang + 4, a1);

    // ---- quyet ban
    u32 fire = 0;
    gun = e.r32(self + 0x5C);
    const u32 holder = e.r32(gun + 0x3F8);
    if (holder != 0 && e.r32(holder + 0x34) != 0 &&
        (call_i(e, X_GunAimTo, gun, {bitsf(a0), bitsf(a1)}) & 0xFF) != 0) {
        const u32 g2 = e.r32(self + 0x5C);
        const float rk = e.rf(e.r32(e.r32(g2 + 0x3F8) + 0x34) + 0x60) * 0.9f;
        if (rk > e.rf(dist)) {
            const float d0 = fabs_bits(sub_wrapped_438b10(e.rf(g2 + 0x480), a0));
            const float d1 = fabs_bits(sub_wrapped_438b10(e.rf(e.r32(self + 0x5C) + 0x484), a1));
            // 0x903040: FADD trong thanh ghi roi FCOMPI voi qword kFireArc (PC53: tong khong lam tron float).
            if (pc_mode() == PC53 ? ((double)kFireArc > (double)d1 + (double)d0) : (kFireArc > d1 + d0)) {
                fire = 1;
                const u32 x = e.r32(e.r32(self + 0x5C) + 0x3F0);
                if (x != 0 && (e.r8(x + 0x634) & 1) != 0) fire = 0;
            }
        }
    }
    {
        const u32 t = call_i(e, vfn(e, self, 0x44), self, {});
        if (t != 0) call_i(e, vfn(e, t, 0x5C), t, {2u});
    }
    const u32 g3 = e.r32(self + 0x5C);
    const u32 arg = (e.r32(lim) & 0xFFFFFF00u) | fire;
    e.local_release(mark);
    return call_i(e, vfn(e, g3, 0x1E8), g3, {arg});
}

inline int guns_call_aa(int fn, HarnessEnv& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    switch (fn) {
    case 30:   // self = ecx(p1); a = {edx(p2), speed, vel, out1, out2}
        *eax = solve_intercept_time_8fb8d0(e, self, A(0), fbits(A(1)), A(2), A(3), A(4));
        return 0;
    case 31:   // a = {edx(p2), speed, vel, out}
        *eax = solve_intercept_point_8fbb00(e, self, A(0), fbits(A(1)), A(2), A(3)) ? 1u : 0u;
        return 0;
    case 32:   // self = ecx(p); a = {edx(tgt), speed, own_vel, out, out_d}
        intercept_solution_901c20(e, self, A(0), fbits(A(1)), A(2), A(3), A(4));
        return 0;
    case 33:
        *eax = lead_aim_tick_902920(e, self, fbits(A(0)));
        return 0;
    case 34:   // a = {a, b}
        *st0 = add_wrapped_438aa0(fbits(A(0)), fbits(A(1)));
        return 0;
    case 40:
        flak_tick_70c370(e, self, fbits(A(0)));
        return 0;
    case 41:
        flak_detonate_70c210(e, self);
        return 0;
    default:
        return 1;
    }
}

}  // namespace guns
