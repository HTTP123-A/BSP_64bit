// ue_l3_a2.h - luot 3 worker a (tag a2, fn 123-129): 004581E0 EntityTrack_EvalPosition. CHUA THU trong game.
// Helpers: prefix l3a2_. Translated from bsp_vanilla.exe (asm/lin/004581e0.asm, capstone).
#pragma once
#include "ue_env.h"

namespace ue {

constexpr u32 l3a2_kTimedFlagCtor = ::game::exe::fn::other::BSP_MovieTimedFlag_Construct;    // thiscall(rec)(float) ret 4
constexpr u32 l3a2_kRecAssign = ::game::exe::fn::menu::MovieRecord38_Assign;        // thiscall(dst)(src) ret 4 (MovieRecord38_Assign)
constexpr u32 l3a2_kRecCopy = ::game::exe::fn::scene::fn_457FF0;          // thiscall(dst)(src) ret 4 (copy construct)
constexpr u32 l3a2_kDestroyStorage = ::game::exe::fn::scene::NativeStringAt4_DestroyStorage;   // thiscall(rec)
constexpr u32 l3a2_kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, l3a2_kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;   // -> pool; thiscall(pool)(p, n, 1) ret 0Ch
constexpr u32 l3a2_kLastSampleTime = ::game::exe::fn::other::BSP_EntityTrack_LastSampleTime;   // thiscall(track) -> st0
constexpr u32 l3a2_kFindSampleBefore = ::game::exe::fn::scene::EntityTrack_FindSampleBefore; // thiscall(track)(it*, t) ret 8
constexpr u32 l3a2_kItDec = ::game::exe::fn::scene::function_454340;            // thiscall(it)(old*, 0) ret 8 (postfix --)
constexpr u32 l3a2_kItDeref = ::game::exe::fn::scene::function_4552C0;          // thiscall(it) -> &node->rec
constexpr u32 l3a2_kItInc = ::game::exe::fn::scene::function_4552F0;            // thiscall(it)(old*, 0) ret 8 (postfix ++)

// inline release of the record string (rec+4 length, rec+8 block): pool->ReturnBlock(p, len + 1, 1)
template <class E> inline void l3a2_rel(E& e, u32 rec) {
    const u32 p = e.r32(rec + 8);
    if (p) {
        const u32 n = e.r32(rec + 4) + 1;
        const u32 pool = call_i(e, l3a2_kPoolGet, 0, {});
        call_v(e, l3a2_kPoolReturn, pool, {p, n, 1});
    }
}

// ---------------------------------------------------------------- 004581E0 BSP_EntityTrack_EvalPosition (track)(out, t, flag) ret 0Ch -> out
// Records (0x38 bytes: +0 time, +4/+8 string, +0Ch pos, +18h heading deg, +1Ch / +28h tangent ends) A, B, C, D on the
// stack. State machine [+14Ch] (flag == 0): past [+190h] - 0.04 -> 1 -> 2, 3 -> 0. State 1/3: A = [+158h], B = [+190h];
// state 2: out = [+1C8h]. Else from the sample list (+F4h, head +F8h, size +FCh): one sample -> its pos; t after the
// last sample -> last pos (iterator +100h/+104h); else A = sample before t, B = next, C = previous (or A), D = after B
// (or B). Hermite position + Catmull-Rom style heading ([+148h], degrees -> radians) between A and B.
// SEH frame not rebuilt; record strings released inline / through 456D10 as the exe does on the normal path.
template <class R, class E> u32 track_eval_position_4581e0(E& e, u32 s, u32 out, u32 tb, u32 flag) {
    const u32 mark = e.local_mark();
    const u32 B = e.local(0x170);                                       // B + x == [esp + x] after the 4 pushes
    const u32 A = B + 0x4C, Bm = B + 0x84, D = B + 0xBC, C = B + 0xF4, Er = B + 0x12C;
    call_v(e, l3a2_kTimedFlagCtor, A, {0});                             // 45820B
    call_v(e, l3a2_kTimedFlagCtor, Bm, {0});
    call_v(e, l3a2_kTimedFlagCtor, C, {0});
    call_v(e, l3a2_kTimedFlagCtor, D, {0});
    auto rel4 = [&]() { l3a2_rel(e, D); l3a2_rel(e, C); l3a2_rel(e, Bm); l3a2_rel(e, A); };
    auto done = [&](u32 r) { e.local_release(mark); return r; };
    const u8 fl = (u8)flag;
    const u32 tq = x87copy(tb);
    if (!fl) {                                                          // 458274
        const R sum = (R)fbits(tb) + (R)0.039999999105930328;           // 458287 fadd qword
        if (sum >= (R)fbits(x87copy(e.r32(s + 0x190)))) {               // 458293 fcompi; jb
            if (e.r32(s + 0x14C) == 1) e.w32(s + 0x14C, 2);
            if (e.r32(s + 0x14C) == 3) { e.w32(s + 0x154, 0); e.w32(s + 0x14C, 0); }
        }
    }
    bool fp = false;
    const u32 stt = e.r32(s + 0x14C);
    if (stt != 0 && !fl) {
        if (stt == 1 || stt == 3) {                                     // 458357
            call_v(e, l3a2_kRecAssign, A, {s + 0x158});
            call_v(e, l3a2_kRecAssign, Bm, {s + 0x190});                // 4586E5
            fp = true;
        } else {                                                        // 4582DF
            e.w32(out, x87copy(e.r32(s + 0x1C8)));
            e.w32(out + 4, x87copy(e.r32(s + 0x1CC)));
            e.w32(out + 8, x87copy(e.r32(s + 0x1D0)));
            call_v(e, l3a2_kDestroyStorage, D, {});
            call_v(e, l3a2_kDestroyStorage, C, {});
            call_v(e, l3a2_kDestroyStorage, Bm, {});
            call_v(e, l3a2_kDestroyStorage, A, {});
            return done(out);
        }
    } else if (e.r32(s + 0xFC) == 1) {                                  // 458387 one sample
        const u32 h = e.r32(s + 0xF8);
        const u32 n = e.r32(h);
        if (n == h) invalid_param(e);
        e.w32(out, x87copy(e.r32(n + 0x14)));
        e.w32(out + 4, x87copy(e.r32(n + 0x18)));
        e.w32(out + 8, x87copy(e.r32(n + 0x1C)));
        rel4();
        return done(out);
    } else {
        const R last = (R)call_d(e, l3a2_kLastSampleTime, s, {});       // 458444
        if ((R)fbits(tb) > last) {                                      // 458450 fcomi; jbe: after the last sample
            const u32 h = e.r32(s + 0xF8);
            e.w32(s + 0x100, s + 0xF4);
            e.w32(s + 0x104, h);
            const u32 pv = e.r32(e.r32(s + 0x104) + 4);                 // 458483 --it
            e.w32(s + 0x104, pv);
            if (pv == e.r32(e.r32(s + 0x100) + 4)) invalid_param(e);
            if (!e.r32(s + 0x100)) invalid_param(e);
            if (e.r32(s + 0x104) == e.r32(e.r32(s + 0x100) + 4)) invalid_param(e);
            call_v(e, l3a2_kRecCopy, Er, {e.r32(s + 0x104) + 8});       // 4584D0
            e.w32(out, e.r32(Er + 0xC));
            e.w32(out + 4, e.r32(Er + 0x10));
            e.w32(out + 8, e.r32(Er + 0x14));
            l3a2_rel(e, Er);
            rel4();
            return done(out);
        }
        // 458554 between samples
        call_v(e, l3a2_kFindSampleBefore, s, {B + 0x2C, tq});
        const u32 ebp = e.r32(B + 0x2C), ebx = e.r32(B + 0x30);
        e.w32(B + 0x1C, ebp);
        e.w32(B + 0x20, ebx);
        if (!ebp) invalid_param(e);
        if (ebx == e.r32(ebp + 4)) invalid_param(e);
        if (ebx == e.r32(ebp + 4)) invalid_param(e);
        e.w32(B + 0x20, e.r32(ebx));                                    // ++it
        call_v(e, l3a2_kRecAssign, A, {ebx + 8});                       // 45859F
        const u32 lst = s + 0xF4;
        e.w32(B + 0x38, e.r32(s + 0xF8));
        if (e.r32(B + 0x1C) != lst) invalid_param(e);
        const u32 nx = e.r32(B + 0x20);
        if (nx == e.r32(B + 0x38)) {                                    // 4585C7 no next sample
            e.w32(out, e.r32(A + 0xC));
            e.w32(out + 4, e.r32(A + 0x10));
            e.w32(out + 8, e.r32(A + 0x14));
            rel4();
            return done(out);
        }
        if (nx == e.r32(e.r32(B + 0x1C) + 4)) invalid_param(e);
        call_v(e, l3a2_kRecAssign, Bm, {e.r32(B + 0x20) + 8});          // 458637
        const u32 first = e.r32(e.r32(lst + 4));
        e.w32(B + 0x38, first);
        if (ebp != lst) invalid_param(e);
        if (ebx == first) {
            call_v(e, l3a2_kRecAssign, C, {A});                         // 45867C (C = A at the first sample)
        } else {
            call_v(e, l3a2_kItDec, B + 0x2C, {B + 0x34, 0});            // 458666
            const u32 p = call_i(e, l3a2_kItDeref, B + 0x2C, {});       // 45866F
            call_v(e, l3a2_kRecAssign, C, {p});
        }
        call_v(e, l3a2_kItInc, B + 0x1C, {B + 0x2C, 0});                // 45868C
        const u32 b2 = e.r32(B + 0x1C), p2 = e.r32(B + 0x20);
        e.w32(B + 0x2C, b2);
        e.w32(B + 0x30, p2);
        call_v(e, l3a2_kItDec, B + 0x1C, {B + 0x34, 0});                // 4586AC
        const u32 hd = e.r32(lst + 4);
        e.w32(B + 0x20, hd);
        if (!b2 || b2 != lst) invalid_param(e);
        const u32 src = (p2 == hd) ? Bm : call_i(e, l3a2_kItDeref, B + 0x2C, {});   // 4586C5
        call_v(e, l3a2_kRecAssign, D, {src});                           // 4586E5
        fp = true;
    }
    (void)fp;
    // ---- 4586EA interpolation between A and B
    const R tA = ld<R>(e, A), tB = ld<R>(e, Bm);
    const R u = ((R)fbits(tb) - tA) / (R)100.0;                         // 4586F7 / 4586FF
    const float dt = st<R>((tB - tA) / (R)100.0);                       // 458708 / 45870A
    const float sv = st<R>(u / (R)dt);                                  // 458710
    const R pi = (R)3.1415927410125732;
    const float aC = st<R>(ld<R>(e, C + 0x18) / (R)180.0 * pi);
    const float aA = st<R>(ld<R>(e, A + 0x18) / (R)180.0 * pi);
    const float aB = st<R>(ld<R>(e, Bm + 0x18) / (R)180.0 * pi);
    const float aD = st<R>(ld<R>(e, D + 0x18) / (R)180.0 * pi);
    const R sr = (R)sv;
    const R x3 = (((R)aC * (R)2.0 - (R)aA * (R)5.0) + (R)aB * (R)4.0) - (R)aD;   // 458769..45878B
    const R x3ss = (x3 * sr) * sr;
    const R y2 = ((R)aB - (R)aC) * sr + (R)aA * (R)2.0;                 // 458799..4587A3
    const R z = x3ss + y2;
    const R w3 = (((R)aA * (R)3.0 - (R)aC) - (R)aB * (R)3.0) + (R)aD;   // 4587A7..4587BD
    const R w3s = ((w3 * sr) * sr) * sr;
    e.wf(s + 0x148, st<R>((w3s + z) * (R)0.5));                         // 4587CD / 4587D1
    // position: Hermite basis with tangents (B+0Ch - B+1Ch), (A+0Ch - A+28h)
    const float e1x = st<R>(ld<R>(e, Bm + 0xC) - ld<R>(e, Bm + 0x1C));
    const float e1y = st<R>(ld<R>(e, Bm + 0x10) - ld<R>(e, Bm + 0x20));
    const float e1z = st<R>(ld<R>(e, Bm + 0x14) - ld<R>(e, Bm + 0x24));
    const R s2 = sr * sr, s3 = sr * s2;                                 // 458815 / 458819
    const float h = st<R>(s3 - s2);
    const float t1x = st<R>((R)e1x * (R)h), t1y = st<R>((R)e1y * (R)h), t1z = st<R>((R)h * (R)e1z);
    const float e0x = st<R>(ld<R>(e, A + 0xC) - ld<R>(e, A + 0x28));
    const float e0y = st<R>(ld<R>(e, A + 0x10) - ld<R>(e, A + 0x2C));
    const float e0z = st<R>(ld<R>(e, A + 0x14) - ld<R>(e, A + 0x30));
    const R t2 = ((R)2.0 * sr) * sr;                                    // 458871 / 458875
    const float g = st<R>((s3 - t2) + sr);                              // 45887B / 45887D
    const float t0x = st<R>((R)e0x * (R)g), t0y = st<R>((R)e0y * (R)g), t0z = st<R>((R)g * (R)e0z);
    const R c3 = ((R)3.0 * sr) * sr;                                    // 4588A7 / 4588AB
    const R c2 = t2 * sr;                                               // 4588B1
    const float h01 = st<R>(c3 - c2);
    const float px1 = st<R>(ld<R>(e, Bm + 0xC) * (R)h01);
    const float py1 = st<R>((R)h01 * ld<R>(e, Bm + 0x10));
    const float pz1 = st<R>((R)h01 * ld<R>(e, Bm + 0x14));
    const float h00 = st<R>((c2 - c3) + (R)1.0);                        // 4588E1 / 4588E5
    const float px0 = st<R>(ld<R>(e, A + 0xC) * (R)h00);
    const float py0 = st<R>(ld<R>(e, A + 0x10) * (R)h00);
    const float pz0 = st<R>((R)h00 * ld<R>(e, A + 0x14));
    const float X = st<R>((R)px0 + (R)px1), Y = st<R>((R)py0 + (R)py1), Z = st<R>((R)pz0 + (R)pz1);
    const float X2 = st<R>((R)X + (R)t0x), Y2 = st<R>((R)Y + (R)t0y), Z2 = st<R>((R)Z + (R)t0z);
    e.wf(out, st<R>((R)X2 + (R)t1x));
    e.wf(out + 4, st<R>((R)Y2 + (R)t1y));
    e.wf(out + 8, st<R>((R)Z2 + (R)t1z));
    rel4();                                                             // 4589A7..458A42
    return done(out);
}

}  // namespace ue
