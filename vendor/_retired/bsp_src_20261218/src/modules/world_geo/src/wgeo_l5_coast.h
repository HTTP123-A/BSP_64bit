// wgeo_l5_coast.h - world_geo luot 5, group COAST (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// capstone listings: MOD\agents\claude3\port_world_geo_1211\asm\00bafce0 / 00bb0070 / 00bbad60 / 00bbbab0.
// Same rules as l3/l4: rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword.
#pragma once
#include "wgeo_l4.h"
namespace wgeo {

// FISTP qword under RC = chop (fldcw |= 0C00h), then the low dword: out of the int64 range / NaN -> the integer indefinite
// 8000000000000000h -> low dword 0.
inline u32 fistp64_chop_lo(float r) {
    const double v = r;
    if (!(v >= -9223372036854775808.0 && v < 9223372036854775808.0)) return 0;
    return (u32)(uint64_t)(int64_t)v;
}

// ------------------------------------------------------------------ 00BAFCE0 Coastline_ResamplePolyline(vec, p0, p1, acc)
// thiscall, ret 10h, void. d = p1 - p0 (FSTP each), L = 00419440 Vector3f_Length(d) (N3 Length3).
// !(L > 10) (fcomi, NaN too): one segment Construct(seg, p0, p1). Else t = st((L / 10) + 1.0), r = st(floor(t)) (CRT
// 0xBF85B0 floor, double on the stack), n = low dword of FISTP qword chop(r), nf = (float)(u32)n, s = d / nf (3 divs);
// n == 0 -> return. i = 0..n-1: last (i == n-1): A = p0 + st(s * i) -> Construct(seg, A, p1); else
// B = p0 + st((i+1) * s), C = p0 + st(s * i) -> Construct(seg, C, B). Each: PushBack(vec, seg) (0xBAFC00), then on the
// LAST element (data + size*2Ch, re-read every time): +24 += *acc, +28 = this+FC * +28, +28 = *acc + +28, *acc = +28.
// Children in the exe: BAED40 CoastSegment_Construct (ret 8, eax -> PushBack), BAFC00 CoastPointVector_PushBack (ret 4),
// BF85B0 floor. (u32 -> float: FILD + FADD 2^32 when negative = u32_to_f.)
template <class E>
void coast_resample_bafce0(E& e, u32 s, u32 vec, u32 p0, u32 p1, u32 acc) {
    auto r3 = [](double v) { return st(rnd3(v)); };
    const float dx = r3((double)e.rf(p1) - e.rf(p0));
    const float dy = r3((double)e.rf(p1 + 4) - e.rf(p0 + 4));
    const float dz = r3((double)e.rf(p1 + 8) - e.rf(p0 + 8));
    const float L = sc3::Length3(dx, dy, dz, pc_mode() == PC53 ? sc3::Precision::PC53 : sc3::Precision::PC24);
    const u32 mark = e.local_mark();
    const u32 seg = e.local(0x2C), A = e.local(12), B = e.local(12), C = e.local(12);
    auto tail = [&](u32 sg) {                                          // PushBack + last element update
        call_v(e, ::game::exe::fn::other::BSP_CoastPointVector_PushBack, vec, {sg});
        u32 el = e.r32(vec) + e.r32(vec + 4) * 0x2C;
        e.wf(el - 8, r3((double)e.rf(el - 8) + e.rf(acc)));
        el = e.r32(vec) + e.r32(vec + 4) * 0x2C;
        e.wf(el - 4, r3((double)e.rf(s + 0xFC) * e.rf(el - 4)));
        el = e.r32(vec) + e.r32(vec + 4) * 0x2C;
        e.wf(el - 4, r3((double)e.rf(acc) + e.rf(el - 4)));
        el = e.r32(vec) + e.r32(vec + 4) * 0x2C;
        e.w32(acc, x87copy(e.r32(el - 4)));
    };
    if (!((double)L > 10.0)) {
        tail(call_i(e, ::game::exe::fn::other::BSP_CoastSegment_Construct, seg, {p0, p1}));                      // CoastSegment_Construct(p0, p1)
        e.local_release(mark);
        return;
    }
    const float t = r3(rnd3((double)L / 10.0) + 1.0);
    const double td = t;
    u32 ta[2];
    std::memcpy(ta, &td, 8);
    const float r = st(e.call_crt(::game::exe::fn::other::LIBCRT_unmatched_00bf85b0, ta, 2).st0);              // floor
    const u32 n = fistp64_chop_lo(r);
    const float nf = u32_to_f(n);
    const float sx = r3((double)dx / nf), sy = r3((double)dy / nf), sz = r3((double)dz / nf);
    for (u32 i = 0; i < n; ++i) {
        u32 sg;
        if (i == n - 1) {
            const float fi = u32_to_f(i);
            const float ax = r3((double)sx * fi), ay = r3((double)sy * fi), az = r3((double)sz * fi);
            e.wf(A, r3((double)e.rf(p0) + ax));
            e.wf(A + 4, r3((double)ay + e.rf(p0 + 4)));
            e.wf(A + 8, r3((double)e.rf(p0 + 8) + az));
            sg = call_i(e, ::game::exe::fn::other::BSP_CoastSegment_Construct, seg, {A, p1});
        } else {
            const float f1 = u32_to_f(i + 1);
            const float bx = r3((double)f1 * sx), by = r3((double)sy * f1), bz = r3((double)f1 * sz);
            const float qx = x87copy_f(e.r32(p0)), qy = x87copy_f(e.r32(p0 + 4)), qz = x87copy_f(e.r32(p0 + 8));
            e.wf(B, r3((double)qx + bx));
            e.wf(B + 4, r3((double)qy + by));
            e.wf(B + 8, r3((double)qz + bz));
            const float fi = u32_to_f(i);
            const float cx = r3((double)sx * fi), cy = r3((double)sy * fi), cz = r3((double)fi * sz);
            e.wf(C, r3((double)qx + cx));
            e.wf(C + 4, r3((double)qy + cy));
            e.wf(C + 8, r3((double)qz + cz));
            sg = call_i(e, ::game::exe::fn::other::BSP_CoastSegment_Construct, seg, {C, B});
        }
        tail(sg);
    }
    e.local_release(mark);
}

// ------------------------------------------------------------------ 00BB0070 Coastline_LoadData(name) (thiscall, ret 4) -> al
// mgr = [109CEEC] (re-read): vt+8 Exists(name) -> al == 0: return that eax. stream = vt+4 Open(name, 2).
// this+30 = stream vt+38 ReadU32(0); cnt = ReadU32(0); CoastPtrVector_Reserve(this+14, cnt) (0xBAEEB0, exe).
// cnt times: m = ReadU32(0); p = new(0Ch) (0xBF681B) -> {0,0,0} (0 if new fails); CoastPointVector_Reserve(p, m)
// (00BAF450 = C++ coastpt_reserve_baf450); m times: 11 floats from stream vt+44 ReadF32(0) (ST0 -> FSTP) into a 2Ch
// local -> CoastPointVector_PushBack(p, &local) (0xBAFC00, exe). Push p into this+14 {data, size, cap}: size == cap ->
// Reserve(max(2 cap, 20h) signed); data + 4 size != 0 -> store; size++. End: InterlockedDecrement(stream+4) (IAT
// CE2220) == 0 -> stream vt+0 (thiscall, no args). Returns eax = (that eax & FFFFFF00h) | 1.
template <class E>
u32 coast_load_data_bb0070(E& e, u32 s, u32 name) {
    u32 mgr = e.r32(::game::exe::var::mission::fileSystem);
    const u32 ok = call_i(e, vfn(e, mgr, 8), mgr, {name});
    if (!(ok & 0xFF)) return ok;
    mgr = e.r32(::game::exe::var::mission::fileSystem);
    const u32 sm = call_i(e, vfn(e, mgr, 4), mgr, {name, 2});
    e.w32(s + 0x30, call_i(e, vfn(e, sm, 0x38), sm, {0}));
    const u32 cnt = call_i(e, vfn(e, sm, 0x38), sm, {0});
    const u32 vv = s + 0x14;
    call_v(e, ::game::exe::fn::other::BSP_CoastPtrVector_Reserve, vv, {cnt});                                   // CoastPtrVector_Reserve
    const u32 mark = e.local_mark();
    const u32 pt = e.local(0x2C);
    for (u32 k = cnt; k != 0; --k) {
        const u32 m = call_i(e, vfn(e, sm, 0x38), sm, {0});
        const u32 p = call_i(e, kOpNew2, 0, {0xC});
        if (p) {
            e.w32(p, 0);
            e.w32(p + 4, 0);
            e.w32(p + 8, 0);
        }
        coastpt_reserve_baf450(e, p, m);
        for (u32 j = m; j != 0; --j) {
            for (u32 f = 0; f < 11; ++f) e.wf(pt + 4 * f, st(call_d(e, vfn(e, sm, 0x44), sm, {0})));
            call_v(e, ::game::exe::fn::other::BSP_CoastPointVector_PushBack, p, {pt});                             // CoastPointVector_PushBack
        }
        const u32 cap = e.r32(vv + 8);
        if (e.r32(vv + 4) == cap) {
            i32 nn = (i32)(cap + cap);
            if (!(nn > 0x20)) nn = 0x20;
            call_v(e, ::game::exe::fn::other::BSP_CoastPtrVector_Reserve, vv, {(u32)nn});
        }
        const u32 a = e.r32(vv) + e.r32(vv + 4) * 4;
        if (a) e.w32(a, p);
        e.w32(vv + 4, e.r32(vv + 4) + 1);
    }
    e.local_release(mark);
    u32 r = iat_call1(e, kIatIDec, sm + 4);
    if (r == 0) r = call_i(e, vfn(e, sm, 0), sm, {});
    return (r & 0xFFFFFF00u) | 1u;
}

// ------------------------------------------------------------------ 00BBAD60 MsarProvider_EnumerateNames(a0, a1, a2, a3)
// thiscall, ret 10h, void. Local string S {size, data} = 0 then copy of *a0 (NativeString_Resize 0x41DD40 (n, 1) ret 8 +
// memcpy 0xBF7680 when a0.size != 0; the exe's "a0 == &S" self-assign test can never be true and is not ported).
// S.data[S.size - 1] != '/' -> T = NativeString_Assign(CE7898) (0x41E870 ret 4); T.size != 0 -> Resize(S, S.size +
// T.size, 1) + memcpy(S.data + old size, T.data, T.size); T.data != 0 -> pool return (419CC0 / BD1510 (ptr, size+1, 1)).
// Then for i < (this+20 - this+1C) / 24 (signed /24 by magic 2AAAAAABh, begin 0 -> 0, unsigned compare, re-read each
// pass; checked iterator -> BF6713): elem = this+1C + 24 i; ProviderName_MatchesEnumerationFilter(ECX = a0, EDX = a1,
// a2, elem) (0xBEE340 ret 8) al != 0 -> NativeStringVector_Append(ECX = a3, elem) (0x4CDC20 ret 4).
// The filter gets the ORIGINAL a0, not S (S with '/' appended is built and freed unused: exe behaviour, keep).
// End: S.data != 0 -> pool return (S.data, S.size + 1). Exe SEH frame (frees S/T on exception) not ported.
template <class E>
void msar_enum_names_bbad60(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3) {
    const u32 mark = e.local_mark();
    const u32 S = e.local(8), T = e.local(8);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {e.r32(a0), 1});                           // NativeString_Resize
    if (e.r32(a0) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(S + 4), e.r32(a0 + 4), e.r32(S)});   // memcpy
    const u32 size = e.r32(S);
    if (e.r8(e.r32(S + 4) + size - 1) != 0x2F) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, T, {::game::exe::var::rdata::rdata_CE7898});                           // NativeString_Assign("/")
        const u32 tsz = e.r32(T), tdat = e.r32(T + 4);
        if (tsz != 0) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {tsz + size, 1});
            call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(S + 4) + size, tdat, tsz});
        }
        if (tdat) pool_return_block(e, tdat, tsz + 1);
    }
    auto count = [&](u32 b) { return (u32)((i32)(e.r32(s + 0x20) - b) / 24); };
    for (u32 i = 0, off = 0;; ++i, off += 0x18) {
        const u32 b = e.r32(s + 0x1C);
        if (!b || i >= count(b)) break;
        const u32 b2 = e.r32(s + 0x1C);
        if (!b2 || !(i < count(b2))) invalid_param(e);
        const u32 el = e.r32(s + 0x1C) + off;
        const u32 args[2] = {a2, el};
        const u32 hit = e.call(::game::exe::fn::scene::ProviderName_MatchesEnumerationFilter, a0, args, 2, RET_EAX, a1).eax;   // MatchesEnumerationFilter (EDX = a1)
        if (hit & 0xFF) call_v(e, ::game::exe::fn::stringArray::append, a3, {el});                // NativeStringVector_Append
    }
    const u32 d = e.r32(S + 4);
    if (d) pool_return_block(e, d, e.r32(S) + 1);
    e.local_release(mark);
}

