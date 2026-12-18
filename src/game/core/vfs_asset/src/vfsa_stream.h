// vfsa_stream.h - stream / physical stream / inflate / sound-row port (port_vfs_asset_1211, 11/12/2026). CHUA THU game.
// Every function: template<class E> over the address Env (vfsa_env.h); comments give the exe address and `ret N`.
#pragma once
#include "vfsa_common.h"

namespace vfsa {

// 00BE42E0 BSP_Stream_ReadDwordSlot34 / 00BE4300 BSP_Stream_ReadDword (same bytes), ret 4 -> EAX.
// vt+24h Read(dst = &arg slot, 4, got = arg). The exe reads into its own argument slot (which still holds `got`).
template <class E>
u32 stream_read_dword_be4300(E& e, u32 s, u32 got) {
    const u32 tmp = e.local(4);
    e.w32(tmp, got);
    e.call(vfn(e, s, 0x24), s, std::initializer_list<u32>{tmp, 4u, got}.begin(), 3, RET_EAX);
    return e.r32(tmp);
}
// 00BE4360 BSP_Stream_ReadFloat, ret 4 -> ST0 (fld dword of the read bits).
template <class E>
float stream_read_float_be4360(E& e, u32 s, u32 got) {
    return fbits(x87copy(stream_read_dword_be4300(e, s, got)));
}

// 00BF0280 (vt+34h) / 00BF02A0 (vt+38h) BSP_StreamReader_Read*AndDebit, ret 4 -> EAX = inner call result.
// reader = {inner stream*, ...}; local slot = pushed ECX (the reader) receives the byte count; *budget -= count.
template <class E>
u32 reader_read_debit_bf0280(E& e, u32 s, u32 budget, u32 slot_off) {
    const u32 inner = e.r32(s);
    const u32 tmp = e.local(4);
    e.w32(tmp, s);
    const u32 r = call_i(e, vfn(e, inner, slot_off), inner, {tmp});
    e.w32(budget, e.r32(budget) - e.r32(tmp));
    return r;
}
// 00BF0510 BSP_StreamReader_ReadStringAndDebit(out, budget) ret 8 -> EAX = out. vt+48h(out, &count): the count slot is
// the exe's own `out` argument slot (holds `out` before the call).
template <class E>
u32 reader_read_string_debit_bf0510(E& e, u32 s, u32 out, u32 budget) {
    const u32 inner = e.r32(s);
    const u32 tmp = e.local(4);
    e.w32(tmp, out);
    call_i(e, vfn(e, inner, 0x48), inner, {out, tmp});
    e.w32(budget, e.r32(budget) - e.r32(tmp));
    return out;
}
// 00BF1000 BSP_Substream_ReadUnchecked(dst, n, got) ret 0Ch -> EAX = count. Source [s+8] vt+24h(dst, n, &n slot);
// [s+20h] (u64 position) += count; if (got) *got = count.
template <class E>
u32 substream_read_bf1000(E& e, u32 s, u32 dst, u32 n, u32 got) {
    const u32 src = e.r32(s + 8);
    const u32 tmp = e.local(4);
    e.w32(tmp, n);
    e.call(vfn(e, src, 0x24), src, std::initializer_list<u32>{dst, n, tmp}.begin(), 3, RET_EAX);
    const u32 c = e.r32(tmp);
    const u32 lo = e.r32(s + 0x20);
    e.w32(s + 0x20, lo + c);
    e.w32(s + 0x24, e.r32(s + 0x24) + (lo + c < lo ? 1u : 0u));
    if (got) e.w32(got, c);
    return c;
}
// 00BF4FA0 BSP_PhysicalStream_QueryFileSize(unused) ret 4 -> EAX = GetFileSize([s+8], &high) (low dword).
template <class E>
u32 physstream_file_size_bf4fa0(E& e, u32 s) {
    const u32 tmp = e.local(4);
    e.w32(tmp, 0);
    const u32 h = e.r32(s + 8);
    return iat_call(e, kIatGetFileSize, {h, tmp}, h);
}
// 00BF4FF0 BSP_PhysicalStream_QueryType(type) ret 4 -> AL: type in the 3-entry table 0109DC30..0109DC3C.
// Full EAX like the exe: AL over the table pointer (found: entry address, else end 0109DC3C).
template <class E>
u32 physstream_query_type_bf4ff0(E& e, u32 type) {
    for (u32 a = ::game::exe::var::data::data_109DC30; a != ::game::exe::var::data::data_109DC3C; a += 4)
        if (e.r32(a) == type) return (a & 0xFFFFFF00u) | 1u;
    return 0x109DC3Cu & 0xFFFFFF00u;
}
// 00BF55A0 BSP_PhysicalStream_RecycleZeroReference: vt+4(0) (deleting dtor slot, flags 0 = destruct only - VFSHOOK
// swaps this slot, see HOOK_NOTES), then PhysicalStreamPool singleton (00BF42A0) +4 AppendDeadSlot(this) (00BF5190).
template <class E>
void physstream_recycle_bf55a0(E& e, u32 s) {
    call_v(e, vfn(e, s, 4), s, {0});
    const u32 pool = call_i(e, ::game::exe::fn::scene::PhysicalStreamPool_GetSingleton, s, {});
    call_v(e, ::game::exe::fn::files::BSP_PhysicalStreamPool_AppendDeadSlot, pool + 4, {s});
}
// 00BF3770 BSP_PhysicalStreamPool_Acquire() -> EAX: pop a dead stream (re-construct 00BF50D0) or new(20h) + construct.
template <class E>
u32 physpool_acquire_bf3770(E& e, u32 pool) {
    const u32 lock = call_i(e, ::game::exe::fn::render::lockOf, pool, {});
    const u32 cs = e.r32(lock + 4);
    if (cs) cs_enter(e, cs);
    u32 res;
    const u32 n = e.r32(pool + 4);
    if (n) {
        res = e.r32(e.r32(pool) + n * 4 - 4);
        e.w32(pool + 4, n - 1);
        if (res) call_v(e, ::game::exe::fn::scene::PhysicalStream_Construct, res, {});
    } else {
        const u32 p = call_i(e, kNew, pool, {0x20});
        res = p ? call_i(e, ::game::exe::fn::scene::PhysicalStream_Construct, p, {}) : 0;
    }
    if (cs) cs_leave(e, cs);
    return res;
}
// 00BF5190 BSP_PhysicalStreamPool_AppendDeadSlot(stream) ret 4 (vector push_back under the render batch lock).
template <class E>
void physpool_append_bf5190(E& e, u32 vec, u32 item) {
    const u32 lock = call_i(e, ::game::exe::fn::render::lockOf, vec, {});
    const u32 cs = e.r32(lock + 4);
    if (cs) cs_enter(e, cs);
    const u32 cap = e.r32(vec + 8);
    if (e.r32(vec + 4) == cap) {
        i32 m = (i32)(cap + cap);
        if (m <= 1) m = 1;
        call_v(e, ::game::exe::fn::files::BSP_PhysicalStreamPool_ReserveSlots, vec, {(u32)m});
    }
    const u32 slot = e.r32(vec) + e.r32(vec + 4) * 4;
    if (slot) e.w32(slot, item);
    e.w32(vec + 4, e.r32(vec + 4) + 1);
    if (cs) cs_leave(e, cs);
}

// 00BBBF00 BSP_RawInflateStream_RefillOutput() -> EAX ([this+20h] out vector, or 0 when the input read returns 0 bytes).
// this: +0C source stream, +1C input buffer {begin,end,cap,pos}, +20 output buffer {begin,end,cap,pos}, +28 z_stream*
// (+0 next_in +4 avail_in +0C next_out +10 avail_out +14 total_out), +2C compressed bytes left, +30 output bytes left.
// inflate = 00BC9890 (ECX z_stream, EDX flush 2|4) stays in the exe. Reads never exceed the input buffer capacity.
template <class E>
u32 inflate_refill_bbbf00(E& e, u32 s) {
    {
        const u32 ob = e.r32(s + 0x20);
        e.w32(e.r32(s + 0x28) + 0xC, e.r32(ob));
        const u32 ob2 = e.r32(s + 0x20);
        const u32 cap = e.r32(ob2 + 8) - e.r32(ob2);
        e.w32(e.r32(s + 0x28) + 0x10, cap);
    }
    const u32 tmp = e.local(4);   // the exe's count slot is the pushed ECX: holds `this`, then the last count
    e.w32(tmp, s);
    if (e.r32(e.r32(s + 0x28) + 0x10) != 0) {
        for (;;) {
            const u32 ib = e.r32(s + 0x1C);
            const u32 avail = e.r32(ib + 4) - e.r32(ib + 0xC);
            if (avail == 0 && e.r32(s + 0x2C) != 0) {
                u32 n = e.r32(ib + 8) - e.r32(ib);
                const u32 left = e.r32(s + 0x2C);
                if (left < n) n = left;
                if (n == 0) return 0;
                const u32 src = e.r32(s + 0xC);
                e.call(vfn(e, src, 0x24), src, std::initializer_list<u32>{e.r32(ib), n, tmp}.begin(), 3, RET_EAX);
                const u32 ib2 = e.r32(s + 0x1C);
                const u32 b = e.r32(ib2);
                e.w32(ib2 + 0xC, b);
                e.w32(ib2 + 4, e.r32(tmp) + b);
                e.w32(s + 0x2C, e.r32(s + 0x2C) - e.r32(tmp));
                e.w32(e.r32(s + 0x28), e.r32(e.r32(s + 0x1C)));
                e.w32(e.r32(s + 0x28) + 4, e.r32(tmp));
            }
            u32 flush;
            if (e.r32(s + 0x2C) != 0) flush = 2;
            else flush = e.r32(s + 0x30) > e.r32(e.r32(s + 0x28) + 0x10) ? 2u : 4u;
            const u32 z = e.r32(s + 0x28);
            const u32 before = e.r32(z + 0x14);
            const u32 st = e.call(::game::exe::fn::scene::fn_BC9890, z, nullptr, 0, RET_EAX, flush).eax;
            const u32 z2 = e.r32(s + 0x28);
            const u32 d = e.r32(z2 + 0x14) - before;
            e.w32(e.r32(s + 0x1C) + 0xC, e.r32(z2));
            e.w32(s + 0x30, e.r32(s + 0x30) - d);
            if (st != 0) break;
            if (e.r32(e.r32(s + 0x28) + 0x10) == 0) break;
        }
    }
    const u32 ob = e.r32(s + 0x20);
    const u32 z = e.r32(s + 0x28);
    const u32 v = e.r32(ob + 8) - e.r32(z + 0x10);
    const u32 b = e.r32(ob);
    e.w32(ob + 4, v);
    e.w32(ob + 0xC, b);
    return ob;
}

// 00BE4620 BSP_Stream_ReadLengthPrefixedString(out, total) ret 8 -> EAX = out (string returned by value).
// len = vt+38h(&c1); temp T = Resize(len) filled with ' '; vt+24h(T.ptr | 0109DB64, len, &c2); *total = c1 + c2;
// out = T (out is NOT freed first: it is the caller's return slot); T returned to the pool.
// NOTE (crash 02:57 review): when T.ptr is 0 after Resize the exe reads `len` bytes into 0109DB64 (static empty string)
// = global overwrite; kept identical (REPORT.md).
template <class E>
u32 stream_read_lpstring_be4620(E& e, u32 s, u32 out, u32 total) {
    const u32 c1 = e.local(4), c2 = e.local(4), T = e.local(8);
    e.w32(c1, 0);
    const u32 len = call_i(e, vfn(e, s, 0x38), s, {c1});
    e.w32(T, 0);
    e.w32(T + 4, 0);
    if (len == 0) {
        if (total) e.w32(total, e.r32(c1));
        e.w32(out, 0);
        e.w32(out + 4, 0);
        if (out != T) call_v(e, kStrResize, out, {0, 1});
        return out;
    }
    call_v(e, kStrResize, T, {len, 1});
    const u32 tl = e.r32(T), tp = e.r32(T + 4);
    if (tl > 0) crt_memset(e, tp, 0x20, tl);
    e.w32(c2, 0);
    call_v(e, vfn(e, s, 0x24), s, {tp ? tp : ::game::exe::var::data::data_109DB64, len, c2});
    if (total) e.w32(total, e.r32(c1) + e.r32(c2));
    e.w32(out, 0);
    e.w32(out + 4, 0);
    if (out != T) {
        call_v(e, kStrResize, out, {tl, 1});
        if (tl) crt_memcpy(e, e.r32(out + 4), tp, e.r32(out));
    }
    if (tp) {
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {tp, tl + 1, 1});
    }
    return out;
}

