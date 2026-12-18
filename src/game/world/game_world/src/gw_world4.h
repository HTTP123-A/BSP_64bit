// gw_world4.h - game_world port, luot 4 (port_game_world_1211, claude3, 11/12/2026). CHUA THU trong game.
//
// Same rules as gw_world2.h / gw_world3.h: capstone listings in MOD\agents\claude3\port_game_world_1211\asm,
// template<class E> over the u32-address Env, unported children through the exe address (e.call). SEH frames of the
// exe (fs:[0] + state) are not rebuilt (children do not throw in the game: operator new aborts), same choice as lot 3.
// Checked-iterator tests (0xBF6713 _invalid_parameter_noinfo) are kept in exe order.
#pragma once
#include "gw_world3.h"
#include "../../../shared/ipc/lua_reader_inplace.h"

namespace gw {

constexpr u32 kNewArr = ::game::exe::fn::memory::takeBytes;   // operator new (cdecl, 1 arg) used by the pointer arrays
constexpr u32 kFreeArr = ::game::exe::fn::crt::free;  // free (cdecl, 1 arg)

// pointer array {data +0, count +4, cap +8} push_back (inlined in B6EB00 / 694850): full -> cap = 2*cap + 2, new array
// (copy count elements, placement test on the slot address), free the old data; slot = data + 4*count (null test).
template <class E>
inline void ptrarr_push(E& e, u32 d, u32 val) {
    if (e.r32(d + 4) == e.r32(d + 8)) {
        const u32 cap = e.r32(d + 8) * 2u + 2u;
        e.w32(d + 8, cap);
        const u32 arr = call_i(e, kNewArr, 0, {cap * 4u});
        u32 c = arr;
        for (u32 i = 0; i < e.r32(d + 4); ++i, c += 4) {
            if (c) e.w32(c, e.r32(e.r32(d) + 4u * i));
        }
        const u32 old = e.r32(d);
        if (old) call_v(e, kFreeArr, 0, {old});
        e.w32(d, arr);
    }
    const u32 slot = e.r32(d) + 4u * e.r32(d + 4);
    if (slot) e.w32(slot, val);
    e.w32(d + 4, e.r32(d + 4) + 1u);
}

// ================================================================== Observer
// 0x6952A0 Observer_UnregisterPair (ECX observed, EDX observer), ret 0. Under the owner lock: pair (0x6949D0); clear
// every slot of the schedule vector [E198E4] (+4 begin, +8 end) that points at it; refcount +0Ch -= 1, at 0: erase the
// pair from both edge arrays (0x694F60, ECX array, EDX pair) and vt[0](1).
template <class E>
void observer_unregister_pair_6952a0(E& e, u32 a, u32 b) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    const u32 p = call_cx_dx_i(e, ::game::exe::fn::other::BSP_Observer_FindPair, a, b);
    if (p) {
        const u32 vec = e.r32(::game::exe::var::shared::telling);
        u32 it = e.r32(vec + 4);
        if (it > e.r32(vec + 8)) invalid_param(e);
        for (;;) {
            const u32 v = e.r32(::game::exe::var::shared::telling);
            const u32 end = e.r32(v + 8);
            if (e.r32(v + 4) > end) invalid_param(e);
            if (vec != v) invalid_param(e);
            if (it == end) break;
            if (!(it < e.r32(vec + 8))) invalid_param(e);
            if (e.r32(it) == p) {
                if (!(it < e.r32(vec + 8))) invalid_param(e);
                e.w32(it, 0);
            }
            if (!(it < e.r32(vec + 8))) invalid_param(e);
            it += 4;
        }
        const u32 rc = e.r32(p + 0x0C) - 1u;
        e.w32(p + 0x0C, rc);
        if (rc == 0) {
            const u32 pa = e.r32(p + 4) + 4;
            const u32 pb = e.r32(p + 8);
            call_cx_dx(e, ::game::exe::fn::other::BSP_ObserverEdgeArray_Erase, pa, p);
            call_cx_dx(e, ::game::exe::fn::other::BSP_ObserverEdgeArray_Erase, pb + 4, p);
            call_v(e, vfn(e, p, 0), p, {1u});
        }
    }
    obs_unlock(e, L);
}

// 0x694850 ObserverEdge_Create (ECX observed, EDX observer), ret 0, EAX = edge: under the owner lock new(10h)
// {vt CF7E64, a, b, refcount 1}, pushed on a's array (+4) and b's array (+4).
template <class E>
u32 observer_edge_create_694850(E& e, u32 a, u32 b) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    u32 p = call_i(e, kNew, 0, {0x10u});
    if (p) {
        e.w32(p, ::game::exe::var::rdata::rdata_CF7E64);
        e.w32(p + 4, a);
        e.w32(p + 8, b);
        e.w32(p + 0x0C, 1);
    }
    ptrarr_push(e, a + 4, p);
    ptrarr_push(e, b + 4, p);
    obs_unlock(e, L);
    return p;
}

// 0x6944C0 ObserverEdgeArray_ExchangeContents (ECX A, EDX B: {data, count, cap}), ret 0: copy of A in a temporary
// array, A = B (grow when cap < count), B = old A (grow), free the temporary.
template <class E>
void observer_edge_exchange_6944c0(E& e, u32 A, u32 B) {
    const u32 n = e.r32(A + 4);
    u32 tmp = 0, cnt = 0;
    if (n) {
        tmp = call_i(e, kNewArr, 0, {n * 4u});
        cnt = n;
        u32 c = tmp;
        for (u32 i = 0; i < n; ++i, c += 4)
            if (c) e.w32(c, e.r32(e.r32(A) + 4u * i));
    }
    if (e.r32(A + 4)) e.w32(A + 4, 0);
    // A <- B
    {
        const u32 m = e.r32(B + 4);
        if (e.r32(A + 8) < m) {
            e.w32(A + 8, m);
            const u32 arr = call_i(e, kNewArr, 0, {m * 4u});
            u32 c = arr;
            for (u32 i = 0; i < e.r32(A + 4); ++i, c += 4)
                if (c) e.w32(c, e.r32(e.r32(A) + 4u * i));
            const u32 old = e.r32(A);
            if (old) call_v(e, kFreeArr, 0, {old});
            e.w32(A, arr);
        }
        e.w32(A + 4, e.r32(B + 4));
        if (e.r32(B + 4)) {
            for (u32 i = 0; i < e.r32(B + 4); ++i) {
                const u32 d = e.r32(A) + 4u * i;
                if (d) e.w32(d, e.r32(4u * i + e.r32(B)));
            }
            if (e.r32(B + 4)) e.w32(B + 4, 0);
        }
    }
    // B <- old A
    if (e.r32(B + 8) < cnt) {
        e.w32(B + 8, cnt);
        const u32 arr = call_i(e, kNewArr, 0, {cnt * 4u});
        u32 c = arr;
        for (u32 i = 0; i < e.r32(B + 4); ++i, c += 4)
            if (c) e.w32(c, e.r32(e.r32(B) + 4u * i));
        const u32 old = e.r32(B);
        if (old) call_v(e, kFreeArr, 0, {old});
        e.w32(B, arr);
    }
    e.w32(B + 4, cnt);
    for (u32 i = 0; i < cnt; ++i) {
        const u32 d = e.r32(B) + 4u * i;
        if (d) e.w32(d, e.r32(4u * i + tmp));
    }
    if (tmp) call_v(e, kFreeArr, 0, {tmp});
}

// 0x695F90 ObserverEdges_DispatchSchedule (ECX owner {+4 data, +8 count}, EDX callback), ret 0. Under the owner lock:
// start = size of the schedule vector [E198E4]; push every edge of the owner (inline push_back or 0x695BC0 insert at
// end); for i in start..size: slot != 0 -> callback(ECX owner, EDX slot->+8); 0x695D00(start, 0) on the vector.
template <class E>
void observer_dispatch_schedule_695f90(E& e, u32 s, u32 cb) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    u32 V = e.r32(::game::exe::var::shared::telling);
    const u32 vb = e.r32(V + 4);
    const u32 start = vb ? (u32)((i32)(e.r32(V + 8) - vb) >> 2) : 0u;
    u32 it = e.r32(s + 4);
    u32 end = it + 4u * e.r32(s + 8);
    if (it != end) {
        const u32 edge_slot = e.local(4);
        const u32 ret_slot = e.local(8);
        for (;;) {
            const u32 b0 = e.r32(V + 4);
            const u32 edge = e.r32(it);
            e.w32(edge_slot, edge);
            const u32 sz = b0 ? (u32)((i32)(e.r32(V + 8) - b0) >> 2) : 0u;
            if (b0 && sz < (u32)((i32)(e.r32(V + 0x0C) - b0) >> 2)) {
                const u32 w = e.r32(V + 8);
                e.w32(w, edge);
                e.w32(V + 8, w + 4);
            } else {
                const u32 en = e.r32(V + 8);
                if (b0 > en) invalid_param(e);
                call_v(e, ::game::exe::fn::other::STL_inst_00695bc0, V, {ret_slot, V, en, edge_slot});
            }
            end = e.r32(s + 4) + 4u * e.r32(s + 8);
            V = e.r32(::game::exe::var::shared::telling);
            it += 4;
            if (it == end) break;
        }
    }
    const u32 b1 = e.r32(V + 4);
    const u32 n = b1 ? (u32)((i32)(e.r32(V + 8) - b1) >> 2) : 0u;
    for (u32 i = start; i != n; ++i) {
        const u32 vp = V + 4;
        const u32 d = e.r32(V + 4);
        if (!d || !(i < (u32)((i32)(e.r32(V + 8) - d) >> 2))) {
            invalid_param(e);
            V = e.r32(::game::exe::var::shared::telling);
        }
        const u32 x = e.r32(e.r32(vp) + 4u * i);
        if (x) {
            call_cx_dx(e, cb, s, e.r32(x + 8));
            V = e.r32(::game::exe::var::shared::telling);
        }
    }
    call_v(e, ::game::exe::fn::other::fn_695D00, V, {start, 0u});
    obs_unlock(e, L);
}

// ================================================================== Node
// 0xB6EB00 NativeNodePool_AllocateRawSlot (thiscall pool), ret 0, EAX = slot (178h bytes). Lock +0Ch (depth +24h).
// Current slab +34h (-1: new slab 0x2F44 bytes, 0xB6DD10(index), pushed on {+28 data, +2C count, +30 cap}).
// Slab: free stack u16 [+2F00 + 2*k], top u16 +2F40. Empty slab: next slab index with a free slot, or -1.
template <class E>
u32 node_pool_alloc_b6eb00(E& e, u32 s) {
    const u32 lk = s + 0x0C;
    call_v(e, e.r32(kIatEnterCs), 0, {lk});
    e.w32(lk + 0x18, e.r32(lk + 0x18) + 1u);
    if (e.r32(s + 0x34) == 0xFFFFFFFFu) {
        e.w32(s + 0x34, e.r32(s + 0x2C));
        const u32 p = call_i(e, kNew, 0, {0x2F44u});
        const u32 slab = p ? call_i(e, ::game::exe::fn::other::BSP_NativeNodePoolSlab_Construct, p, {e.r32(s + 0x34)}) : 0u;
        ptrarr_push(e, s + 0x28, slab);
    }
    const u32 slab = e.r32(e.r32(s + 0x28) + 4u * e.r32(s + 0x34));
    const u16 top = (u16)(e.r16(slab + 0x2F40) - 1u);
    e.w16(slab + 0x2F40, top);
    const u32 r = (u32)e.r16(slab + 2u * top + 0x2F00) * 0x178u + slab;
    if (top == 0) {
        u32 i = e.r32(s + 0x34) + 1u;
        e.w32(s + 0x34, 0xFFFFFFFFu);
        if (i < e.r32(s + 0x2C)) {
            u32 c = e.r32(s + 0x28) + 4u * i;
            for (;;) {
                if (e.r16(e.r32(c) + 0x2F40) != 0) {
                    e.w32(s + 0x34, i);
                    break;
                }
                ++i;
                c += 4;
                if (!(i < e.r32(s + 0x2C))) break;
            }
        }
    }
    e.w32(lk + 0x18, e.r32(lk + 0x18) - 1u);
    call_v(e, e.r32(kIatLeaveCs), 0, {lk});
    return r;
}

// 0x5A3EF0 Node_FindChildByName (stdcall: parent, NativeString by value {len, chars}, float factor), ret 10h.
// For every child (+34h first, +3Ch next): name header = child+54h (0xB6D800 inlined: lea eax,[ecx+54h]); part after
// the first CF00B0 separator (strstr) as substring (0x469840); equal length and _stricmp == 0 (empty == empty) ->
// 0xB6DA70 SetVisibilityFactor(factor, 0). Substring and the by-value name go back to the sized pool (0xBD1510).
template <class E>
void node_find_child_by_name_5a3ef0(E& e, u32 parent, u32 len, u32 chars, u32 factor) {
    u32 ch = e.r32(parent + 0x34);
    if (ch) {
        const u32 sub = e.local(8);
        do {
            const u32 hdr = ch + 0x54;
            const u32 nm = e.r32(hdr + 4);
            u32 idx = 0xFFFFFFFFu;
            if (nm) {
                const u32 f = call_i(e, ::game::exe::fn::other::strstr, 0, {nm, ::game::exe::var::rdata::rdata_CF00B0});   // strstr
                if (f) idx = f - e.r32(hdr + 4);
            }
            idx += 1;
            if ((i32)idx < 0) idx = 0;
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Substring, hdr, {sub, idx, 0x7FFFFFFFu});
            const u32 sl = e.r32(sub);
            if (sl == len) {
                u32 c;
                if (sl == 0) c = len ? 0xFFFFFFFFu : 0u;
                else if (len == 0) c = 1;
                else c = call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(sub + 4), chars});   // _stricmp
                if (c == 0) call_v(e, ::game::exe::fn::node::setVisibility, ch, {x87copy(factor), 0u});
            }
            const u32 sc = e.r32(sub + 4);
            if (sc) {
                const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
                call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {sc, e.r32(sub) + 1u, 1u});
            }
            ch = e.r32(ch + 0x3C);
        } while (ch);
    }
    if (chars) {
        const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
        call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {chars, len + 1u, 1u});
    }
}

// ================================================================== World
// 0x905080 World_AddMatrixInterpolator (thiscall world, key, 7 floats, ...), ret 20h: list +4B0 (head +4B4) gets a
// node (0x9045C0 buynode + 0x904E50 incsize) at the end: +8 key, +0C..+24 the 7 floats (movss copies), +28 matrix of
// key+74h (0x4134F0), +68 = [F876A4]. Every access to the last node is checked (2x 0xBF6713 test, exe order).
template <class E>
void world_add_matrix_interp_905080(E& e, u32 s, u32 key, const u32* fv) {
    const u32 lst = s + 0x4B0;
    const u32 head = e.r32(s + 0x4B4);
    const u32 val = e.local(0x60);
    const u32 node = call_i(e, ::game::exe::fn::ai::STL_list_buynode, lst, {head, e.r32(head + 4), val});
    call_v(e, 0x904E50, lst, {1u});
    e.w32(head + 4, node);
    e.w32(e.r32(node + 4), node);
    auto last = [&]() {
        const u32 h = e.r32(lst + 4);
        const u32 it = e.r32(h + 4);
        if (it == h) invalid_param(e);
        if (it == e.r32(lst + 4)) invalid_param(e);
        return it;
    };
    u32 it = last();
    e.w32(it + 8, key);
    it = last();
    e.w32(it + 0x0C, fv[0]);
    e.w32(it + 0x10, fv[1]);
    e.w32(it + 0x14, fv[2]);
    it = last();
    e.w32(it + 0x18, fv[3]);
    e.w32(it + 0x1C, fv[4]);
    e.w32(it + 0x20, fv[5]);
    it = last();
    e.w32(it + 0x24, fv[6]);
    it = last();
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, it + 0x28, {key + 0x74});
    const u32 t = e.r32(::game::exe::var::gameTime);
    it = last();
    e.w32(it + 0x68, t);
}

// 0x951820 EntityIdTable_LoadUsed (thiscall table, stream), ret 4. Stream vt[4](0, D19B8C) begin; for i = 0..:
// vt[14h](1, i) == 0 -> stop; vt[10h](1, i, 1, &id16) reads the id (the u16 lives in the exe's argument slot);
// free list empty (+50h) -> 0x951720 rebuild; entry (id 0: +10h, else (id - [+4])*16 + [+4Ch]) moves from its list
// into list +3Ch with +0C = DEEEDEEE (count +50h - 1); entry of id moves into list +1Ch with +0C = 0 (count + 1).
// vt[8]() end.
template <class E>
void entity_id_table_load_used_951820(E& e, u32 s, u32 st) {
    call_v(e, vfn(e, st, 4), st, {0u, ::game::exe::var::text::used});
    const u32 idp = e.local(4);
    e.w32(idp, st);
    auto relink = [&](u32 x, u32 tag, u32 H) {
        const u32 nx = e.r32(x), pv = e.r32(x + 4);
        e.w32(x + 0x0C, tag);
        e.w32(nx + 4, pv);
        e.w32(e.r32(x + 4), e.r32(x));
        e.w32(x + 4, H);
        const u32 f = e.r32(H);
        e.w32(x, f);
        e.w32(f + 4, x);
        e.w32(e.r32(x + 4), x);
    };
    for (u32 i = 0;; ++i) {
        if (!(call_i(e, vfn(e, st, 0x14), st, {1u, i}) & 0xFFu)) break;
        call_v(e, vfn(e, st, 0x10), st, {1u, i, 1u, idp});
        const u32 id = e.r16(idp);
        if (e.r32(s + 0x50) == 0) call_v(e, ::game::exe::fn::scene::EntityIdTable_RebuildFreeList, s, {});
        const u32 x = id ? ((id - e.r32(s + 4)) << 4) + e.r32(s + 0x4C) : e.r32(s + 0x10);
        relink(x, 0xDEEEDEEEu, s + 0x3C);
        e.w32(s + 0x50, e.r32(s + 0x50) - 1u);
        const u32 y = ((id - e.r32(s + 4)) << 4) + e.r32(s + 0x4C);
        relink(y, 0, s + 0x1C);
        e.w32(s + 0x50, e.r32(s + 0x50) + 1u);
    }
    call_v(e, vfn(e, st, 8), st, {});
}

// 0x59E120 Game_ClampPointToWorldBoundsXZ (stdcall point*, 2 unused args), ret 0Ch. Bounds of [E188A8]: X +711C/+7128,
// Z +7124/+7130 (min/max by x87 compare, NaN -> the second operand), widened by 500.0; x then z clamped with the exe
// compare order (lo > v -> lo, else v > hi -> hi, else v).
template <class E>
void game_clamp_point_xz_59e120(E& e, u32 pt) {
    const u32 g = e.r32(kGame);
    const float a = fbits(x87copy(e.r32(g + 0x711C)));
    const float b = fbits(x87copy(e.r32(g + 0x7128)));
    const float c = fbits(x87copy(e.r32(g + 0x7124)));
    const float d = fbits(x87copy(e.r32(g + 0x7130)));
    const float lox = (b > a) ? a : b;
    const float hix = (a > b) ? a : b;
    const float loz = (d > c) ? c : d;
    const float hiz = (c > d) ? c : d;
    const float hx = st(rnd((double)hix + 500.0));
    const float lx = st(rnd((double)lox - 500.0));
    const float x = fbits(x87copy(e.r32(pt)));
    float rx;
    if (lx > x) rx = lx;
    else if (x > hx) rx = hx;
    else rx = x;
    const float hz = st(rnd((double)hiz + 500.0));
    e.wf(pt, rx);
    const float lz = st(rnd((double)loz - 500.0));
    const float z = fbits(x87copy(e.r32(pt + 4)));
    float rz;
    if (lz > z) rz = lz;
    else if (z > hz) rz = hz;
    else rz = z;
    e.wf(pt + 4, rz);
}

