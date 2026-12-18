// guns_fire.h - BSP_Gun_Fire 0x730160 (fn 20). Viet tu asm\00730160_Gun_Fire.asm (585 lenh).
// thiscall(this = gun, u8 forced, float forced_a, float forced_b), RET 0Ch.
// Luong: chan ban (input/che do/mang) -> lay ma tran nong (+3CCh node +F0h) -> chon nong ke tiep (+44Ch)
// -> do toe (spread, class+4) nhan he so ky nang/AI -> lech goc ngau nhien (A = rand*k, B = tan(spread)*rand)
// D = huong nong (hang 2 ma tran) + B*cos(A)*truc Y + B*sin(A)*truc X -> vi tri nong -> SpawnShotAndEffects
// -> tru dan bang dan (+3B4h) -> giat nong (chi khi co ban ghi, FIX HOUSTON 10/12) -> rearm nong
// FIX HARPOON 10/12: 0x85C3F0 nhan vec vao qua EDX (call_fc); Game32Env::call giu XMM (guns_env.h).
// -> nong ke = (idx+1) % so nong.
#pragma once
#include "guns_aa.h"   // X_ObjWorldUpdate, X_RandRange

namespace guns {

constexpr u32 X_InputManager = ::game::exe::fn::input::get;        // static -> mgr*
constexpr u32 X_MatrixMultiply = ::game::exe::fn::ship::multiplied;      // thiscall(a, out*, b*) RET 8 -> out*
constexpr u32 X_MatrixCopy = ::game::exe::fn::other::BSP_Matrix_Copy4x4X87;          // thiscall(dst, src*) RET 4
constexpr u32 X_MuzzleCountRaw = ::game::exe::fn::weapons::BSP_GunClass_MuzzleCountRaw;      // thiscall(guncls) -> int
constexpr u32 X_NextReadyBarrel = ::game::exe::fn::weapons::BSP_Gun_NextReadyBarrel;     // thiscall(gun, idx) RET 4 -> int
constexpr u32 X_GameSettings = ::game::exe::fn::settings::get;        // static -> settings*
constexpr u32 X_RoleIsAiHeld = ::game::exe::fn::entity::computerHolds;        // thiscall(unit, role) RET 4 -> AL
constexpr u32 X_RotateAboutAxis = ::game::exe::fn::turningGun::turnVector;     // LTCG: ecx = out*, EDX = vec vao*, [esp] axis*, [esp+4] angle; RET 8
                                                  // (0x85C3F3 fld [edx+4] dau tien; Gun_Fire 0x73050E: ecx = edx = &D)
constexpr u32 X_TanF = ::game::exe::fn::other::BSP_Math_TangentX87Float;                // (x) RET 4 -> st0
constexpr u32 X_PowerupMul = ::game::exe::fn::sea::scatterModifier;          // thiscall([F88C30], kind, unit) RET 8 -> st0
constexpr u32 X_VecAt = ::game::exe::fn::weapons::fn_4181A0;               // thiscall(vector, i) RET 4 -> elem*
constexpr u32 X_TransformPoint = ::game::exe::fn::ship::showImpact;      // thiscall(pt*, out*, mat*) RET 8
constexpr u32 X_SpawnShot = ::game::exe::fn::gun::spawnShot;           // thiscall(gun, pos*, local*, dir*, last) RET 10h
constexpr u32 X_BarrelAt = ::game::exe::fn::weapons::function_728180;            // thiscall(gun+3D0h, i) RET 4 -> elem*
constexpr u32 X_RearmBarrel = ::game::exe::fn::gun::rearmBarrel;         // thiscall(gun, i, 1) RET 8
constexpr u32 kModifiersGlobal = ::game::exe::var::modifiers;
constexpr float kFireRandA = 6.2831854820251465f; // [0xCE3D9C] = 2pi

// FIX HOUSTON 10/12: Gun_Fire gap sung co DistMax != 0 nhung khong co ban ghi giat nong cho nong idx.
// Mac dinh chi dem; guns_game32.cpp gan callback de log (gun, class, DistMax, idx, so ban ghi). Chi doc gia tri
// da truyen vao, khong goi exe, khong cap phat.
typedef void (*gun_fire_norecoil_fn)(u32 self, u32 cls, u32 distmax_bits, u32 idx, u32 nrec, u32 rec_begin);
inline gun_fire_norecoil_fn& gun_fire_norecoil_cb() { static gun_fire_norecoil_fn f = nullptr; return f; }
inline void gun_fire_norecoil_note(u32 self, u32 cls, u32 dm, u32 idx, u32 nrec, u32 rb) {
    if (gun_fire_norecoil_fn f = gun_fire_norecoil_cb()) f(self, cls, dm, idx, nrec, rb);
}

// clean weapon code (modules\weapon64, world_projectiles; set by dll\features\weapon64.cpp): sees the two small calculations of this function and may replace the result.
// scattered: M = muzzle matrix, a = angle around the barrel, b = distance from its axis, result = direction (3 floats); else a = spread, tubes, index, result = angle
typedef void (*gun_shot_fn)(bool scattered, u32 M, float a, float b, i32 tubes, i32 index, u32 result);
inline gun_shot_fn& gun_shot_cb() { static gun_shot_fn f = nullptr; return f; }

template <class E>
inline void gun_fire_730160(E& e, u32 self, u8 forced, u32 forced_a, u32 forced_b) {
    // ---- chan
    {
        const u32 im = call_i(e, X_InputManager, self, {});
        const u32 st = e.r32(im + 4) + 0x540;
        if (e.r8(st + 0x28) != 0 && e.rf(st + 0x24) > 0.0f) return;
    }
    if (e.r8(self + 0x5D) != 0) return;
    const u32 g = e.r32(kGameGlobal);
    const u8 mode2 = (e.r32(g + 0x1FE4) == 2) ? 1 : 0;
    if ((i32)e.r32(self + 0x358) > 0 && mode2 == 0) return;

    const u32 mark = e.local_mark();
    // ---- ma tran nong (copy 16 dword tu node+F0h), nhan them ma tran tu +3Ch neu co
    const u32 node = e.r32(self + 0x3CC);
    if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_ObjWorldUpdate, node, {});
    const u32 M = e.local(0x40);
    for (u32 o = 0; o < 0x40; o += 4) e.w32(M + o, e.r32(node + 0xF0 + o));
    const u32 att = e.r32(self + 0x3C);
    if (att != 0 && (call_i(e, vfn(e, att, 0x8C), att, {}) & 0xFF) != 0) {
        const u32 t1 = e.local(0x40), t2 = e.local(0x40);
        const u32 a = call_i(e, vfn(e, att, 0x94), att, {t1});
        const u32 r = call_i(e, X_MatrixMultiply, a, {t2, M});
        call_v(e, X_MatrixCopy, M, {r});
    }
    const u32 D = e.local(12);                         // [S+2Ch] huong ban = hang 2 ma tran
    e.w32(D + 0, e.r32(M + 0x20));
    e.w32(D + 4, e.r32(M + 0x24));
    e.w32(D + 8, e.r32(M + 0x28));

