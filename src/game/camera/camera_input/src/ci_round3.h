#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// ci_round3.h - camera/input cluster, round 3 (port_camera_input_1211 luot 3, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone, agents\claude3\port_camera_input_1211\tools\cidis.py / c.py), not guessed.
// Same conventions as ci_modes.h: x87 register values kept in double (PC53 view), every fstp to a float slot rounds to float.
// STL / Lua / pool helpers of the exe are called through the Env at their exe address (HOOK_NOTES "Luot 3").
#pragma once
#include "ci_modes.h"
#include "ci_input2.h"

namespace ci {
namespace k {
// fld/fstp of a float quiets a signalling NaN (x87 invalid, masked); every other bit pattern is copied unchanged.
inline u32 FldCopy(u32 b) { return ((b & 0x7F800000u) == 0x7F800000u && (b & 0x7FFFFFu) && !(b & 0x400000u)) ? (b | 0x400000u) : b; }
// 00412E20 stdcall(x) -> st0: fsincos, sin / cos, rounded to float
inline float TanX87(float x) { const double a = x; return float(std::sin(a) / std::cos(a)); }
// 005803E0 core: a + float(float(b - a) * t) per component
inline V3 LerpRounded(V3 a, V3 b, float t) {
    const float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
    return {a.x + dx * t, a.y + dy * t, a.z + dz * t};
}
// |v| as the exe's inlined x87 sequence: float(x*x), float(y*y), float(z*z); float((xx + yy) + zz); float(sqrt); 1/len or 0
inline float InvLenX87(float x, float y, float z) {
    const float xx = x * x, yy = y * y, zz = z * z;
    const float s = float((double(xx) + yy) + zz);
    const float l = float(std::sqrt(double(s)));
    return l > 0.0f ? float(1.0 / double(l)) : 0.0f;
}
}  // namespace k

// 005803E0 fastcall(out, a*; b*, float* t) ret 8 -> eax out: out = a + (b - a) * t, each step rounded to float
template <class E> u32 LerpRounded_5803E0(E& e, u32 out, u32 a, u32 b, u32 pt) {
    const V3 r = k::LerpRounded(e.rv(a), e.rv(b), e.rf(pt));
    e.wv(out, r); return out;
}
// 00B642F0 thiscall(out, fovY, aspect, zn, zf) ret 10h -> eax out: D3D left-handed perspective.
//  h = float(fov * 0.5); cot = float(1 / TanX87(h)); m0 = float(cot / aspect); m5 = cot; m10 = Q = float(zf / (zf - zn));
//  m11 = 1; m14 = float(-zn * Q); all other entries 0.
template <class E> u32 MatPerspective_B642F0(E& e, u32 out, float fov, float aspect, float zn, float zf) {
    const float h = float(double(fov) * 0.5);
    const float cot = float(1.0 / double(k::TanX87(h)));
    const float q = float(double(zf) / (double(zf) - zn));
    float m[16] = {};
    m[0] = float(double(cot) / aspect); m[5] = cot; m[10] = q; m[11] = 1.0f; m[14] = float(-double(zn) * q);
    e.wm(out, m); return out;
}

enum : u32 { kInvertOrthoScaled = int(::game::exe::fn::cameraInput::inverseOfPose) };

// 00B0DB00 thiscall(history, float time, node) ret 8: delayed view-projection (CameraHistory).
//  history: +0 delay, +4 count (0..8), +8 + i*48h entries {world matrix 16 floats, +40h fov, +44h time}, +248h VP out, +288h last pos.
//  1) node world refreshed (flag [node+5Ch] & 2); |last pos - node pos| > 20 -> count = 0.
//  2) count == 8 -> drop entry 0 (126 words moved down), count = 7. Append {node world +F0h, fov +1C4h, time}, count++.
//  3) target = float(time - delay); walk back from the newest pair (lo = n-1, hi = n) while target > t_hi and t_lo >= target.
//  4) u = clamp((target - t_lo) / (t_hi - t_lo), 0, 1) (NaN passes). Lerp position row 3, axis column 2 (D, normalised),
//     column 1 (U, normalised); R = norm(U x D), Y = norm(D x R). M = rows [R.x Y.x D.x 0][R.y Y.y D.y 0][R.z Y.z D.z 0][pos 1].
//  5) P = Perspective(lerp fov, node +1C8h aspect, +1D4h zn, +1D8h zf); VP = Invert(M) * P -> +248h; pos -> +288h.
template <class E> void CameraHistoryUpdate_B0DB00(E& e, u32 h, float time, u32 node) {
    using namespace k;
    const u32 mk = e.mark();
    if (!(e.r8(node + 0x5C) & 2)) e.call(kRefreshNodeWorld, node);
    const u32 d = e.local(16);
    {
        const V3 p = e.rv(node + 0x120), q = e.rv(h + 0x288);
        e.wv(d, q - p);
        if (Length_419440(e, d) > 20.0f) e.w32(h + 4, 0);
    }
    if (e.r32(h + 4) == 8) {
        for (u32 o = 0; o < 0x1F8; o += 4) e.w32(h + 8 + o, FldCopy(e.r32(h + 0x50 + o)));
        e.w32(h + 4, 7);
    }
    if (!(e.r8(node + 0x5C) & 2)) e.call(kRefreshNodeWorld, node);
    u32 n = e.r32(h + 4);
    const u32 ent = h + 8 + n * 0x48;
    for (u32 o = 0; o < 0x40; o += 4) e.w32(ent + o, FldCopy(e.r32(node + 0xF0 + o)));
#ifdef X64_PORT
    e.w32(h + (e.r32(h + 4) + 1) * 0x48, FldCopy(bf(optics::atAddress(node).angle)));
#else
    e.w32(h + (e.r32(h + 4) + 1) * 0x48, FldCopy(e.r32(node + 0x1C4)));
#endif
    e.wf(h + e.r32(h + 4) * 0x48 + 0x4C, time);
    const float target = float(double(time) - e.rf(h));
    n = e.r32(h + 4);
    e.w32(h + 4, n + 1);
    u32 lo = n, hi = n;
    if (n) {
        lo = n - 1;
        for (;;) {
            const float thi = e.rf(h + hi * 0x48 + 0x4C);
            if (!(target > thi)) break;
            const float tlo = e.rf(h + lo * 0x48 + 0x4C);
            if (!(tlo >= target)) break;
            if (!lo) break;
            --lo; --hi;
        }
    }
    const u32 L = h + lo * 0x48, Hh = h + hi * 0x48;
    const float tlo = e.rf(L + 0x4C), thi = e.rf(Hh + 0x4C);
    float u = float((double(target) - tlo) / (double(thi) - tlo));
    if (0.0f > u) u = 0.0f;
    else if (u > 1.0f) u = 1.0f;
    const V3 pos = LerpRounded(e.rv(L + 0x38), e.rv(Hh + 0x38), u);
    const V3 c2 = LerpRounded({e.rf(L + 0x10), e.rf(L + 0x20), e.rf(L + 0x30)}, {e.rf(Hh + 0x10), e.rf(Hh + 0x20), e.rf(Hh + 0x30)}, u);
    float inv = InvLenX87(c2.x, c2.y, c2.z);
    const V3 D = {inv * c2.x, inv * c2.y, inv * c2.z};
    const V3 c1 = LerpRounded({e.rf(L + 0xC), e.rf(L + 0x1C), e.rf(L + 0x2C)}, {e.rf(Hh + 0xC), e.rf(Hh + 0x1C), e.rf(Hh + 0x2C)}, u);
    inv = InvLenX87(c1.x, c1.y, c1.z);
    const V3 U = {inv * c1.x, inv * c1.y, inv * c1.z};
    const V3 X = {float(double(U.y) * D.z - double(U.z) * D.y), float(double(U.z) * D.x - double(U.x) * D.z), float(double(U.x) * D.y - double(U.y) * D.x)};
    inv = InvLenX87(X.x, X.y, X.z);
    const V3 Rr = {X.x * inv, X.y * inv, inv * X.z};
    const V3 Y = {float(double(D.y) * Rr.z - double(D.z) * Rr.y), float(double(D.z) * Rr.x - double(D.x) * Rr.z), float(double(D.x) * Rr.y - double(D.y) * Rr.x)};
    inv = InvLenX87(Y.x, Y.y, Y.z);
    const V3 Yn = {Y.x * inv, Y.y * inv, inv * Y.z};
    const float flo = e.rf(L + 0x48), fhi = e.rf(Hh + 0x48);
    const float fov = float(double(flo) + (double(fhi) - flo) * u);
    const u32 M = e.local(64), P = e.local(64), I = e.local(64), VP = e.local(64);
    const float m[16] = {Rr.x, Yn.x, D.x, 0.0f, Rr.y, Yn.y, D.y, 0.0f, Rr.z, Yn.z, D.z, 0.0f, pos.x, pos.y, pos.z, 1.0f};
    e.wm(M, m);
#ifdef X64_PORT
    const u32 pm = MatPerspective_B642F0(e, P, fov, e.rf(node + 0x1C8), optics::atAddress(node).nearest, optics::atAddress(node).farthest);
#else
    const u32 pm = MatPerspective_B642F0(e, P, fov, e.rf(node + 0x1C8), e.rf(node + 0x1D4), e.rf(node + 0x1D8));
#endif
    const u32 im = e.d().raw(kInvertOrthoScaled, I, M, nullptr, 0, R_EAX).eax;   // fastcall(out, in), no stack args
    const u32 vp = MatMul_413920(e, im, VP, pm);
    for (u32 o = 0; o < 0x40; o += 4) e.w32(h + 0x248 + o, FldCopy(e.r32(vp + o)));
    if (!(e.r8(node + 0x5C) & 2)) e.call(kRefreshNodeWorld, node);
    for (u32 o = 0; o < 12; o += 4) e.w32(h + 0x288 + o, e.r32(node + 0x120 + o));
    e.release(mk);
}

// ---- 00982540 WarningManager_PumpInputChannel
enum : u32 {
    kStrResize = ::game::exe::fn::other::BSP_NativeString_Resize, kMemmove = ::game::exe::fn::other::memcpy, kChannelIndex = ::game::exe::fn::mission::listenersOf, kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,
    kInputMgrGet = ::game::exe::fn::input::get, kStrVecAppend = ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, kDwordVecAppend = ::game::exe::fn::other::LIBSTL_CheckedDwordVector_Append_00697F40, kFloatVecInsert = ::game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120,
    kSetIterNext = ::game::exe::fn::other::fn_969B50, kMapIterNext = ::game::exe::fn::other::fn_966960, kOpNew = ::game::exe::fn::crt::newMemory, kVariantInt = ::game::exe::fn::other::variant_construct_int_00884a00, kVariantNumber = ::game::exe::fn::mixed::variant_construct_number,
    kVariantVecPush = ::game::exe::fn::luaVariantVector::pushBack, kVariantDtor = ::game::exe::fn::other::variant_destruct_00884af0, kLuaCallNamedTS = ::game::exe::fn::menu::callLua, kVariantVecResize = ::game::exe::fn::script::BSP_LuaVariantVector_Resize,
    kCrtFree = ::game::exe::fn::crt::free, kOpDelete = ::game::exe::fn::ship::deleteSlot, kLuaHostHolder = ::game::exe::var::theGame, kStrInput = int(::game::exe::var::text::input)
};
// 00982540 thiscall(warningMgr) ret 0: channel "input" ([this+F8h] ChannelIndex) is a map name -> {+4 name string, +10h set<action idx>}.
//  For every action idx with InputManager action (+28h) set and (+20h) clear: collect (name, idx, action +24h value).
//  Then per entry: Lua variant vector {int idx, number value}, CallNamedThreadSafe(0, &name, vec, 0, -1), free the vector.
//  Native strings are {len, ptr}; pool blocks are len+1 bytes. Checked-iterator asserts of the exe (0BF6713) are not reachable
//  with consistent containers and are not mirrored.
template <class E> void WarningPumpInputChannel_982540(E& e, u32 self) {
    const u32 mk = e.mark();
    const u32 str = e.local(8), itO = e.local(8), itI = e.local(8), idx = e.local(4), val = e.local(4), ret = e.local(8), var = e.local(0x18);
    const u32 vf = e.local(16), vs = e.local(16), vi = e.local(16);   // VC8 vectors: +0 proxy, +4 first, +8 last, +C end
    e.w32(str, 0); e.w32(str + 4, 0);
    e.call(kStrResize, str, {5, 1});
    const u32 slen = e.r32(str), sp = e.r32(str + 4);
    if (sp) e.call(kMemmove, 0, {sp, kStrInput, slen + 1});
    const u32 map = e.call(kChannelIndex, self + 0xF8, {str});
    if (sp) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {sp, slen + 1, 1}); }
    if (!e.r32(map + 8)) { e.release(mk); return; }
    for (u32 v : {vf, vs, vi}) { e.w32(v + 4, 0); e.w32(v + 8, 0); e.w32(v + 0xC, 0); }
    e.w32(itO, map); e.w32(itO + 4, e.r32(e.r32(map + 4)));
    while (e.r32(itO + 4) != e.r32(map + 4)) {
        const u32 V = e.r32(e.r32(itO + 4) + 0x14);
        e.w32(itI, V + 0x10); e.w32(itI + 4, e.r32(e.r32(V + 0x14)));
        while (e.r32(itI + 4) != e.r32(V + 0x14)) {
            const u32 a = e.r32(e.r32(itI + 4) + 0xC);
            e.w32(idx, a);
            const u32 mgr = e.call(kInputMgrGet, 0);
            if (a >= e.r32(mgr + 8)) { e.call(kSetIterNext, itI); continue; }   // memreview: AddListener("input") takes any number for an action
            const u32 act = e.r32(mgr + 4) + a * 0x30;
            if (e.r8(act + 0x28) && !e.r8(act + 0x20)) {
                e.call(kStrVecAppend, vs, {V + 4});
                e.call(kDwordVecAppend, vi, {idx});
                const u32 fv = e.r32(e.r32(e.call(kInputMgrGet, 0) + 4) + a * 0x30 + 0x24);
                e.w32(val, fv);
                const u32 first = e.r32(vf + 4), last = e.r32(vf + 8);
                if (first && u32(i32(last - first) >> 2) < u32(i32(e.r32(vf + 0xC) - first) >> 2)) {
                    e.w32(last, fv); e.w32(vf + 8, last + 4);
                } else {
                    e.call(kFloatVecInsert, vf, {ret, vf, last, val});
                }
            }
            e.call(kSetIterNext, itI);
        }
        e.call(kMapIterNext, itO);
    }
    for (u32 i = 0;; ++i) {
        const u32 first = e.r32(vs + 4);
        if (!first || i >= u32(i32(e.r32(vs + 8) - first) >> 3)) break;
        const u32 vv = e.call(kOpNew, 0, {12});
        if (vv) { e.w32(vv, 0); e.w32(vv + 4, 0); e.w32(vv + 8, 0); }
        e.call(kVariantInt, var, {e.r32(e.r32(vi + 4) + 4 * i)});
        e.call(kVariantVecPush, vv, {var});
        e.call(kVariantDtor, var);
        e.call(kVariantNumber, var, {k::FldCopy(e.r32(e.r32(vf + 4) + 4 * i))});
        e.call(kVariantVecPush, vv, {var});
        e.call(kVariantDtor, var);
        const u32 host = e.r32(e.r32(kLuaHostHolder) + 0x1A08);
        e.call(kLuaCallNamedTS, host, {0, e.r32(vs + 4) + 8 * i, vv, 0, 0xFFFFFFFFu});
        if (vv) { e.call(kVariantVecResize, vv, {0}); e.call(kCrtFree, 0, {e.r32(vv)}); e.call(kOpDelete, 0, {vv}); }
    }
    if (const u32 f = e.r32(vf + 4)) e.call(kOpDelete, 0, {f});
    if (const u32 g = e.r32(vi + 4)) e.call(kOpDelete, 0, {g});
    if (const u32 s = e.r32(vs + 4)) {
        const u32 l = e.r32(vs + 8);
        for (u32 p = s; p != l; p += 8)
            if (const u32 ptr = e.r32(p + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {ptr, e.r32(p) + 1, 1}); }
        e.call(kOpDelete, 0, {s});
    }
    e.release(mk);
}