// ================================================================== Game init / misc (batch B)
// sized pool return of a block: 0x419CC0()->0xBD1510(chars, size, 1)
template <class E>
inline void pool_return(E& e, u32 chars, u32 size) {
    const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
    call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {chars, size, 1u});
}
// NativeString {0,0} resized to n (0x41DD40(n, 1)) and filled with the C string `lit` (memcpy len + 1)
template <class E>
inline void native_str_lit(E& e, u32 str, u32 n, u32 lit) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {n, 1u});
    const u32 c = e.r32(str + 4);
    if (c) call_v(e, ::game::exe::fn::other::memcpy, 0, {c, lit, e.r32(str) + 1u});
}

// 0x780DB0 MultiScore_Construct (thiscall, owner arg), ret 4, EAX = this. Base 0x77EED0, vtables, role 9
// (0x77F2D0), then in a borrowed Lua state (local LuaStateOwner 4C8h): globals[name] = {} and name[0..7] = {} for
// D04080 / D04070 (NativeString lengths 0Ah / 0Fh).
template <class E>
u32 multiscore_construct_780db0(E& e, u32 s, u32 owner) {
    call_v(e, ::game::exe::fn::ordnance::construct, s, {owner});
    e.w32(s, ::game::exe::var::rdata::rdata_D040B8);
    e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D040A0);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D04098);
    e.w32(s + 0x170, ::game::exe::var::rdata::rdata_D04094);
    e.w32(s + 0x1E4, ::game::exe::var::rdata::rdata_D0408C);
    e.w32(s + 0xC4, 0x60);
    e.w32(s + 0x54, 2);
    e.w32(s + 0x58, 0);
    call_v(e, ::game::exe::fn::network::Unit_AssignSingleDeviceRole, s, {9u});
    e.w8(s + 0x310, 0);
    const u32 L = e.local(0x4D0);
    const u32 str = e.local(8);
    const u32 t = e.local(0x20);
    const u32 obj = e.local(0x20);
    call_v(e, ::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, L, {e.r32(e.r32(e.r32(e.r32(kGame) + 0x1A08) + 4) + 4)});
    const u32 names[2] = {::game::exe::var::text::MultiScore, ::game::exe::var::text::MultiScore_save};
    const u32 lens[2] = {0x0Au, 0x0Fu};
    for (int k = 0; k < 2; ++k) {
        native_str_lit(e, str, lens[k], names[k]);
        const u32 gl = call_i(e, ::game::exe::fn::lua::globals, L, {t});
        call_v(e, ::game::exe::fn::mission::setTableAtName, gl, {str});
        call_v(e, ::game::exe::fn::lua::end, t, {});
        if (e.r32(str + 4)) pool_return(e, e.r32(str + 4), e.r32(str) + 1u);
        const u32 g2 = call_i(e, ::game::exe::fn::lua::globals, L, {t});
        call_v(e, ::game::exe::fn::lua::byName, g2, {obj, names[k]});
        call_v(e, ::game::exe::fn::lua::end, t, {});
        for (u32 i = 0; i < 8; ++i) call_v(e, ::game::exe::fn::mission::setTableAtIndex, obj, {i});
        call_v(e, ::game::exe::fn::lua::end, obj, {});
    }
    call_v(e, ::game::exe::fn::mission::endScripts, L, {});
    return s;
}

// 0x4D5BD0 Game_ApplyMapBounds (thiscall game), ret 0 (tail jump to 0x4C71C0). 0x4C7DD0; the 48 map-box floats of
// E189A0.. copied (movss) to +705C..+70B8 / +70EC..+7118 / +70BC..+70E8; if (byte +61C || +1FE4 || mode 8/9) and
// mode +614 <= 7 (jump table 4D6254): box of the mode -> +711C..+7130 (x87 copies), else -+[E0826C]/2, +-[E08270]/2
// with +7120 = +712C = 0. 4 border lists (+7134 + 0Ch*i): 3 records new(44h) {+0 span(i)/3 (0x4B6C40 ST0), +4 = 2}.
template <class E>
void game_apply_map_bounds_4d5bd0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::scene::GamePayloadLists_ClearActualStorage, s, {});
    for (u32 i = 0; i < 24; ++i) e.w32(s + 0x705C + 4 * i, e.r32(::game::exe::var::data::data_E189A0 + 4 * i));
    for (u32 i = 0; i < 12; ++i) e.w32(s + 0x70EC + 4 * i, e.r32(::game::exe::var::data::data_E18A00 + 4 * i));
    for (u32 i = 0; i < 12; ++i) e.w32(s + 0x70BC + 4 * i, e.r32(::game::exe::var::data::data_E18A30 + 4 * i));
    const u32 m = e.r32(s + 0x614);
    static const u32 box[8] = {0x705C, 0x7074, 0x708C, 0x70A4, 0x70EC, 0x7104, 0x70BC, 0x70D4};
    if ((e.r8(s + 0x61C) || e.r32(s + 0x1FE4) || m == 9 || m == 8) && m <= 7) {
        for (u32 i = 0; i < 6; ++i) e.w32(s + 0x711C + 4 * i, x87copy(e.r32(s + box[m] + 4 * i)));
    } else {
        const float a = st(rnd(-(double)e.rf(::game::exe::var::data::data_E0826C) * 0.5));
        const float b = st(rnd((double)e.rf(::game::exe::var::data::data_E08270) * 0.5));
        e.w32(s + 0x7120, 0);
        e.wf(s + 0x711C, a);
        e.wf(s + 0x7124, b);
        const float c = st(rnd((double)e.rf(::game::exe::var::data::data_E0826C) * 0.5));
        e.w32(s + 0x712C, 0);
        const float d = st(rnd(-(double)e.rf(::game::exe::var::data::data_E08270) * 0.5));
        e.wf(s + 0x7128, c);
        e.wf(s + 0x7130, d);
    }
    const u32 val = e.local(4);
    for (u32 i = 0; i < 4; ++i) {
        const u32 lst = s + 0x7134 + 0x0C * i;
        for (int k = 3; k > 0; --k) {
            const u32 p = call_i(e, kNew, 0, {0x44u});
            e.w32(val, p);
            e.w32(p + 4, 2);
            const double span = call_d(e, ::game::exe::fn::scene::Game_GetMapBoxSpan, s, {i});
            e.wf(p, st(rnd(span / 3.0)));
            const u32 head = e.r32(lst + 4);
            const u32 node = call_i(e, ::game::exe::fn::menu::STL_List_BuyNode, lst, {head, e.r32(head + 4), val});
            call_v(e, ::game::exe::fn::other::STL_List_IncrementSizeChecked_004cf450, lst, {1u});
            e.w32(head + 4, node);
            e.w32(e.r32(node + 4), node);
        }
    }
    call_v(e, ::game::exe::fn::other::BSP_World_LayoutBorderZoneRecords, s, {});
}

// 0x4DD7C0 Game_CompleteLeaderboardRead (thiscall game), ret 0, EAX = status. Overlapped +7038, state +7058 (0 ->
// 8000FFFF; 1 read, 2 write). XGetOverlappedResult thunk A4D42E (ov, 0, 1) / extended error thunk A4D422 (ov).
// Done: results +7054 -> local LeaderboardResults (0x4DCA80, rows 0x4BCD20, names 0x4C5E60 / 0x4C5E20) or the
// empty-board prompt (0x531B00, 11 stack args incl. a by-value NativeString), 0x564F60 notify, 0x4D9CA0 destroy.
template <class E>
u32 game_complete_lb_read_4dd7c0(E& e, u32 s) {
    if (e.r32(s + 0x7058) == 0) return 0x8000FFFFu;
    const u32 ov = s + 0x7038;
    if (e.r32(ov) == 0x3E5 && e.r32(s + 0x7058) != 1) return 0x3E5;
    const u32 r = call_i(e, ::game::exe::fn::network::fn_A4D42E, 0, {ov, 0u, 1u});
    if (r != 0 && e.r32(s + 0x7058) != 1) {
        e.w32(s + 0x7058, 0);
        return 0x80004005u;
    }
    const u32 v = e.r32(s + 0x7058);
    if (v == 2) {
        if ((i32)call_i(e, ::game::exe::fn::network::fn_A4D422, 0, {ov}) < 0) {
            e.w32(s + 0x7058, 0);
            return 0x80004005u;
        }
    } else if (v != 1) {
        e.w32(s + 0x7058, 0);
        return 0x3E5;
    }
    e.w32(s + 0x7058, 0);
    const u32 L = e.r32(s + 0x7054);
    if (!L) return 0;
    const u32 R = e.local(0x20);
    e.w32(R + 4, 0);
    e.w32(R + 8, 0);
    e.w32(R + 0x0C, 0);
    if (e.r32(L) != 0) {
        const u32 bp = e.r32(L + 4);
        e.w32(e.r32(e.r32(::game::exe::var::menus::main) + 0x6C) + 0x14C, e.r32(bp + 4));
        call_v(e, ::game::exe::fn::network::Leaderboard_ProcessReadResults, R, {e.r32(bp + 8)});
        if (e.r32(bp + 8) != 0) {
            const u32 ws = e.local(8);
            u32 off = 0;
            for (u32 i = 0; i < e.r32(bp + 8); ++i, off += 0x30) {
                const u32 row = e.r32(bp + 0x0C) + off;
                const u32 d = call_i(e, ::game::exe::fn::network::fn_4BCD20, R, {i});
                e.w8(d, 1);
                e.w32(d + 4, e.r32(row + 8));
                call_v(e, ::game::exe::fn::other::BSP_WideString_ConstructFromCString, ws, {row + 0x18});
                call_v(e, ::game::exe::fn::menu::assignWide, d + 8, {ws});
                if (e.r32(ws + 4)) pool_return(e, e.r32(ws + 4), e.r32(ws) * 2u + 2u);
                e.w32(d + 0x10, e.r32(row + 0x10));
                e.w32(d + 0x58, e.r32(row));
                e.w32(d + 0x5C, e.r32(row + 4));
                e.w32(d + 0x14, e.r32(row + 0x28));
            }
        }
    } else {
        const u32 A = e.local(8), B = e.local(8), T = e.local(8);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, A, {::game::exe::var::strings::empty});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, B, {::game::exe::var::text::FE_pc_xsm_requireslive});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, T, {::game::exe::var::strings::empty});
        const u32 scr = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
        call_v(e, ::game::exe::fn::menuPromptScreen::raise, scr, {2u, B, 2u, 0u, 0u, A, 0u, 0u, e.r32(T), e.r32(T + 4), 1u});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, B, {});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, A, {});
    }
    call_v(e, ::game::exe::fn::network::LeaderboardsScreen_OnReadComplete, e.r32(e.r32(::game::exe::var::menus::main) + 0x6C), {R});
    call_v(e, ::game::exe::fn::network::fn_4D9CA0, R, {});
    return 0;
}

// 0x4DC6A0 Game_ConstructGlobalSubsystems (thiscall game), ret 0. FileBlock of CE7CAC (0xBE0A30 / 0xBDCB30), Lua
// folders + config loaders, Lua string CE4DE0, every effect name of GlobalConfig +10h (8-byte entries) acquired
// (0x871BA0, EDX = name) and pushed on +718C (0x4D9C00; handle released by InterlockedDecrement / vt[0]),
// GlobalConfig +2D8 = 0, then 5 singletons new + ctor + load (+21D0, +21E4, [F88C30], +21E0, +21C4).
template <class E>
void game_construct_globals_4dc6a0(E& e, u32 s) {
    const u32 str = e.local(8);
    const u32 fb = e.local(0x40);
    const u32 h = e.local(4);
    native_str_lit(e, str, 0x0B, ::game::exe::var::text::Game_Global);
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Construct, fb, {str, 1u});
    if (e.r32(str + 4)) pool_return(e, e.r32(str + 4), e.r32(str) + 1u);
    call_v(e, ::game::exe::fn::script::BSP_MissionLua_RunGlobalScriptFolders, e.r32(s + 0x1A08), {});
    call_v(e, ::game::exe::fn::other::BSP_RaceConfig_Load, 0, {});
    call_v(e, ::game::exe::fn::mission::load_robot_config, 0, {});
    call_v(e, ::game::exe::fn::ai::function_6F7B50, 0, {});
    call_v(e, ::game::exe::fn::ships::ReconTables_Install, 0, {});
    call_v(e, ::game::exe::fn::other::BSP_MarkerClasses_LoadGlobals, 0, {});
    const u32 lm = e.r32(e.r32(s + 0x1A08) + 4);
    if (lm) call_v(e, ::game::exe::fn::script::BSP_LuaMachine_RunString, lm, {::game::exe::var::text::collectgarbage_collect, 0u, 0u, 2u});
    const u32 one[1] = {1u};
    for (u32 i = 0;; ++i) {
        const u32 g = call_i(e, ::game::exe::fn::score::settings, 0, {});
        const u32 v = e.r32(g + 0x10);
        if (!v || !(i < (u32)((i32)(e.r32(g + 0x14) - v) >> 3))) break;
        const u32 g2 = call_i(e, ::game::exe::fn::score::settings, 0, {});
        const u32 v2 = e.r32(g2 + 0x10);
        if (!v2 || !(i < (u32)((i32)(e.r32(g2 + 0x14) - v2) >> 3))) invalid_param(e);
        const u32 nm = e.r32(g2 + 0x10) + 8u * i;
        const u32 r = e.call(::game::exe::fn::other::BSP_EffectHandle_AcquireByName, h, one, 1, RET_EAX, nm).eax;
        call_v(e, ::game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, s + 0x718C, {r});
        const u32 x = e.r32(h);
        if (x) {
            if (call_i(e, e.r32(kIatDecrement), 0, {x + 4}) == 0) call_v(e, vfn(e, x, 0), x, {});
            e.w32(h, 0);
        }
    }
    e.w32(call_i(e, ::game::exe::fn::score::settings, 0, {}) + 0x2D8, 0);
    struct Sg { u32 size, ctor, slot, load; };
    static constexpr Sg sg[5] = {{0x58, ::game::exe::fn::scene::TrafficConfig_Construct, 0x21D0, ::game::exe::fn::scene::TrafficConfig_LoadPartyPairs}, {0x38, ::game::exe::fn::menu::PanelOwner_Construct, 0x21E4, ::game::exe::fn::menu::Panel_LoadDialogConfiguration},
                             {0x1C4, ::game::exe::fn::other::BSP_PowerupConfig_Construct, 0, ::game::exe::fn::script::BSP_PowerupConfig_LoadLua}, {0x1B0, ::game::exe::fn::other::BSP_WarningManager_Construct, 0x21E0, ::game::exe::fn::mission::WarningManager_Init},
                             {0x7C, ::game::exe::fn::network::WeatherConfig_Construct, 0x21C4, ::game::exe::fn::planes::WeatherConfig_LoadGlobals}};
    for (const Sg& q : sg) {
        const u32 p = call_i(e, kNew, 0, {q.size});
        const u32 x = p ? call_i(e, q.ctor, p, {}) : 0u;
        e.w32(q.slot ? s + q.slot : ::game::exe::var::modifiers, x);
        call_v(e, q.load, x, {});
    }
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Destroy, fb, {});
}

// ================================================================== batch C
// 0x6F7360 FixedStepCallback_RepeatingStep (thiscall callback = CommandBuilding+310h, float dt), ret 4.
// Not in a [E188A8]+1FE4 == 2 replay: inferior-list message when +4C4 and every unit slot (+468, 64h stride, +14)
// is valid (+174 id != 0), HUD rebind; repair of the building (rate [+228]+180) and of each unit (rate +184 /
// +188 / +18C by vt[5Ch]/vt[204h] flags 45h/46h/1Bh); capture (+4B0/+4AC, mode [-2BC] == 2) or the reinforcement
// timer (+464 += dt > (int)+45C and +460 < 3 -> message CFADD0). Always: +4C8 = max(+4C8 - dt, 0) (NaN kept).
template <class E>
void fixedstep_repeating_6f7360(E& e, u32 s, u32 dt) {
    const u32 B = s - 0x310;
    const float fdt = fbits(x87copy(dt));
    if (e.r32(e.r32(kGame) + 0x1FE4) != 2) {
        if (e.r8(s + 0x4C4)) {
            bool skip = false;
            if ((i32)e.r32(s + 0x46C) > 0) {
                u32 el = e.r32(s + 0x468) + 0x14;
                for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x46C); ++i, el += 0x64) {
                    const u32 u = e.r32(el);
                    if (u && e.r16(u + 0x174) == 0) { skip = true; break; }
                }
            }
            if (!skip) {
                const u32 msg = e.local(0x40);
                const u32 r = call_i(e, ::game::exe::fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Cons, msg, {s + 0x468});
                call_v(e, ::game::exe::fn::message::sendToHost, B, {r, 4u, 0u});
                call_v(e, ::game::exe::fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Dest, msg, {});
                const u32 h = e.r32(::game::exe::var::view);
                if (h && call_i(e, ::game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit, e.r32(h + 0x40), {}) == B)
                    call_v(e, ::game::exe::fn::weapons::BSP_HudWeaponGroupScreen_RebindFirstUnit, e.r32(e.r32(::game::exe::var::view) + 0x50), {});
            }
        }
        if (e.r8(s + 0x68)) {
            call_v(e, ::game::exe::fn::other::BSP_CommandBuilding_Repair, B, {B, x87copy(dt), x87copy(e.r32(e.r32(s + 0x228) + 0x180))});
            for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x46C); ++i) {
                const u32 u = e.r32(0x64 * i + e.r32(s + 0x468) + 0x14);
                if (!u) continue;
                u32 rate = e.r32(e.r32(s + 0x228) + 0x184);
                u8 b1 = (u8)call_i(e, vfn(e, u, 0x5C), u, {0x45u});
                u8 b2 = (u8)call_i(e, vfn(e, u, 0x5C), u, {0x46u});
                if ((u8)call_i(e, vfn(e, u, 0x5C), u, {0x1Bu})) {
                    b1 |= (u8)call_i(e, vfn(e, u, 0x204), u, {0x45u});
                    b2 |= (u8)call_i(e, vfn(e, u, 0x204), u, {0x46u});
                }
                if (b1) rate = e.r32(e.r32(s + 0x228) + 0x188);
                else if (b2) rate = e.r32(e.r32(s + 0x228) + 0x18C);
                call_v(e, ::game::exe::fn::other::BSP_CommandBuilding_Repair, B, {u, x87copy(dt), x87copy(rate)});
            }
        }
        if (e.r32(s - 0x2BC) != 2) {
            const float t = st(rnd((double)e.rf(s + 0x464) + (double)fdt));
            e.wf(s + 0x464, t);
            if ((double)t > (double)(i32)e.r32(s + 0x45C) && (i32)e.r32(s + 0x460) < 3) {
                const u32 n = e.r32(s + 0x460) + 1u;
                const u32 msg = e.local(0x40);
                call_v(e, ::game::exe::fn::message::construct, msg, {0xD4u});
                e.w16(msg + 0x18, 0);
                e.w32(msg + 4, 1);
                e.w8(msg + 0x1A, 0);
                e.w32(msg, ::game::exe::var::script::text02o);
                e.w32(msg + 0x1C, n);
                e.w32(msg + 0x20, 0);
                call_v(e, ::game::exe::fn::message::sendToHost, B, {msg, 7u, 0u});
            }
        } else {
            const float a = fbits(x87copy(e.r32(s + 0x4B0)));
            if (fdt < a || fdt != fdt || a != a) {
                e.wf(s + 0x4B0, st(rnd((double)a - (double)fdt)));
            } else {
                const double d = rnd((double)e.rf(s + 0x4AC) - (double)fdt);
                e.wf(s + 0x4B0, st(rnd((double)a + d)));
                call_v(e, ::game::exe::fn::scene::CommandBuilding_CaptureTick, B, {});
            }
        }
    }
    const float v = st(rnd((double)e.rf(s + 0x4C8) - (double)fdt));
    e.wf(s + 0x4C8, (0.0f > v) ? 0.0f : v);
}

