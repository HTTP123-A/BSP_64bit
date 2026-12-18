// wgeo_l5_grid.h - world_geo luot 5, group GRID (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// fn 89 00B98BE0 GridIndexBuilder_BuildPatch, fn 90 00AE0F10 BushQuadNode_Read. capstone listings:
// MOD\agents\claude3\port_world_geo_1211\asm. rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword.
#pragma once
#include "wgeo_l4.h"

namespace wgeo {

// x87 binary op with two NaN operands: the NaN with the larger significand (quieted); equal significands -> positive
// NaN (measured on the real CPU, HOW_TO_SUBMIT). One NaN: x87 and SSE agree (that operand, quieted) -> r.
inline double x87nan2(double a, double b, double r) {
    if (a == a || b == b) return r;
    uint64_t ua, ub;
    std::memcpy(&ua, &a, 8);
    std::memcpy(&ub, &b, 8);
    const uint64_t M = 0x000FFFFFFFFFFFFFull, Q = 0x0008000000000000ull;
    const uint64_t ma = (ua | Q) & M, mb = (ub | Q) & M;
    const uint64_t u = ma > mb ? (ua | Q) : mb > ma ? (ub | Q) : ((ua | Q) & ~0x8000000000000000ull);
    double v;
    std::memcpy(&v, &u, 8);
    return v;
}
inline double x87add(double a, double b) { return x87nan2(a, b, rnd3(a + b)); }
inline double x87sub(double a, double b) { return x87nan2(a, b, rnd3(a - b)); }

// ------------------------------------------------------------------ 00B98BE0 GridIndexBuilder_BuildPatch(N, flags) (ret 8)
// thiscall, EH frame (local vector14 freed on unwind; the port has no SEH frame, children only throw on out-of-memory).
// Local record rec (0x20, exe esp+50h): +0 N, +4 e1 (flags&1), +8 e4 (flags&4), +C e8 (flags&8), +10 e2 (flags&2),
// e = bit ? N+N : N; +14 vector14 {data, size, cap} = 0.
// start = this+C (word count of the index array this+8 {data, size, cap}), verts = (this+4 + 1)^2 (32-bit imul).
// flags == 0: WriteEdgeStripA(N) (00B978B0 exe). Else WriteEdgeStripB(N) (00B97C80, C++ port fn 82),
// WriteEdgeStripC(1, N, e1) (00B980A0 exe, ret C), then 3 inline edge fans (bit4 bottom row W, bit8 column 0, bit2
// column W), each: q = W / N, st = W / M (M = e of that edge). N == 1: M triangles to the centre (h, h), h = W >> 1.
// N != 1: stepping x by st with the inner row/column r stepping by q, extra stitching triangle when r == x and r is
// not the last inner value. idx(r, c) = (u16)((u16)((u16)(this+4) + 1) * r + c) (16-bit imul / add as the exe).
// Push = wordarr_push (l4: size == cap -> WordArray_Reserve(max(2 cap, 1)) 005296A0, data + 2 size != 0 -> store).
// W not a multiple of st (N != 1) never terminates in the exe (x / unsigned wrap) - same in the port.
// Tail: n = (this+C - start) / 3 (unsigned); Vector14_Reserve(&rec.vec, 1) (00B974B0); p = data + 14h * size:
// p != 0 -> {4, 0, verts, start, n}; size++. (i32)N >= (i32)this+18 -> Vector0C_Resize(this+14, N + 1) (00B989F0);
// Vector20_PushBack([this+14] + 12 N, &rec) (00B98770); Vector14_Resize(&rec.vec, 0) (00B97560); free(rec.vec.data)
// (00BF6989 cdecl).
template <class E>
void grid_build_patch_b98be0(E& e, u32 s, u32 N, u32 flags) {
    const u32 mark = e.local_mark();
    const u32 rec = e.local(0x20);
    const u32 vec = rec + 0x14;
    e.w32(vec, 0);
    e.w32(vec + 4, 0);
    e.w32(vec + 8, 0);
    e.w32(rec, N);
    const u32 e1 = (flags & 1) ? N + N : N, e2 = (flags & 2) ? N + N : N;
    const u32 e4 = (flags & 4) ? N + N : N, e8 = (flags & 8) ? N + N : N;
    e.w32(rec + 4, e1);
    e.w32(rec + 0x10, e2);
    e.w32(rec + 8, e4);
    e.w32(rec + 0xC, e8);
    const u32 start = e.r32(s + 0xC);
    const u32 w1v = e.r32(s + 4) + 1;
    const u32 verts = w1v * w1v;
    const u32 arr = s + 8;
    auto idx = [&](u32 r, u32 c) {
        const u16 w1 = (u16)(e.r16(s + 4) + 1);
        return (u16)((u16)(w1 * (u16)r) + (u16)c);
    };
    auto push = [&](u16 w) { wordarr_push(e, arr, w); };
    if (flags == 0) {
        call_v(e, ::game::exe::fn::other::BSP_GridIndices_WriteEdgeStripA, s, {N});                                    // WriteEdgeStripA
    } else {
        grid_edge_strip_b_b97c80(e, s, N);                                // fn 82 (C++)
        call_v(e, ::game::exe::fn::other::BSP_GridIndices_WriteEdgeStripC, s, {1, N, e1});                               // WriteEdgeStripC
        // ---- bit4: bottom row W, x = W .. 0 step st, inner row R = W - q, c from W - q down by q
        {
            const u32 W = e.r32(s + 4);
            const u32 q = W / N, st = W / e4;
            if (N == 1) {
                const u32 h = W >> 1;
                u32 x = W;
                for (u32 k = e4; k != 0; --k) {
                    const u32 nx = x - st;
                    push(idx(W, nx));
                    push(idx(W, x));
                    push(idx(h, h));
                    x = nx;
                }
            } else {
                const u32 R = W - q;
                u32 x = W, c = W - q;
                while (x != 0) {
                    const u32 nx = x - st;
                    push(idx(W, nx));
                    push(idx(W, x));
                    push(idx(R, c));
                    x = nx;
                    if (c == x && c != q) {
                        const u32 nc = c - q;
                        push(idx(R, nc));
                        push(idx(W, x));
                        push(idx(R, c));
                        c = nc;
                    }
                }
            }
        }
        // ---- bit8: column 0, x = W .. 0 step st, inner column q, r from W - q down by q
        {
            const u32 W = e.r32(s + 4);
            const u32 q = W / N, st = W / e8;
            if (N == 1) {
                const u32 h = W >> 1;
                u32 x = W;
                for (u32 k = e8; k != 0; --k) {
                    const u32 nx = x - st;
                    push(idx(nx, 0));
                    push(idx(x, 0));
                    push(idx(h, h));
                    x = nx;
                }
            } else {
                u32 x = W, r = W - q;
                while (x != 0) {
                    const u32 nx = x - st;
                    push(idx(nx, 0));
                    push(idx(x, 0));
                    push(idx(r, q));
                    x = nx;
                    if (r == x && r != q) {
                        const u32 nr = r - q;
                        push(idx(nr, q));
                        push(idx(x, 0));
                        push(idx(r, q));
                        r = nr;
                    }
                }
            }
        }
        // ---- bit2: column W, x = 0 .. W step st, inner column C = W - q, r from q up by q
        {
            const u32 W = e.r32(s + 4);
            const u32 q = W / N, st = W / e2;
            if (N == 1) {
                const u32 h = W >> 1;
                u32 x = 0;
                for (u32 k = e2; k != 0; --k) {
                    const u32 nx = st + x;
                    push(idx(nx, W));
                    push(idx(x, W));
                    push(idx(h, h));
                    x = nx;
                }
            } else {
                const u32 C = W - q;
                u32 x = 0, r = q;
                while (x != W) {
                    const u32 nx = st + x;
                    push(idx(nx, W));
                    push(idx(x, W));
                    push(idx(r, C));
                    x = nx;
                    if (r == x && r != W - q) {
                        const u32 nr = q + r;
                        push(idx(nr, C));
                        push(idx(x, W));
                        push(idx(r, C));
                        r = nr;
                    }
                }
            }
        }
    }
    const u32 n = (e.r32(s + 0xC) - start) / 3;
    call_v(e, ::game::exe::fn::other::BSP_Vector14_Reserve, vec, {1});                                        // Vector14_Reserve
    const u32 size = e.r32(vec + 4);
    const u32 p = e.r32(vec) + size * 0x14;
    if (p) {
        e.w32(p, 4);
        e.w32(p + 4, 0);
        e.w32(p + 8, verts);
        e.w32(p + 0xC, start);
        e.w32(p + 0x10, n);
    }
    e.w32(vec + 4, size + 1);
    const u32 Nr = e.r32(rec);
    if ((i32)Nr >= (i32)e.r32(s + 0x18)) call_v(e, ::game::exe::fn::vector0C::resize, s + 0x14, {Nr + 1});   // Vector0C_Resize
    call_v(e, ::game::exe::fn::other::BSP_Vector20_PushBack, e.r32(s + 0x14) + Nr * 12, {rec});              // Vector20_PushBack
    call_v(e, ::game::exe::fn::other::BSP_Vector14_Resize, vec, {0});                                        // Vector14_Resize(0)
    call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(vec)});                                 // free
    e.local_release(mark);
}