// ---- InputSettings: binding conflicts. Keys (device / input names) are native strings {len, char*}: InputKeyEq (ci_input2.h).
// 00552250 thiscall(vec16) -> eax: element count of a VC8 vector of 16-byte elements (+4 first, +8 last), 0 when unallocated
template <class E> u32 Vec16Count_552250(E& e, u32 v) { const u32 f = e.r32(v + 4); return f ? u32(i32(e.r32(v + 8) - f) >> 4) : 0; }
// 0048F230 thiscall(bitRef {cont, word*, bit}) -> al: bit value ((1 << (bit & 31)) & *word) != 0. Range asserts not mirrored.
template <class E> u32 BitRefGet_48F230(E& e, u32 it) { return (e.r32(e.r32(it + 4)) >> (e.r32(it + 8) & 31)) & 1u; }
// 0048D3B0 thiscall(bitIter {cont, word*, bit}, n) ret 4 -> eax iter: advance by n bits (n < 0 and bit < -n: step words back).
template <class E> u32 BitIterAdvance_48D3B0(E& e, u32 it, u32 n) {
    if (!n) return it;
    const u32 off = e.r32(it + 8);
    if (i32(n) < 0 && off < 0u - n) {
        const u32 a = off + n;
        const u32 back = ((0xFFFFFFFFu - a) >> 5) * 4;
        e.w32(it + 4, e.r32(it + 4) + (uint32_t(-4) - back)); e.w32(it + 8, a & 31);
    } else {
        const u32 a = off + n;
        e.w32(it + 4, e.r32(it + 4) + (a >> 5) * 4); e.w32(it + 8, a & 31);
    }
    return it;
}
enum : u32 {
    kDeviceMapIndex = ::game::exe::fn::inputSettings::ofDevice, kDescMapIndex = ::game::exe::fn::script::STL_DescriptorVectorMap_Index_N28_006A45C0, kBitMapIndex = ::game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, kBitRefAt = ::game::exe::fn::shared::fn_48F930,
    kDwordVecPush = ::game::exe::fn::other::fn_442190, kStrConcat = ::game::exe::fn::other::BSP_NativeString_Concat, kStrConflictClose = ::game::exe::var::rdata::rdata_CF81D8, kStrConflictOpen = int(::game::exe::var::rdata::rdata_CF81D0)
};
// 006AAC50 thiscall(settings, devKey*, inKey*, descIdx, outMsg*) ret 10h -> al: 1 when the binding (dev, in) descriptor descIdx
//  conflicts with another binding of the same action group (or settings +50h set). Steps (exe order):
//  devEnt = map(+8)[dev]; elem = descs(devEnt +0Ch)[in][descIdx] (20 B; type -1 = unbound -> 0); bit = bits(devEnt +6Ch)[in][descIdx].
//  A) first action i (vector +34h, 16 B) with a binding whose keys are (dev, in); none -> 0.
//  B) group = {i} + partners of i from the pair list +44h (each entry: dword vector {a, b}).
//  C) isAxis = IsInAxisPair(dev, in); for every action of the group, every binding (keys k0, k1), descriptors d = 0, 1:
//     skip unbound; for d == descIdx skip the binding itself (k0 == dev and k1 == in), and when isAxis and k0 == dev and both in and
//     k1 are halves of one axis pair of devEnt (+5Ch) skip type 1 code >= 8 / type 2 code >= 3Ch; conflict when type, +4 and +0Ch
//     equal elem's and the descriptor's bit equals bit. outMsg = k1 + "|. (|" + k0 + "|.)|".
//  Checked-iterator asserts (0BF6713) are not mirrored (consistent containers only).
template <class E> u32 InputSettingsFindBindingConflict_6AAC50(E& e, u32 st, u32 dev, u32 in, u32 di, u32 outMsg, u32 candidate = 0, bool reversed = false) {
    if (e.r8(st + 0x50)) return 1;
    const u32 mk = e.mark();
    const u32 ref = e.local(16), V = e.local(16), fv = e.local(4), bit = e.local(16);
    const u32 s1 = e.local(8), s2 = e.local(8), t1 = e.local(8), t2 = e.local(8), t3 = e.local(8);
    const u32 devEnt = e.call(kDeviceMapIndex, st + 8, {dev});
    // Test a pending key before the setter can change either half of an axis.
    u32 elem = candidate;
    u32 qbit = reversed;
    if (!candidate) {
        const u32 dvec = e.call(kDescMapIndex, devEnt + 0xC, {in});
        elem = e.r32(dvec + 4) + di * 20;
        if (e.r32(elem) == 0xFFFFFFFFu) { e.release(mk); return 0; }
        const u32 bv = e.call(kBitMapIndex, devEnt + 0x6C, {in});
        const u32 rp = e.call(kBitRefAt, bv, {ref, di});
        qbit = BitRefGet_48F230(e, rp) & 0xFF;
    }
    u32 found = 0xFFFFFFFFu;
    for (u32 i = 0; found == 0xFFFFFFFFu; ++i) {
        const u32 f = e.r32(st + 0x34);
        if (!f || i >= u32(i32(e.r32(st + 0x38) - f) >> 4)) { e.release(mk); return 0; }
        const u32 A = f + i * 16;
        if (!Vec16Count_552250(e, A)) continue;
        for (u32 j = 0;;) {
            const u32 keys = e.r32(e.r32(A + 4) + j * 16 + 4);
            if (InputKeyEq(e, dev, keys) && InputKeyEq(e, in, keys + 8)) { found = i; break; }
            if (++j >= Vec16Count_552250(e, A)) break;
        }
    }
    e.w32(V + 4, 0); e.w32(V + 8, 0); e.w32(V + 0xC, 0); e.w32(fv, found);
    e.call(kDwordVecPush, V, {fv});
    for (u32 kk = 0;; ++kk) {
        const u32 f = e.r32(st + 0x44);
        if (!f || kk >= u32(i32(e.r32(st + 0x48) - f) >> 4)) break;
        const u32 w = e.r32(f + kk * 16 + 4);
        if (e.r32(w) == found) e.call(kDwordVecPush, V, {w + 4});
        else if (e.r32(w + 4) == found) e.call(kDwordVecPush, V, {w});
    }
    const bool isAxis = u8(InputSettingsIsInAxisPair_6A9F70(e, st, dev, in)) != 0;
    for (u32 m = 0;; ++m) {
        const u32 vfst = e.r32(V + 4);
        if (!vfst) { e.release(mk); return 0; }
        if (m >= u32(i32(e.r32(V + 8) - vfst) >> 2)) { e.call(kOpDelete, 0, {vfst}); e.release(mk); return 0; }
        const u32 A = e.r32(st + 0x34) + e.r32(vfst + 4 * m) * 16;
        if (!Vec16Count_552250(e, A)) continue;
        for (u32 j = 0;;) {
            const u32 keys = e.r32(e.r32(A + 4) + j * 16 + 4), k1 = keys + 8;
            const bool dm = InputKeyEq(e, dev, keys), im = InputKeyEq(e, in, k1);
            bool ax = false;
            if (isAxis && dm) {
                for (u32 p = e.r32(devEnt + 0x60); p != e.r32(devEnt + 0x64); p += 16) {
                    const u32 pk = e.r32(p + 4);
                    if (!InputKeyEq(e, in, pk) && !InputKeyEq(e, in, pk + 8)) continue;
                    if (InputKeyEq(e, k1, pk) || InputKeyEq(e, k1, pk + 8)) { ax = true; break; }
                }
            }
            for (u32 d = 0; d < 2; ++d) {
                const u32 de = e.call(kDeviceMapIndex, st + 8, {keys});
                const u32 D = e.r32(e.call(kDescMapIndex, de + 0xC, {k1}) + 4) + d * 20;
                const u32 t = e.r32(D);
                if (t == 0xFFFFFFFFu) continue;
                if (d == di) {
                    if (dm && im) continue;
                    if (ax && ((t == 1 && e.r32(D + 0xC) >= 8) || (t == 2 && e.r32(D + 0xC) >= 0x3C))) continue;
                }
                if (t != e.r32(elem) || e.r32(D + 4) != e.r32(elem + 4) || e.r32(D + 0xC) != e.r32(elem + 0xC)) continue;
                const u32 b2 = e.call(kBitMapIndex, e.call(kDeviceMapIndex, st + 8, {keys}) + 0x6C, {k1});
                e.w32(bit, b2); e.w32(bit + 4, e.r32(b2 + 8)); e.w32(bit + 8, 0);
                BitIterAdvance_48D3B0(e, bit, d);
                if (((e.r32(e.r32(bit + 4)) >> (e.r32(bit + 8) & 31)) & 1u) != qbit) continue;
                // conflict
                if (outMsg) {
                    e.w32(s1, 0); e.w32(s1 + 4, 0); e.call(kStrResize, s1, {4, 1});
                    if (const u32 p = e.r32(s1 + 4)) e.call(kMemmove, 0, {p, kStrConflictClose, e.r32(s1) + 1});
                    e.w32(s2, 0); e.w32(s2 + 4, 0); e.call(kStrResize, s2, {5, 1});
                    const u32 p2 = e.r32(s2 + 4);
                    if (p2) e.call(kMemmove, 0, {p2, kStrConflictOpen, e.r32(s2) + 1});
                    const u32 r1 = e.call(kStrConcat, k1, {t1, s2});
                    const u32 r2 = e.call(kStrConcat, r1, {t2, keys});
                    const u32 r3 = e.call(kStrConcat, r2, {t3, s1});
                    if (outMsg != r3) {
                        e.call(kStrResize, outMsg, {e.r32(r3), 1});
                        if (e.r32(r3)) e.call(kMemmove, 0, {e.r32(outMsg + 4), e.r32(r3 + 4), e.r32(outMsg)});
                    }
                    for (u32 s : {t3, t2, t1})
                        if (const u32 p = e.r32(s + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p, e.r32(s) + 1, 1}); }
                    if (p2) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p2, e.r32(s2) + 1, 1}); }
                    if (const u32 p = e.r32(s1 + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p, e.r32(s1) + 1, 1}); }
                }
                if (const u32 f = e.r32(V + 4)) e.call(kOpDelete, 0, {f});
                e.release(mk);
                return 1;
            }
            if (++j >= Vec16Count_552250(e, A)) break;
        }
    }
}