// 0x4E5540 Game_BeginStartupSequence (thiscall game), ret 0. [F8ABEC] = 4CEB40; MoviePlayer (new 34h, 0x4F8AF0) in
// [E18D48], vt[10h](), completion 4F89D0. Unless [109CEE8]: command line +7168 switches (strstr, idx != -1) set
// E188AC / E198CC / E18D91 / F8BC50; CE7888 or E188AC -> OnInitOnce(1), OnInitTitle, resource preload; CE7888 also
// OnInit + DrainStateRequests + state request 0Ah (+5D4 = 0Ah), else +5D4 = 2. Otherwise logo sequence (+5D4 = 1,
// new 80h + 0x6851E0 in [E198A4], vt[4]()).
template <class E>
void game_begin_startup_4e5540(E& e, u32 s) {
    e.w32(::game::exe::var::data::data_F8ABEC, ::game::exe::fn::other::BSP_Game_SetPausedByPlatform);
    u32 p = call_i(e, kNew, 0, {0x34u});
    u32 mp = p ? call_i(e, ::game::exe::fn::other::BSP_MoviePlayer_Construct, p, {}) : 0u;
    e.w32(::game::exe::var::moviePlayer, mp);
    call_v(e, vfn(e, mp, 0x10), mp, {});
    call_v(e, ::game::exe::fn::mission::whenFilmEnds, e.r32(::game::exe::var::moviePlayer), {::game::exe::fn::mission::filmEnded});
    bool full = false, init = false;
    if (e.r32(::game::exe::var::data::data_109CEE8) != 0) {
        e.w8(::game::exe::var::data::data_E188AC, 0);
    } else {
        auto has = [&](u32 lit) {
            const u32 c = e.r32(s + 0x7168);
            if (!c) return false;
            const u32 f = call_i(e, ::game::exe::fn::other::strstr, 0, {c, lit});
            return f && f - e.r32(s + 0x7168) != 0xFFFFFFFFu;
        };
        if (has(::game::exe::var::text::skipLogos)) e.w8(::game::exe::var::data::data_E188AC, 1);
        if (has(::game::exe::var::text::noskipLogos)) e.w8(::game::exe::var::data::data_E188AC, 0);
        if (has(::game::exe::var::text::skipTitle)) e.w8(::game::exe::var::data::data_E198CC, 1);
        if (has(::game::exe::var::text::skipBriefings)) e.w8(::game::exe::var::data::allLayersShowOnePage, 1);
        if (has(::game::exe::var::text::lockitMark)) e.w32(::game::exe::var::data::data_F8BC50, 1);
        if (has(::game::exe::var::text::lockitRaw)) e.w32(::game::exe::var::data::data_F8BC50, 2);
        if (has(::game::exe::var::text::skipBriefings)) e.w8(::game::exe::var::data::allLayersShowOnePage, 1);
        if (has(::game::exe::var::text::scn)) {
            e.w8(::game::exe::var::data::data_E198CC, 1);
            e.w8(::game::exe::var::data::data_E188AC, 1);
            full = init = true;
        } else if (e.r8(::game::exe::var::data::data_E188AC)) {
            init = true;
        }
    }
    if (init) {
        call_v(e, ::game::exe::fn::app::BSP_Game_OnInitOnce, s, {1u});
        call_v(e, ::game::exe::fn::mission::showTitle, s, {});
        const u32 c = call_i(e, ::game::exe::fn::app::BSP_GameSingleton_00f8998c_GetOrCreate, 0, {});
        call_v(e, ::game::exe::fn::files::BSP_CommonResourceCache_Preload, c, {});
        if (!full) {
            e.w32(s + 0x5D4, 2);
            return;
        }
        call_v(e, ::game::exe::fn::app::BSP_Game_OnInit, s, {});
        call_v(e, ::game::exe::fn::other::BSP_Game_DrainStateRequests, s, {});
        const u32 v = e.local(4);
        e.w32(s + 0x5D4, 0x0A);
        e.w32(v, 0x0A);
        call_v(e, ::game::exe::fn::mission::addState, s + 0x5D8, {v});
        return;
    }
    e.w32(s + 0x5D4, 1);
    p = call_i(e, kNew, 0, {0x80u});
    const u32 lg = p ? call_i(e, ::game::exe::fn::mission::LogoSequence_Construct, p, {}) : 0u;
    e.w32(::game::exe::var::menu::logoMovieDoneValue, lg);
    call_v(e, vfn(e, lg, 4), lg, {});
}

// 0x77FAD0 NetEntity_ReadReplicationState (thiscall entity), ret 0. 0x9295B0; create message (+C0, kind 2): group
// leader -> group (+284, 0x70DB20) formation (+4FC = byte CA, 0x70EFD0(byte CB)); member -> join group of handle u16
// C8 (0x521E30, CX = id) and copy the member record (0x70D080) offsets (formation 18h) or slots. Save data (kind 3):
// LuaReader over 0x9238A0 data (0x4425C0 by value, 14h) - recon set, fields 290/2D8, group, unit handle 2B0.
// Lua self table "D03DA0", warning channel (vt[5Ch](5) or (18h)), vt[0Ch](+15C, 0) when +15C > 0.
template <class E> inline void repl_lua_reader(E& e, u32 ent, u32 R) {
    const u32 T = e.local(0x14);
    call_v(e, ::game::exe::fn::saved::data, ent, {T});
    call_v(e, ::game::exe::fn::script::BSP_LuaReader_Construct, R, {e.r32(T), e.r32(T + 4), e.r32(T + 8), e.r32(T + 0x0C), e.r32(T + 0x10)});
}
#if defined(_M_IX86)
template <u32 K> inline void repl_lua_reader(Game32EnvT<K>&, u32 ent, u32 R) { saved_lua_reader_inplace(ent, R); }   // ax 13/12
#endif
template <class E>
void netentity_read_repl_77fad0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::app::SEntity_DefaultInitSlotA4, s, {});
    u32 c = e.r32(s + 0xC0);
    if (c && e.r32(c + 4) == 2) {
        const u32 d = e.r32(c + 8);
        if (e.r8(d + 0xC5)) {
            if (e.r8(d + 0xC6)) {
                if (e.r32(s + 0x284) == 0) call_v(e, ::game::exe::fn::other::BSP_UnitGroup_CreateForLeader, s, {});
                e.w32(e.r32(s + 0x284) + 0x4FC, e.r8(d + 0xCA));
                call_v(e, ::game::exe::fn::unitGroup::applyFormationShape, e.r32(s + 0x284), {(u32)e.r8(d + 0xCB)});
            } else {
                // CX = u16 id; the upper half of ECX is whatever 0x9295B0 left (the harness stub keeps ECX = this)
                const u32 h = call_i(e, ::game::exe::fn::entity::ofHandle, (s & 0xFFFF0000u) | e.r16(d + 0xC8), {});
                if (h) {
                    call_v(e, ::game::exe::fn::other::BSP_UnitGroup_JoinOrMerge, s, {h});
                    const u32 rec = call_i(e, ::game::exe::fn::formation::stationOf, e.r32(s + 0x284), {s});
                    if (e.r32(e.r32(s + 0x284) + 0x4FC) == 0x18) {
                        for (u32 i = 0; i < 3; ++i) e.w32(rec + 4 + 4 * i, x87copy(e.r32(d + 0xCC + 4 * i)));
                    } else {
                        for (u32 i = 0; i < 4; ++i) {
                            e.w32(rec + 0x10 + 4 * i, x87copy(e.r32(d + 0xD8 + 4 * i)));
                            e.w32(rec + 0x20 + 4 * i, x87copy(e.r32(d + 0xEC + 4 * i)));
                        }
                    }
                }
            }
        }
    }
    c = e.r32(s + 0xC0);
    if (c && e.r32(c + 4) == 3) {
        const u32 R = e.local(0x20);
        repl_lua_reader(e, s, R);
        call_v(e, ::game::exe::fn::saved::enterKey, R, {0u, ::game::exe::var::text::netEntity});
        call_v(e, ::game::exe::fn::saved::enterKey, R, {0u, ::game::exe::var::text::reconData});
        call_v(e, ::game::exe::fn::files::BSP_ReconDetectionSet_ReadArchive, s + 0x1E4, {R});
        call_v(e, ::game::exe::fn::saved::leaveKey, R, {});
        call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::hasPlrCmd, 3u, s + 0x290});
        if (call_i(e, ::game::exe::fn::script::BSP_LuaReader_HasKey, R, {0u, ::game::exe::var::text::formation}) & 0xFFu) {
            call_v(e, ::game::exe::fn::saved::enterKey, R, {0u, ::game::exe::var::text::formation});
            e.w32(s + 0x284, call_i(e, ::game::exe::fn::ai::UnitGroup_CreateFromScene, R, {}));
            call_v(e, ::game::exe::fn::saved::leaveKey, R, {});
        }
        call_v(e, vfn(e, R, 4), R, {0u, ::game::exe::var::text::lastBanto});
        call_v(e, ::game::exe::fn::other::BSP_SaveReader_ReadUnitHandle, s + 0x2B0, {R});
        call_v(e, vfn(e, R, 8), R, {});
        call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::lastBantoPlayerIndex, 1u, s + 0x2D8});
        call_v(e, ::game::exe::fn::saved::leaveKey, R, {});
        call_v(e, ::game::exe::fn::saved::endReader, R, {});
    }
    const u32 str = e.local(8);
    const u32 obj = e.local(0x20);
    native_str_lit(e, str, 0x0A, ::game::exe::var::text::reconlevel);
    const u32 o = call_i(e, ::game::exe::fn::scriptArgs::thisTableOf, s, {obj});
    call_v(e, ::game::exe::fn::mission::setTableAtName, o, {str});
    call_v(e, ::game::exe::fn::lua::end, obj, {});
    if (e.r32(str + 4)) pool_return(e, e.r32(str + 4), e.r32(str) + 1u);
    if ((call_i(e, vfn(e, s, 0x5C), s, {5u}) & 0xFFu) || (call_i(e, vfn(e, s, 0x5C), s, {0x18u}) & 0xFFu))
        call_v(e, ::game::exe::fn::mission::WarningManager_DispatchGenerateChannel, e.r32(::game::exe::var::missionEvents), {s});
    if (e.r32(s + 0x15C) > 0) call_v(e, vfn(e, s, 0x0C), s, {s + 0x15C, 0u});
}

// 0x766FC0 NetEntityCreateMessage_Construct (thiscall msg; base arg, u16 class, entity, bool name), ret 10h, EAX = msg.
// Snapshot of the entity: ids, position +A4, basis angles (0x42D2E0 of +74), scale |row0| (sqrt, 0 below 1e-10) and
// "scaled" flag |s-1| > 1e-4f, flags 5Ch, waypoints +1AC (unless vt[5Ch](2Ah)), 9 slots +188 (+60 = all equal), owner
// vt[12Ch] (vt[5Ch](5)), name copy (0x438E40 of vt[10h]), group +284 (vt[5Ch](2)): formation, leader id, offsets.
template <class E>
u32 netcreate_construct_766fc0(E& e, u32 m, u32 a1, u32 cls, u32 ent, u32 named) {
    call_v(e, ::game::exe::fn::message::construct, m, {a1});
    e.w16(m + 0x18, 0);
    e.w8(m + 0x1A, 0);
    e.w32(m, ::game::exe::var::rdata::rdata_D03720);
    e.w32(m + 0x4C, 0);
    e.w32(m + 0x50, 0);
    e.w32(m + 0x54, 0);
    e.w8(m + 0xBC, (u8)named);
    e.w32(m + 4, 1);
    e.w16(m + 0x1C, e.r16(ent + 0x174));
    e.w16(m + 0x1E, (u16)cls);
    e.w32(m + 0x40, e.r32(ent + 0x28C));
    const u32 par = e.r32(ent + 0x3C);
    e.w16(m + 0x20, par ? e.r16(par + 0x174) : (u16)0);
    for (u32 i = 0; i < 3; ++i) e.w32(m + 0x24 + 4 * i, x87copy(e.r32(ent + 0xA4 + 4 * i)));
    const u32 bm = ent + 0x74;
    { const u32 out[] = {m + 0x34, m + 0x38}; e.call(::game::exe::fn::matrix::extractNormalizedBasisAngles, bm, out, 2, RET_VOID, m + 0x30); }   // EDX = first angle out
    const double a = e.rf(bm + 4), b = e.rf(bm), c = e.rf(bm + 8);
    const float q = st(rnd(rnd(rnd(a * a) + rnd(b * b)) + rnd(c * c)));
    float r;
    if ((double)q > 1e-10) r = (float)crt_sqrt((double)q);
    else r = 0.0f;
    e.wf(m + 0x104, r);
    const float dv = st(rnd((double)r - 1.0));
    const float ad = fbits(bitsf(dv) & 0x7FFFFFFFu);
    e.w8(m + 0x100, ((double)ad > 9.9999997473787516e-05) ? 1 : 0);
    e.w8(m + 0x3C, e.r8(ent + 0x5C));
    e.w32(m + 0x58, 0);
    e.w32(m + 0x5C, 1);
    e.w8(m + 0x44, 0);
    if (!(call_i(e, vfn(e, ent, 0x5C), ent, {0x2Au}) & 0xFFu)) {
        e.w8(m + 0x88, 1);
        for (u32 i = 0; i < 9; ++i) e.w32(m + 0x8C + 4 * i, e.r32(ent + 0x1AC + 4 * i));
    } else {
        e.w8(m + 0x88, 0);
    }
    e.w32(m + 0xB0, e.r32(ent + 0x54));
    for (u32 i = 0; i < 9; ++i) e.w32(m + 0x64 + 4 * i, e.r32(ent + 0x188 + 4 * i));
    e.w8(m + 0x60, 1);
    {
        const u32 e0 = e.r32(ent + 0x188);
        for (u32 i = 1; i < 9; ++i)
            if (e.r32(ent + 0x188 + 4 * i) != e0) { e.w8(m + 0x60, 0); break; }
    }
    if (call_i(e, vfn(e, ent, 0x5C), ent, {5u}) & 0xFFu) {
        e.w8(m + 0xB4, 1);
        e.w32(m + 0xB8, call_i(e, vfn(e, ent, 0x12C), ent, {}));
    } else {
        e.w8(m + 0xB4, 0);
    }
    const u8 nm = e.r8(m + 0xBC);
    e.w32(m + 0xC0, 0);
    if (nm) {
        const u32 n = call_i(e, vfn(e, ent, 0x10), ent, {});
        e.w32(m + 0xC0, call_i(e, ::game::exe::fn::other::BSP_NativeString_Duplicate, n, {}));
    }
    e.w8(m + 0xC4, e.r8(ent + 0x58));
    e.w8(m + 0xC5, 0);
    if (call_i(e, vfn(e, ent, 0x5C), ent, {2u}) & 0xFFu) {
        const u32 g = e.r32(ent + 0x284);
        e.w8(m + 0xC5, g ? 1 : 0);
        if (g) {
            e.w8(m + 0xCA, e.r8(g + 0x4FC));
            e.w8(m + 0xCB, e.r8(g + 0x500));
            e.w16(m + 0xC8, e.r16(e.r32(g + 0x14) + 0x174));
            const bool lead = ent == e.r32(g + 0x14);
            e.w8(m + 0xC6, lead ? 1 : 0);
            if (!lead) {
                const u8 f = e.r8(m + 0xCA);
                if (f == 0x18) {
                    const u32 tmp = e.local(0x10);
                    const u32 r3 = call_i(e, ::game::exe::fn::ai::UnitGroup_CopyRawMemberVector, g, {tmp, ent});
                    for (u32 i = 0; i < 3; ++i) e.w32(m + 0xCC + 4 * i, x87copy(e.r32(r3 + 4 * i)));
                } else if (f == 6) {
                    const u32 rec = call_i(e, ::game::exe::fn::formation::stationOf, g, {ent});
                    for (u32 i = 0; i < 4; ++i) {
                        e.w32(m + 0xD8 + 4 * i, x87copy(e.r32(rec + 0x10 + 4 * i)));
                        e.w32(m + 0xEC + 4 * i, x87copy(e.r32(rec + 0x20 + 4 * i)));
                    }
                }
            }
        }
    }
    e.w32(m + 0x108, x87copy(e.r32(ent + 0x304)));
    e.w32(m + 0x10C, e.r32(ent + 0x180));
    return m;
}

// ================================================================== batch D
// inline singly linked unit list append {count +0, head +4, tail +8}, node new(0Ch) {next +0 (= old tail), +4 = 0, +8}
// (exe order: node+8, node+0 = tail, tail->+4 or head, tail = node, node+4 = 0, count + 1)
template <class E>
inline void unit_list_append(E& e, u32 L, u32 u) {
    const u32 nd = call_i(e, kNew, 0, {0x0Cu});
    if (nd) {
        e.w32(nd, 0);
        e.w32(nd + 4, 0);
        e.w32(nd + 8, 0);
    }
    e.w32(nd + 8, u);
    e.w32(nd, e.r32(L + 8));
    if (e.r32(L) != 0) e.w32(e.r32(L + 8) + 4, nd);
    else e.w32(L + 4, nd);
    e.w32(L + 8, nd);
    e.w32(nd + 4, 0);
    e.w32(L, e.r32(L) + 1u);
}