    // ---- chon nong
    const u8 ai = (u8)call_i(e, vfn(e, self, 0x5C), self, {0x24u});
    if (ai != 0 && mode2 != 0) {
        const i32 want = (i32)e.r32(self + 0x4D0);
        e.w32(self + 0x44C, (u32)(want < 0 ? 0 : want));
        const u32 cls = e.r32(self + 0x3F4);
        if ((i32)call_i(e, X_MuzzleCountRaw, cls, {}) > 0) {
            const i32 n = (i32)call_i(e, X_MuzzleCountRaw, cls, {});
            const i32 c = (i32)e.r32(self + 0x44C);
            e.w32(self + 0x44C, (u32)(c < n - 1 ? c : n - 1));
        } else {
            e.w32(self + 0x44C, 0);
        }
    } else {
        const u32 r = call_i(e, X_NextReadyBarrel, self, {e.r32(self + 0x44C)});
        e.w32(self + 0x44C, r);
        if (ai != 0) e.w32(self + 0x4D0, r);
    }

    // ---- do toe
    float spread = e.rf(e.r32(self + 0x3F8) + 4);            // [S+0Ch]
    {
        const u32 cls = e.r32(self + 0x3F4);
        const u32 k = e.r32(cls + 0x80);
        if (k == 1 || k == 5 || k == 6) {
            const u32 gs = call_i(e, X_GameSettings, cls, {});
            if (e.r8(gs + 0x760) != 0) spread = 0.0f;
        }
    }
    {
        const u32 wk = e.r32(e.r32(self + 0x3F8) + 0x34);
        const u32 unit = e.r32(self + 0x3F0);
        u32 mod = 0;       // doi tuong he so (vtbl[24h] -> st0)
        if (wk != 0 && unit != 0) {
            auto role = [&](u32 r) { return (call_i(e, X_RoleIsAiHeld, e.r32(self + 0x3F0), {r}) & 0xFF) != 0; };
            if ((call_i(e, vfn(e, unit, 0x5C), unit, {0xFu}) & 0xFF) != 0 &&
                e.r32(e.r32(self + 0x3F4) + 0x80) == 0) {
                if (role(1)) mod = e.r32(e.r32(self + 0x3F0) + 0xDF4);
            } else {
                const u32 kind = e.r32(e.r32(e.r32(self + 0x3F8) + 0x34) + 8);
                if (kind == 0xA) {
                    if (e.r32(self + 0x39C) != 0 && role(5)) mod = e.r32(self + 0x39C);
                } else if (kind == 0xB) {
                    if (role(7)) {
                        mod = e.r32(self + 0x3A4);
                        if (mod == 0) mod = e.r32(self + 0x3A0);
                    }
                } else if (kind == 0x10) {
                    if (role(3)) mod = e.r32(self + 0x394);
                } else if (kind >= 4 && kind <= 7) {
                    if (role(4)) mod = e.r32(self + 0x398);
                } else {
                    if (e.r32(self + 0x390) != 0 && role(2) && role(3)) mod = e.r32(self + 0x390);
                }
            }
            // 0x730498 FMUL dword [spread] ngay tren ST0 cua vt24 (PC53: ST0 53 bit) roi FSTP -> dung ST0 nguyen.
            if (mod != 0) spread = (float)(call_d(e, vfn(e, mod, 0x24), mod, {}) * (double)spread);
        }
    }

