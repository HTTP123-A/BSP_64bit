// mr_rules4_spawn.h - mission_rules port turn 4, part "spawn" (coordinator, claude3 11/12/2026). CHUA THU trong game.
// 00948CC0 SpawnRequest_Construct, 009480B0 spawn_member_sort (std::sort introsort loop), 00941350 member count.
// Translated from capstone listings (asm/00948cc0_*.asm, tools/fdis.py 9480b0 941350); children stay in the exe.
#pragma once

namespace mr {

// 00941350 (thiscall, ret 0): vector<16-byte member> size = first ? (last - first) >> 4 (sar) : 0
template <class E>
u32 spawn_member_count_941350(E& e, u32 s) {
    const u32 f = e.r32(s + 4);
    if (!f) return 0;
    return (u32)((i32)(e.r32(s + 8) - f) >> 4);
}

// 009480B0 std::_Sort(first = ECX, last = EDX, ideal, pred) ret 8, 16-byte elements. Children in the exe:
// 9473B0 unguarded_partition (ecx = &pair out, edx = first, [last, pred], ret 8), 947680 insertion sort
// (ecx, edx, [pred], ret 4), 946570 make_heap (ecx, edx, [pred, 0, 0], ret 0Ch), 947750 sort_heap (ret 4); the two
// recursive calls are direct calls of this port (in the hybrid the exe call would land in the hook anyway).
template <class E>
void spawn_member_sort_9480b0(E& e, u32 first, u32 last, u32 ideal, u32 pred) {
    // The pair returned by 9473B0 lives in a local only until it is read (the exe rereads out.first after the
    // recursive call - the callee cannot touch this frame, so `lo` is the same value); recursion is a direct call of
    // this port (same as the exe call landing in the hook), so nested levels need no local space.
    i32 cnt = (i32)(last - first) >> 4;
    i32 id = (i32)ideal;
    while (cnt > 32) {
        if (id <= 0) {
            if ((i32)((last - first) & 0xFFFFFFF0u) > 16) {
                const u32 a[3] = {pred, 0, 0};
                e.call(::game::exe::fn::mission::spawn_member_make_heap, first, a, 3, RET_VOID, last);
            }
            const u32 a[1] = {pred};
            e.call(::game::exe::fn::mission::spawn_member_sort_heap, first, a, 1, RET_VOID, last);
            return;
        }
        u32 lo, hi;
        {
            const u32 mk = e.local_mark();
            const u32 out = e.local(8);
            const u32 a[2] = {last, pred};
            e.call(::game::exe::fn::other::spawn_member_unguarded_partition_009473b0, out, a, 2, RET_VOID, first);
            lo = e.r32(out);
            hi = e.r32(out + 4);
            e.local_release(mk);
        }
        id /= 2;           // cdq / sub / sar: toward zero
        id += id / 2;
        if ((i32)((lo - first) & 0xFFFFFFF0u) < (i32)((last - hi) & 0xFFFFFFF0u)) {
            spawn_member_sort_9480b0(e, first, lo, (u32)id, pred);
            first = hi;
        } else {
            spawn_member_sort_9480b0(e, hi, last, (u32)id, pred);
            last = lo;
        }
        cnt = (i32)(last - first) >> 4;
    }
    if (cnt > 1) {
        const u32 a[1] = {pred};
        e.call(::game::exe::fn::mission::spawn_member_insertion_sort, first, a, 1, RET_VOID, last);
    }
}

// 00948CC0 SpawnRequest_Construct(14 stack args, ret 38h) -> eax = this.
//   a0 -> 9487D0 (base ctor, ret 4); a1 -> +7C; a2 -> 8F8610 SpawnRefFrame_CopyConstruct(this+10); a3..a6 floats
//   +68..+74; a7 +78; a8 +80; a9 NativeString* -> +84; +90..98 = 0; a10 -> 7 dwords at +9C; a11 NativeString* -> +B8;
//   +C0 = 0; a12 +C4; a13 +C8; +D0..D8 = 0. Members (vector<16 bytes> at +4/+8) sorted (9480B0, pred = a0 slot with
//   its low byte cleared by the exe), then per group of 3 members (cur, nb1, nb2): half-extents A (+A4) / B (+A0,
//   previous group) and up to 3 offsets vec3 pushed into +8C (4215D0 vector<vec3>::push_back).
template <class E>
inline void spawn_str_copy(E& e, u32 dst, u32 src) {
    e.w32(dst, 0);
    e.w32(dst + 4, 0);
    if (dst == src) return;
    call_v(e, G_STR_RESIZE, dst, {e.r32(src), 1});
    if (e.r32(src) == 0) return;
    call_v(e, G_MEMCPY, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}
// max(t, cur) as the exe: fcompi t vs cur, ja -> t (NaN keeps cur)
inline float spawn_fmax(float t, float cur) { return t > cur ? t : cur; }
template <class R, class E>
inline float spawn_half_sum(E& e, u32 p, u32 q, u32 off) {
    return (float)xmul<R>(xadd<R>((double)e.rf(p + off), (double)e.rf(q + off)), 0.5);
}

template <class R, class E>
u32 spawn_request_ctor_948cc0_t(E& e, u32 s, const u32* a) {
    call_v(e, ::game::exe::fn::mission::function_9487D0, s, {a[0]});
    call_v(e, ::game::exe::fn::app::BSP_SpawnRefFrame_CopyConstruct, s + 0x10, {a[2]});
    e.w32(s + 0x68, a[3]);
    e.w32(s + 0x6C, a[4]);
    e.w32(s + 0x70, a[5]);
    e.w32(s + 0x74, a[6]);
    e.w32(s + 0x78, a[7]);
    e.w32(s + 0x80, a[8]);
    spawn_str_copy(e, s + 0x84, a[9]);
    e.w32(s + 0x90, 0);
    e.w32(s + 0x94, 0);
    e.w32(s + 0x98, 0);
    for (u32 i = 0; i < 7; ++i) e.w32(s + 0x9C + 4 * i, e.r32(a[10] + 4 * i));
    spawn_str_copy(e, s + 0xB8, a[11]);
    e.w8(s + 0xC0, 0);
    e.w32(s + 0xC4, a[12]);
    e.w32(s + 0xC8, a[13]);
    e.w32(s + 0xD0, 0);
    e.w32(s + 0xD4, 0);
    e.w32(s + 0xD8, 0);
    e.w32(s + 0x7C, a[1]);
    const u32 pred = a[0] & 0xFFFFFF00u;
    if (e.r32(s + 4) > e.r32(s + 8)) invalid_param(e);
    if (e.r32(s + 4) > e.r32(s + 8)) invalid_param(e);
    {
        const u32 f = e.r32(s + 4), l = e.r32(s + 8);
        const u32 sa[2] = {(u32)((i32)(l - f) >> 4), pred};
        e.call(::game::exe::fn::other::spawn_member_sort_009480b0, f, sa, 2, RET_VOID, l);
    }
    auto trap_idx = [&](u32 k) {   // checked operator[]: first == 0 || k >= size (unsigned)
        const u32 f = e.r32(s + 4);
        if (!f || k >= (u32)((i32)(e.r32(s + 8) - f) >> 4)) invalid_param(e);
    };
    auto elem = [&](u32 k) { return e.r32(e.r32(s + 4) + 16u * k); };
    const u32 mk = e.local_mark();
    const u32 vec = e.local(16);
    float z = 0.0f;
    u32 grp = 0, j = 1;
    for (;;) {
        const u32 cnt = call_i(e, ::game::exe::fn::other::fn_941350, s, {});
        if (grp >= (u32)(((uint64_t)(u32)(cnt + 2u) * 0xAAAAAAABull) >> 33)) break;
        float fa = 0.0f, fb = 0.0f;
        const float ac = e.rf(s + 0xAC);
        if (ac > 0.0f) {
            fa = ac;
            fb = ac;
        }
        trap_idx(j - 1);
        const u32 cur = elem(j - 1);
        u32 nb1 = 0, nb2 = 0;
        if (call_i(e, ::game::exe::fn::other::fn_941350, s, {}) > j) {
            trap_idx(j);
            nb1 = elem(j);
        }
        if (call_i(e, ::game::exe::fn::other::fn_941350, s, {}) > j + 1) {
            trap_idx(j + 1);
            nb2 = elem(j + 1);
        }
        if (nb1) fa = spawn_fmax(spawn_half_sum<R>(e, nb1, cur, 0xA4), fa);
        if (nb2) fa = spawn_fmax(spawn_half_sum<R>(e, nb2, cur, 0xA4), fa);
        if ((i32)grp > 0) {
            trap_idx(j - 4);
            const u32 p0 = elem(j - 4);
            trap_idx(j - 3);
            const u32 p1 = elem(j - 3);
            trap_idx(j - 2);
            const u32 p2 = elem(j - 2);
            fb = spawn_fmax(spawn_half_sum<R>(e, p0, cur, 0xA0), fb);
            if (nb1) fb = spawn_fmax(spawn_half_sum<R>(e, p1, nb1, 0xA0), fb);
            if (nb2) fb = spawn_fmax(spawn_half_sum<R>(e, p2, nb2, 0xA0), fb);
        }
        fa = (float)xmul<R>((double)fa, 2.5);
        fb = (float)xmul<R>((double)fb, 1.5);
        fa = (float)xadd<R>((double)fa, 5.0);
        fb = (float)xadd<R>(5.0, (double)fb);
        if ((i32)grp > 0) z = (float)xadd<R>((double)z, -(double)fb);
        auto push = [&](float x) {
            e.wf(vec, x);
            e.w32(vec + 4, 0);
            e.wf(vec + 8, z);
            call_v(e, ::game::exe::fn::effect::appendMuzzle, s + 0x8C, {vec});   // vector<vec3>::push_back
        };
        if (nb1 && !nb2) {
            push(-fa * 0.5f);   // fchs + fmul 0.5 (exact scaling, one rounding at FSTP)
            push((float)((double)fa * 0.5));
        } else {
            push(0.0f);
            if (nb1) {   // SSE subss -0.0 - A: NaN operand comes back quiet with its own sign
                const u32 b = bitsf(fa);
                push(fbits(is_nan_bits(b) ? (b | 0x00400000u) : (b ^ 0x80000000u)));
            }
            if (nb2) push(fa);
        }
        ++grp;
        j += 3;
    }
    e.local_release(mk);
    return s;
}
template <class E>
u32 spawn_request_ctor_948cc0(E& e, u32 s, const u32* a) {
    if (pc_mode() == PC53) return spawn_request_ctor_948cc0_t<double>(e, s, a);
    return spawn_request_ctor_948cc0_t<float>(e, s, a);
}

}  // namespace mr