// ---- ControlBindingScreen (UI). Gui calls stay exe calls (widgets, listbox, scroller).
enum : u32 {
    kGuiResolvedPos = ::game::exe::fn::widget::place, kGuiGetSize = ::game::exe::fn::hud::BSP_GuiWidget_GetSize, kListItem = ::game::exe::fn::other::STL_inst_00a9be00, kListGetSel = ::game::exe::fn::listbox::selectedRow, kListFirstItem = ::game::exe::fn::other::STL_inst_00425e50,
    kScrollTowardStart = ::game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, kScrollTowardEnd = ::game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, kListSelectSilent = ::game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently, kCbsRefreshSelected = int(::game::exe::fn::camera::BSP_ControlBindingScreen_RefreshSelectedBinding)
};
// 0055CEC0 thiscall(screen, bool keepSelection) ret 4 -> al. Listbox [+20h] (count +104h), clip widget [+218h].
//  Top-left = resolved pos - size * anchor(+18h/+1Ch). Item i visible when top_i > clip top and clip top + clip h > top_i + h_i;
//  item vt +60h(visible). +21Ch / +220h = first / last visible (start: count / 0). Then, when +1E8h, +1C0h and the argument are 0:
//  selection above / below the visible range scrolls the scroller (+1A0h) by the first item's height -> 1. Otherwise move the
//  selection to the first / last visible row, skipping rows with +77h set (towards the inside), select silently, refresh -> 1.
template <class E> u32 CbsScrollToSelection_55CEC0(E& e, u32 s, u32 keep) {
    const u32 mk = e.mark();
    const u32 P = e.local(8), Q = e.local(8);
    const u32 lb = e.r32(s + 0x20);
    e.w32(s + 0x21C, e.r32(lb + 0x104)); e.w32(s + 0x220, 0);
    e.call(kGuiResolvedPos, e.r32(s + 0x218), {P});
    const u32 csz = e.call(kGuiGetSize, e.r32(s + 0x218));
    const float csx = e.rf(csz), csy = e.rf(csz + 4);
    const u32 cw = e.r32(s + 0x218);
    const float ax = e.rf(cw + 0x18), ay = e.rf(cw + 0x1C);
    e.wf(P, float(double(e.rf(P)) - double(csx) * ax));
    const float p0y = float(double(e.rf(P + 4)) - double(csy) * ay);
    e.wf(P + 4, p0y);
    for (i32 i = 0; i < i32(e.r32(lb + 0x104)); ++i) {
        const u32 w = e.call(kListItem, lb, {u32(i)});
        e.call(kGuiResolvedPos, w, {Q});
        const u32 z = e.call(kGuiGetSize, w);
        const float sx = e.rf(z), sy = e.rf(z + 4);
        e.wf(Q, float(double(e.rf(Q)) - double(sx) * e.rf(w + 0x18)));
        const float qy = float(double(e.rf(Q + 4)) - double(sy) * e.rf(w + 0x1C));
        e.wf(Q + 4, qy);
        u32 vis = 0;
        if (qy > p0y && double(p0y) + csy > double(sy) + qy) {
            vis = 1;
            if (i < i32(e.r32(s + 0x21C))) e.w32(s + 0x21C, u32(i));
            else if (i > i32(e.r32(s + 0x220))) e.w32(s + 0x220, u32(i));
        }
        e.v(w, 0x60, {vis});
    }
    auto done = [&](u32 r) { e.release(mk); return r; };
    if (!e.r8(s + 0x1E8) && !e.r32(s + 0x1C0) && !u8(keep)) {
        if (i32(e.call(kListGetSel, lb)) != -1 && i32(e.call(kListGetSel, lb)) < i32(e.r32(s + 0x21C))) {
            const u32 z = e.call(kGuiGetSize, e.call(kListFirstItem, lb));
            e.call(kScrollTowardStart, s + 0x1A0, {k::FldCopy(e.r32(z + 4))});
            return done(1);
        }
        if (i32(e.call(kListGetSel, lb)) != -1 && i32(e.call(kListGetSel, lb)) > i32(e.r32(s + 0x220))) {
            const u32 z = e.call(kGuiGetSize, e.call(kListFirstItem, lb));
            e.call(kScrollTowardEnd, s + 0x1A0, {k::FldCopy(e.r32(z + 4))});
            return done(1);
        }
        return done(0);
    }
    i32 idx = 0;
    if (i32(e.call(kListGetSel, lb)) != -1 && (idx = i32(e.r32(s + 0x21C)), i32(e.call(kListGetSel, lb)) < idx)) {
        if (e.r8(e.call(kListItem, lb, {u32(idx)}) + 0x77))
            do ++idx; while (e.r8(e.call(kListItem, lb, {u32(idx)}) + 0x77));
    } else if (i32(e.call(kListGetSel, lb)) != -1 && (idx = i32(e.r32(s + 0x220)), i32(e.call(kListGetSel, lb)) > idx)) {
        if (e.r8(e.call(kListItem, lb, {u32(idx)}) + 0x77))
            do --idx; while (e.r8(e.call(kListItem, lb, {u32(idx)}) + 0x77));
    } else {
        return done(0);
    }
    if (idx == -1) return done(0);
    e.call(kListSelectSilent, lb, {u32(idx)});
    e.call(kCbsRefreshSelected, s);
    e.w32(s + 0x224, u32(idx));
    return done(1);
}