    // ---- lech goc
    if (e.r32(e.r32(e.r32(self + 0x3F8) + 0x34) + 8) == 0xA) {
        // phao nhieu nong dan deu: spread/(n-1)*idx - spread/2, quay D quanh truc Y
        const u32 cls = e.r32(self + 0x3F4);
        if ((i32)call_i(e, X_MuzzleCountRaw, cls, {}) < 2) {
            spread = 0.0f;
        } else {
            const i32 n1 = (i32)call_i(e, X_MuzzleCountRaw, cls, {}) - 1;
            const i32 idx = (i32)e.r32(self + 0x44C);
            const float whole = spread; (void)whole;
            if (pc_mode() == PC53) {   // FDIVR/FIMUL/FADDP deu trong thanh ghi, chi FSTP cuoi (0x7304FE)
                spread = (float)(((double)spread / (double)n1) * (double)idx + (double)(-spread * 0.5f));
            } else {
                const float q = (float)((double)spread / (double)n1);             // FILD + FDIVR qword, PC24
                const float qi = (float)((double)q * (double)idx);                // FIMUL
                spread = qi + (-spread * 0.5f);
            }
#if defined(_M_IX86)
            if (gun_shot_fn f = gun_shot_cb()) f(false, 0, whole, 0.0f, n1 + 1, idx, (u32)(uintptr_t)&spread);
#endif
        }
        // FIX HARPOON 10/12: exe 0x73050E-0x730515 "lea edx,[esp+30h]; mov ecx,edx; call 0x85C3F0" -> EDX = ECX = &D.
        // Ban cu call_v (EDX = 0) -> AV doc [00000004] tai 0x85C3F3 (dump 23200, 03:51, ngay khi phong Harpoon/Tomahawk:
        // nhanh kind 0xA = be phong nhieu nong).
        call_fc(e, X_RotateAboutAxis, D, D, {M + 0x10, bitsf(spread)}, RET_VOID);
    } else if (spread > 0.0f) {
        if (forced != 0) {
            e.w32(self + 0x400, forced_a);
            e.w32(self + 0x404, forced_b);
        } else {
            e.wf(self + 0x400, call_f(e, X_RandRange, 1u, {bitsf(0.0f), bitsf(kFireRandA)}));
            // r2: FSTP QWORD [esp+14h] (giu double); tan * r2 trong thanh ghi roi FSTP dword (0x73058B..597).
            const double r2 = call_d(e, X_RandRange, 1u, {bitsf(0.0f), bitsf(1.0f)});
            const float t = (float)(call_d(e, X_TanF, 1u, {bitsf(spread)}) * r2);
            e.wf(self + 0x404, t);
            const u32 unit = e.r32(self + 0x3F0);
            if (unit != 0) {
                const u32 wk = e.r32(e.r32(self + 0x3F8) + 0x34);
                if (wk != 0) {
                    const u32 kind = e.r32(wk + 8);
                    if (kind >= 4 && kind <= 7) e.wf(self + 0x404, t * e.rf(unit + 0x63C));
                }
            }
        }
        const float m = call_f(e, X_PowerupMul, e.r32(kModifiersGlobal), {7u, e.r32(self + 0x3F0)});
        const float A = e.rf(self + 0x400) * m;
        e.wf(self + 0x400, A);
        const float B = m * e.rf(self + 0x404);
        e.wf(self + 0x404, B);
        const float cA = (float)std::cos((double)A);           // FCOS (khong theo PC) + FSTP dword
        const float y0 = e.rf(M + 0x10) * cA, y1 = e.rf(M + 0x14) * cA, y2 = cA * e.rf(M + 0x18);
        const float by0 = y0 * B, by1 = y1 * B, by2 = B * y2;
        e.wf(D + 0, by0 + e.rf(D + 0));
        e.wf(D + 4, by1 + e.rf(D + 4));
        e.wf(D + 8, by2 + e.rf(D + 8));
        const float sA = (float)std::sin((double)A);           // FSIN
        const float x0 = e.rf(M + 0x0) * sA, x1 = e.rf(M + 0x4) * sA, x2 = sA * e.rf(M + 0x8);
        const float bx0 = x0 * B, bx1 = x1 * B, bx2 = B * x2;
        e.wf(D + 0, bx0 + e.rf(D + 0));
        e.wf(D + 4, bx1 + e.rf(D + 4));
        e.wf(D + 8, bx2 + e.rf(D + 8));
#if defined(_M_IX86)
        if (gun_shot_fn f = gun_shot_cb()) f(true, M, A, B, 0, 0, D);
#endif
    }