// 00A85B50 BSP_SoundStream_AdvanceRow(dt) ret 4 -> AL. this: +0 target, +4 current, +8 speed (float).
// speed == 0 -> 0. step = speed*dt; current moves toward target by step, clamped (then speed = 0). Template R = x87 PC.
template <class R, class E>
u32 sound_advance_row_a85b50(E& e, u32 s, u32 dt_bits) {
    const u32 spb = e.r32(s + 8);
    const float sp = fbits(spb);
    if (sp == 0.0f) return 0;   // ucomiss ordered-equal only (NaN goes on)
    const float step = st<R>((R)fbits(x87copy(spb)) * (R)fbits(x87copy(dt_bits)));
    const u32 Tb = x87copy(e.r32(s));
    const float T = fbits(Tb);
    const float P = fbits(x87copy(e.r32(s + 4)));
    float np;
    if (T > P) {
        np = st<R>((R)P + (R)step);
        e.wf(s + 4, np);
        if (!(np >= T)) return 1;   // fcomi unordered sets CF: jb taken
    } else if (P > T) {
        np = st<R>((R)P - (R)step);
        e.wf(s + 4, np);
        if (!(T >= np)) return 1;
    } else {   // equal or unordered
        e.w32(s + 8, 0);
        return 0;
    }
    e.w32(s + 4, Tb);
    e.w32(s + 8, 0);
    return 1;
}

}  // namespace vfsa