// ---- camera children (round 3)
// 004F9B30 fastcall(out, a*; b*) ret 4 -> eax out: out = a x b, each component one x87 expression rounded to float
template <class E> u32 Cross_4F9B30(E& e, u32 out, u32 pa, u32 pb) {
    const V3 a = e.rv(pa), b = e.rv(pb);
    const Reg r;
    const float x = float(r(r(double(a.y) * b.z) - r(double(a.z) * b.y))), y = float(r(r(double(a.z) * b.x) - r(double(a.x) * b.z))), z = float(r(r(double(a.x) * b.y) - r(double(a.y) * b.x)));
    e.wf(out, x); e.wf(out + 4, y); e.wf(out + 8, z); return out;
}
// 0042CF10 stdcall(x) ret 4 -> st0: x > 1 -> [CE3C64] (pi/2), -1 > x -> [CE3CCC] (-pi/2); else
//  2 * atan(x / (sqrt(1 - x*x) + 1)) with float roundings after x*x, 1 - xx, sqrt, the division, atan and the doubling.
template <class E> float AsinClamped_42CF10(E& e, float x) {
    if (x > 1.0f) return e.rf(int(::game::exe::var::rdata::rdata_CE3C64));
    if (-1.0f > x) return e.rf(int(::game::exe::var::rdata::rdata_CE3CCC));
    const float xx = x * x, s = 1.0f - xx, r = float(std::sqrt(double(s)));
    const float q = float(double(x) / Reg()(double(r) + 1.0));
    const float t = float(std::atan(double(q)));
    return t + t;
}
// 0042D2E0 fastcall(m, float* pitch; float* yaw, float* roll) ret 8: rows 0..2 copied and NormalizeWithFloor'ed (0042B260),
//  pitch = -AsinClamped(r2.y); c = cos(pitch); |c| > 1e-4: roll = atan2(r0.y / c, r1.y / c), yaw = atan2(r2.x / c, r2.z / c)
//  (quotients rounded to float); else roll = 0, yaw = atan2(r1.x, r0.x). Every result rounded to float.
template <class E> void ExtractAngles_42D2E0(E& e, u32 m, u32 pitch, u32 yaw, u32 roll) {
    const u32 mk = e.mark();
    const u32 r0 = e.local(16), r1 = e.local(16), r2 = e.local(16);
    e.wv(r0, e.rv(m)); e.wv(r1, e.rv(m + 0x10)); e.wv(r2, e.rv(m + 0x20));
    NormalizeWithFloor_42B260(e, r0); NormalizeWithFloor_42B260(e, r1); NormalizeWithFloor_42B260(e, r2);
    const float p = -AsinClamped_42CF10(e, e.rf(r2 + 4));
    e.wf(pitch, p);
    const float c = float(std::cos(double(p)));
    if (double(std::fabs(c)) > rd(e, int(::game::exe::var::rdata::rdata_D7A268))) {
        const float a = float(double(e.rf(r0 + 4)) / c), b = float(double(e.rf(r1 + 4)) / c);
        e.wf(roll, float(std::atan2(double(a), double(b))));
        const float u = float(double(e.rf(r2)) / c), w = float(double(e.rf(r2 + 8)) / c);
        e.wf(yaw, float(std::atan2(double(u), double(w))));
    } else {
        e.wf(roll, 0.0f);
        e.wf(yaw, float(std::atan2(double(e.rf(r1)), double(e.rf(r0)))));
    }
    e.release(mk);
}
// 0085DC80 thiscall(m) ret 0: forward row (+20h) normalised (1/|f| or 0); d = up(+10h).f. |d| > 0.999: right(+0) -= f * (f.right),
//  normalise, up = -(right x f), normalise. Else: up -= f * d, normalise, right = up x f, normalise. (Normalize_419510 / Cross_4F9B30.)
template <class E> void OrthonormalizeBasisRows_85DC80(E& e, u32 m) {
    const u32 mk = e.mark();
    const u32 tmp = e.local(16);
    const u32 fw = m + 0x20, up = m + 0x10;
    const float l = Length_419440(e, fw), inv = l > 0.0f ? float(1.0 / double(l)) : 0.0f;
    const V3 f0 = e.rv(fw);
    e.wv(fw, {f0.x * inv, f0.y * inv, inv * f0.z});
    const V3 f = e.rv(fw), u = e.rv(up);
    const Reg rg;
    const float d = float(rg(rg(rg(double(u.y) * f.y) + rg(double(u.x) * f.x)) + rg(double(u.z) * f.z)));
    auto copyBack = [&](u32 dst, u32 src) { for (u32 o = 0; o < 12; o += 4) e.w32(dst + o, k::FldCopy(e.r32(src + o))); };
    if (double(std::fabs(d)) > rd(e, int(::game::exe::var::rdata::rdata_D0D0A0))) {
        const V3 r = e.rv(m);
        const float d2 = float((double(f.y) * r.y + double(f.x) * r.x) + double(f.z) * r.z);
        e.wv(m, {r.x - f.x * d2, r.y - f.y * d2, r.z - d2 * f.z});
        copyBack(m, Normalize_419510(e, tmp, m));
        Cross_4F9B30(e, tmp, m, fw);
        const V3 c = e.rv(tmp);
        e.wv(up, {-0.0f - c.x, -0.0f - c.y, -0.0f - c.z});
        copyBack(up, Normalize_419510(e, tmp, up));
    } else {
        e.wv(up, {u.x - d * f.x, u.y - f.y * d, u.z - d * f.z});
        copyBack(up, Normalize_419510(e, tmp, up));
        Cross_4F9B30(e, tmp, up, fw);
        for (u32 o = 0; o < 12; o += 4) e.w32(m + o, e.r32(tmp + o));
        copyBack(m, Normalize_419510(e, tmp, m));
    }
    e.release(mk);
}