    // ---- vi tri nong + tao dan
    const u32 cls = e.r32(self + 0x3F4);
    const u32 mb = e.r32(cls + 0x9C);
    const u32 posw = e.local(12);       // [S+14h] / [S+3Ch]
    const u32 posl = e.local(12);       // [S+20h]
    if (mb != 0 && vec_count(mb, e.r32(cls + 0x98 + 8), 12) > 0) {
        const u32 idx = e.r32(self + 0x44C);
        const u32 mp = call_i(e, X_VecAt, cls + 0x98, {idx});
        e.w32(posl + 0, e.r32(mp + 0));
        e.w32(posl + 4, e.r32(mp + 4));
        e.w32(posl + 8, e.r32(mp + 8));
        const u32 out = e.local(12);
        call_v(e, X_TransformPoint, posl, {out, M});
        for (u32 o = 0; o < 12; o += 4) e.w32(posw + o, e.r32(out + o));
        u32 last = 0;
        u32 mag = e.r32(self + 0x3B4);
        if (e.r32(mag + 0xC) != 0) {
            const u32 slot = e.r32(mag + 0xC) + e.r32(self + 0x44C) * 4;
            e.w32(slot, e.r32(slot) - 1);
            mag = e.r32(self + 0x3B4);
            if ((i32)e.r32(e.r32(mag + 0xC) + e.r32(self + 0x44C) * 4) <= 0) last = 1;
        }
        call_v(e, X_SpawnShot, self, {posw, posl, D, last});
        if (last) {
            mag = e.r32(self + 0x3B4);
            e.w32(e.r32(mag + 0xC) + e.r32(self + 0x44C) * 4, e.r32(mag + 8));   // nap lai bang
        }
    } else {
        u32 last = 0;
        u32 mag = e.r32(self + 0x3B4);
        if (e.r32(mag + 0xC) != 0) {
            const u32 slot = e.r32(mag + 0xC);
            e.w32(slot, e.r32(slot) - 1);
            mag = e.r32(self + 0x3B4);
            if ((i32)e.r32(e.r32(mag + 0xC)) <= 0) last = 1;
        }
        e.wf(posl + 0, 0.0f); e.wf(posl + 4, 0.0f); e.wf(posl + 8, 0.0f);
        const u32 obj = e.r32(self + 0x3BC);
        if ((e.r8(obj + 0x5C) & 2) == 0) call_v(e, X_ObjWorldUpdate, obj, {});
        e.w32(posw + 0, e.r32(obj + 0x120));
        e.w32(posw + 4, e.r32(obj + 0x124));
        e.w32(posw + 8, e.r32(obj + 0x128));
        call_v(e, X_SpawnShot, self, {posw, posl, D, last});
        if (last) {
            mag = e.r32(self + 0x3B4);
            e.w32(e.r32(mag + 0xC), e.r32(mag + 8));
        }
    }