// 0x4C3CB0 Game_BuildLocalPlayerUnitLists (thiscall game), ret 0. Once (+193C) for a local player 0..7 (+18EC): clear
// (0x4BFDF0), then the 3 unit lists of the participant (+18CC[p] -> +30: +DDC, +DE8, +E00; node +4 next, [+8]+4 unit)
// filtered (alive +5C, not +5D/+60/+5E) into the HUD lists +1964/+1970/+197C/+1988/+1994/+19A0/+19AC/+19B8 by the
// vt[5Ch] class flags, then +19B8 gets every other list appended (0x4C2BE0).
template <class E>
void game_build_local_unit_lists_4c3cb0(E& e, u32 s) {
    if (e.r8(s + 0x193C)) return;
    const u32 m0 = e.r32(s + 0x18EC);
    if ((i32)m0 < 0 || (i32)m0 > 7) return;
    e.w8(s + 0x193C, 1);
    call_v(e, ::game::exe::fn::other::BSP_Game_ClearLocalPlayerUnitLists, s, {});
    const u32 P = e.r32(e.r32(s + 4 * e.r32(s + 0x18EC) + 0x18CC) + 0x30);
    auto has = [&](u32 u, u32 f) { return (call_i(e, vfn(e, u, 0x5C), u, {f}) & 0xFFu) != 0; };
    auto ok = [&](u32 u) { return e.r8(u + 0x5C) && !e.r8(u + 0x5D) && !e.r8(u + 0x60) && !e.r8(u + 0x5E); };
    auto push = [&](u32 off, u32 u) { call_v(e, ::game::exe::fn::list::append, s + off, {u}); };
    for (u32 n = e.r32(P + 0xDDC); n; n = e.r32(n + 4)) {
        const u32 u = e.r32(e.r32(n + 8) + 4);
        if (!ok(u) || has(u, 0x2A)) continue;
        if (has(u, 6)) push(0x1964, u);
        push(0x1970, u);
    }
    for (u32 n = e.r32(P + 0xDE8); n; n = e.r32(n + 4)) {
        const u32 u = e.r32(e.r32(n + 8) + 4);
        if (!ok(u)) continue;
        if (has(u, 6)) unit_list_append(e, s + 0x197C, u);
        else if (has(u, 0x18)) push(0x1988, u);
        else if (has(u, 0x0F)) continue;
        else if (has(u, 0x45)) push(0x1994, u);
        else if (has(u, 0x46)) push(0x19A0, u);
        else if (has(u, 0x1B)) push(0x19AC, u);
        else if (has(u, 0x35) ||
                 (call_i(e, ::game::exe::fn::hud::isTarget, e.r32(s + 4 * e.r32(e.r32(kGame) + 0x18EC) + 0x21A4), {u}) & 0xFFu))
            push(0x19B8, u);
    }
    for (u32 n = e.r32(P + 0xE00); n; n = e.r32(n + 4)) {
        const u32 u = e.r32(e.r32(n + 8) + 4);
        if (!ok(u)) continue;
        if (has(u, 6)) unit_list_append(e, s + 0x197C, u);
        else if (has(u, 0x18)) unit_list_append(e, s + 0x1988, u);
        else if (has(u, 0x45)) unit_list_append(e, s + 0x1994, u);
        else if (has(u, 0x46)) push(0x19A0, u);
        else if (has(u, 0x1B)) push(0x19AC, u);
    }
    for (u32 off : {0x197Cu, 0x1988u, 0x1994u, 0x19A0u, 0x19ACu}) call_v(e, ::game::exe::fn::mission::UnitList_AppendAll, s + 0x19B8, {s + off});
}

// release helper of the exe: if (p) { p->vt[0](1); slot = 0 }
template <class E>
inline void del_slot(E& e, u32 slot) {
    const u32 p = e.r32(slot);
    if (!p) return;
    call_v(e, vfn(e, p, 0), p, {1u});
    e.w32(slot, 0);
}
// ref-counted effect handle (+4 count, InterlockedDecrement through [CE2220] read once by the caller)
template <class E>
inline void ref_release(E& e, u32 dec, u32 x) {
    if (call_i(e, dec, 0, {x + 4}) == 0) call_v(e, vfn(e, x, 0), x, {});
}

// 0x4D2BB0 Game_DestroyWorld (thiscall game), ret 0 (tail jump to 0x60D3E0 PleaseWaitScreen_Hide when a world
// exists). Input context 1Dh, scene hidden records, then with a world (+19CC): please-wait, every owned subsystem
// released (vt[0](1) / vt[4](1)), spawn manager freed, [F87560..64] vector cleared (memmove_s), effects stopped
// (+19D8/+19E4: 0x867B10, +9 = 1, refcount), sound listener reset to identity, scene nodes, foliage, payload lists,
// containers, 8 participant slots +21A4 and their references (0x7F8180 of +18CC).
template <class E>
void game_destroy_world_4d2bb0(E& e, u32 s) {
    const u32 im = call_i(e, ::game::exe::fn::input::get, 0, {});
    call_v(e, ::game::exe::fn::input::setContext, im, {0x1Du, 0u});
    const u32 sd = e.r32(::game::exe::var::mission::unitStock);
    if (sd) call_v(e, ::game::exe::fn::scene::SceneDatabase_ClearHiddenRecords, sd, {});
    if (e.r32(s + 0x19CC) == 0) return;
    call_v(e, ::game::exe::fn::pleaseWaitScreen::showWithWorker, e.r32(::game::exe::var::menu::pleaseWait), {1u});
    {
        const u32 p = e.r32(s + 0x19E8);
        if (p) {
            call_v(e, vfn(e, p, 4), p, {1u});
            e.w32(s + 0x19E8, 0);
        }
    }
    const u32 rd = call_i(e, ::game::exe::fn::script::BSP_RainDescriptor_GetSingleton, 0, {});
    call_v(e, ::game::exe::fn::scene::WorldAtmosphere_ReleaseNode, rd, {});
    call_v(e, ::game::exe::fn::other::BSP_Game_ClearLocalPlayerUnitLists, s, {});
    const u32 kill = e.r32(s + 0x1ED4);
    e.w8(s + 0x193C, 0);
    if (kill) {
        call_v(e, ::game::exe::fn::planes::complain, 0, {::game::exe::var::text::new_cameramover_setted_d, 0u});
        const u32 k = e.r32(s + 0x1ED4);
        if (k) {
            call_v(e, ::game::exe::fn::entity::remove, k, {2u});
            e.w32(s + 0x1ED4, 0);
        }
        e.w32(s + 0x1ED4, 0);
        if (e.r32(::game::exe::var::view)) e.w8(::game::exe::var::data::locked, 0);
    }
    del_slot(e, s + 0x21D0);
    del_slot(e, s + 0x21D4);
    for (u32 i = 0; i < 3; ++i) del_slot(e, s + 0x21A4 + 4 * i);
    for (u32 off : {0x21C4u, 0x21C8u, 0x21CCu, 0x21DCu, 0x21E0u, 0x21E4u, 0x21E8u}) del_slot(e, s + off);
    {
        const u32 sp = e.r32(::game::exe::var::units::spawnManager);
        if (sp) {
            call_v(e, ::game::exe::fn::scene::spawn_manager_destroy, sp, {});
            call_v(e, kFree, 0, {sp});
            e.w32(::game::exe::var::units::spawnManager, 0);
        }
    }
    del_slot(e, ::game::exe::var::modifiers);
    {
        u32 eax = e.r32(::game::exe::var::data::data_F87564), edi = e.r32(::game::exe::var::data::data_F87560);
        const u32 ebp = eax;
        if (edi > eax) {
            invalid_param(e);
            eax = e.r32(::game::exe::var::data::data_F87564);
            edi = e.r32(::game::exe::var::data::data_F87560);
            if (edi > eax) {
                invalid_param(e);
                eax = e.r32(::game::exe::var::data::data_F87564);
            }
        }
        if (edi != ebp) {
            const i32 n = (i32)(eax - ebp) >> 2;
            const u32 dst = 4u * (u32)n + edi;
            if (n > 0) call_v(e, ::game::exe::fn::other::memmove_s, 0, {edi, 4u * (u32)n, ebp, 4u * (u32)n});
            e.w32(::game::exe::var::data::data_F87564, dst);
        }
    }
    del_slot(e, s + 0x19CC);
    call_v(e, ::game::exe::fn::render::BSP_RenderService_FlushListener, e.r32(::game::exe::var::ship::updateSubmarine), {});
    const u32 dec = e.r32(kIatDecrement);
    for (u32 off : {0x19D8u, 0x19E4u}) {
        u32 x = e.r32(s + off);
        if (x) {
            call_v(e, ::game::exe::fn::pointEffect::stopAllParts, x, {});
            e.w8(x + 9, 1);
            x = e.r32(s + off);
            if (x) {
                ref_release(e, dec, x);
                e.w32(s + off, 0);
            }
            e.w32(s + off, 0);
        }
    }
    {
        const u32 g = e.r32(kGame);
        if (e.r32(g + 0x5FC)) call_v(e, ::game::exe::fn::other::BSP_EffectHandleVector_Resize, e.r32(g + 0x5FC) + 0xD50, {0u});
    }
    const u32 em = call_i(e, ::game::exe::fn::effects::allEffects, 0, {});
    call_v(e, ::game::exe::fn::other::BSP_EffectManager_ClearLiveReferences, em, {});
    {
        const u32 p = e.r32(s + 0x19F0);
        if (p) {
            call_v(e, vfn(e, p, 4), p, {1u});
            e.w32(s + 0x19F0, 0);
        }
    }
    call_v(e, ::game::exe::fn::sound::SoundSystem_StopRetainedPointers, e.r32(::game::exe::var::mission::sounds), {});
    {
        const u32 snd = e.r32(::game::exe::var::mission::sounds);
        const u32 M = e.local(0x40);
        for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, (i % 5 == 0) ? 0x3F800000u : 0u);
        call_v(e, vfn(e, snd, 4), snd, {M, 0u, 0u, 0u});
    }
    {
        const u32 x = e.r32(s + 0x19F4);
        if (x) {
            ref_release(e, dec, x);
            e.w32(s + 0x19F4, 0);
        }
    }
    if (e.r32(s + 0x19F8)) {
        call_v(e, ::game::exe::fn::effects::endNode, e.r32(s + 0x19F8), {});
        e.w32(s + 0x19F8, 0);
    }
    if (e.r32(s + 0x19EC)) {
        call_v(e, ::game::exe::fn::nativeScene::release, e.r32(s + 0x19EC), {});
        e.w32(s + 0x19EC, 0);
    }
    call_v(e, ::game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape, e.r32(::game::exe::var::hotScene::detailOptions), {0u});
    call_v(e, ::game::exe::fn::scene::GamePayloadLists_ClearActualStorage, s, {});
    call_v(e, ::game::exe::fn::other::BSP_Game_DestroyWorldContainers, s, {});
    for (u32 i = 0; i < 8; ++i) {
        const u32 slot = s + 0x21A4 + 4 * i;
        del_slot(e, slot);
        call_v(e, ::game::exe::fn::mission::GameParticipant_ReleaseReferences, e.r32(slot - 0x8D8), {});
    }
    call_v(e, ::game::exe::fn::pleaseWaitScreen::hide, e.r32(::game::exe::var::menu::pleaseWait), {});
}

template <class E>
inline u32 c_strlen(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n)) ++n;
    return n;
}
// MSVC 2005 std::string (LegacySbo): +4 buffer / pointer, +14h size, +18h capacity; c_str = cap >= 10h ? ptr : buf
template <class E>
inline u32 sbo_cstr(E& e, u32 s) { return e.r32(s + 0x18) >= 0x10 ? e.r32(s + 4) : s + 4; }

// 0x4E1D70 Game_BuildSceneRecord (thiscall game; name, bool unique, unused, flags), ret 10h, AL = added.
// FileBlock of "<CE7F0C><short name>" (0x4CD7F0 short name, EDX = NativeString of the name, 0x4261A0 concat);
// unique: an existing record (+5F0 count, +5F4 list, node +4 next / +8 record) with the same +910 name -> 0. Else
// new SceneRecord(109Ch) named (+90C/+910 sized-pool string), [109CEEC]->vt[8](name) -> +914, read the scene file
// (0x46DF00) when set, appended to the list (inline); non-unique: 0x41DD40 resize + memcpy, read, 0x4C2C80 push,
// award hint queue cleared (0x4E1CA0 / 0x68EA00).
template <class E>
u32 game_build_scene_record_4e1d70(E& e, u32 g, u32 name, u32 uniq, u32 /*a3*/, u32 a4) {
    const u32 A = e.local(8), N = e.local(8), C = e.local(8), SH = e.local(8), FB = e.local(0x40);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, N, {name});
    const u32 shp = e.call(::game::exe::fn::other::BSP_Scene_DeriveShortName, SH, std::initializer_list<u32>{0u}.begin(), 1, RET_EAX, N).eax;
    e.w32(A, 0);
    e.w32(A + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, A, {2u, 1u});
    const u32 ach = e.r32(A + 4), alen = e.r32(A);
    if (ach) call_v(e, ::game::exe::fn::other::memcpy, 0, {ach, ::game::exe::var::rdata::rdata_CE7F0C, alen + 1u});
    const u32 cat = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, A, {C, shp});
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Construct, FB, {cat, 1u});
    if (e.r32(C + 4)) pool_return(e, e.r32(C + 4), e.r32(C) + 1u);
    if (ach) pool_return(e, ach, alen + 1u);
    if (e.r32(SH + 4)) pool_return(e, e.r32(SH + 4), e.r32(SH) + 1u);
    if (e.r32(N + 4)) pool_return(e, e.r32(N + 4), e.r32(N) + 1u);
    if ((u8)uniq) {
        const i32 n = (i32)e.r32(g + 0x5F0);
        for (i32 i = 0; i < n; ++i) {
            u32 rec = 0;
            if (i >= 0 && i < n) {
                u32 nd = e.r32(g + 0x5F4);
                for (i32 k = 0; nd; ++k) {
                    if (i == k) { rec = e.r32(nd + 8); break; }
                    nd = e.r32(nd + 4);
                }
            }
            u32 a = e.r32(rec + 0x910);
            if (!a) a = ::game::exe::var::data::data_E18B1C;
            u32 b = name;
            bool eq = true;
            for (;;) {
                const u8 ca = e.r8(a), cb = e.r8(b);
                if (ca != cb) { eq = false; break; }
                if (!ca) break;
                ++a;
                ++b;
            }
            if (eq) {
                call_v(e, ::game::exe::fn::other::BSP_FileBlock_Destroy, FB, {});
                return 0;
            }
        }
        const u32 p = call_i(e, kNew, 0, {0x109Cu});
        const u32 rec = p ? call_i(e, ::game::exe::fn::scene::SceneRecord_Construct, p, {}) : 0u;
        const u32 len = name ? c_strlen(e, name) : 0u;
        if (len != e.r32(rec + 0x90C)) {
            if (len == 0) {
                if (e.r32(rec + 0x910)) pool_return(e, e.r32(rec + 0x910), e.r32(rec + 0x90C) + 1u);
                e.w32(rec + 0x910, 0);
                e.w32(rec + 0x90C, 0);
            } else {
                const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
                const u32 blk = call_i(e, ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, pool, {len + 1u, 1u});
                const u32 ol = e.r32(rec + 0x90C), oc = e.r32(rec + 0x910);
                if (oc) pool_return(e, oc, ol + 1u);
                e.w32(rec + 0x910, blk);
                e.w32(rec + 0x90C, len);
                e.w8(blk + len, 0);
            }
        }
        if (e.r32(rec + 0x910)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(rec + 0x910), name, e.r32(rec + 0x90C)});
        e.w32(A, 0);
        e.w32(A + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, A, {c_strlen(e, name), 1u});
        if (e.r32(A + 4)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(A + 4), name, e.r32(A) + 1u});
        const u32 cv = e.r32(::game::exe::var::mission::fileSystem);
        e.w8(rec + 0x914, (u8)call_i(e, vfn(e, cv, 8), cv, {A}));
        if (e.r32(A + 4)) pool_return(e, e.r32(A + 4), e.r32(A) + 1u);
        if (e.r8(rec + 0x914)) call_v(e, ::game::exe::fn::files::BSP_SceneFile_Read, e.r32(::game::exe::var::mission::unitStock), {name, 0u, 0u, rec, a4, 0u});
        unit_list_append(e, g + 0x5F0, rec);
    } else {
        const u32 p = call_i(e, kNew, 0, {0x109Cu});
        const u32 rec = p ? call_i(e, ::game::exe::fn::scene::SceneRecord_Construct, p, {}) : 0u;
        const u32 ns = rec + 0x90C;
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, ns, {name ? c_strlen(e, name) : 0u, 0u});
        if (e.r32(ns + 4)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(ns + 4), name, e.r32(ns)});
        call_v(e, ::game::exe::fn::files::BSP_SceneFile_Read, e.r32(::game::exe::var::mission::unitStock), {name, 0u, 0u, rec, a4, 0u});
        call_v(e, ::game::exe::fn::ai::SceneRecordList_PushBack, g + 0x5F0, {rec});
        const u32 at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
        call_v(e, ::game::exe::fn::hints::clear, at, {});
    }
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Destroy, FB, {});
    return 1;
}

// 0x4E2200 Game_RunConsoleCommandQueue (thiscall game), ret 0. With commands (+640) and no pending load (+5E8): pop
// the first queued std::string (+638 list, 0x4CECF0 erase). "CE7F54" (6 chars) in a menu state (5/0Dh/8/15h): next
// entry = count, re-queued (0x4D3900) as count-1 + the keyword. "CE7F4C" -> state request 10h; tokens CE4AB0 / CE7F44
// -> 12h / 13h; "*CE7888" suffix: scene path (lowercase, CE7F28 prefix unless CE7F3C, current-directory prefix cut),
// console string CE7F10, BuildSceneRecord + select, profile read of the newest save, state request 0Ah.
template <class E>
void game_run_console_queue_4e2200(E& e, u32 g) {
    const u32 v = e.local(8);          // dword request value / NativeString S1 (same slot in the exe)
    const u32 S2 = e.local(8), L1 = e.local(0x20), L2 = e.local(0x20), S3 = e.local(8), it = e.local(8);
    const u32 L3 = e.local(0x20), L4 = e.local(0x20), buf = e.local(0x100);
    e.w32(v, 0);
    if (e.r32(g + 0x640) == 0 || e.r32(g + 0x5E8) != 0) return;
    const u32 q = g + 0x638;
    auto pop_front = [&]() {
        const u32 first = e.r32(e.r32(q + 4));
        if (first == e.r32(q + 4)) invalid_param(e);
        call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {first + 8, 0u, 0xFFFFFFFFu});
        call_v(e, ::game::exe::fn::mission::function_4CECF0, q, {it, q, e.r32(e.r32(q + 4))});
    };
    auto enqueue = [&](u32 r) {
        e.w32(v, r);
        call_v(e, ::game::exe::fn::mission::addState, g + 0x5D8, {v});
    };
    {
        const u32 first = e.r32(e.r32(q + 4));
        if (first == e.r32(q + 4)) invalid_param(e);
        e.w32(L1 + 0x18, 0x0F);
        e.w32(L1 + 0x14, 0);
        e.w8(L1 + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {first + 8, 0u, 0xFFFFFFFFu});
        call_v(e, ::game::exe::fn::mission::function_4CECF0, q, {it, q, e.r32(e.r32(q + 4))});
    }
    bool to_tail = false;   // 4E271D: destroy L2 + S2
    auto menu = [&]() { const u32 st = e.r32(g + 0x5D4); return st == 5 || st == 0x0D || st == 8 || st == 0x15; };
    if (call_i(e, ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, L1, {0u, e.r32(L1 + 0x14), ::game::exe::var::text::frames, 6u}) == 0 && e.r32(g + 0x640) != 0 && menu()) {
        pop_front();
        const i32 n = (i32)call_i(e, ::game::exe::fn::other::fn_BF8417, 0, {sbo_cstr(e, L1)});
        if (n > 0) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_FromInt, S2, {(u32)(n - 1)});
            const u32 p = e.r32(S2 + 4) ? e.r32(S2 + 4) : ::game::exe::var::data::data_E18B1C;
            call_v(e, ::game::exe::fn::other::BSP_LegacySboString_ConstructFromCString, L2, {p});
            call_v(e, ::game::exe::fn::mission::function_4D3900, q, {L2});
            call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L2, {});
            call_v(e, ::game::exe::fn::other::BSP_LegacySboString_ConstructFromCString, L2, {::game::exe::var::text::frames});
            call_v(e, ::game::exe::fn::mission::function_4D3900, q, {L2});
            to_tail = true;
        }
    } else if (call_i(e, ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, L1, {0u, e.r32(L1 + 0x14), ::game::exe::var::text::term, 4u}) == 0) {
        enqueue(0x10);
    } else if (call_i(e, ::game::exe::fn::other::BSP_CommandLine_MatchesToken, 0, {L1, ::game::exe::var::text::pause}) & 0xFFu) {
        enqueue(0x12);
    } else if (call_i(e, ::game::exe::fn::other::BSP_CommandLine_MatchesToken, 0, {L1, ::game::exe::var::text::quit}) & 0xFFu) {
        enqueue(0x13);
    } else {
        bool hit = false;
        const u32 size = e.r32(L1 + 0x14);
        if (size > 4) {
            const u32 sub = call_i(e, ::game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, L1, {L2, size - 4u, 0xFFFFFFFFu});
            e.w32(v, 1);
            hit = (call_i(e, ::game::exe::fn::other::BSP_CommandLine_MatchesToken, 0, {sub, ::game::exe::var::text::scn}) & 0xFFu) != 0;
        }
        if (e.r8(v) & 1) call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L2, {});
        if (hit) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S2, {sbo_cstr(e, L1)});
            call_v(e, ::game::exe::fn::other::BSP_String_LowercaseAscii, S2, {});
            const u32 p = e.r32(S2 + 4);
            bool has = false;
            if (p) {
                const u32 f = call_i(e, ::game::exe::fn::other::strstr, 0, {p, ::game::exe::var::text::scenes});
                has = f && f - p != 0xFFFFFFFFu;
            }
            if (!has) {
                const u32 l3 = call_i(e, ::game::exe::fn::other::BSP_LegacySboString_ConstructFromCString, L3, {::game::exe::var::text::universe_scenes});
                const u32 r = call_i(e, ::game::exe::fn::shared::std_operator, 0, {L4, l3, L1});
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {r, 0u, 0xFFFFFFFFu});
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L4, {});
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L3, {});
            }
            call_v(e, ::game::exe::fn::other::BSP_LegacySboString_CopyConstruct, L2, {L1});
            if (call_i(e, e.r32(::game::exe::var::import::kernel32_GetCurrentDirectoryA), 0, {0xFFu, buf})) {
                const u32 len = c_strlen(e, buf);
                bool same = true;
                for (u32 i = 0; i < len; ++i) {
                    const u32 cp = call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {i});
                    const u32 a = call_i(e, ::game::exe::fn::other::fn_BF9611, 0, {(u32)(i32)(int8_t)e.r8(buf + i)});
                    e.w32(v, a);
                    const u32 b = call_i(e, ::game::exe::fn::other::fn_BF9611, 0, {(u32)(i32)(int8_t)e.r8(cp)});
                    if (a != b) { same = false; break; }
                }
                if (same) {
                    u32 from = len;
                    if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {len})) == 0x5C) from = len + 1;
                    else if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {len})) == 0x2F) from = len + 1;
                    const u32 sub = call_i(e, ::game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, L2, {L3, from, 0xFFFFFFFFu});
                    call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L2, {sub, 0u, 0xFFFFFFFFu});
                    call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L3, {});
                }
            }
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, v, {::game::exe::var::text::command_line_mission});
            call_v(e, ::game::exe::fn::other::BSP_Game_AssignConsoleString2198, g, {v});
            call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, v, {});
            call_v(e, ::game::exe::fn::other::BSP_Game_BuildSceneRecord, g, {sbo_cstr(e, L2), 0u, 0xFFFFFFFFu, 0u});
            call_v(e, ::game::exe::fn::other::BSP_Game_SelectSceneRecord, g, {e.r32(g + 0x5F0) - 1u});
            const u32 pm = e.r32(::game::exe::var::mission::storage);
            if (e.r8(pm + 0x21)) {
                call_v(e, ::game::exe::fn::other::BSP_StorageManager_GetNewestSlotName, pm, {v});
                const u32 es = call_i(e, ::game::exe::fn::other::BSP_ProfileManager_ConstructEmptySaveName, S3, {});
                const u8 ne = (u8)call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, v, {es});
                call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S3, {});
                if (ne) call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_RequestRead, e.r32(kGame) + 0x650, {v, ::game::exe::fn::session::nothingToDo});
                call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, v, {});
            }
            enqueue(0x0A);
            to_tail = true;
        }
    }
    if (to_tail) {
        call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, L2, {});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S2, {});
    }
    if (e.r32(L1 + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(L1 + 4)});
}