enum : u32 { kEntityRefreshWorld = ::game::exe::fn::entity::refreshWorld, kCameraRefToWorld = int(::game::exe::fn::camera::BSP_CameraRef_TransformToWorld) };
// 0042DCD0 thiscall(mover, float rateScale, bool addTargetYaw) ret 8 -> al: CameraMover focus on a target.
//  No target object (+3ACh) or +3D4h <= 0, or "follow entity" (+3D8h) without entity (+3C4h; then +3D4h = -1, +3D8h = 0):
//  offsets +3E0h/+3E4h = 0 -> 0. Else T = entity world pos (+FCh) or +3C8h; D = T - mover pos; yaw = WrapSub(atan2(D.z, D.x), pi/2)
//  (+ target yaw from ExtractAngles(target +CCh) when the flag is set); TurnToward(WrapAdd(yaw, +3E0h),
//  rate, WrapAdd(AsinClamped(norm(D).y), +3E4h), rate) with rate = float(+3DCh * rateScale) -> 1.
template <class E> u32 MoverUpdateFocus_42DCD0(E& e, u32 m, float scale, u32 addYaw) {
    if (!e.r32(m + 0x3AC) || 0.0f >= e.rf(m + 0x3D4)) { e.wf(m + 0x3E0, 0.0f); e.wf(m + 0x3E4, 0.0f); return 0; }
    const u8 follow = e.r8(m + 0x3D8);
    if (follow && !e.r32(m + 0x3C4)) {
        e.wf(m + 0x3D4, -1.0f); e.w8(m + 0x3D8, 0);
        e.wf(m + 0x3E0, 0.0f); e.wf(m + 0x3E4, 0.0f); return 0;
    }
    V3 T = e.rv(m + 0x3C8);
    if (follow) {
        const u32 ent = e.r32(m + 0x3C4);
        if (!e.r8(ent + 0xC8)) e.call(kEntityRefreshWorld, ent);
        T = e.rv(ent + 0xFC);
    }
    if (!e.r8(m + 0xC8)) e.call(kEntityRefreshWorld, m);
    const u32 mk = e.mark();
    const u32 D = e.local(16), N = e.local(16), op = e.local(4), oy = e.local(4), orl = e.local(4);
    const V3 d = {T.x - e.rf(m + 0xFC), T.y - e.rf(m + 0x100), T.z - e.rf(m + 0x104)};
    e.wv(D, d);
    float yaw = k::WrapSub(float(std::atan2(double(d.z), double(d.x))), e.rf(int(::game::exe::var::rdata::rdata_CE3C64)));
    if (u8(addYaw)) {
        if (const u32 t = e.r32(m + 0x3AC)) {
            if (!e.r8(t + 0xC8)) e.call(kEntityRefreshWorld, t);
            ExtractAngles_42D2E0(e, t + 0xCC, op, oy, orl);
            yaw = k::WrapAdd(yaw, e.rf(oy));
        }
    }
    Normalize_419510(e, N, D);
    const float ny = e.rf(N + 4);
    const float Y = k::WrapAdd(yaw, e.rf(m + 0x3E0));
    const float P = k::WrapAdd(AsinClamped_42CF10(e, ny), e.rf(m + 0x3E4));
    const float rate = float(double(e.rf(m + 0x3DC)) * scale);
    MoverTurnToward_42C750(e, m, Y, rate, P, rate);
    e.release(mk);
    return 1;
}
// 00796F40 thiscall(pathRecord, entity) ret 4: entity released. Reference entity (+14h): +18h = CameraRefToWorld(this, out, 1);
//  mode +48h 3 -> +28h = +28h * entity world (+CCh), mode 2; mode 5 -> +34h += pitch, +38h += yaw (ExtractAngles), mode 4; +14h = 0.
//  Look-at entity (+24h): mode 1 -> +28h = entity world pos (+FCh), mode 2; +24h = 0.
template <class E> void CameraPathRecordOnEntityReleased_796F40(E& e, u32 r, u32 ent) {
    const u32 mk = e.mark();
    const u32 tmp = e.local(16), a1 = e.local(4), a2 = e.local(4);
    if (ent == e.r32(r + 0x14)) {
        const u32 w = e.call(kCameraRefToWorld, r, {tmp, 1});
        for (u32 o = 0; o < 12; o += 4) e.w32(r + 0x18 + o, k::FldCopy(e.r32(w + o)));
        const u32 mode = e.r32(r + 0x48);
        if (mode == 3) {
            const u32 x = e.r32(r + 0x14);
            if (!e.r8(x + 0xC8)) e.call(kEntityRefreshWorld, x);
            TransformAffinePoint_4142E0(e, r + 0x28, tmp, x + 0xCC);
            for (u32 o = 0; o < 12; o += 4) e.w32(r + 0x28 + o, e.r32(tmp + o));
            e.w32(r + 0x48, 2);
        } else if (mode == 5) {
            const u32 x = e.r32(r + 0x14);
            if (!e.r8(x + 0xC8)) e.call(kEntityRefreshWorld, x);
            ExtractAngles_42D2E0(e, x + 0xCC, tmp, a1, a2);
            e.wf(r + 0x34, e.rf(r + 0x34) + e.rf(tmp));
            e.w32(r + 0x48, 4);
            e.wf(r + 0x38, e.rf(r + 0x38) + e.rf(a1));
        }
        e.w32(r + 0x14, 0);
    }
    const u32 look = e.r32(r + 0x24);
    if (ent == look) {
        if (e.r32(r + 0x48) == 1) {
            if (!e.r8(look + 0xC8)) e.call(kEntityRefreshWorld, look);
            for (u32 o = 0; o < 12; o += 4) e.w32(r + 0x28 + o, k::FldCopy(e.r32(look + 0xFC + o)));
            e.w32(r + 0x48, 2);
        }
        e.w32(r + 0x24, 0);
    }
    e.release(mk);
}