    // ---- nong: giat nong (BarrelRecoil), nap lai, nong ke tiep
    {
        const float rl = e.rf(e.r32(self + 0x3F4) + 0xB0);    // class BarrelRecoil.DistMax (0x732DCB)
        if (!(rl == 0.0f)) {                                    // UCOMISS/LAHF: chi bang 0 moi bo qua
            // FIX HARPOON 10/12 - NGUYEN NHAN GOC cua 3 lan van HOUSTON: phep so DistMax o day dung dung field
            // (class+B0h, nhu 0x730983), nhung ban DLL cu so voi XMM3 = 0.0f dat TRUOC SpawnShot; SpawnShot (exe) pha
            // XMM3 vi Game32Env::call khong giu XMM -> DistMax = 0 van vao day (log 03:50 "DistMax=00000000 records=0").
            // Da sua o guns_env.h (Game32Env::call giu XMM0-7). Kiem bien duoi day GIU LAI de phong ve (trong bien: y
            // het exe; exe that voi DistMax != 0 va vector rong cung van 0xC000000D).
            // FIX HOUSTON 10/12: vector ban ghi giat nong (20 byte) o +3D0 chi duoc tao o Gun init 0x72E6D0 khi
            // DistMax != 0 VA model co du node "base"/"barrel"/"barrelfront_<k>" (dung o barrelfront dau tien
            // khong tim thay). Exe 0x7309A7 chi kiem DistMax roi goi vector::operator[] co kiem (0x728180):
            // vector rong / idx ngoai bien -> _invalid_parameter_noinfo -> 0xC000000D, game tat (3 dump 10/12,
            // idx 0, begin NULL). Kiem bien TRUOC khi goi: trong bien thi goi exe y het cu (cung lenh, cung thu
            // tu); ngoai bien thi bo phan giat nong cua phat nay (khong co ban ghi de giat), phan con lai chay nhu cu.
            const u32 idx = e.r32(self + 0x44C);
            const u32 rb = e.r32(self + 0x3D4);                // vector: +4 begin, +8 end (nhu 0x728183)
            const u32 nrec = rb != 0 ? (u32)vec_count(rb, e.r32(self + 0x3D8), 20) : 0u;   // chia co dau nhu exe, so sanh JB
            if (idx < nrec) {
                const u32 b = call_i(e, X_BarrelAt, self + 0x3D0, {idx});
                const float cur = e.rf(b + 8);
                if (cur == 0.0f) {                              // JP: chi khi bang 0 (co thu tu)
                    const u32 src = e.r32(self + 0x3F4) + 0xA8;
                    const u32 b2 = call_i(e, X_BarrelAt, self + 0x3D0, {e.r32(self + 0x44C)});
                    e.w32(b2 + 8, e.r32(src));
                }
            } else {
                gun_fire_norecoil_note(self, e.r32(self + 0x3F4), bitsf(rl), idx, nrec, rb);
            }
        }
    }
    call_v(e, X_RearmBarrel, self, {e.r32(self + 0x44C), 1u});
    const i32 nxt = ((i32)e.r32(self + 0x44C) + 1) % (i32)e.r32(self + 0x448);
    e.w32(self + 0x450, e.r32(e.r32(self + 0x3F8) + 0x30));
    e.w32(self + 0x44C, (u32)nxt);
    e.local_release(mark);
}

inline int guns_call_fire(int fn, HarnessEnv& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)eax; (void)st0;
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    switch (fn) {
    case 20:
        gun_fire_730160(e, self, (u8)A(0), A(1), A(2));
        return 0;
    default:
        return 1;
    }
}

}  // namespace guns