// 0x4DCF90 Game_DestroyActualStorage (thiscall game; destructor body), ret 0. Member destruction in exe order:
// [1090AA4] = 1, engine worlds, embedded owners, scene records, global singletons (vt[0](1) / vt[0Ch](1)), class
// registry, award registry (free), [E188A8] = 0, critical section, ref-counted handles (+21F4, +19D4..+19E4), unit
// lists, trees (EraseRange(begin, end) + free of the head), eh vector destructors (0xBF7C6E), strings, vectors.
template <class E>
void game_destroy_storage_4dcf90(E& e, u32 s) {
    auto vslot = [&](u32 slot, u32 off) {
        const u32 p = e.r32(slot);
        if (!p) return;
        call_v(e, vfn(e, p, off), p, {1u});
        e.w32(slot, 0);
    };
    const u32 tmp = e.local(8);
    auto tree_clear = [&](u32 t, u32 erase) {
        const u32 head = e.r32(t + 4);
        call_v(e, erase, t, {tmp, t, e.r32(head), t, head});
        call_v(e, kFree, 0, {e.r32(t + 4)});
    };
    e.w32(s, ::game::exe::var::rdata::rdata_CE7CB8);
    e.w32(::game::exe::var::shared::poolIsGone, 1);
    call_v(e, ::game::exe::fn::mission::PointerCell_DestroyTwoBufferOwner, s + 0x30, {});
    call_v(e, ::game::exe::fn::planes::DYN_Engine_DestroyWorldsAndCurrentSingleton_00C4, e.r32(s + 0x14), {});
    call_v(e, ::game::exe::fn::mission::GameEmbedded_DisableOwners, s + 0x1EF0, {});
    call_v(e, ::game::exe::fn::scene::GameCleanup_NoOp, 0, {});
    call_v(e, ::game::exe::fn::other::BSP_SceneRecordList_DestroyAll, s + 0x5F0, {});
    vslot(::game::exe::var::data::data_E18678, 0);
    vslot(::game::exe::var::data::data_E1867C, 0);
    call_v(e, ::game::exe::fn::other::BSP_GameClassRegistry_ClearGlobals, 0, {});
    {
        const u32 ar = e.r32(::game::exe::var::mission::awards);
        if (ar) {
            call_v(e, ::game::exe::fn::other::BSP_AwardRegistry_DestroyActualStorage, ar, {});
            call_v(e, kFree, 0, {ar});
            e.w32(::game::exe::var::mission::awards, 0);
        }
    }
    vslot(::game::exe::var::data::data_E18DB0, 0x0C);
    vslot(::game::exe::var::menu::pleaseWait, 0x0C);
    vslot(::game::exe::var::helpBar, 0x0C);
    vslot(::game::exe::var::menu::destroyAttractValue, 0);
    vslot(s + 0x19C8, 0x0C);
    vslot(::game::exe::var::moviePlayer, 0x0C);
    call_v(e, ::game::exe::fn::mission::GameSingleton_Delete_E18E6C, 0, {});
    call_v(e, ::game::exe::fn::mission::GameSingleton_Delete_E18D80, 0, {});
    call_v(e, ::game::exe::fn::weapons::BSP_LuaGlobalVectors_ClearOwnedPayloads, 0, {});
    call_v(e, ::game::exe::fn::mission::GameSingleton_Delete_F89B34, 0, {});
    const u32 dec = e.r32(kIatDecrement);
    {
        const u32 x = e.r32(s + 0x21F4);
        if (x) ref_release(e, dec, x);
    }
    call_v(e, kFree, 0, {e.r32(s + 0x2200)});
    const u32 rm = call_i(e, ::game::exe::fn::effects::resources, 0, {});
    call_v(e, ::game::exe::fn::files::BSP_ResourceManager_ClearNameCache, rm, {});
    call_v(e, ::game::exe::fn::scene::GamePayloadLists_ClearActualStorage, s, {});
    e.w32(kGame, 0);
    vslot(::game::exe::var::data::data_E19B0C, 0);
    vslot(::game::exe::var::data::data_E19B08, 0);
    vslot(::game::exe::var::data::data_E19B04, 0);
    call_v(e, ::game::exe::fn::effects::endLock, s + 0x1EE8, {});
    {
        const u32 v = s + 0x718C;
        const u32 b = e.r32(s + 0x7190);
        if (b) {
            const u32 a2[2] = {v, s};
            e.call(::game::exe::fn::other::BSP_ReferencePointerRange_Release, b, a2, 2, RET_VOID, e.r32(v + 8));
            call_v(e, kFree, 0, {e.r32(v + 4)});
        }
        e.w32(v + 4, 0);
        e.w32(v + 8, 0);
        e.w32(v + 0x0C, 0);
    }
    call_v(e, ::game::exe::fn::other::BSP_GameReferenceSlots_ResizeActualStorage, s + 0x7178, {0u});
    call_v(e, kFreeArr, 0, {e.r32(s + 0x7178)});
    call_v(e, ::game::exe::fn::other::BSP_GamePointerList_DestroyActualStorage, s + 0x716C, {});
    if (e.r32(s + 0x7168)) pool_return(e, e.r32(s + 0x7168), e.r32(s + 0x7164) + 1u);
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x7134, 0x0Cu, 4u, ::game::exe::fn::shared::thunk_BSP_GameList_DestroyStorage});
    if (e.r32(s + 0x219C)) pool_return(e, e.r32(s + 0x219C), e.r32(s + 0x2198) + 1u);
    call_v(e, ::game::exe::fn::mission::GameEmbedded_DestroyActualStorage, s + 0x1EF0, {});
    call_v(e, ::game::exe::fn::mission::endScripts, s + 0x1A0C, {});
    for (u32 off : {0x19E4u, 0x19E0u, 0x19DCu, 0x19D8u, 0x19D4u}) {
        const u32 x = e.r32(s + off);
        if (x) {
            ref_release(e, dec, x);
            e.w32(s + off, 0);
        }
    }
    for (u32 off : {0x19B8u, 0x19ACu, 0x19A0u, 0x1994u, 0x1988u, 0x197Cu, 0x1970u, 0x1964u})
        call_v(e, ::game::exe::fn::mission::clearUnitLinks, s + off, {});
    call_v(e, ::game::exe::fn::mission::RaceRecord_Destroy, s + 0x1944, {});
    tree_clear(s + 0x1930, ::game::exe::fn::rawStringTree::eraseRange);
    e.w32(s + 0x1934, 0);
    e.w32(s + 0x1938, 0);
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x1008, 0x118u, 8u, ::game::exe::fn::other::BSP_GameParticipant_DestroyActualStorage});
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x748, 0x118u, 8u, ::game::exe::fn::other::BSP_GameParticipant_DestroyActualStorage});
    call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_DestroyActualStorage, s + 0x650, {});
    call_v(e, ::game::exe::fn::other::BSP_GameSmallStringNodeList_ClearActualStorage, s + 0x638, {});
    call_v(e, kFree, 0, {e.r32(s + 0x63C)});
    e.w32(s + 0x63C, 0);
    tree_clear(s + 0x628, ::game::exe::fn::other::STL_GameTree_EraseRange_N18_004D22F0);
    e.w32(s + 0x62C, 0);
    e.w32(s + 0x630, 0);
    if (e.r32(s + 0x604)) pool_return(e, e.r32(s + 0x604), e.r32(s + 0x600) + 1u);
    call_v(e, ::game::exe::fn::scene::SceneLinkList_ClearActualStorage, s + 0x5F0, {});
    call_v(e, ::game::exe::fn::other::BSP_GamePointerBlocks_DestroyActualStorage, s + 0x5D8, {});
    tree_clear(s + 0x5C8, ::game::exe::fn::other::STL_GameTree_EraseRange_N18_004D2000);
    e.w32(s + 0x5CC, 0);
    e.w32(s + 0x5D0, 0);
    tree_clear(s + 0x5BC, ::game::exe::fn::weapons::STL_GameStringPayloadTree_EraseRange_N28);
    e.w32(s + 0x5C0, 0);
    e.w32(s + 0x5C4, 0);
    tree_clear(s + 0x5B0, ::game::exe::fn::other::STL_IntOnlyTree_EraseRange_N14_004CEF40);
    e.w32(s + 0x5B4, 0);
    e.w32(s + 0x5B8, 0);
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x560, 0x10u, 5u, ::game::exe::fn::other::BSP_GameVector_DestroyStorage});
    call_v(e, ::game::exe::fn::camera_and_input::InputConfiguration_Destroy, s + 0x3C, {});
    if (e.r32(s + 0x24)) call_v(e, kFree, 0, {e.r32(s + 0x24)});
    e.w32(s + 0x24, 0);
    e.w32(s + 0x28, 0);
    e.w32(s + 0x2C, 0);
}

// 0x4DDB90 Game_ConstructActualStorage (thiscall game, const NativeString* cmdline), ret 4, EAX = game. Member
// construction in exe order (blank tree heads: node from the allocator, "is nil" byte, self links), eh vector
// constructors (0xBF7CD1), command line copy (+7164), config loads, 3 GameGrid (0, +-0.6981317 from CE7D20/CE7D1C),
// mission Lua host +1A08, [E188A8] = game, dynamics engine (0xC55F50) world created from a local descriptor
// (.rdata constants inlined: 0.05, -10, 0.1, 0.85, 1, 0.02, 0.5; ints 1, 20, 0, 10), callback owner +1C, critical
// section +1EE8.
template <class E>
u32 game_construct_storage_4ddb90(E& e, u32 s, u32 cmd) {
    auto blank = [&](u32 t, u32 alloc, u32 nil) {
        const u32 h = call_i(e, alloc, t, {});
        e.w32(t + 4, h);
        e.w8(h + nil, 1);
        e.w32(e.r32(t + 4) + 4, e.r32(t + 4));
        e.w32(e.r32(t + 4), e.r32(t + 4));
        e.w32(e.r32(t + 4) + 8, e.r32(t + 4));
        e.w32(t + 8, 0);
    };
    const u32 ebp = s + 0x1C;
    e.w32(s, ::game::exe::var::rdata::rdata_CE7CB8);
    e.w8(s + 8, 1);
    e.w32(s + 0x0C, 0xFFFFFFFFu);
    e.w8(s + 0x10, 0);
    e.w32(ebp, ::game::exe::var::rdata::rdata_CE78C0);
    e.w32(ebp + 8, 0);
    e.w32(ebp + 0x0C, 0);
    e.w32(ebp + 0x10, 0);
    call_v(e, ::game::exe::fn::camera_and_input::InputConfiguration_Construct, s + 0x3C, {});
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x560, 0x10u, 5u, ::game::exe::fn::render::STL_GameVectorHeader_InitializeEmpty, ::game::exe::fn::other::BSP_GameVector_DestroyStorage});
    blank(s + 0x5B0, ::game::exe::fn::other::STL_GameTree_AllocateBlank_004c2700, 0x11);
    blank(s + 0x5BC, ::game::exe::fn::other::STL_GameTree_AllocateBlank_004c2750, 0x25);
    blank(s + 0x5C8, ::game::exe::fn::other::STL_GameTree_AllocateBlank_004c27a0, 0x15);
    for (u32 off : {0x5DCu, 0x5E0u, 0x5E4u, 0x5E8u}) e.w32(s + off, 0);
    e.w8(s + 0x5EC, 0);
    for (u32 off : {0x5F0u, 0x5F4u, 0x5F8u, 0x600u, 0x604u}) e.w32(s + off, 0);
    e.w8(s + 0x610, 0);
    e.w8(s + 0x61D, 0);
    e.w8(s + 0x61E, 1);
    e.w8(s + 0x61F, 0);
    e.w8(s + 0x620, 0);
    e.w32(s + 0x624, 0);
    blank(s + 0x628, ::game::exe::fn::other::STL_GameTree_AllocateBlank_004c2830, 0x15);
    e.w8(s + 0x634, 0);
    e.w8(s + 0x635, 0);
    e.w32(s + 0x63C, call_i(e, ::game::exe::fn::other::STL_GameList_AllocateHead_004c1950, s + 0x638, {}));
    e.w32(s + 0x640, 0);
    call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_Construct, s + 0x650, {});
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x748, 0x118u, 8u, ::game::exe::fn::mixed::ParticipantRecord_Construct, ::game::exe::fn::other::BSP_GameParticipant_DestroyActualStorage});
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x1008, 0x118u, 8u, ::game::exe::fn::mixed::ParticipantRecord_Construct, ::game::exe::fn::other::BSP_GameParticipant_DestroyActualStorage});
    blank(s + 0x1930, ::game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0x15);
    e.w32(s + 0x1940, 0);
    call_v(e, ::game::exe::fn::mission::RaceRecord_Construct, s + 0x1944, {});
    for (u32 i = 0; i < 24; ++i) e.w32(s + 0x1964 + 4 * i, 0);
    e.w8(s + 0x19C4, 0);
    for (u32 i = 0; i < 6; ++i) e.w32(s + 0x19D4 + 4 * i, 0);
    call_v(e, ::game::exe::fn::mission::constructScripts, s + 0x1A0C, {});
    call_v(e, ::game::exe::fn::mission::GameEmbeddedState_Construct, s + 0x1EF0, {});
    e.w8(s + 0x2194, 1);
    e.w32(s + 0x2198, 0);
    e.w32(s + 0x219C, 0);
    for (u32 i = 0; i < 4; ++i) e.w32(s + 0x21F4 + 4 * i, 0);
    e.w8(s + 0x22DC, 1);
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x7134, 0x0Cu, 4u, ::game::exe::fn::shared::STL_GameList0c_ConstructEmpty, ::game::exe::fn::shared::thunk_BSP_GameList_DestroyStorage});
    const u32 ns = s + 0x7164;
    e.w32(ns, 0);
    e.w32(ns + 4, 0);
    e.w32(s + 0x7170, call_i(e, ::game::exe::fn::other::STL_GameList_AllocateHead_004c1a40, s + 0x716C, {}));
    for (u32 off : {0x7174u, 0x7178u, 0x717Cu, 0x7180u}) e.w32(s + off, 0);
    e.w8(s + 0x7184, 0);
    for (u32 off : {0x7190u, 0x7194u, 0x7198u}) e.w32(s + off, 0);
    e.w8(s + 0x719C, 0);
    e.w8(s + 0x719D, 0);
    e.w8(s + 0x719E, 0);
    e.w32(s + 0x38, 0);
    e.w8(s + 0x1EE0, 0);
    if (ns != cmd) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, ns, {e.r32(cmd), 1u});
        if (e.r32(cmd) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(ns + 4), e.r32(cmd + 4), e.r32(ns)});
    }
    call_v(e, ::game::exe::fn::other::BSP_UnitConversionTable_AppendDefaults, 0, {});
    e.w32(s + 0x618, 4);
    e.w32(s + 0x614, 4);
    e.w8(s + 0x61C, 0);
    const u32 gc = call_i(e, ::game::exe::fn::score::settings, 0, {});
    call_v(e, ::game::exe::fn::script::GlobalConfig_LoadFromLuaGlobals, gc, {});
    call_v(e, ::game::exe::fn::scene::GameResourceParsers_Register, 0, {});
    const u32 ang[3] = {0u, 0x3F32B8C3u, 0xBF32B8C3u};   // fldz / [CE7D20] / [CE7D1C] (finite: FLD/FSTP exact)
    const u32 slot[3] = {::game::exe::var::data::data_E19B0C, ::game::exe::var::data::data_E19B08, ::game::exe::var::data::data_E19B04};
    for (int i = 0; i < 3; ++i) {
        const u32 p = call_i(e, kNew, 0, {0x84u});
        const u32 x = p ? call_i(e, ::game::exe::fn::effects::GameGrid_Construct, p, {ang[i]}) : 0u;
        e.w32(slot[i], x);
    }
    call_v(e, ::game::exe::fn::weapons::BSP_GunneryTargetRanks_Build, 0, {});
    {
        const u32 p = call_i(e, kNew, 0, {0x14u});
        e.w32(s + 0x1A08, p ? call_i(e, ::game::exe::fn::script::MissionLuaHost_Construct, p, {}) : 0u);
    }
    e.w32(s + 0x5D4, 0);
    e.w8(s + 0x2193, 0);
    e.w32(s + 0x5FC, 0);
    e.w32(::game::exe::var::moviePlayer, 0);
    e.w32(s + 0x19C8, 0);
    e.w32(s + 0x21E0, 0);
    e.w8(s + 0x2191, 0);
    e.w8(s + 0x2192, 0);
    e.w32(s + 0x18C8, 0xFFFFFFFFu);
    e.w32(s + 0x18EC, 0xFFFFFFFFu);
    e.w32(s + 0x7058, 0);
    for (u32 off : {0x22DDu, 0x1EE5u, 0x1EE3u, 0x1EE4u, 0x1EE1u}) e.w8(s + off, 0);
    e.w32(kGame, s);
    e.w32(s + 0x34, 0);
    const u32 cnt = e.local(4);
    e.w32(cnt, 1);
    e.w32(cnt, call_i(e, ::game::exe::fn::app::BSP_FrameJobPool_ReadProcessorEnvironment, 0, {}));
    const u32 eng = call_i(e, ::game::exe::fn::planes::Dyn_Engine_EnsureInitialized, cnt, {});
    const u32 P = e.local(0x40);
    static constexpr u32 desc[16] = {::game::exe::floatBits(0.05f), 0, ::game::exe::floatBits(-1e+01f), 0, 1, 0, 0, 0x14, 0, 0x0A, 0,
                                 ::game::exe::floatBits(0.1f), ::game::exe::floatBits(0.85f), 0x3F800000u, ::game::exe::floatBits(0.02f), 0x3F000000u};
    for (u32 i = 0; i < 16; ++i) e.w32(P + 4 * i, desc[i]);
    e.w32(s + 0x14, eng);
    const u32 w = call_i(e, ::game::exe::fn::planes::Dyn_Engine_CreateWorld, eng, {P});
    e.w32(s + 0x18, w);
    call_v(e, ::game::exe::fn::physics::Dyn_World_SetCallbackOwner, w, {ebp});
    {
        const u32 p = call_i(e, kNew, 0, {0x20u});
        if (p) for (u32 off : {4u, 8u, 0x0Cu, 0x14u, 0x18u, 0x1Cu}) e.w32(p + off, 0);
        e.w32(s + 0x30, p);
    }
    for (u32 i = 0; i < 8; ++i) e.w32(s + 0x21A4 + 4 * i, 0);
    e.w8(s + 0x1EE7, 0);
    e.w32(s + 0x1EE8, call_i(e, ::game::exe::fn::effects::newLock, 0, {}));
    return s;
}