enum : u32 { kScrollerSetAutoScroll = ::game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, kScrollerEndThumbDrag = int(::game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag) };
// 005539E0 thiscall(screen, widget) ret 4: widget released. Screen state +15Ch == 3 -> nothing. Widget type (vt +5Ch, asked again
//  before every test as the exe does): 10h / 2 -> nothing; 3 -> vt +4Ch(+D4h ? 0.5 : 1.0); else scroller (+194h): widgets +1F8h /
//  +1F4h -> SetAutoScroll(0, 0.0, 0), +200h -> EndThumbDrag; type 6 -> vt +88h(+D4h != 0, 0, 1.0); type 12h -> vt +84h(+D4h != 0).
template <class E> void CbsOnWidgetReleased_5539E0(E& e, u32 s, u32 w) {
    if (e.r32(s + 0x15C) == 3) return;
    if (e.v(w, 0x5C) == 0x10) return;
    if (e.v(w, 0x5C) == 2) return;
    if (e.v(w, 0x5C) == 3) { e.v(w, 0x4C, {e.r32(e.r8(w + 0xD4) ? int(::game::exe::var::rdata::rdata_CE3800) : int(::game::exe::var::rdata::rdata_D7A24C))}); return; }
    if (w == e.r32(s + 0x1F8) || w == e.r32(s + 0x1F4)) e.call(kScrollerSetAutoScroll, s + 0x194, {0, bf(0.0f), 0});
    else if (w == e.r32(s + 0x200)) e.call(kScrollerEndThumbDrag, s + 0x194);
    if (e.v(w, 0x5C) == 6) { e.v(w, 0x88, {u32(e.r8(w + 0xD4) != 0), 0, bf(1.0f)}); return; }
    if (e.v(w, 0x5C) == 0x12) e.v(w, 0x84, {u32(e.r8(w + 0xD4) != 0)});
}
enum : u32 { kGuiPointerMgr = ::game::exe::var::inputDevices, kStrAssign = ::game::exe::fn::other::BSP_NativeString_Assign, kStrConcatInt = ::game::exe::fn::other::BSP_NativeString_ConcatInt, kGuiFindChild = ::game::exe::fn::widget::findChild,
             kGuiContainsPointer = ::game::exe::fn::menu::pointerIsOver, kStrIconSuffix = ::game::exe::var::text::Icon, kStrSlider0 = int(::game::exe::var::text::slider0) };