// ------------------------------------------------------------------ 00BBBAB0 MsarProvider_VerifyChecksum() (thiscall, ret 0) -> al
// stream = this+14 == 0 -> al = 0 (upper eax = the caller's, port returns 0). ReadHeader(&hdr) (0xBBA090 ret 4, 14h-byte
// local: +0 valid byte, +4 crc, +8 / +C byte counts, +10 seed); !hdr.valid -> eax(ReadHeader) & FFFFFF00h.
// crc = ~hdr.seed; buf = new(10000h) (0xBF55BE); rem = hdr+8 + hdr+C; while rem: chunk = min(rem, 10000h), stream vt+24
// Read(buf, chunk, &got) (ret C); got != chunk -> stop; Crc32_Update(&crc, buf, chunk) (0xBBA030 ret 8); rem -= chunk.
// crc re-read after the loop (kept in a register when rem == 0 at the start). free(buf) (0xBF6989).
// rem != 0 or ~crc != hdr+4 -> eax(free) & FFFFFF00h. Then stream vt+30 (GetPosition) and vt+20 (GetSize) both return
// 64-bit EDX:EAX (call_ll); different -> eax(vt+20) & FFFFFF00h; equal -> ReadToc() (0xBBB890, ret 0) -> its eax | 1.
template <class E>
u32 msar_verify_checksum_bbbab0(E& e, u32 s) {
    if (e.r32(s + 0x14) == 0) return 0;
    const u32 mark = e.local_mark();
    const u32 hdr = e.local(0x14), got = e.local(4), crc = e.local(4);
    const u32 rh = call_i(e, ::game::exe::fn::other::BSP_MsarProvider_ReadHeader, s, {hdr});                     // MsarProvider_ReadHeader
    if (e.r8(hdr) == 0) {
        e.local_release(mark);
        return rh & 0xFFFFFF00u;
    }
    u32 c = ~e.r32(hdr + 0x10);
    e.w32(crc, c);
    const u32 buf = call_i(e, kOpNew, 0, {0x10000});
    u32 rem = e.r32(hdr + 8) + e.r32(hdr + 0xC);
    if (rem) {
        for (;;) {
            const u32 chunk = rem < 0x10000u ? rem : 0x10000u;
            const u32 sm = e.r32(s + 0x14);
            call_v(e, vfn(e, sm, 0x24), sm, {buf, chunk, got});       // stream Read(buf, n, &got)
            if (e.r32(got) != chunk) break;
            call_v(e, ::game::exe::fn::scene::Crc32_Update, crc, {buf, chunk});                   // Crc32_Update
            rem -= chunk;
            if (!rem) break;
        }
        c = e.r32(crc);
    }
    const u32 fr = call_i(e, kFree2, 0, {buf});
    const u32 hcrc = e.r32(hdr + 4);
    e.local_release(mark);
    if (rem != 0 || ~c != hcrc) return fr & 0xFFFFFF00u;
    const u32 sm = e.r32(s + 0x14);
    const uint64_t pos = call_ll(e, vfn(e, sm, 0x30), sm, {});        // EDX:EAX
    const uint64_t len = call_ll(e, vfn(e, sm, 0x20), sm, {});        // EDX:EAX
    if (len != pos) return (u32)len & 0xFFFFFF00u;
    return (call_i(e, ::game::exe::fn::other::BSP_MsarProvider_ReadToc, s, {}) & 0xFFFFFF00u) | 1u;           // MsarProvider_ReadToc
}

}  // namespace wgeo