// 0x781910 NetTableSyncMessage_Read (thiscall msg-object, SessionMessage* in), ret 4. Reads the extended header,
// a 5-bit row count, clears the text (+28, NativeString resized to 0 and filled from CE3A0C) and the variant map
// (+1C, subtree destroyed, head relinked to itself), then for each row appends to the text:
// "<D04080><CF5980><game->slot[game+18EC]+20><D0424C>" (StringBuilder), key (string: "<'>key<'>" with
// CE436C quotes, or 32-bit uint), "<D04248>", value (string quoted the same way, or float read with
// (0, 1, FLT_MAX, 32)), "<CE5698>". The byte flags reuse the caller's argument slot in the exe; here a local.
template <class E>
void netsync_read_781910(E& e, u32 o, u32 msg) {
    const u32 str = o + 0x28;
    auto append = [&](u32 p, u32 n) {
        if (!n) return;
        const u32 old = e.r32(str);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {old + n, 1u});
        call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(str + 4) + old, p, n});
    };
    const u32 T = e.local(8);
    auto lit = [&](u32 l, u32 n) {
        native_str_lit(e, T, n, l);
        const u32 len = e.r32(T), p = e.r32(T + 4);
        append(p, len);
        if (p) pool_return(e, p, len + 1u);
    };
    const u32 os = e.local(8);
    auto quoted = [&]() {
        e.w32(os, 0);
        e.w32(os + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadOwnedString, msg + 4, {os});
        lit(::game::exe::var::rdata::rdata_CE436C, 1);
        append(e.r32(os + 4), e.r32(os));
        lit(::game::exe::var::rdata::rdata_CE436C, 1);
        if (e.r32(os + 4)) pool_return(e, e.r32(os + 4), e.r32(os) + 1u);
    };
    call_v(e, ::game::exe::fn::message::readHeader, o, {msg});
    const u32 cur = msg + 4;
    const u32 cnt = e.local(4);
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, cur, {cnt, 5u});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {0u, 0u});
    if (e.r32(str + 4)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(str + 4), ::game::exe::var::strings::empty, e.r32(str)});
    {
        const u32 m = o + 0x1C;
        call_v(e, ::game::exe::fn::script::BSP_MissionLuaVariantMap_DestroySubtree, m, {e.r32(e.r32(o + 0x20) + 4)});
        u32 h = e.r32(m + 4);
        e.w32(h + 4, h);
        h = e.r32(m + 4);
        e.w32(m + 8, 0);
        e.w32(h, h);
        h = e.r32(m + 4);
        e.w32(h + 8, h);
    }
    const u32 sb = e.local(0x20);
    const u32 flag = e.local(4);
    const u32 val = e.local(4);
    for (u32 i = 0; i < e.r32(cnt); ++i) {
        u32 b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_Construct, sb, {});
        const u32 g = e.r32(kGame);
        const u32 v = e.r32(e.r32(g + e.r32(g + 0x18EC) * 4 + 0x18CC) + 0x20);
        b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b, {::game::exe::var::text::MultiScore});
        b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b, {::game::exe::var::rdata::rdata_CF5980});
        b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendInt, b, {v});
        b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b, {::game::exe::var::rdata::rdata_D0424C});
        append(e.r32(b + 4), e.r32(b));
        call_v(e, ::game::exe::fn::other::BSP_StringBuilder_Destroy, sb, {});
        call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadBoolean, cur, {flag});
        if (e.r8(flag)) {
            quoted();
        } else {
            call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, cur, {val, 0x20u});
            call_v(e, ::game::exe::fn::other::BSP_NativeString_AppendInt, str, {e.r32(val)});
        }
        lit(::game::exe::var::rdata::rdata_D04248, 2);
        call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadBoolean, cur, {flag});
        if (e.r8(flag)) {
            quoted();
        } else {
            call_v(e, ::game::exe::fn::reader::float32, cur, {val, 0u, 1u, 0x7F7FFFFFu, 0x20u});
            call_v(e, ::game::exe::fn::other::BSP_NativeString_AppendFloat, str, {x87copy(e.r32(val))});
        }
        lit(::game::exe::var::rdata::rdata_CE5698, 1);
    }
}

// NativeString copy-assign into a fresh {0,0} local (exe pattern: Resize(src.len, 1), memcpy(dst.ptr, src.ptr, dst.len)
// when src.len != 0)
template <class E>
inline void native_str_copy_new(E& e, u32 dst, u32 src) {
    e.w32(dst, 0);
    e.w32(dst + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, dst, {e.r32(src), 1u});
    if (e.r32(src) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}

// 0x4D4DF0 Game_LoadSceneContents (thiscall game), ret 0. Logs the record name, runs the Lua reset string, opens
// the scene file block (<CE7914> + short name), remap textures, preloads effects, swaps the global effect handle
// [E18A78] (CE7908), loads the avoid-zone file (name[0..len-4) + <CE7900>) when it exists, picks the "-08" mode
// flag, resolves <dir of name> + <CE7838> (mode 9 on a failed profile check), reads the scene file twice around
// the class-preload aliasing, creates the MultiScore (mode 1, not flagged) with an identity matrix.
template <class E>
void game_load_scene_contents_4d4df0(E& e, u32 s) {
    const u32 dec = e.r32(kIatDecrement);
    auto rec = [&]() { return e.r32(s + 0x5FC); };
    auto free_str = [&](u32 str) {
        if (e.r32(str + 4)) pool_return(e, e.r32(str + 4), e.r32(str) + 1u);
    };
    {
        const u32 g = e.r32(kGame) + 0x19D0;
        e.w8(g, 0);
        e.w8(g + 1, 0);
    }
    {
        const u32 nm = e.r32(rec() + 0x90C + 4);
        call_v(e, ::game::exe::fn::planes::complain, 0, {::game::exe::var::text::Loading_scene_s, nm ? nm : ::game::exe::var::data::data_E18B1C});
    }
    {
        const u32 lm = e.r32(e.r32(s + 0x1A08) + 4);
        if (lm) call_v(e, ::game::exe::fn::script::BSP_LuaMachine_RunString, lm, {::game::exe::var::text::collectgarbage_collect, 0u, 0u, 2u});
    }
    const u32 T = e.local(8), SN = e.local(8), R = e.local(8), FB = e.local(0x20), H = e.local(4);
    const u32 X = e.local(8), U = e.local(8), V = e.local(8), W = e.local(8), Y = e.local(8), Z = e.local(8);
    const u32 Q = e.local(8), M = e.local(0x40);
    {
        const u32 a1[1] = {1u};
        e.call(::game::exe::fn::other::BSP_Scene_DeriveShortName, SN, a1, 1, RET_EAX, rec() + 0x90C);
    }
    native_str_lit(e, T, 2, ::game::exe::var::rdata::rdata_CE7914);
    const u32 tp = e.r32(T + 4);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Concat, T, {R, SN});
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Construct, FB, {R, 1u});
    free_str(R);
    if (tp) pool_return(e, tp, e.r32(T) + 1u);
    free_str(SN);
    {
        const u32 fx[4] = {::game::exe::fn::render::BSP_RenderResources_SetRemapTexture0, ::game::exe::fn::render::BSP_RenderResources_SetRemapTexture1, ::game::exe::fn::render::BSP_RenderResources_SetRemapTexture2, ::game::exe::fn::render::BSP_RenderResources_SetRemapTexture3};
        for (u32 i = 0; i < 4; ++i) {
            const u32 a = e.r32(e.r32(kGame) + 0x5FC) + 0xC24 + 8 * i;
            call_v(e, fx[i], e.r32(::game::exe::var::ship::updateSubmarine), {a});
        }
    }
    call_v(e, ::game::exe::fn::effects::SceneRecord_PreloadEffects, e.r32(e.r32(kGame) + 0x5FC), {});
    native_str_lit(e, T, 0x0B, ::game::exe::var::text::PlaneRumble);
    {
        const u32 a1[1] = {1u};
        const u32 hp = e.call(::game::exe::fn::other::BSP_EffectHandle_AcquireByName, H, a1, 1, RET_EAX, T).eax;
        const u32 nw = e.r32(hp);
        const u32 old = e.r32(::game::exe::var::data::data_E18A78);
        if (old != nw) {
            e.w32(::game::exe::var::data::data_E18A78, nw);
            if (nw) call_v(e, e.r32(::game::exe::var::imports::interlockedIncrement), 0, {nw + 4});
            if (old) ref_release(e, dec, old);
        }
        const u32 h = e.r32(H);
        if (h) {
            ref_release(e, dec, h);
            e.w32(H, 0);
        }
    }
    free_str(T);
    native_str_copy_new(e, T, rec() + 0x90C);
    const u32 tl = e.r32(T);
    native_str_lit(e, U, 4, ::game::exe::var::text::nav);
    const u32 up = e.r32(U + 4);
    e.w32(V, 0);
    e.w32(V + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, V, {tl, 1u});
    const u32 vl = e.r32(V), vp = e.r32(V + 4);
    if (tl) call_v(e, ::game::exe::fn::other::memcpy, 0, {vp, e.r32(T + 4), vl});
    const u32 w = call_i(e, ::game::exe::fn::other::BSP_NativeString_Substring, V, {W, 0u, tl - 4u});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Concat, w, {X, U});
    free_str(W);
    if (vp) pool_return(e, vp, vl + 1u);
    if (up) pool_return(e, up, e.r32(U) + 1u);
    {
        const u32 cv = e.r32(::game::exe::var::mission::fileSystem);
        if (call_i(e, vfn(e, cv, 8), cv, {X}) & 0xFF) {
            const u32 S = U;
            call_v(e, ::game::exe::fn::files::BSP_VFS_OpenStreamInto, S, {X, 2u});
            const u32 az = call_i(e, ::game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, 0, {});
            call_v(e, ::game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream, az, {S});
            call_v(e, ::game::exe::fn::files::BSP_VFS_ReleaseStream, S, {});
        }
    }
    native_str_copy_new(e, Y, rec() + 0x90C);
    bool flag;
    {
        u32 m = e.r32(s + 0x614);
        if (e.r8(s + 0x61C) == 0 && e.r32(s + 0x1FE4) == 0 && m != 9) flag = true;
        else flag = (m == 8);
    }
    native_str_lit(e, Z, 1, ::game::exe::var::strings::dot);
    const u32 zl = e.r32(Z), zp = e.r32(Z + 4);
    const u32 pos = call_i(e, ::game::exe::fn::other::BSP_NativeString_ReverseFindHeader, Y, {Z, 0x7FFFFFFFu});
    const u32 q = call_i(e, ::game::exe::fn::other::BSP_NativeString_Substring, Y, {Q, 0u, pos});
    if (q != Y) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, Y, {e.r32(q), 1u});
        if (e.r32(q) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(Y + 4), e.r32(q + 4), e.r32(Y)});
    }
    free_str(Q);
    if (zp) pool_return(e, zp, zl + 1u);
    native_str_lit(e, Z, 4, ::game::exe::var::text::ema);
    {
        const u32 rp = e.r32(Z + 4), rl = e.r32(Z);
        if (rl) {
            const u32 old = e.r32(Y);
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, Y, {old + rl, 1u});
            call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(Y + 4) + old, rp, rl});
        }
        if (rp) pool_return(e, rp, rl + 1u);
    }
    const u32 ok = call_i(e, ::game::exe::fn::effects::resolveName, e.r32(::game::exe::var::mission::fileSystem), {Y}) & 0xFF;
    if (flag && ok) {
        const u32 g = e.r32(kGame);
        if ((call_i(e, ::game::exe::fn::script::hasCheckpointCall, g + 0x650, {g + 0x2198}) & 0xFF) == 0) call_v(e, ::game::exe::fn::menu::setGameMode, s, {9u, 0u});
    }
    call_v(e, ::game::exe::fn::other::BSP_Scene_ClearPendingClassIds, 0, {});
    call_v(e, ::game::exe::fn::other::STL_CheckedDwordVector_ClearEmbedded8_00468C90, e.r32(::game::exe::var::mission::unitStock), {});
    auto or_empty = [&](u32 p) { return p ? p : ::game::exe::var::data::data_E18B1C; };
    {
        const u32 b = or_empty(e.r32(s + 0x604));
        const u32 r = rec();
        const u32 n = or_empty(e.r32(r + 0x910));
        call_v(e, ::game::exe::fn::files::BSP_SceneFile_Read, e.r32(::game::exe::var::mission::unitStock), {n, 0u, 0u, r, b, 1u});
    }
    call_v(e, ::game::exe::fn::other::BSP_SceneDatabase_DestroyPendingObjects, e.r32(::game::exe::var::mission::unitStock), {});
    call_v(e, ::game::exe::fn::other::BSP_Scene_BuildClassPreloadAliases, ::game::exe::var::data::data_10904E4, {});
    call_v(e, ::game::exe::fn::other::BSP_Scene_ResolvePreloadAliases, 0, {});
    {
        const u32 b = or_empty(e.r32(s + 0x604));
        const u32 r = rec();
        const u32 n = or_empty(e.r32(r + 0x910));
        call_v(e, ::game::exe::fn::files::BSP_SceneFile_Read, e.r32(::game::exe::var::mission::unitStock), {n, 0u, 1u, r, b, 0u});
    }
    if (!flag && e.r32(e.r32(kGame) + 0x1FE4) == 1) {
        const u32 p = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {0x314u});
        call_v(e, ::game::exe::fn::other::memset, 0, {p, 0u, 0x314u});
        const u32 ms = p ? call_i(e, ::game::exe::fn::other::BSP_MultiScore_Construct, p, {0u}) : 0u;
        for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, (i % 5 == 0) ? 0x3F800000u : 0u);
        const u32 f = vfn(e, ms, 0x98);
        call_v(e, f, ms, {0u, e.r32(e.r32(kGame) + 0x19CC), M});
    }
    free_str(Y);
    free_str(X);
    free_str(T);
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Destroy, FB, {});
    call_v(e, ::game::exe::fn::ocean::BSP_SceneRecord_ScatterClouds, e.r32(s + 0x5FC), {});
}