// 005F2290 thiscall(row) -> eax: slider row hit test. Pointer = first entry of vector [F8BBF4]+90h (none -> 0); row type
//  (vt +5Ch) must be 2 and pointer vt +20h(0) true. Child i = "slider0" + i + "_Icon" (i = 1..9) under the pointer
//  (FindChildByName(name, 1), ContainsPointer); state = child vt +94h (16 bit): 0 -> i != 1; 1 -> (i != 9 ? -1 : 0);
//  else -> i == 1 ? -1 : (i == 9). No child hit -> 0.
template <class E> u32 CbsSliderValueFromRow_5F2290(E& e, u32 row) {
    const u32 g = e.r32(kGuiPointerMgr);
    u32 ptr = 0;
    { const u32 f = e.r32(g + 0x94); if (f && (i32(e.r32(g + 0x98) - f) >> 2)) ptr = e.r32(f); }
    if (e.v(row, 0x5C) != 2 || !ptr) return 0;
    if (!e.vb(ptr, 0x20, {0})) return 0;
    const u32 mk = e.mark();
    const u32 sIcon = e.local(8), sSl = e.local(8), t1 = e.local(8), t2 = e.local(8);
    u32 i = 1, child = 0;
    for (;; ++i) {
        if (i > 9) { e.release(mk); return 0; }
        e.call(kStrAssign, sIcon, {kStrIconSuffix});
        const u32 a = e.call(kStrAssign, sSl, {kStrSlider0});
        const u32 c1 = e.call(kStrConcatInt, a, {t1, i});
        const u32 c2 = e.call(kStrConcat, c1, {t2, sIcon});
        child = e.call(kGuiFindChild, row, {c2, 1});
        for (u32 s : {t2, t1, sSl, sIcon})
            if (const u32 p = e.r32(s + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p, e.r32(s) + 1, 1}); }
        if (u8(e.call(kGuiContainsPointer, child))) break;
    }
    e.release(mk);
    const u16 st = u16(e.v(child, 0x94));
    if (st == 0) return i != 1;
    if (u16(e.v(child, 0x94)) == 1) return i != 9 ? 0xFFFFFFFFu : 0;
    if (i == 1) return 0xFFFFFFFFu;
    return i == 9;
}

enum : u32 { kGuiMgrGetOrCreate = ::game::exe::fn::gui::managerOf, kGuiRemoveDestroyPage = ::game::exe::fn::gui::removePage, kFrontEndScreenDestruct = int(::game::exe::fn::weaponGroups::endScreen) };
// 00555820 thiscall(screen) ret 0: destructor. vtables (CEE524 / CEE510 / CEE4F0), GUI pages +14h and +18h removed and destroyed,
//  strings +184h and +3Ch freed (pool blocks len+1), +8 vtable CEB0FC, then FrontEndScreen destructor.
template <class E> void CbsDestruct_555820(E& e, u32 s) {
    e.w32(s, int(::game::exe::var::rdata::rdata_CEE524)); e.w32(s + 8, int(::game::exe::var::rdata::rdata_CEE510)); e.w32(s + 0xC, int(::game::exe::var::rdata::rdata_CEE4F0));
    e.call(kGuiRemoveDestroyPage, e.call(kGuiMgrGetOrCreate, s), {e.r32(s + 0x14)});
    e.call(kGuiRemoveDestroyPage, e.call(kGuiMgrGetOrCreate, 0), {e.r32(s + 0x18)});
    for (u32 o : {0x184u, 0x3Cu})
        if (const u32 p = e.r32(s + o + 4)) { const u32 pool = e.call(kPoolGet, 0); e.call(kPoolReturn, pool, {p, e.r32(s + o) + 1, 1}); }
    e.w32(s + 8, int(::game::exe::vtable::ListListener));
    e.call(kFrontEndScreenDestruct, s);
}