// ------------------------------------------------------------------ 00AE0F10 BushQuadNode_Read(strm, c*, he*, a3) (ret 10h) -> this
// thiscall, EH frame (frees a new'd child if its Read throws; the port has no SEH frame). Stream vcalls: +38 ReadInt(0)
// (eax), +44 ReadFloat(0) (ST0). Node: +0 centre, +C half extent (FLD/FSTP copies), +18 colour, +1C..+28 children,
// +2C, +30 ints, +34 child count.
// leaf = ReadInt; +2C = ReadInt; copy c / he; +34 = 0. leaf != 0: +1C/+20/+24 = 0, +18 = FFFFFFFFh, +28 = 0.
// leaf == 0: h = he * 0.5 (D7A280 double 0.5); 4 children k (ReadInt != 0 -> +34 += 1, new(38h) (BF681B), non-null ->
// Read(child, strm, &cc, &h, a3) (recursive, C++), else 0 -> +1C + 4k):
//   cc0 = (c.x - h.x, c.y - h.y, c.z - h.z), cc1 = (c.x + h.x, +0.0, c.z - h.z), cc2 = (c.x + h.x, c.y + h.y, h.z + c.z),
//   cc3 = (c.x - h.x, +0.0, h.z + c.z) (y = 0 for children 1 and 3 as the exe, xorps). Each sum is FSTP float.
//   +18 (colour) is NOT written on this path.
// Both paths end: +30 = ReadInt; v1 = st(ReadFloat + a3), v2 = st(ReadFloat + a3); +4 = (v2 + v1) * 0.5,
// +10 = (v2 - v1) * 0.5 (one rounding per op, then FSTP). a3 for the children goes through FLD/FSTP (sNaN quieted).
// Locals: 2 x 16 bytes per level -> game entry uses Game32EnvT<0x2000> (256 levels).
template <class E>
u32 bushnode_read_ae0f10(E& e, u32 s, u32 strm, u32 pc, u32 ph, u32 a3) {
    auto rdi = [&]() { return call_i(e, vfn(e, strm, 0x38), strm, {0}); };
    const u32 leaf = rdi();
    e.w32(s + 0x2C, rdi());
    for (u32 k = 0; k < 12; k += 4) e.w32(s + k, x87copy(e.r32(pc + k)));
    for (u32 k = 0; k < 12; k += 4) e.w32(s + 0xC + k, x87copy(e.r32(ph + k)));
    e.w32(s + 0x34, 0);
    if (leaf != 0) {
        e.w32(s + 0x1C, 0);
        e.w32(s + 0x20, 0);
        e.w32(s + 0x24, 0);
        e.w32(s + 0x18, 0xFFFFFFFFu);
        e.w32(s + 0x28, 0);
    } else {
        const u32 mark = e.local_mark();
        const u32 H = e.local(12), CC = e.local(12);
        for (u32 k = 0; k < 12; k += 4) e.wf(H + k, st(rnd3((double)e.rf(s + 0xC + k) * 0.5)));
        const double hx = e.rf(H), hy = e.rf(H + 4), hz = e.rf(H + 8);
        const u32 a3q = x87copy(a3);
        for (u32 k = 0; k < 4; ++k) {
            const u32 off = 0x1C + 4 * k;
            if (!rdi()) {
                e.w32(s + off, 0);
                continue;
            }
            e.w32(s + 0x34, e.r32(s + 0x34) + 1);
            u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x38});                       // operator new
            if (p) {
                const double cx = e.rf(s), cy = e.rf(s + 4), cz = e.rf(s + 8);
                float x, y, z;
                switch (k) {
                case 0: x = st(x87sub(cx, hx)); y = st(x87sub(cy, hy)); z = st(x87sub(cz, hz)); break;
                case 1: x = st(x87add(cx, hx)); y = 0.0f; z = st(x87sub(cz, hz)); break;
                case 2: x = st(x87add(cx, hx)); y = st(x87add(cy, hy)); z = st(x87add(hz, cz)); break;
                default: x = st(x87sub(cx, hx)); y = 0.0f; z = st(x87add(hz, cz)); break;
                }
                e.wf(CC, x);
                e.wf(CC + 4, y);
                e.wf(CC + 8, z);
                p = bushnode_read_ae0f10(e, p, strm, CC, H, a3q);
            }
            e.w32(s + off, p);
        }
        e.local_release(mark);
    }
    e.w32(s + 0x30, rdi());
    const double fa = (double)fbits(a3);
    const float v1 = st(x87add(call_d(e, vfn(e, strm, 0x44), strm, {0}), fa));
    const float v2 = st(x87add(call_d(e, vfn(e, strm, 0x44), strm, {0}), fa));
    e.wf(s + 4, st(rnd3(x87add((double)v2, (double)v1) * 0.5)));
    e.wf(s + 0x10, st(rnd3(x87sub((double)v2, (double)v1) * 0.5)));
    return s;
}

}  // namespace wgeo