// 0x4E27E0 Game_ApplyCommandLineOptions (thiscall game), ret 0. Splits the command line (+7168, 0x94EC70 with CE3A90
// separators) into a std::vector<std::string> and walks it with a checked iterator (0xBF6713 on a bad iterator, kept
// in exe order). Per entry L1: '*' prefix -> the entry is re-read forever (exe: `continue` without ++it, kept);
// exact CE8184 (5 chars) -> skipped; CE817C (7): the next two entries are a/b vehicle class ids -> registry
// [+10h+a*4] = b, [+2010h+b*4] = a; CE8174 prefix (5): difficulty name -> profile +5Ch; CE8168 (10) / a list of
// ignored tokens and prefixes (temporaries destroyed through the exe's flag word); CE80B4 -> it.advance(2); CE7F54
// -> console command + next entry when present; CE7F4C / CE4AB0 / CE7F44 / CE80A8 -> console command; CE809C
// prefix (9) -> command-line text; "<x>CE7888" suffix (quotes stripped) -> scene path (as 0x4E2200) + record build
// + state requests 0Eh/0Ah; game-mode and engine-level flags; the rest are no-ops. At the end the source string
// +7164/+7168 is emptied (CE3A0C) and the vector freed (0x4CE520 with the exe's stale [esp+40h] slot).
template <class E>
void game_apply_cmdline_4e27e0(E& e, u32 g) {
    // [esp+40h] (request value / tolower result / the vector's by-value allocator at the end) sits right before
    // the vector in the exe frame; same layout here
    const u32 CL = e.local(0x20), Lt = e.local(0x20), VB = e.local(0x14), it = e.local(8), L1 = e.local(0x20);
    const u32 reqv = VB, V = VB + 4, T1 = e.local(0x20), T2 = e.local(0x20), T4 = e.local(0x20), T5 = e.local(0x20);
    const u32 T6 = e.local(0x20), NS1 = e.local(8), NS2 = e.local(8), NS3 = e.local(8), NS4 = e.local(8);
    const u32 ES = e.local(8), L2 = e.local(0x20), Q = e.local(0x10), buf = e.local(0x100);
    u32 dflags = 0;
    e.w32(CL + 0x18, 0x0F);
    e.w32(CL + 0x14, 0);
    e.w8(CL + 4, 0);
    {
        u32 p = e.r32(g + 0x7168);
        if (!p) p = ::game::exe::var::data::data_E18B1C;
        e.w32(Lt + 0x18, 0x0F);
        e.w32(Lt + 0x14, 0);
        e.w8(Lt + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_CharacterString_AssignCounted, Lt, {p, c_strlen(e, p)});
    }
    {
        const u32 a1[1] = {::game::exe::var::rdata::rdata_CE3A90};
        e.call(::game::exe::fn::other::split_command_line_0094ec70, V, a1, 1, RET_VOID, Lt);
    }
    if (e.r32(Lt + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(Lt + 4)});
    e.w32(Lt + 0x18, 0x0F);
    e.w32(Lt + 0x14, 0);
    e.w8(Lt + 4, 0);
    if (e.r32(V + 4) > e.r32(V + 8)) invalid_param(e);
    e.w32(it, V);
    e.w32(it + 4, e.r32(V + 4));
    auto match = [&](u32 str, u32 tok) { return (call_i(e, ::game::exe::fn::other::BSP_CommandLine_MatchesToken, 0, {str, tok}) & 0xFFu) != 0; };
    auto csub = [&](u32 dst, u32 pos, u32 n) { return call_i(e, ::game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, L1, {dst, pos, n}); };
    auto destroy = [&](u32 t) { call_v(e, ::game::exe::fn::other::BSP_LegacySboString_Destroy, t, {}); };
    auto drop_reset = [&](u32 t) {
        if (e.r32(t + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(t + 4)});
        e.w32(t + 0x18, 0x0F);
        e.w32(t + 0x14, 0);
        e.w8(t + 4, 0);
    };
    auto set_cmdline = [&]() { call_v(e, ::game::exe::fn::hud::BSP_Game_SetCommandLineText, e.r32(kGame), {sbo_cstr(e, CL)}); };
    for (;;) {
        const u32 cur = e.r32(it + 4);
        const u32 cont = e.r32(it);
        const u32 end = e.r32(V + 8);
        if (e.r32(V + 4) > end) invalid_param(e);
        if (cont == 0 || cont != V) invalid_param(e);
        if (cur == end) break;
        if (cont == 0) invalid_param(e);
        if (cur >= e.r32(cont + 8)) invalid_param(e);
        e.w32(L1 + 0x18, 0x0F);
        e.w32(L1 + 0x14, 0);
        e.w8(L1 + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {cur, 0u, 0xFFFFFFFFu});
        if (e.r8(sbo_cstr(e, L1)) == 0x2A) {
            if (e.r32(L1 + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(L1 + 4)});
            continue;
        }
        [&]() {
            const u32 size = e.r32(L1 + 0x14);
            {
                const u32 n = size < 5 ? size : 5u;
                const u32 r = call_i(e, ::game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {sbo_cstr(e, L1), ::game::exe::var::text::nolog, n});
                if (r == 0 && size == 5) return;
            }
            if (call_i(e, ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, L1, {0u, size, ::game::exe::var::text::replace, 7u}) == 0) {
                u32 x = cur;
                if (x >= e.r32(cont + 8)) invalid_param(e);
                x += 0x1C;
                if (x >= e.r32(cont + 8)) invalid_param(e);
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {x, 0u, 0xFFFFFFFFu});
                const u32 a = call_i(e, ::game::exe::fn::other::fn_BF8417, 0, {sbo_cstr(e, L1)});
                const u32 c2 = e.r32(it);
                if (x >= e.r32(c2 + 8)) invalid_param(e);
                x += 0x1C;
                e.w32(it + 4, x);
                if (x >= e.r32(c2 + 8)) invalid_param(e);
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {x, 0u, 0xFFFFFFFFu});
                const u32 b = call_i(e, ::game::exe::fn::other::fn_BF8417, 0, {sbo_cstr(e, L1)});
                const u32 R = call_i(e, ::game::exe::fn::mission::unitClasses, 0, {});
                e.w32(R + a * 4 + 0x10, b);
                e.w32(R + b * 4 + 0x2010, a);
                return;
            }
            {
                const u32 sub = csub(T1, 0, 5);
                const bool dif = call_i(e, ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, sub, {0u, e.r32(sub + 0x14), ::game::exe::var::text::diff, 5u}) == 0;
                if (e.r32(T1 + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(T1 + 4)});
                if (dif) {
                    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NS1, {sbo_cstr(e, L1) + 5});
                    const u32 pr = e.r32(kGame) + 0x650;
                    e.w32(pr + 0x5C, call_i(e, ::game::exe::fn::menu::Difficulty_IndexOfName, NS1, {}));
                    if (e.r32(NS1 + 4)) pool_return(e, e.r32(NS1 + 4), e.r32(NS1) + 1u);
                    return;
                }
            }
            bool skip;
            u32 bl;
            {
                bool hit = call_i(e, ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, L1, {0u, size, ::game::exe::var::text::cachedload, 0x0Au}) == 0;
                for (u32 t : {::game::exe::var::text::filelog, ::game::exe::var::text::n1frame, ::game::exe::var::text::server_CE8150, ::game::exe::var::text::smallserver, ::game::exe::var::text::smallclient, ::game::exe::var::text::faststart, ::game::exe::var::text::fastlobby}) {
                    if (hit) break;
                    hit = match(L1, t);
                }
                if (hit) {
                    bl = dflags;
                    skip = true;
                } else {
                    skip = true;
                    bl = dflags;
                    [&]() {
                        dflags = bl |= 1;
                        if (match(csub(T2, 0, 3), ::game::exe::var::text::ip)) return;
                        dflags = bl |= 2;
                        if (match(csub(T1, 0, 0x0A), ::game::exe::var::text::localport)) return;
                        dflags = bl |= 4;
                        if (match(csub(T4, 0, 0x0C), ::game::exe::var::text::connectport)) return;
                        dflags = bl |= 8;
                        if (match(csub(T5, 0, 6), ::game::exe::var::text::debug)) return;
                        if (match(L1, ::game::exe::var::text::nozip) || match(L1, ::game::exe::var::text::freecam) || match(L1, ::game::exe::var::text::fixfps)) return;
                        dflags = bl |= 0x10;
                        if (match(csub(T6, 0, 8), ::game::exe::var::text::content_CE80D4)) return;
                        if (match(L1, ::game::exe::var::text::nomemlimit) || match(L1, ::game::exe::var::text::memlimit)) return;
                        skip = false;
                    }();
                }
            }
            if (bl & 0x10) { dflags = bl &= ~0x10u; drop_reset(T6); }
            if (bl & 8) { dflags = bl &= ~8u; drop_reset(T5); }
            if (bl & 4) { dflags = bl &= ~4u; drop_reset(T4); }
            if (bl & 2) { dflags = bl &= ~2u; drop_reset(T1); }
            if (bl & 1) {
                dflags = bl &= ~1u;
                if (e.r32(T2 + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(T2 + 4)});
            }
            if (skip) return;
            if (match(L1, ::game::exe::var::text::auto_)) {
                call_v(e, ::game::exe::fn::menu::function_4BCEC0, it, {2u});
                return;
            }
            if (match(L1, ::game::exe::var::text::frames)) {
                call_v(e, ::game::exe::fn::menu::function_4D6F30, g, {L1});
                call_v(e, ::game::exe::fn::menu::function_4BCE80, it, {Q + 4, 0u});
                const u32 en = call_i(e, ::game::exe::fn::menu::fn_4C44D0, V, {Q});
                if ((call_i(e, ::game::exe::fn::network::function_4BCF00, it, {en}) & 0xFFu) == 0) return;
                const u32 nx = call_i(e, ::game::exe::fn::menu::fn_4BCDF0, it, {});
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_CopyConstruct, T2, {nx});
                call_v(e, ::game::exe::fn::menu::function_4D6F30, g, {T2});
                destroy(T2);
                return;
            }
            if (match(L1, ::game::exe::var::text::term) || match(L1, ::game::exe::var::text::pause) || match(L1, ::game::exe::var::text::quit) || match(L1, ::game::exe::var::text::freecamera)) {
                call_v(e, ::game::exe::fn::menu::function_4D6F30, g, {L1});
                return;
            }
            {
                const bool cmd = match(csub(T2, 0, 9), ::game::exe::var::text::SubScene);
                destroy(T2);
                if (cmd) {
                    const u32 t = csub(T2, 9, 0xFFFFFFFFu);
                    call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, CL, {t, 0u, 0xFFFFFFFFu});
                    destroy(T2);
                    set_cmdline();
                    return;
                }
            }
            if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L1, {0u})) == 0x22) {
                const u32 t = csub(T2, 1, 0xFFFFFFFFu);
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {t, 0u, 0xFFFFFFFFu});
                destroy(T2);
            }
            if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L1, {e.r32(L1 + 0x14) - 1u})) == 0x22) {
                const u32 t = csub(T2, 0, e.r32(L1 + 0x14) - 1u);
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {t, 0u, 0xFFFFFFFFu});
                destroy(T2);
            }
            bool scene = false;
            if (e.r32(L1 + 0x14) > 4) {
                const u32 t = csub(T2, e.r32(L1 + 0x14) - 4u, 0xFFFFFFFFu);
                dflags |= 0x20;
                scene = match(t, ::game::exe::var::text::scn);
            }
            if (dflags & 0x20) {
                dflags &= ~0x20u;
                destroy(T2);
            }
            if (scene) {
                call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NS2, {sbo_cstr(e, L1)});
                call_v(e, ::game::exe::fn::other::BSP_String_LowercaseAscii, NS2, {});
                const u32 p = e.r32(NS2 + 4);
                bool has = false;
                if (p) {
                    const u32 f = call_i(e, ::game::exe::fn::other::strstr, 0, {p, ::game::exe::var::text::scenes});
                    has = f && f - p != 0xFFFFFFFFu;
                }
                if (!has) {
                    const u32 l3 = call_i(e, ::game::exe::fn::other::BSP_LegacySboString_ConstructFromCString, T1, {::game::exe::var::text::universe_scenes});
                    const u32 r = call_i(e, ::game::exe::fn::shared::std_operator, 0, {T2, l3, L1});
                    call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L1, {r, 0u, 0xFFFFFFFFu});
                    destroy(T2);
                    destroy(T1);
                }
                call_v(e, ::game::exe::fn::other::BSP_LegacySboString_CopyConstruct, L2, {L1});
                if (call_i(e, e.r32(::game::exe::var::import::kernel32_GetCurrentDirectoryA), 0, {0xFFu, buf})) {
                    const u32 len = c_strlen(e, buf);
                    bool same = true;
                    for (u32 i = 0; i < len; ++i) {
                        const u32 cp = call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {i});
                        const u32 a = call_i(e, ::game::exe::fn::other::fn_BF9611, 0, {(u32)(i32)(int8_t)e.r8(buf + i)});
                        e.w32(reqv, a);
                        const u32 b = call_i(e, ::game::exe::fn::other::fn_BF9611, 0, {(u32)(i32)(int8_t)e.r8(cp)});
                        if (a != b) { same = false; break; }
                    }
                    if (same) {
                        u32 from = len;
                        if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {len})) == 0x5C) from = len + 1;
                        else if (e.r8(call_i(e, ::game::exe::fn::mission::function_4BCB10, L2, {len})) == 0x2F) from = len + 1;
                        const u32 t = call_i(e, ::game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, L2, {T2, from, 0xFFFFFFFFu});
                        call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, L2, {t, 0u, 0xFFFFFFFFu});
                        destroy(T2);
                    }
                }
                call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NS3, {::game::exe::var::text::command_line_mission});
                call_v(e, ::game::exe::fn::other::BSP_Game_AssignConsoleString2198, e.r32(kGame), {NS3});
                call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, NS3, {});
                call_v(e, ::game::exe::fn::other::BSP_Game_SetPendingScene, e.r32(kGame), {sbo_cstr(e, L2), sbo_cstr(e, CL)});
                set_cmdline();
                const u32 pm = e.r32(::game::exe::var::mission::storage);
                if (e.r8(pm + 0x21)) {
                    call_v(e, ::game::exe::fn::other::BSP_StorageManager_GetNewestSlotName, pm, {NS4});
                    const u32 es = call_i(e, ::game::exe::fn::other::BSP_ProfileManager_ConstructEmptySaveName, ES, {});
                    const u8 ne = (u8)call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, NS4, {es});
                    call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, ES, {});
                    if (ne) call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_RequestRead, e.r32(kGame) + 0x650, {NS4, ::game::exe::fn::session::nothingToDo});
                    call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, NS4, {});
                }
                if (e.r32(g + 0x5F0) != 0) {
                    e.w32(reqv, 0x0E);
                    call_v(e, ::game::exe::fn::mission::addState, g + 0x5D8, {reqv});
                }
                e.w32(reqv, 0x0A);
                call_v(e, ::game::exe::fn::mission::addState, g + 0x5D8, {reqv});
                call_v(e, ::game::exe::fn::other::BSP_Game_BuildSceneRecord, g, {sbo_cstr(e, L2), 0u, 0xFFFFFFFFu, sbo_cstr(e, CL)});
                call_v(e, ::game::exe::fn::other::BSP_Game_SelectSceneRecord, g, {0u});
                set_cmdline();
                call_v(e, ::game::exe::fn::other::BSP_Game_ResetParticipantTable, g, {});
                destroy(L2);
                call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, NS2, {});
                return;
            }
            if (match(L1, ::game::exe::var::text::singlethread)) { e.w8(::game::exe::var::data::data_E0B6CE, 0); return; }
            if (match(L1, ::game::exe::var::text::flaktest)) { e.w8(::game::exe::var::data::data_E19B4D, 1); return; }
            if (match(L1, ::game::exe::var::text::novehiclelog)) { e.w8(::game::exe::var::data::data_E0CFC0, 0); return; }
            if (match(L1, ::game::exe::var::text::siege)) { call_v(e, ::game::exe::fn::menu::setGameMode, g, {6u, 1u}); return; }
            if (match(L1, ::game::exe::var::text::duel_CE8060)) { call_v(e, ::game::exe::fn::menu::setGameMode, g, {4u, 1u}); return; }
            {
                static constexpr u32 lv[7][2] = {{::game::exe::var::text::DD_duel, 0}, {::game::exe::var::text::CL_duel, 1}, {::game::exe::var::text::CA_duel, 2}, {::game::exe::var::text::BB_duel, 3},
                                             {::game::exe::var::text::PT_duel, 4}, {::game::exe::var::text::Sub_duel, 5}, {::game::exe::var::text::fighter_duel, 6}};
                for (const auto& k : lv) {
                    if (match(L1, k[0])) {
                        call_v(e, ::game::exe::fn::menu::setGameMode, g, {4u, 1u});
                        call_v(e, ::game::exe::fn::menu::function_5D4A00, k[1], {});
                        e.w32(g + 0x2030, k[1]);
                        return;
                    }
                }
            }
            {
                static constexpr u32 md[6][2] = {{::game::exe::var::text::competitive_CE8010, 7}, {::game::exe::var::text::escort_CE8008, 5}, {::game::exe::var::text::ic1, 0}, {::game::exe::var::text::ic2, 1},
                                             {::game::exe::var::text::ic3, 2}, {::game::exe::var::text::ic4, 3}};
                for (const auto& k : md) {
                    if (match(L1, k[0])) {
                        call_v(e, ::game::exe::fn::menu::setGameMode, g, {k[1], 1u});
                        return;
                    }
                }
            }
            if (match(L1, ::game::exe::var::text::nohints)) { e.w32(::game::exe::var::data::data_F8898C, 0); return; }
            for (u32 t : {::game::exe::var::text::skipLogos, ::game::exe::var::text::noskipLogos, ::game::exe::var::text::skipTitle, ::game::exe::var::text::skipBriefings, ::game::exe::var::text::lockitMark, ::game::exe::var::text::lockitRaw, ::game::exe::var::text::hiresmode, ::game::exe::var::text::reloadresources,
                          ::game::exe::var::text::genshaders, ::game::exe::var::text::devshaders, ::game::exe::var::text::devrr, ::game::exe::var::text::noperforce})
                if (match(L1, t)) return;
        }();
        const u32 c3 = e.r32(it);
        if (c3 == 0) invalid_param(e);
        if (e.r32(it + 4) >= e.r32(c3 + 8)) invalid_param(e);
        e.w32(it + 4, e.r32(it + 4) + 0x1C);
        if (e.r32(L1 + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(L1 + 4)});
    }
    if (e.r32(g + 0x7164)) {
        if (e.r32(g + 0x7168)) pool_return(e, e.r32(g + 0x7168), e.r32(g + 0x7164) + 1u);
        e.w32(g + 0x7168, 0);
        e.w32(g + 0x7164, 0);
    }
    if (e.r32(g + 0x7168)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(g + 0x7168), ::game::exe::var::strings::empty, e.r32(g + 0x7164)});
    if (e.r32(V + 4)) {
        const u32 a2[2] = {V, e.r32(reqv)};
        e.call(::game::exe::fn::other::STL_StringRange_Destroy_1C, e.r32(V + 4), a2, 2, RET_VOID, e.r32(V + 8));
        call_v(e, kFree, 0, {e.r32(V + 4)});
    }
    e.w32(V + 4, 0);
    e.w32(V + 8, 0);
    e.w32(V + 0x0C, 0);
    if (e.r32(CL + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(CL + 4)});
}