// shared tail of 00433800 / 00433CB0 (inlined twice in the exe): F = M fwd row, H = NormalizeWithFloor(ship r2.x, 0, ship r2.z)
//  in a local, P1 = H (H.F), P2 = Up (Up.F), R = F - (P2 + P1); g = GameSettings +454h;
//  offset = (R * (g * prof+540h) + P2 * (prof+544h * g)) + P1 * (g * prof+53Ch). Single float ops, dots in one x87 expression.
template <class E> V3 SubCamPlaceOffset(E& e, u32 c, u32 prof, u32 M, u32 Hl) {
    const V3 F = e.rv(M + 0x20);
    const u32 s = e.r32(c + 0x3AC);
    if (!e.r8(s + 0xC8)) e.call(kEntityRefreshWorld, s);
    e.w32(Hl, k::FldCopy(e.r32(s + 0xEC))); e.w32(Hl + 8, k::FldCopy(e.r32(s + 0xF4))); e.wf(Hl + 4, 0.0f);
    NormalizeWithFloor_42B260(e, Hl);
    const V3 Hh = e.rv(Hl);
    const Reg r;
    const float dot = float(r(r(r(double(Hh.x) * F.x) + r(double(Hh.y) * F.y)) + r(double(Hh.z) * F.z)));
    V3 P1 = {Hh.x * dot, Hh.y * dot, Hh.z * dot};
    const V3 U = e.rv(kWorldUp);
    const float d2 = float(r(r(r(double(U.x) * F.x) + r(double(U.y) * F.y)) + r(double(F.z) * U.z)));
    V3 P2 = {U.x * d2, U.y * d2, d2 * U.z};
    V3 Rv = F - (P2 + P1);
    const float g = e.rf(e.call(kGameSettings, 0) + 0x454);
    const float s1 = g * e.rf(prof + 0x53C);
    P1 = {P1.x * s1, P1.y * s1, s1 * P1.z};
    const float s2 = e.rf(prof + 0x544) * g;
    P2 = {P2.x * s2, P2.y * s2, s2 * P2.z};
    const float s3 = g * e.rf(prof + 0x540);
    Rv = {Rv.x * s3, Rv.y * s3, s3 * Rv.z};
    return (Rv + P2) + P1;
}
// 00433800 thiscall(subCam, unused) ret 4: surfaced placement. Ship [+3ACh] (profile [ship+538h]); M = +2B8h.
//  pos.xz = ship pos (or F87574 without ship), pos.y = ship y - float(float(ship r2.y * prof+A0h) * 0.3) + prof+538h.
//  M rows: fwd = (ship r2.x, 0, ship r2.z), up = (0, 1, 0), Orthonormalize; M = RotY(-yaw +384h) * M; pitch +388h < 0: M = RotX(-pitch) * M.
//  F = M fwd, H = NormalizeWithFloor(ship r2.x, 0, r2.z); P1 = H (H.F), P2 = Up(F8758C) (Up.F), R = F - (P2 + P1);
//  g = GameSettings +454h: offset = (R * g*prof+540h + P2 * prof+544h*g) + P1 * g*prof+53Ch; pos -= offset;
//  pitch >= 0: M = RotX(-pitch) * M. +2E8h = pos, +404h = 0.
template <class E> void SubCamPlaceSurfaced_433800(E& e, u32 c, u32 unused) {
    (void)unused;
    const u32 ship = e.r32(c + 0x3AC), prof = e.r32(ship + 0x538);
    auto fresh = [&](u32 x) { if (!e.r8(x + 0xC8)) e.call(kEntityRefreshWorld, x); return x; };
    u32 pp = ::game::exe::var::nowhere;
    if (ship) { fresh(ship); pp = ship + 0xFC; }
    float px = e.rf(pp), pz = e.rf(pp + 8);
    u32 s = fresh(e.r32(c + 0x3AC));
    const float k1 = float(double(e.rf(s + 0xF0)) * e.rf(prof + 0xA0));
    const float k2 = float(double(k1) * rd(e, int(::game::exe::var::rdata::rdata_CE3DC8)));
    s = fresh(e.r32(c + 0x3AC));
    const float t0 = float(double(e.rf(s + 0x100)) - k2);
    float py = float(double(t0) + e.rf(prof + 0x538));
    s = fresh(e.r32(c + 0x3AC));
    const u32 M = c + 0x2B8;
    e.w32(M + 0x20, e.r32(s + 0xEC)); e.w32(M + 0x28, e.r32(s + 0xF4));
    e.wf(M + 0x24, 0.0f); e.wf(M + 0x10, 0.0f); e.wf(M + 0x14, 1.0f); e.wf(M + 0x18, 0.0f);
    OrthonormalizeBasisRows_85DC80(e, M);
    const u32 mk = e.mark();
    const u32 ang = e.local(4), R1 = e.local(64), A = e.local(64), O = e.local(64), Hl = e.local(16);
    auto premul = [&](bool rotY) {
        const u32 r = rotY ? MatRotY_B646E0(e, R1, ang) : MatRotX_B64640(e, R1, ang);
        MatCopy_4134F0(e, A, r);
        MatCopy_4134F0(e, M, MatMul_413920(e, A, O, M));
    };
    e.wf(ang, -0.0f - e.rf(c + 0x384)); premul(true);
    if (0.0f > e.rf(c + 0x388)) { e.wf(ang, -0.0f - e.rf(c + 0x388)); premul(false); }
    const V3 off = SubCamPlaceOffset(e, c, prof, M, Hl);
    px = px - off.x; py = py - off.y; pz = pz - off.z;
    if (!(e.rf(c + 0x388) < 0.0f) && !std::isnan(e.rf(c + 0x388))) { e.wf(ang, -0.0f - e.rf(c + 0x388)); premul(false); }
    e.wf(c + 0x2E8, px); e.wf(c + 0x2EC, py); e.wf(c + 0x2F0, pz); e.w8(c + 0x404, 0);
    e.release(mk);
}
// 00433CB0 thiscall(subCam, unused, bool storePitch) ret 8: submerged placement. pos = ship pos (or F87574);
//  p = max(pitch +388h, float(ship y / 50)) (NaN -> ship y / 50), stored to +388h when the flag is set. M as in 00433800 with
//  RotY(-yaw) then RotX(-p); pos -= SubCamPlaceOffset; y = min(y + min(prof+538h, 10), -3) (NaN -> 10 / -3). +2E8h = pos, +404h = 0.
template <class E> void SubCamPlaceSubmerged_433CB0(E& e, u32 c, u32 unused, u32 storePitch) {
    (void)unused;
    const u32 ship = e.r32(c + 0x3AC), prof = e.r32(ship + 0x538);
    auto fresh = [&](u32 x) { if (!e.r8(x + 0xC8)) e.call(kEntityRefreshWorld, x); return x; };
    u32 pp = ::game::exe::var::nowhere;
    if (ship) { fresh(ship); pp = ship + 0xFC; }
    float px = e.rf(pp), py = e.rf(pp + 4), pz = e.rf(pp + 8);
    u32 s = fresh(e.r32(c + 0x3AC));
    const float q = float(double(e.rf(s + 0x100)) / rd(e, int(::game::exe::var::rdata::rdata_CE3938)));
    const float pitch = e.rf(c + 0x388);
    const float p = pitch > q ? pitch : q;
    if (u8(storePitch)) e.wf(c + 0x388, p);
    s = fresh(e.r32(c + 0x3AC));
    const u32 M = c + 0x2B8;
    e.w32(M + 0x20, e.r32(s + 0xEC)); e.w32(M + 0x28, e.r32(s + 0xF4));
    e.wf(M + 0x24, 0.0f); e.wf(M + 0x10, 0.0f); e.wf(M + 0x14, 1.0f); e.wf(M + 0x18, 0.0f);
    OrthonormalizeBasisRows_85DC80(e, M);
    const u32 mk = e.mark();
    const u32 ang = e.local(4), R1 = e.local(64), A = e.local(64), O = e.local(64), Hl = e.local(16);
    e.wf(ang, -0.0f - e.rf(c + 0x384));
    MatCopy_4134F0(e, A, MatRotY_B646E0(e, R1, ang));
    MatCopy_4134F0(e, M, MatMul_413920(e, A, O, M));
    e.wf(ang, -0.0f - p);
    MatCopy_4134F0(e, A, MatRotX_B64640(e, R1, ang));
    MatCopy_4134F0(e, M, MatMul_413920(e, A, O, M));
    const V3 off = SubCamPlaceOffset(e, c, prof, M, Hl);
    px = px - off.x; py = py - off.y; pz = pz - off.z;
    const float p538 = e.rf(prof + 0x538);
    const float h = 10.0f > p538 ? p538 : 10.0f;
    py = h + py;
    const float y = -3.0f > py ? py : -3.0f;
    e.wf(c + 0x2EC, y); e.wf(c + 0x2E8, px); e.wf(c + 0x2F0, pz); e.w8(c + 0x404, 0);
    e.release(mk);
}

// ---- InputActionDeadlineMap (global std::map at E18A7Ch: head E18A80h, size E18A84h). In native64 this is a plain static map;
// the ports keep the exe's order for the hybrid hook.
enum : u32 { kDeadlineMap = ::game::exe::var::data::nextRepeatTimes, kTreeAllocBlank = ::game::exe::fn::other::STL_GameTree_AllocateBlank_004c27a0, kTreeEraseRange = ::game::exe::fn::other::STL_GameTree_EraseRange_N18_004D2000, kCrtAtexit = ::game::exe::fn::scene::atEnd,
             kDeadlineMapDestroy = int(::game::exe::fn::camera::BSP_InputActionDeadlineMap_StaticDestroy) };
// 00CC9E30 static initializer -> eax (atexit result): head = AllocateBlank(map), head isnil (+15h) = 1, left/parent/right = head,
//  size = 0, atexit(00CD9EC0).
template <class E> u32 DeadlineMapStaticInit_CC9E30(E& e) {
    e.w32(kDeadlineMap + 4, e.call(kTreeAllocBlank, kDeadlineMap));
    e.w8(e.r32(kDeadlineMap + 4) + 0x15, 1);
    { const u32 h = e.r32(kDeadlineMap + 4); e.w32(h + 4, h); }
    { const u32 h = e.r32(kDeadlineMap + 4); e.w32(h, h); }
    { const u32 h = e.r32(kDeadlineMap + 4); e.w32(h + 8, h); }
    e.w32(kDeadlineMap + 8, 0);
    return e.call(kCrtAtexit, 0, {kDeadlineMapDestroy});
}
// 00CD9EC0 static destructor: EraseRange(&ret, {map, head->left}, {map, head}), delete head, head = size = 0.
template <class E> void DeadlineMapStaticDestroy_CD9EC0(E& e) {
    const u32 mk = e.mark();
    const u32 ret = e.local(8);
    const u32 h = e.r32(kDeadlineMap + 4);
    e.call(kTreeEraseRange, kDeadlineMap, {ret, kDeadlineMap, e.r32(h), kDeadlineMap, h});
    e.call(kOpDelete, 0, {e.r32(kDeadlineMap + 4)});
    e.w32(kDeadlineMap + 4, 0); e.w32(kDeadlineMap + 8, 0);
    e.release(mk);
}
}  // namespace ci
