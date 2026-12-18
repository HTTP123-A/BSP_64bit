// scd_port4_rl.h - scene_data port, LUOT 4: 0049E560 BSP_TrafficManager_RebuildLayers (ret 0). CHUA THU trong game.
// Included at the end of scd_port.h (after scd_port3.h). Translation of the capstone listing
// asm\0049e560_BSP_TrafficManager_RebuildLayers.asm (691 insn). No SEH frame in the exe (plain sub esp, 0C0h).
// x87: template R = float (PC24) / double (PC53); one rounded op per x87 instruction in exe order; values the exe keeps
// on the x87 stack across blocks (layer origin o0..o2, cell size, constant 2.0) are R/float variables here (they are
// exact float loads, so no extra rounding). fcompi + jbe = "taken when <= or unordered": written as (a > b) ? x : y.
// SSE parts (movss copies, subss from -0.0f) are plain float ops / bit copies like the exe.
#pragma once

namespace scd {

// FIDIV m32int: exact quotient rounded ONCE to the precision of R.
inline double fidiv_rl(double a, i32 k) { return a / (double)k; }
// PC24: a / k in double can double-round when the 53-bit quotient lands exactly on a float midpoint; decide that case
// with the exact sign of a - m * k (fma: single rounding keeps the sign).
inline float fidiv_rl(float a, i32 k) {
    const double q = (double)a / (double)k;
    float f = (float)q;
    if (!std::isfinite(q) || (double)f == q) return f;
    const float g = std::nextafter(f, q > (double)f ? std::numeric_limits<float>::infinity()
                                                    : -std::numeric_limits<float>::infinity());
    if ((double)f + (double)g != 2.0 * q || !std::isfinite(g)) return f;   // not a midpoint: single rounding was right
    double r = std::fma(-q, (double)k, (double)a);                           // sign of a - m*k (m = q exactly)
    if (k < 0) r = -r;                                                        // sign of a/k - m
    if (r == 0.0) return f;                                                   // exact tie: RNE already
    const float up = (double)f > (double)g ? f : g, dn = (double)f > (double)g ? g : f;
    return r > 0.0 ? up : dn;
}

// ================================================================== 0049E560 BSP_TrafficManager_RebuildLayers (ret 0)
// this (ECX) = traffic manager. Calls SceneEntityLayers_ResetAll, copies the world box from the game object
// ([E188A8] + 711Ch / 7124h / 7128h / 7130h) into +3Ch..+68h, builds 8 corner/offset triples (+6Ch..+C8h, +-2.0),
// 4 layer frames (origin +CCh + 0Ch*i, axis +FCh + 0Ch*i, SSE -0.0f - axis ...), the extents +15Ch..+168h, the slot
// count +38h = _ftol2(min(+15C, +160) / +30h / (int)+34h); then for each of the 4 layers: cell count +17Ch + 4i,
// cell size +16Ch + 4i, flag byte +20Ch + i = 0, resize the vectors (+18Ch + 10h*i, +1CCh + 10h*i: 24-byte box per
// slot) and the bit vector (+210h + 14h*i), and per slot j writes the box (min - 2, max + 2) and clears bit j.
template <class E, class R>
void traffic_rebuild_layers_body(E& e, u32 s) {
    const u32 IT = e.local(0x10);                // bit iterator {container, word ptr, bit offset} (exe esp+48h)
    static volatile float kNegZero = -0.0f;      // [D7A208]: subss from -0.0f (NaN keeps its sign, no negate fold)
    const R two = (R)2.0;                        // fld qword [D7A308]

    call_v(e, ::game::exe::fn::other::BSP_SceneEntityLayers_ResetAll, s, {});                  // BSP_SceneEntityLayers_ResetAll
    const u32 P = e.r32(::game::exe::var::theGame) + 0x711C;      // eax
    e.w32(s + 0x3C, x87copy(e.r32(P)));
    e.w32(s + 0x40, x87copy(e.r32(P + 4)));
    e.w32(s + 0x44, x87copy(e.r32(P + 8)));
    const u32 g2 = e.r32(::game::exe::var::theGame);
    const u32 A = g2 + 0x7124, B = g2 + 0x7130;  // edx, ebx
    {
        const float f24 = st<R>((R)e.rf(A) - (R)e.rf(B));
        const float h10 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F87598));
        const float h14 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F8759C));
        const float h18 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F875A0));
        const float l38 = st<R>((R)e.rf(s + 0x3C) - (R)h10);
        const float l3c = st<R>((R)e.rf(s + 0x40) - (R)h14);
        const float l40 = st<R>((R)e.rf(s + 0x44) - (R)h18);
        e.wf(s + 0x48, l38);
        e.wf(s + 0x4C, l3c);
        e.wf(s + 0x50, l40);
    }
    {
        const u32 C = e.r32(::game::exe::var::theGame) + 0x7128;  // ecx
        e.w32(s + 0x54, x87copy(e.r32(C)));
        e.w32(s + 0x58, x87copy(e.r32(C + 4)));
        e.w32(s + 0x5C, x87copy(e.r32(C + 8)));
        const float f24 = st<R>((R)e.rf(C) - (R)e.rf(P));
        const float h10 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F87580));
        const float h14 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F87584));
        const float h18 = st<R>((R)f24 * (R)e.rf(::game::exe::var::data::data_F87588));
        const float l38 = st<R>((R)e.rf(s + 0x3C) + (R)h10);
        const float l3c = st<R>((R)e.rf(s + 0x40) + (R)h14);
        const float l40 = st<R>((R)e.rf(s + 0x44) + (R)h18);
        e.wf(s + 0x60, l38);
        e.wf(s + 0x64, l3c);
        e.wf(s + 0x68, l40);
    }
    // 2.0 stays in ST0 from 49E696 to 49E836: dst[k] = src[k] +- 2 (3 reads, then 3 stores, like the exe)
    auto pm2 = [&](u32 dst, u32 src, bool add) {
        float v[3];
        for (u32 k = 0; k < 3; ++k) v[k] = st<R>(add ? (R)e.rf(src + 4 * k) + two : (R)e.rf(src + 4 * k) - two);
        for (u32 k = 0; k < 3; ++k) e.wf(dst + 4 * k, v[k]);
    };
    pm2(s + 0x6C, s + 0x3C, false);
    pm2(s + 0x78, s + 0x60, true);
    pm2(s + 0x84, s + 0x48, false);
    pm2(s + 0x90, s + 0x3C, true);
    pm2(s + 0x9C, s + 0x48, false);
    pm2(s + 0xA8, s + 0x54, true);
    pm2(s + 0xB4, s + 0x54, false);
    {   // +C0..+C8: fadd st(1) x2 then fadd dword [esi+68h] onto the 2.0 itself (same value)
        const float v0 = st<R>((R)e.rf(s + 0x60) + two);
        const float v1 = st<R>((R)e.rf(s + 0x64) + two);
        const float v2 = st<R>(two + (R)e.rf(s + 0x68));
        e.wf(s + 0xC0, v0);
        e.wf(s + 0xC4, v1);
        e.wf(s + 0xC8, v2);
    }
    // layer frames
    const u32 c80 = e.r32(::game::exe::var::data::data_F87580), c84 = e.r32(::game::exe::var::data::data_F87584), c88 = e.r32(::game::exe::var::data::data_F87588);
    const u32 c98 = e.r32(::game::exe::var::data::data_F87598), c9c = e.r32(::game::exe::var::data::data_F8759C), ca0 = e.r32(::game::exe::var::data::data_F875A0);
    auto neg = [&](u32 c) { const float z = kNegZero; return bitsf(z - fbits(c)); };   // subss
    e.w32(s + 0xCC, x87copy(e.r32(s + 0x3C)));
    e.w32(s + 0xD0, x87copy(e.r32(s + 0x40)));
    e.w32(s + 0xD4, x87copy(e.r32(s + 0x44)));
    e.w32(s + 0xFC, c80);
    e.w32(s + 0x100, c84);
    e.w32(s + 0x104, c88);
    e.w32(s + 0x12C, c98);
    e.w32(s + 0x130, c9c);
    e.w32(s + 0x134, ca0);
    e.w32(s + 0xD8, x87copy(e.r32(s + 0x48)));
    e.w32(s + 0xDC, x87copy(e.r32(s + 0x4C)));
    e.w32(s + 0xE0, x87copy(e.r32(s + 0x50)));
    e.w32(s + 0x108, c98);
    e.w32(s + 0x10C, c9c);
    e.w32(s + 0x110, ca0);
    e.w32(s + 0x138, neg(c80));
    e.w32(s + 0x13C, neg(c84));
    e.w32(s + 0x140, neg(c88));
    e.w32(s + 0xE4, x87copy(e.r32(s + 0x54)));
    e.w32(s + 0xE8, x87copy(e.r32(s + 0x58)));
    e.w32(s + 0xEC, x87copy(e.r32(s + 0x5C)));
    e.w32(s + 0x114, neg(c80));
    e.w32(s + 0x118, neg(c84));
    e.w32(s + 0x11C, neg(c88));
    e.w32(s + 0x144, neg(c98));
    e.w32(s + 0x148, neg(c9c));
    e.w32(s + 0x14C, neg(ca0));
    e.w32(s + 0xF0, x87copy(e.r32(s + 0x60)));
    e.w32(s + 0xF4, x87copy(e.r32(s + 0x64)));
    e.w32(s + 0xF8, x87copy(e.r32(s + 0x68)));
    e.w32(s + 0x120, neg(c98));
    e.w32(s + 0x124, neg(c9c));
    e.w32(s + 0x128, neg(ca0));
    e.w32(s + 0x150, c80);
    e.w32(s + 0x154, c84);
    e.w32(s + 0x158, c88);
    // extents (edx / ebx of the first read of [E188A8]); fst then fstp
    {
        const float v = st<R>((R)e.rf(A) - (R)e.rf(B));
        e.wf(s + 0x164, v);
        e.wf(s + 0x15C, v);
        const u32 g4 = e.r32(::game::exe::var::theGame);
        const float w = st<R>((R)e.rf(g4 + 0x7128) - (R)e.rf(g4 + 0x711C));
        e.wf(s + 0x168, w);
        e.wf(s + 0x160, w);
    }
    {
        const u32 b2c = x87copy(e.r32(s + 0x15C)), b1c = x87copy(e.r32(s + 0x160));
        const u32 m = (fbits(b1c) > fbits(b2c)) ? b2c : b1c;            // fcompi [1C] vs [2C]; jbe -> [1C]
        R q = (R)fbits(m) / (R)e.rf(s + 0x30);
        q = fidiv_rl(q, (i32)e.r32(s + 0x34));
        e.w32(s + 0x38, ftol_sse2((double)q));                           // _ftol2 BF7420 (SSE2 path)
    }

    for (u32 i = 0; i < 4; ++i) {
        const u32 cp = s + 0x17C + 4 * i;        // ebp / [esp+30h]: cell count; cp-20h extent, cp-10h cell size
        const u32 vb = s + 0x1CC + 0x10 * i;     // ebx: vector of 24-byte boxes
        const u32 bv = s + 0x210 + 0x14 * i;     // [esp+34h]: checked bit vector {nbits, ?, begin, end, cap}
        const u32 org = s + 0xCC + 0xC * i;      // edi: origin, axis at +30h
        {
            const float a = fbits(x87copy(e.r32(cp - 0x20)));
            const u32 n = ftol_sse2((double)((R)a / (R)e.rf(s + 0x30)));
            const R c = fidiv_rl((R)a, (i32)n);
            e.w32(cp, n);
            e.wf(cp - 0x10, st<R>(c));
            e.w8(s + i + 0x20C, 0);
            call_v(e, ::game::exe::fn::other::STL_Vector_Resize_00495ae0, vb - 0x40, {e.r32(cp), 0});           // STL_Vector_Resize_00495ae0
            // 495BA0 (ret 1Ch): count + a 24-byte box BY VALUE that the exe never initialises (stack garbage);
            // the port passes zeros (harness masks these 6 dwords).
            call_v(e, ::game::exe::fn::scene::function_495BA0, vb, {e.r32(s + 0x38), 0, 0, 0, 0, 0, 0});
            call_v(e, ::game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50, bv, {e.r32(s + 0x38), 0});               // STL_CheckedBitVector_Resize
        }
        if (!((i32)e.r32(s + 0x38) > 0)) continue;
        u32 off = 0;                             // [esp+44h]: j * 18h
        u32 j = 0;
        do {
            const i32 lo = (i32)(e.r32(cp) * j) / (i32)e.r32(s + 0x38);
            const i32 hi = (i32)(e.r32(cp) * (j + 1)) / (i32)e.r32(s + 0x38) - 1;   // n re-read (same memory)
            const float fhi = (float)hi;         // fild + fstp [84h]
            const float flo = (float)lo;         // fild + fstp [28h]
            // ---- min corner
            float h0, h1, h2, l0, l1, l2;
            {
                const float cs = fbits(x87copy(e.r32(cp - 0x10)));
                const float t28 = st<R>((R)cs * (R)fhi);
                const float p88 = st<R>((R)t28 * (R)e.rf(org + 0x30));
                const float p8c = st<R>((R)e.rf(org + 0x34) * (R)t28);
                const float p90 = st<R>((R)t28 * (R)e.rf(org + 0x38));
                const float o0 = fbits(x87copy(e.r32(org)));
                h0 = st<R>((R)p88 + (R)o0);
                const float o1 = fbits(x87copy(e.r32(org + 4)));
                h1 = st<R>((R)p8c + (R)o1);
                const float o2 = fbits(x87copy(e.r32(org + 8)));
                h2 = st<R>((R)p90 + (R)o2);
                const float t20 = st<R>((R)cs * (R)flo);
                const float qa0 = st<R>((R)t20 * (R)e.rf(org + 0x30));
                const float qa4 = st<R>((R)e.rf(org + 0x34) * (R)t20);
                const float qa8 = st<R>((R)t20 * (R)e.rf(org + 0x38));
                l0 = st<R>((R)o0 + (R)qa0);
                l1 = st<R>((R)o1 + (R)qa4);
                l2 = st<R>((R)o2 + (R)qa8);
            }
            const float m60 = (h2 > l2) ? l2 : h2;
            const float m74 = (h1 > l1) ? l1 : h1;
            const float m70 = (h0 > l0) ? l0 : h0;
            {
                const float b0 = st<R>((R)m70 - two), b1 = st<R>((R)m74 - two), b2 = st<R>((R)m60 - two);
                const u32 b = e.r32(vb + 4);
                if (!b || !(j < (u32)((i32)(e.r32(vb + 8) - b) / 24))) invalid_param(e);
                const u32 p = e.r32(vb + 4) + off;
                e.wf(p, b0);
                e.wf(p + 4, b1);
                e.wf(p + 8, b2);
            }
            // ---- max corner (recomputed from memory)
            {
                const float cs = fbits(x87copy(e.r32(cp - 0x10)));
                const float t20 = st<R>((R)cs * (R)fhi);
                const float q94 = st<R>((R)t20 * (R)e.rf(org + 0x30));
                const float q98 = st<R>((R)e.rf(org + 0x34) * (R)t20);
                const float q9c = st<R>((R)t20 * (R)e.rf(org + 0x38));
                const float o0 = fbits(x87copy(e.r32(org)));
                h0 = st<R>((R)q94 + (R)o0);
                const float o1 = fbits(x87copy(e.r32(org + 4)));
                h1 = st<R>((R)q98 + (R)o1);
                const float o2 = fbits(x87copy(e.r32(org + 8)));
                h2 = st<R>((R)q9c + (R)o2);
                const float u20 = st<R>((R)cs * (R)flo);
                const float qac = st<R>((R)u20 * (R)e.rf(org + 0x30));
                const float qb0 = st<R>((R)e.rf(org + 0x34) * (R)u20);
                const float qb4 = st<R>((R)u20 * (R)e.rf(org + 0x38));
                l0 = st<R>((R)o0 + (R)qac);
                l1 = st<R>((R)o1 + (R)qb0);
                l2 = st<R>((R)o2 + (R)qb4);
            }
            const float m24 = (l2 > h2) ? l2 : h2;
            const float m5c = (l1 > h1) ? l1 : h1;
            const float m58 = (l0 > h0) ? l0 : h0;
            {
                const float b0 = st<R>((R)m58 + two), b1 = st<R>((R)m5c + two), b2 = st<R>(two + (R)m24);
                const u32 b = e.r32(vb + 4);
                if (!b || !(j < (u32)((i32)(e.r32(vb + 8) - b) / 24))) invalid_param(e);
                const u32 p = e.r32(vb + 4) + off + 0xC;
                e.wf(p, b0);
                e.wf(p + 4, b1);
                e.wf(p + 8, b2);
            }
            // ---- bits[j] = false (checked vector<bool> iterator, inlined)
            {
                u32 w = e.r32(bv + 8);
                if (w > e.r32(bv + 0xC)) invalid_param(e);
                if (bv == 0) invalid_param(e);
                if (bv == 0) invalid_param(e);
                e.w32(IT, bv);
                e.w32(IT + 4, w);
                e.w32(IT + 8, 0);
                call_v(e, ::game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, IT, {j});                            // STL_BitIterator_Advance (ret 4)
                u32 c = e.r32(IT);
                const u32 wp = e.r32(IT + 4);
                if (c == 0) {
                    invalid_param(e);
                    invalid_param(e);
                    invalid_param(e);
                    c = e.r32(IT);
                } else if (wp == 0) {
                    invalid_param(e);
                    c = e.r32(IT);
                }
                w = e.r32(c + 8);
                if (w > e.r32(c + 0xC)) {
                    invalid_param(e);
                    c = e.r32(IT);
                }
                const u32 bit = (u32)(((i32)(wp - w) >> 2) << 5) + e.r32(IT + 8);
                if (!(bit < e.r32(c))) invalid_param(e);
                const u32 sh = e.r32(IT + 8) & 31u;
                off += 0x18;
                e.w32(wp, e.r32(wp) & ~(1u << sh));
            }
            ++j;
        } while ((i32)j < (i32)e.r32(s + 0x38));
    }
}
template <class E>
void traffic_rebuild_layers_49e560(E& e, u32 s) {
    if (pc_mode() == PC53) traffic_rebuild_layers_body<E, double>(e, s);
    else traffic_rebuild_layers_body<E, float>(e, s);
}

}  // namespace scd