// 0x4DE610 Game_ConstructWorld (thiscall game), ret 0. Builds the world (new 4BCh, zeroed), native scene "CE7E10",
// camera "CE7E04" (near 1.5, viewport, up (0,100,0), clear colour 506Eh, LOD from [F889D4] in {0.5, 0.7, 1}
// (index 0..2 only: the exe reads its own stack table), 1000 with [F8899C]), foliage, display settings, default
// lighting; with a scene record (+5FC) its effects (+1044 sun effect at dir(angles)*1e6, +104C matrix effect and
// effect 192h), world parameter strings and the particle clock entry; without one a fixed light (-1,1,-2) and
// defaults. Then shadow owner, atmosphere / clouds / sky box, system fog (colours ABA3A5), ocean environment, 8
// objective sets and the mission managers, settings, input context 1Dh.
template <class E>
void game_construct_world_4de610(E& e, u32 s) {
    const u32 dec = e.r32(kIatDecrement);
    const u32 NA = e.local(8), NB = e.local(8), H = e.local(4), V3 = e.local(0x10), POS = e.local(0x10);
    const u32 M = e.local(0x40), OUT = e.local(4), SLOT = e.local(4), C4 = e.local(0x10), DIR = e.local(0x10);
    u32 dflags = 0;
    auto rec = [&]() { return e.r32(s + 0x5FC); };
    auto free_ns = [&](u32 ns) {
        if (e.r32(ns + 4)) pool_return(e, e.r32(ns + 4), e.r32(ns) + 1u);
    };
    auto new_obj = [&](u32 size, u32 ctor) {
        const u32 p = call_i(e, kNew, 0, {size});
        return p ? call_i(e, ctor, p, {}) : 0u;
    };
    auto param = [&](u32 a, u32 b) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NA, {a});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NB, {b});
        call_v(e, ::game::exe::fn::other::BSP_WorldParameterTable_SetString, e.r32(::game::exe::var::data::data_F8D434), {NB, NA});
        free_ns(NB);
        free_ns(NA);
    };
    if (e.r8(s + 0x719D)) e.w32(e.r32(::game::exe::var::mission::renderer) + 0x18, 0x20000000u);
    {
        const u32 p = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {0x4BCu});
        call_v(e, ::game::exe::fn::other::memset, 0, {p, 0u, 0x4BCu});
        const u32 w = p ? call_i(e, ::game::exe::fn::scene::World_Construct, p, {}) : 0u;
        e.w32(s + 0x19CC, w);
        call_v(e, ::game::exe::fn::scene::World_AllocateEntityChains, w, {1u, 1u});
    }
    {
        const u32 q = call_i(e, kNew, 0, {0x24u});
        u32 r = 0;
        if (q) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NA, {::game::exe::var::text::World});
            dflags = 1;
            r = call_i(e, ::game::exe::fn::other::BSP_NativeScene_Construct, q, {NA});
        }
        e.w32(s + 0x19EC, r);
        if (dflags & 1) {
            dflags &= ~1u;
            free_ns(NA);
        }
    }
    {
        const u32 c = e.r32(::game::exe::var::data::waterRenderer);
        call_v(e, vfn(e, c, 4), c, {(u32)e.r8(::game::exe::var::data::waterQuality)});
    }
    {
        const u32 cam = call_i(e, ::game::exe::fn::render::takeCamera, 0x458, {});
        u32 r = 0;
        if (cam) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NA, {::game::exe::var::text::Operator});
            dflags |= 2;
            r = call_i(e, ::game::exe::fn::render::startCamera, cam, {NA});
        }
        e.w32(s + 0x19FC, r);
        if (dflags & 2) {
            dflags &= ~2u;
            free_ns(NA);
        }
    }
    e.w32(::game::exe::var::data::data_E188B0, e.r32(s + 0x19FC));
    call_v(e, ::game::exe::fn::camera::setValue1D4, e.r32(s + 0x19FC), {0x3FC00000u});
    {
        const u32 vp = new_obj(0x34, ::game::exe::fn::render::startViewport);
        e.w32(s + 0x1A00, vp);
        call_v(e, ::game::exe::fn::render::setViewport, e.r32(s + 0x19FC), {vp});
        ref_release(e, dec, e.r32(s + 0x1A00));
    }
    {
        const u32 cam = e.r32(s + 0x19FC);
        e.w32(V3, 0);
        e.w32(V3 + 4, ::game::exe::floatBits(1e+02f));
        e.w32(V3 + 8, 0);
        call_v(e, vfn(e, cam, 0x30), cam, {V3});
    }
    call_v(e, ::game::exe::fn::render::clearColour, e.r32(s + 0x19FC), {0x0000506Eu});
    call_v(e, ::game::exe::fn::render::BSP_Renderer_SetTextureDetailBiasWord, e.r32(::game::exe::var::mission::renderer), {2u - e.r32(::game::exe::var::data::data_F889E8)});
    {
        const u32 r = e.r32(::game::exe::var::mission::renderer);
        call_v(e, vfn(e, r, 0xF0), r, {x87copy(e.r32(::game::exe::var::data::data_F889E4))});
    }
    {
        const u32 lod[3] = {0x3F000000u, ::game::exe::floatBits(0.7f), 0x3F800000u};
        const u32 li = e.r32(::game::exe::var::data::data_F889D4);   // 0..2 in the game; outside, the exe reads its own stack (not reproducible)
        e.w32(e.r32(s + 0x19FC) + 0x4C, lod[li < 3 ? li : 2]);
        if (e.r8(::game::exe::var::data::data_F8899C)) e.w32(e.r32(s + 0x19FC) + 0x4C, ::game::exe::floatBits(1e+03f));
    }
    call_v(e, ::game::exe::fn::ocean::BSP_FoliageSystem_SetEnabled, e.r32(::game::exe::var::hotScene::detailOptions), {(u32)e.r8(::game::exe::var::data::data_F88A06)});
    call_v(e, ::game::exe::fn::camera::BSP_Game_ApplyCameraDisplaySettings, s, {});
    call_v(e, ::game::exe::fn::scene::ensureDefaultLighting, s, {});
    u32 x;   // particle clock entry
    if (rec()) {
        e.w32(e.r32(s + 0x19FC) + 0x178, e.r32(rec() + 0xA78));
        call_v(e, ::game::exe::fn::ocean::BSP_FoliageSystem_SetScalar08, e.r32(::game::exe::var::hotScene::detailOptions), {x87copy(e.r32(rec() + 0xA88))});
        call_v(e, ::game::exe::fn::ocean::BSP_FoliageSystem_SetScalar0C, e.r32(::game::exe::var::hotScene::detailOptions), {x87copy(e.r32(rec() + 0xA8C))});
        call_v(e, ::game::exe::fn::scene::FoliageOwner_SetRawByte, e.r32(::game::exe::var::hotScene::detailOptions), {(u32)e.r8(rec() + 0xA90)});
        auto acquire = [&](u32 out, u32 name) {
            const u32 a1[1] = {1u};
            return e.call(::game::exe::fn::other::BSP_EffectHandle_AcquireByName, out, a1, 1, RET_EAX, name).eax;
        };
        auto drop = [&](u32 h) {
            const u32 v = e.r32(h);
            if (v) ref_release(e, dec, v);
        };
        auto effect = [&](u32 create, u32 src, u32 dst, u32 data) {
            e.w32(OUT, SLOT);
            const u32 ref = e.r32(src);
            if (ref) call_v(e, e.r32(::game::exe::var::imports::interlockedIncrement), 0, {ref + 4});
            const u32 a4[4] = {ref, data, 0u, 0u};
            const u32 r = e.call(create, OUT, a4, 4, RET_EAX, e.r32(s + 0x19EC)).eax;
            call_v(e, ::game::exe::fn::effect::keepEffect, dst, {r});
            drop(OUT);
        };
        if (e.r32(rec() + 0x1044)) {
            const u32 h = acquire(H, rec() + 0x1044);
            call_v(e, ::game::exe::fn::shared::fn_440580, s + 0x19D4, {h});
            drop(H);
            const u32 r = rec();
            const u32 d = call_i(e, ::game::exe::fn::math::direction, DIR, {x87copy(e.r32(r + 0x1010)), x87copy(e.r32(r + 0x100C))});
            const double k = 1000000.0;
            e.wf(POS, st(rnd((double)e.rf(d) * k)));
            e.wf(POS + 4, st(rnd((double)e.rf(d + 4) * k)));
            e.wf(POS + 8, st(rnd(k * (double)e.rf(d + 8))));
            effect(::game::exe::fn::effect::startAtPlace, s + 0x19D4, s + 0x19D8, POS);
        }
        if (e.r32(rec() + 0x104C)) {
            const u32 h = acquire(OUT, rec() + 0x104C);
            call_v(e, ::game::exe::fn::shared::fn_440580, s + 0x19DC, {h});
            drop(OUT);
            for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, (i % 5 == 0) ? 0x3F800000u : 0u);
            effect(::game::exe::fn::effect::startAtMatrix, s + 0x19DC, s + 0x19E4, M);
            {
                const u32 a1[1] = {1u};
                const u32 h2 = e.call(::game::exe::fn::units::effectByName, OUT, a1, 1, RET_EAX, 0x192).eax;
                call_v(e, ::game::exe::fn::shared::fn_440580, s + 0x19E0, {h2});
                drop(OUT);
            }
        }
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NB, {::game::exe::var::text::CausticsTextureSource});
        call_v(e, ::game::exe::fn::other::BSP_WorldParameterTable_SetString, e.r32(::game::exe::var::data::data_F8D434), {NB, rec() + 0xACC});
        free_ns(NB);
        param(::game::exe::var::text::ShoreWaves0, ::game::exe::var::text::ShoreWaveTextureSource0);
        param(::game::exe::var::text::ShoreWaves1, ::game::exe::var::text::ShoreWaveTextureSource1);
        param(::game::exe::var::text::ShoreWaves2, ::game::exe::var::text::ShoreWaveTextureSource2);
        const u32 nb = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, NB, {::game::exe::var::text::CausticsTextureSource});
        const u32 pc = call_i(e, ::game::exe::fn::render::clock, 0, {});
        x = call_i(e, ::game::exe::fn::scene::function_B1B400, pc, {nb, rec() + 0xACC});
        free_ns(NB);
        call_v(e, vfn(e, x, 0x20), x, {x87copy(e.r32(rec() + 0xAB8))});
        call_v(e, vfn(e, x, 0x24), x, {rec() + 0xABC});
    } else {
        e.w32(V3, ::game::exe::floatBits(-1.0f));
        e.w32(V3 + 4, 0x3F800000u);
        e.w32(V3 + 8, 0xC0000000u);
        const u32 n = e.call(::game::exe::fn::other::BSP_Vector3f_Normalize, DIR, nullptr, 0, RET_EAX, V3).eax;
        {
            const u32 L = e.r32(s + 0x19F8);
            e.w32(L + 0x1E0, x87copy(e.r32(n)));
            e.w32(L + 0x1E4, x87copy(e.r32(n + 4)));
            e.w32(L + 0x1E8, x87copy(e.r32(n + 8)));
        }
        for (u32 i = 0; i < 3; ++i) e.w32(C4 + 4 * i, 0x3F000000u);
        e.w32(C4 + 12, 0x3F800000u);
        call_v(e, ::game::exe::fn::effects::lightColour, e.r32(s + 0x19F8), {C4});
        {
            const u32 L = e.r32(s + 0x19F8);
            e.w32(L + 0x1C4, ::game::exe::floatBits(0.4f));
            e.w32(L + 0x1C8, ::game::exe::floatBits(0.4f));
            e.w32(L + 0x1CC, ::game::exe::floatBits(0.1f));
            e.w32(L + 0x1D0, 0x3F800000u);
            e.w32(e.r32(s + 0x19F8) + 0x1D4, ::game::exe::floatBits(32.0f));
        }
        param(::game::exe::var::text::CausticsDayLight, ::game::exe::var::text::CausticsTextureSource);
        param(::game::exe::var::text::ShoreWaves0, ::game::exe::var::text::ShoreWaveTextureSource0);
        param(::game::exe::var::text::ShoreWaves1, ::game::exe::var::text::ShoreWaveTextureSource1);
        param(::game::exe::var::text::ShoreWaves2, ::game::exe::var::text::ShoreWaveTextureSource2);
        const u32 na = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, NA, {::game::exe::var::text::CausticsDayLight});
        const u32 nb = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, NB, {::game::exe::var::text::CausticsTextureSource});
        const u32 pc = call_i(e, ::game::exe::fn::render::clock, 0, {});
        x = call_i(e, ::game::exe::fn::scene::function_B1B400, pc, {nb, na});
        free_ns(NB);
        free_ns(NA);
        call_v(e, vfn(e, x, 0x20), x, {::game::exe::floatBits(0.3f)});
        e.w32(C4, ::game::exe::floatBits(0.4f));
        e.w32(C4 + 4, ::game::exe::floatBits(0.4f));
        e.w32(C4 + 8, ::game::exe::floatBits(0.1f));
        e.w32(C4 + 12, 0x3F800000u);
        call_v(e, vfn(e, x, 0x24), x, {C4});
    }
    ref_release(e, dec, x);
    call_v(e, ::game::exe::fn::ship::initModel, e.r32(s + 0x19F8), {e.r32(s + 0x19EC)});
    call_v(e, ::game::exe::fn::render::BSP_RenderResources_InitializeMembers_PartialEnt, e.r32(::game::exe::var::ship::updateSubmarine), {(u32)e.r8(::game::exe::var::data::sceneOption1), (u32)e.r8(::game::exe::var::data::sceneOption2), e.r32(::game::exe::var::data::antiAliasing)});
    {
        const u32 so = e.call(::game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner, e.r32(s + 0x19F8), nullptr, 0, RET_EAX, 0).eax;
        call_v(e, ::game::exe::fn::render::BSP_DirectionalLight_SetShadowOwner, e.r32(s + 0x19F8), {so});
        ref_release(e, dec, so);
    }
    if (rec()) {
        const u32 t = e.r32(rec() + 0xA84);
        const u32 o = call_i(e, ::game::exe::fn::render::BSP_Light_GetShadowMapOwner, e.r32(s + 0x19F8), {});
        e.w32(o + 8, t);
    }
    auto clouds = [&]() { return call_i(e, ::game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, e.r32(s + 0x19E8), {}); };
    if (rec()) {
        const u32 a = call_i(e, kNew, 0, {0x40u});
        const u32 atm = a ? call_i(e, ::game::exe::fn::other::BSP_Atmosphere_Construct, a, {e.r32(s + 0x19EC), rec() + 0xC54}) : 0u;
        e.w32(s + 0x19E8, atm);
        {
            const u32 l = e.r32(s + 0x19F8);
            call_v(e, ::game::exe::fn::effects::CloudManager_Set94, call_i(e, ::game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, atm, {}), {l});
        }
        for (u32 k = 0; k < 3; ++k) {
            const u32 off[3] = {0x1014u, 0x1024u, 0x1034u};
            const u32 fn[3] = {::game::exe::fn::effects::CloudManager_SetColour70, ::game::exe::fn::effects::CloudManager_SetColour80, ::game::exe::fn::effects::CloudManager_SetColour60};
            const u32 c = rec() + off[k];
            const u32 v0 = e.r32(c), v1 = e.r32(c + 4), v2 = e.r32(c + 8), v3 = e.r32(c + 12);
            call_v(e, fn[k], clouds(), {v0, v1, v2, v3});
        }
        {
            const u32 f = x87copy(e.r32(rec() + 0xC5C));
            call_v(e, ::game::exe::fn::ocean::BSP_SkyBox_SetRotationDegrees, call_i(e, ::game::exe::fn::ocean::BSP_Atmosphere_GetSkyBox, e.r32(s + 0x19E8), {}), {f});
        }
        {
            const u32 f = x87copy(e.r32(rec() + 0xC60));
            call_v(e, ::game::exe::fn::ocean::BSP_SkyBox_SetLuminance, call_i(e, ::game::exe::fn::ocean::BSP_Atmosphere_GetSkyBox, e.r32(s + 0x19E8), {}), {f});
        }
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NB, {::game::exe::var::text::WaterTracerColor});
        call_v(e, ::game::exe::fn::scene::WorldParameterTable_SetRecord, e.r32(::game::exe::var::data::data_F8D434), {NB, rec() + 0xC44});
        free_ns(NB);
    } else {
        const u32 n = call_i(e, kNew, 0, {0x40u});
        u32 atm = 0;
        if (n) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, NA, {::game::exe::var::text::sky_001});
            dflags |= 4;
            atm = call_i(e, ::game::exe::fn::other::BSP_Atmosphere_Construct, n, {e.r32(s + 0x19EC), NA});
        }
        e.w32(s + 0x19E8, atm);
        if (dflags & 4) free_ns(NA);
        const u32 l = e.r32(s + 0x19F8);
        call_v(e, ::game::exe::fn::effects::CloudManager_Set94, clouds(), {l});
    }
    {
        const u32 en = e.r8(::game::exe::var::data::data_F889F4);
        call_v(e, ::game::exe::fn::ocean::BSP_CloudManager_SetEnabled, clouds(), {en});
    }
    const u32 fog = new_obj(0x94, ::game::exe::fn::ocean::startFog);
    if (e.r32(s + 0x19E8)) call_v(e, ::game::exe::fn::effects::FogReceiver_SetSystemFogOwner, e.r32(s + 0x19E8), {fog});
    call_v(e, ::game::exe::fn::render::BSP_Camera_SetSystemFogOwner, e.r32(s + 0x19FC), {fog});
    ref_release(e, dec, fog);
    call_v(e, ::game::exe::fn::ocean::fog68, fog, {0u});
    call_v(e, ::game::exe::fn::ocean::fog78, fog, {0u});
    e.w32(C4, 0x3F25A5A6u);
    e.w32(C4 + 4, ::game::exe::floatBits(0.6392157f));
    e.w32(C4 + 8, 0x3F2BABACu);
    e.w32(C4 + 12, 0);   // fldz / 255.0 = +0
    call_v(e, ::game::exe::fn::ocean::fogColour, fog, {C4});
    if (rec())
        for (u32 i = 0; i < 4; ++i) call_v(e, ::game::exe::fn::ocean::fogDirection, fog, {rec() + 0xA20 + 0x10 * i, i});
    call_v(e, ::game::exe::fn::render::clearColour, e.r32(s + 0x19FC), {0x00A5A3ABu});
    {
        const u32 o = call_i(e, kNew, 0, {0xB8u});
        u32 oe = 0;
        if (o) {
            const u32 r = rec();
            const u32 dl = r ? ((r & 0xFFFFFF00u) | e.r8(r + 0xC20)) : 0u;   // push edx after mov dl, byte
            oe = call_i(e, ::game::exe::fn::ocean::BSP_OceanEnvironment_Construct, o, {e.r32(s + 0x19EC), dl});
        }
        e.w32(s + 0x19F0, oe);
    }
    if (rec()) {
        native_str_lit(e, NB, 0x1B, ::game::exe::var::text::Ocean_initialization_failed);
        {
            const u32 p = e.r32(NB + 4);
            if (p) pool_return(e, p, e.r32(NB) + 1u);
        }
        call_v(e, ::game::exe::fn::other::fn_78C9B0, e.r32(s + 0x19F0), {rec() + 0x990});
        const u32 rd = call_i(e, ::game::exe::fn::script::BSP_RainDescriptor_GetSingleton, 0, {});
        call_v(e, ::game::exe::fn::scene::WorldAtmosphere_ApplyPreset, rd, {rec() + 0x990});
        call_v(e, ::game::exe::fn::ocean::BSP_OceanEnvironment_InitWaterParticles, e.r32(s + 0x19F0), {e.r32(s + 0x19EC), e.r32(rec() + 0xC18)});
        call_v(e, ::game::exe::fn::ocean::BSP_OceanEnvironment_InitBeams, e.r32(s + 0x19F0), {e.r32(s + 0x19EC), e.r32(rec() + 0xC1C)});
    }
    e.w8(e.r32(e.r32(s + 0x19F0) + 0xA8) + 0xF8, e.r8(::game::exe::var::data::data_F889EC));
    call_v(e, ::game::exe::fn::ship::initModel, e.r32(s + 0x19FC), {e.r32(s + 0x19EC)});
    e.w32(::game::exe::var::data::data_F89A04, 0);
    for (u32 i = 0; i < 8; ++i) {
        const u32 o = call_i(e, kNew, 0, {0x30u});
        const u32 obj = o ? call_i(e, ::game::exe::fn::script::BSP_ObjectiveSet_Construct, o, {i}) : 0u;
        e.w32(s + 0x21A4 + 4 * i, obj);
        call_v(e, ::game::exe::fn::ai::function_8DA160, obj, {});
    }
    call_v(e, ::game::exe::fn::script::BSP_MissionScoring_ResetForNewMission, e.r32(s + 0x21A0), {});
    {
        static constexpr u32 mg[6][4] = {{0x10, ::game::exe::fn::scene::MapPingList_Construct, 0x21C8, ::game::exe::fn::other::BSP_MapPing_ResetCooldown}, {0x10, ::game::exe::fn::other::BSP_WatchList_Construct, 0x21CC, ::game::exe::fn::ai::function_920EC0},
                                     {0x50, ::game::exe::fn::scene::MarkerManager_Construct, 0x21D4, ::game::exe::fn::ai::function_6D6200}, {0x70, ::game::exe::fn::scene::MessageManager_Construct, 0x21DC, ::game::exe::fn::ai::function_7018C0},
                                     {0x58, ::game::exe::fn::menu::MissionNarrative_Construct, 0x21E8, ::game::exe::fn::menu::MissionNarrative_Reset}, {0x10, ::game::exe::fn::scene::spawn_manager_construct, 0, ::game::exe::fn::ai::function_941310}};
        for (const auto& m : mg) {
            const u32 o = new_obj(m[0], m[1]);
            e.w32(m[2] ? s + m[2] : ::game::exe::var::units::spawnManager, o);
            call_v(e, m[3], o, {});
        }
    }
    call_v(e, ::game::exe::fn::menu::applySettings, ::game::exe::var::settingsObject, {});
    const u32 im = call_i(e, ::game::exe::fn::input::get, 0, {});
    call_v(e, ::game::exe::fn::input::setContext, im, {0x1Du, 1u});
}

}  // namespace gw
