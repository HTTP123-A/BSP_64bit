// vfsa_r4_8_vfs.h - vfs/asset port, round 4 worker 8 (tag vfs, fn 180-199). CHUA THU trong game.
// Read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here, tools/fdis.py: 0 bytes differ).
// Same rules as rounds 1-3: every exe child stays in the exe (Env::call), same order and arguments; exe stack locals
// handed to children are Env locals. Arguments passed BY VALUE whose address the exe hands to a child (string in
// BE0FC0, iterator in BE6760 / BE0080) are copied into an Env local first: the caller's argument area is dead after
// the callee-pop return, so the only difference is the address (harness normalises both to LOC).
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w8 {

constexpr u32 kStrEqCI = ::game::exe::fn::nativeString::equalsCStringInsensitive;      // BSP_NativeString_EqualsCStringInsensitive thiscall(str, cstr) ret 4 -> AL
constexpr u32 kAssignCounted = ::game::exe::fn::other::BSP_CharacterString_AssignCounted, kLogicErrorCtor = ::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct;

// std::length_error / std::out_of_range thrown through the exe (exe body: std::string tmp(lit, n); logic_error(tmp);
// vt = vt; _CxxThrowException(&ex, info)). Never returns in the game; the x86 entries test the condition BEFORE
// VFSA_ENTER and call vfsa32_w8_throw (vfsa_r4_8_vfs_game.inc, same scheme as bad_alloc of round 3).
template <class E>
void throw_logic(E& e, u32 lit, u32 n, u32 vt, u32 info) {
    const u32 m = e.local_mark();
    const u32 str = e.local(0x1C), ex = e.local(0x24);
    e.w32(str + 0x18, 0xF);
    e.w32(str + 0x14, 0);
    e.w8(str + 4, 0);
    call_v(e, kAssignCounted, str, {lit, n});
    call_v(e, kLogicErrorCtor, ex, {str});
    e.w32(ex, vt);
    call_v(e, kCxxThrow, 0, {ex, info});
    e.local_release(m);
}
// "map/set<T> too long" (insert) and "invalid map/set<T> iterator" (erase)
inline constexpr u32 kTooLong[4] = {::game::exe::var::text::map_set_T_too_long, 0x13, ::game::exe::var::rdata::rdata_D69260, ::game::exe::var::rdata::rdata_D83F98};
inline constexpr u32 kBadIter[4] = {::game::exe::var::text::invalid_map_set_T_iterator, 0x1B, ::game::exe::var::rdata::logicErrorVtable, ::game::exe::var::rdata::logicErrorThrowInfo};

// ------------------------------------------------------------------ 00BE0FC0 VfsEnumerationResults_AppendUniqueName
// (NativeString name by value: len, ptr) ret 8. it = NameList_FindInsensitive(ECX out, EDX &name, {this, begin,
// this, head}); checked iterator; found -> debug printf(D68540, name); else node = AllocateCopy(this, {head,
// head->prev, &name}), GrowCount(1), link before head. Finally the by-value string is returned to the pool.
template <class E>
void append_unique_name_be0fc0(E& e, u32 s, u32 len, u32 ptr) {
    const u32 m = e.local_mark();
    const u32 str = e.local(8), out = e.local(8);
    e.w32(str, len);
    e.w32(str + 4, ptr);
    const u32 head0 = e.r32(s + 4);
    const u32 begin = e.r32(head0);
    const u32 r = e.call(::game::exe::fn::scene::NameList_FindInsensitive, out, std::initializer_list<u32>{s, begin, s, head0}.begin(), 4, RET_EAX, str).eax;
    const u32 c = e.r32(r);
    const u32 node = e.r32(r + 4);
    if (s != c) invalid_param(e);
    const u32 hd = e.r32(s + 4);
    if (s == 0) invalid_param(e);
    const u32 p = e.r32(str + 4);
    if (node == hd) {
        const u32 h = e.r32(s + 4);
        const u32 nn = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, s, {h, e.r32(h + 4), str});
        call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, s, {1});
        e.w32(h + 4, nn);
        e.w32(e.r32(nn + 4), nn);
    } else {
        call_v(e, kLogPrintf, 0, {::game::exe::var::text::FIND_rejected_duplicate_filename_s, p ? p : ::game::exe::var::data::data_109CEF0});
    }
    if (p) {
        const u32 n = e.r32(str);
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {p, n + 1, 1});
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BD3EC0 StorageOperation_ReadArchive() ret 0
// [this+20h] = 0; vt[28h](this+24h, [this+2Ch], &data, &size); size < 6 -> failed. Failed -> [this+30h] = 0.
// Else tag = first 4 bytes of data as a C string; tag in {D682E4, D682DC, D682D4, CECA94} (case-insensitive) ->
// raw archive: [this+30h] = data, [this+34h] = size, OpenReadArchive. Otherwise compressed blocks: pass 1 XORs the
// first 6 bytes of every block (c7 04 0f 48 fe 4c) and counts them (block = u32 len + len bytes); remaining < 6 ->
// free data, failed. buf = new(count << 16); pass 2 inflates every block (0BC94D0 fastcall(ECX dst, EDX &outlen =
// 10000h, src, len)); error -> free both, failed; else [this+30h] = buf, [this+34h] = total, free data, Open.
template <class E>
void storage_read_archive_bd3ec0(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 pdata = e.local(4), psize = e.local(4), tag = e.local(8), str = e.local(8), outlen = e.local(4);
    e.w8(s + 0x20, 0);
    call_v(e, vfn(e, s, 0x28), s, {s + 0x24, e.r32(s + 0x2C), pdata, psize});
    if (e.r32(psize) < 6) e.w8(s + 0x20, 1);
    if (e.r8(s + 0x20)) {
        e.w32(s + 0x30, 0);
        e.local_release(m);
        return;
    }
    e.w32(tag, e.r32(e.r32(pdata)));
    e.w8(tag + 4, 0);
    call_v(e, kStrAssign, str, {tag});
    bool raw = false;
    for (u32 lit : {::game::exe::var::text::Opti, ::game::exe::var::text::Play, ::game::exe::var::text::BSP, ::game::exe::var::text::Save}) {
        if (call_i(e, kStrEqCI, str, {lit}) & 0xFF) {
            raw = true;
            break;
        }
    }
    if (raw) {
        e.w32(s + 0x30, e.r32(pdata));
        e.w32(s + 0x34, e.r32(psize));
        call_v(e, ::game::exe::fn::files::BSP_StorageOperation_OpenReadArchive, s, {});
        str_free(e, str);
        e.local_release(m);
        return;
    }
    u32 off = 0, cnt = 0;
    u32 size = e.r32(psize);
    if (size != 0) {
        do {
            const u32 p = e.r32(pdata);
            if (size - off < 6) {
                call_v(e, kFreeB, 0, {p});
                e.w8(s + 0x20, 1);
                e.w32(s + 0x30, 0);
                call_v(e, kStrDestroy, str, {});
                e.local_release(m);
                return;
            }
            static const u8 kx[6] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C};
            for (u32 i = 0; i < 6; ++i) e.w8(p + off + i, e.r8(p + off + i) ^ kx[i]);
            off = off + e.r32(e.r32(pdata) + off) + 4;
            size = e.r32(psize);
            ++cnt;
        } while (off < size);
    }
    const u32 buf = call_i(e, kNewB, 0, {cnt << 16});
    u32 total = 0, pos = 0;
    if (e.r32(psize) != 0) {
        do {
            const u32 p = e.r32(pdata);
            const u32 bl = e.r32(pos + p);
            pos += 4;
            e.w32(outlen, 0x10000);
            const u32 src = pos + p;
            const u32 rc = e.call(::game::exe::fn::mission::unpack, buf + total, std::initializer_list<u32>{src, bl}.begin(), 2, RET_EAX, outlen).eax;
            if (rc != 0) {
                call_v(e, kFreeB, 0, {e.r32(pdata)});
                call_v(e, kFreeB, 0, {buf});
                e.w8(s + 0x20, 1);
                e.w32(s + 0x30, 0);
                call_v(e, kStrDestroy, str, {});
                e.local_release(m);
                return;
            }
            total += e.r32(outlen);
            pos += bl;
        } while (pos < e.r32(psize));
    }
    const u32 p = e.r32(pdata);
    e.w32(s + 0x30, buf);
    e.w32(s + 0x34, total);
    call_v(e, kFreeB, 0, {p});
    call_v(e, ::game::exe::fn::files::BSP_StorageOperation_OpenReadArchive, s, {});
    call_v(e, kStrDestroy, str, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ shared: std::list clear (inline in BE1F60)
// first = head->next; head->next = head; head->prev = head; [size] = 0; free every node; free(head) (by the caller).
template <class E>
void list_clear_free(E& e, u32 headslot, u32 sizeslot) {
    const u32 h = e.r32(headslot);
    u32 a = e.r32(h);
    e.w32(h, h);
    const u32 h2 = e.r32(headslot);
    e.w32(h2 + 4, h2);
    const bool empty = a == e.r32(headslot);
    e.w32(sizeslot, 0);
    if (!empty) {
        u32 nx;
        do {
            nx = e.r32(a);
            call_v(e, kFree, 0, {a});
            a = nx;
        } while (nx != e.r32(headslot));
    }
}
// map clear (inline): EraseRange(ECX tree, {&out, tree, begin, tree, head}); free(head); [+4] = [+8] = 0.
template <class E>
void map_clear_free(E& e, u32 t, u32 erase, u32 out) {
    const u32 h = e.r32(t + 4);
    call_v(e, erase, t, {out, t, e.r32(h), t, h});
    call_v(e, kFree, 0, {e.r32(t + 4)});
    e.w32(t + 4, 0);
    e.w32(t + 8, 0);
}

// ------------------------------------------------------------------ 00BE1F60 NativeVfsManager_DestroyStorage() ret 0
// vt = D685B4; [109CEE8] -> vt[0](1); every mount (this+3Ch map, checked iterator, Advance 0BD97E0 on a local
// iterator): [node+18h] -> vt[4](1); then members in reverse order: pair vector +94h, list +80h, map +6Ch (4D1A50),
// list +64h (payload destroy 0BE1220), map +54h (0BE0C30), string vector +48h, mount map +3Ch (0BE0D00), list +34h,
// string +0Ch; base DestroyAndUnpublish (0BDA790).
template <class E>
void vfsmgr_destroy_be1f60(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 it = e.local(8), out = e.local(8);
    e.w32(s, ::game::exe::var::rdata::rdata_D685B4);
    const u32 g = e.r32(::game::exe::var::data::data_109CEE8);
    if (g) call_v(e, vfn(e, g, 0), g, {1});
    const u32 mt = s + 0x3C;
    e.w32(it + 4, e.r32(e.r32(s + 0x40)));
    e.w32(it, mt);
    const u32 head = e.r32(mt + 4);
    u32 c = mt;
    for (;;) {
        if (c == 0 || c != mt) invalid_param(e);
        if (e.r32(it + 4) == head) break;
        if (c == 0) invalid_param(e);
        if (e.r32(it + 4) == e.r32(c + 4)) invalid_param(e);
        const u32 o = e.r32(e.r32(it + 4) + 0x18);
        if (o) call_v(e, vfn(e, o, 4), o, {1});
        call_v(e, ::game::exe::fn::files::BSP_VFS_AdvanceMountIterator, it, {});
        c = e.r32(it);
    }
    call_v(e, ::game::exe::fn::nativeVfsPairVector::resize, s + 0x94, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 0x94)});
    list_clear_free(e, s + 0x80, s + 0x84);
    call_v(e, kFree, 0, {e.r32(s + 0x80)});
    e.w32(s + 0x80, 0);
    map_clear_free(e, s + 0x6C, ::game::exe::fn::rawStringTree::eraseRange, out);
    {   // list +64h with payload
        const u32 h = e.r32(s + 0x64);
        u32 a = e.r32(h);
        e.w32(h, h);
        const u32 h2 = e.r32(s + 0x64);
        e.w32(h2 + 4, h2);
        const bool empty = a == e.r32(s + 0x64);
        e.w32(s + 0x68, 0);
        if (!empty) {
            do {
                const u32 nx = e.r32(a);
                call_v(e, ::game::exe::fn::weapons::BSP_VFSRequestPayload_DestroyStorage, a + 8, {});
                call_v(e, kFree, 0, {a});
                a = nx;
            } while (a != e.r32(s + 0x64));
        }
        call_v(e, kFree, 0, {e.r32(s + 0x64)});
        e.w32(s + 0x64, 0);
    }
    map_clear_free(e, s + 0x54, ::game::exe::fn::nativePhysicalIndex::eraseRange, out);
    call_v(e, ::game::exe::fn::stringArray::resize, s + 0x48, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 0x48)});
    map_clear_free(e, mt, ::game::exe::fn::vfsMountTree::eraseRange, out);
    list_clear_free(e, s + 0x34, s + 0x38);
    call_v(e, kFree, 0, {e.r32(s + 0x34)});
    e.w32(s + 0x34, 0);
    str_free(e, s + 0xC);
    call_v(e, ::game::exe::fn::files::BSP_VfsManagerBase_DestroyAndUnpublish, s, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BB5F40 / 00BB97B0 Append filtered names
// (filter, a1, a2, out vector) ret 10h. prefix = copy of *filter (+ "/" (CE7898) when non-empty and not ending in
// '/' - BB97B0 tests the last byte even when empty, like the exe); the prefix is built and freed but not used.
// For every entry (24h bytes): MatchesEnumerationFilter(ECX filter, EDX a1, {a2, entry}) -> AL ? out.Append(entry).
// BB5F40: std::vector at [this+20h, +24h) with checked index (signed /24h); BB97B0: array [this+28h], count [this+2Ch].
template <class E>
void filtered_prefix(E& e, u32 pre, u32 filter, bool test_empty) {
    e.w32(pre, 0);
    e.w32(pre + 4, 0);
    str_copy(e, pre, filter);
    const u32 len = e.r32(pre);
    if (test_empty && len == 0) return;
    if (e.r8(e.r32(pre + 4) + len - 1) == 0x2F) return;
    const u32 t = e.local(8);
    call_v(e, kStrAssign, t, {::game::exe::var::rdata::rdata_CE7898});
    const u32 tl = e.r32(t), tp = e.r32(t + 4);
    if (tl) {
        const u32 ol = e.r32(pre);
        call_v(e, kStrResize, pre, {tl + ol, 1});
        crt_memcpy(e, e.r32(pre + 4) + ol, tp, tl);
    }
    if (tp) {
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {tp, tl + 1, 1});
    }
}
template <class E>
inline void filtered_one(E& e, u32 item, u32 filter, u32 a1, u32 a2, u32 outv) {
    const u32 ok = e.call(::game::exe::fn::scene::ProviderName_MatchesEnumerationFilter, filter, std::initializer_list<u32>{a2, item}.begin(), 2, RET_EAX, a1).eax & 0xFF;
    if (ok) call_v(e, ::game::exe::fn::stringArray::append, outv, {item});
}
template <class E>
void mpak_append_filtered_bb5f40(E& e, u32 s, u32 filter, u32 a1, u32 a2, u32 outv) {
    const u32 m = e.local_mark();
    const u32 pre = e.local(8);
    filtered_prefix(e, pre, filter, true);
    auto count = [&]() { return (u32)((i32)(e.r32(s + 0x24) - e.r32(s + 0x20)) / 0x24); };
    for (u32 i = 0, off = 0;; ++i, off += 0x24) {
        if (e.r32(s + 0x20) == 0) break;
        if (i >= count()) break;
        if (e.r32(s + 0x20) == 0 || i >= count()) invalid_param(e);
        filtered_one(e, e.r32(s + 0x20) + off, filter, a1, a2, outv);
    }
    str_free(e, pre);
    e.local_release(m);
}
template <class E>
void mpkg_append_filtered_bb97b0(E& e, u32 s, u32 filter, u32 a1, u32 a2, u32 outv) {
    const u32 m = e.local_mark();
    const u32 pre = e.local(8);
    filtered_prefix(e, pre, filter, false);
    if ((i32)e.r32(s + 0x2C) > 0) {
        i32 i = 0;
        u32 off = 0;
        do {
            filtered_one(e, e.r32(s + 0x28) + off, filter, a1, a2, outv);
            ++i;
            off += 0x24;
        } while (i < (i32)e.r32(s + 0x2C));
    }
    str_free(e, pre);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BE7FA0 FileStore_Construct() ret 0 -> EAX this
// tmp = "" (CE3A0C); FileProviderBase_Construct(this, {&tmp}); free tmp (ptr cached before the call); vt = D689E8;
// resident map +14h (0BE55E0, nil +19h), pending map +20h (0BE5690).
template <class E>
u32 filestore_construct_be7fa0(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 t = e.local(8);
    e.w32(t, 0);
    e.w32(t + 4, 0);
    call_v(e, kStrResize, t, {0, 1});
    const u32 p = e.r32(t + 4);
    if (p) crt_memcpy(e, p, ::game::exe::var::strings::empty, e.r32(t) + 1);
    call_v(e, ::game::exe::fn::other::BSP_FileProviderBase_Construct, s, {t});
    if (p) {
        const u32 n = e.r32(t);
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {p, n + 1, 1});
    }
    e.w32(s, ::game::exe::var::rdata::rdata_D689E8);
    tree_init(e, s + 0x14, ::game::exe::fn::files::BSP_FileStore_AllocateResidentNode, 0x19);
    tree_init(e, s + 0x20, ::game::exe::fn::files::BSP_FileStore_AllocatePendingNode, 0x19);
    e.local_release(m);
    return s;
}

// ------------------------------------------------------------------ std::_Tree::_Insert (00BE6EE0) / erase(iterator)
// Same body as 00B7FF80 (round 2, capstone diff: only the 3 child addresses differ): node +0 left +4 parent +8
// right, color +18h (0 red), isnil +19h.
template <class E>
u32 pending_insert_be6ee0(E& e, u32 s, u32 out, u32 addleft, u32 where, u32 val) {
    if (e.r32(s + 8) >= 0x15555554u) {
        throw_logic(e, kTooLong[0], kTooLong[1], kTooLong[2], kTooLong[3]);
        return 0;
    }
    u32 head = e.r32(s + 4);
    const u32 nn = call_i(e, ::game::exe::fn::scene::AllocateNativeFileStorePendingNode, s, {head, where, head, val, 0});
    head = e.r32(s + 4);
    e.w32(s + 8, e.r32(s + 8) + 1);
    if (where == head) {
        e.w32(head + 4, nn);
        e.w32(e.r32(s + 4), nn);
        e.w32(e.r32(s + 4) + 8, nn);
    } else if ((u8)addleft) {
        e.w32(where, nn);
        const u32 h = e.r32(s + 4);
        if (where == e.r32(h)) e.w32(h, nn);
    } else {
        e.w32(where + 8, nn);
        const u32 h = e.r32(s + 4);
        if (where == e.r32(h + 8)) e.w32(h + 8, nn);
    }
    u32 x = nn;
    while (e.r8(e.r32(x + 4) + 0x18) == 0) {
        const u32 p = e.r32(x + 4);
        const u32 g = e.r32(p + 4);
        if (p == e.r32(g)) {
            const u32 y = e.r32(g + 8);
            if (e.r8(y + 0x18) == 0) {
                e.w8(p + 0x18, 1);
                e.w8(y + 0x18, 1);
                e.w8(e.r32(e.r32(x + 4) + 4) + 0x18, 0);
                x = e.r32(e.r32(x + 4) + 4);
            } else {
                if (x == e.r32(p + 8)) {
                    x = p;
                    call_v(e, ::game::exe::fn::files::BSP_FileStorePendingTree_RotateLeft, s, {x});
                }
                e.w8(e.r32(x + 4) + 0x18, 1);
                e.w8(e.r32(e.r32(x + 4) + 4) + 0x18, 0);
                call_v(e, ::game::exe::fn::files::BSP_FileStorePendingTree_RotateRight, s, {e.r32(e.r32(x + 4) + 4)});
            }
        } else {
            const u32 y = e.r32(g);
            if (e.r8(y + 0x18) == 0) {
                e.w8(p + 0x18, 1);
                e.w8(y + 0x18, 1);
                e.w8(e.r32(e.r32(x + 4) + 4) + 0x18, 0);
                x = e.r32(e.r32(x + 4) + 4);
            } else {
                if (x == e.r32(p)) {
                    x = p;
                    call_v(e, ::game::exe::fn::files::BSP_FileStorePendingTree_RotateRight, s, {x});
                }
                e.w8(e.r32(x + 4) + 0x18, 1);
                e.w8(e.r32(e.r32(x + 4) + 4) + 0x18, 0);
                const u32 a = e.r32(e.r32(x + 4) + 4);
                const u32 c = e.r32(a + 8);
                e.w32(a + 8, e.r32(c));
                const u32 d = e.r32(c);
                if (e.r8(d + 0x19) == 0) e.w32(d + 4, a);
                e.w32(c + 4, e.r32(a + 4));
                const u32 h = e.r32(s + 4);
                if (a == e.r32(h + 4)) {
                    e.w32(h + 4, c);
                } else {
                    const u32 pa = e.r32(a + 4);
                    if (a == e.r32(pa)) e.w32(pa, c);
                    else e.w32(pa + 8, c);
                }
                e.w32(c, a);
                e.w32(a + 4, c);
            }
        }
    }
    e.w8(e.r32(e.r32(s + 4) + 4) + 0x18, 1);
    e.w32(out + 4, nn);
    e.w32(out, s);
    return out;
}

// erase(out, where{cont, node}) ret 0Ch (00BE6760 FileStore resident map, 00BE0080 VFS mount map). Exe: isnil(node)
// -> out_of_range; ++where (Advance child on the by-value iterator); unlink + RB fixup (std::_Tree::erase, written in
// exe order); payload destroy; free(node); size > 0 -> --size; *out = where (advanced).
struct TreeOps {
    u32 color, nil, advance, minimum, maximum, rotl, rotr;
};
constexpr TreeOps kResidentOps{0x18, 0x19, ::game::exe::fn::files::BSP_FileStoreResidentIterator_Advance, ::game::exe::fn::files::BSP_FileStoreResidentTree_Minimum, ::game::exe::fn::files::BSP_FileStoreResidentTree_Maximum, ::game::exe::fn::files::BSP_FileStoreResidentTree_RotateLeft, ::game::exe::fn::files::BSP_FileStoreResidentTree_RotateRight};
constexpr TreeOps kMountOps{0x20, 0x21, ::game::exe::fn::files::BSP_VFS_AdvanceMountIterator, ::game::exe::fn::files::BSP_VfsMountTree_Minimum, ::game::exe::fn::files::BSP_VfsMountTree_Maximum, ::game::exe::fn::files::BSP_VfsMountTree_RotateLeft, ::game::exe::fn::files::BSP_VfsMountTree_RotateRight};

template <class E, class Pay>
u32 tree_erase(E& e, const TreeOps& t, u32 s, u32 out, u32 cont, u32 node, Pay pay) {
    if (e.r8(node + t.nil)) {
        throw_logic(e, kBadIter[0], kBadIter[1], kBadIter[2], kBadIter[3]);
        return 0;
    }
    const u32 m = e.local_mark();
    const u32 it = e.local(8);
    e.w32(it, cont);
    e.w32(it + 4, node);
    const u32 er = node;
    call_v(e, t.advance, it, {});
    auto nil = [&](u32 n) { return e.r8(n + t.nil) != 0; };
    auto col = [&](u32 n) { return e.r8(n + t.color); };
    const u32 left = e.r32(er);
    u32 fix, fixp;
    u32 pn = er;
    if (nil(left)) {
        fix = e.r32(er + 8);
    } else if (nil(e.r32(er + 8))) {
        fix = left;
    } else {
        pn = e.r32(it + 4);
        fix = e.r32(pn + 8);
    }
    if (pn == er) {
        fixp = e.r32(er + 4);
        if (!nil(fix)) e.w32(fix + 4, fixp);
        u32 h = e.r32(s + 4);
        if (e.r32(h + 4) == er) e.w32(h + 4, fix);
        else if (e.r32(fixp) == er) e.w32(fixp, fix);
        else e.w32(fixp + 8, fix);
        h = e.r32(s + 4);
        if (e.r32(h) == er) e.w32(h, nil(fix) ? fixp : call_i(e, t.minimum, fix, {}));
        h = e.r32(s + 4);
        if (e.r32(h + 8) == er) e.w32(h + 8, nil(fix) ? fixp : call_i(e, t.maximum, fix, {}));
    } else {
        e.w32(left + 4, pn);
        e.w32(pn, e.r32(er));
        if (pn == e.r32(er + 8)) {
            fixp = pn;
        } else {
            fixp = e.r32(pn + 4);
            if (!nil(fix)) e.w32(fix + 4, fixp);
            e.w32(fixp, fix);
            e.w32(pn + 8, e.r32(er + 8));
            e.w32(e.r32(er + 8) + 4, pn);
        }
        const u32 h = e.r32(s + 4);
        if (e.r32(h + 4) == er) {
            e.w32(h + 4, pn);
        } else {
            const u32 pa = e.r32(er + 4);
            if (e.r32(pa) == er) e.w32(pa, pn);
            else e.w32(pa + 8, pn);
        }
        e.w32(pn + 4, e.r32(er + 4));
        const u8 c1 = col(er), c2 = col(pn);
        e.w8(pn + t.color, c1);
        e.w8(er + t.color, c2);
    }
    if (col(er) == 1) {
        if (fix != e.r32(e.r32(s + 4) + 4)) {
            for (;;) {
                if (col(fix) != 1) break;
                u32 a = e.r32(fixp);
                if (fix == a) {
                    a = e.r32(fixp + 8);
                    if (col(a) == 0) {
                        e.w8(a + t.color, 1);
                        e.w8(fixp + t.color, 0);
                        call_v(e, t.rotl, s, {fixp});
                        a = e.r32(fixp + 8);
                    }
                    if (!nil(a)) {
                        if (col(e.r32(a)) == 1 && col(e.r32(a + 8)) == 1) {
                            e.w8(a + t.color, 0);
                        } else {
                            if (col(e.r32(a + 8)) == 1) {
                                e.w8(e.r32(a) + t.color, 1);
                                e.w8(a + t.color, 0);
                                call_v(e, t.rotr, s, {a});
                                a = e.r32(fixp + 8);
                            }
                            e.w8(a + t.color, col(fixp));
                            e.w8(fixp + t.color, 1);
                            e.w8(e.r32(a + 8) + t.color, 1);
                            call_v(e, t.rotl, s, {fixp});
                            break;
                        }
                    }
                } else {
                    if (col(a) == 0) {
                        e.w8(a + t.color, 1);
                        e.w8(fixp + t.color, 0);
                        call_v(e, t.rotr, s, {fixp});
                        a = e.r32(fixp);
                    }
                    if (!nil(a)) {
                        if (col(e.r32(a + 8)) == 1 && col(e.r32(a)) == 1) {
                            e.w8(a + t.color, 0);
                        } else {
                            if (col(e.r32(a)) == 1) {
                                e.w8(e.r32(a + 8) + t.color, 1);
                                e.w8(a + t.color, 0);
                                call_v(e, t.rotl, s, {a});
                                a = e.r32(fixp);
                            }
                            e.w8(a + t.color, col(fixp));
                            e.w8(fixp + t.color, 1);
                            e.w8(e.r32(a) + t.color, 1);
                            call_v(e, t.rotr, s, {fixp});
                            break;
                        }
                    }
                }
                fix = fixp;
                fixp = e.r32(fixp + 4);
                if (fix == e.r32(e.r32(s + 4) + 4)) break;
            }
        }
        e.w8(fix + t.color, 1);
    }
    pay(er);
    call_v(e, kFree, 0, {er});
    const u32 n = e.r32(s + 8);
    if (n > 0) e.w32(s + 8, n - 1);
    e.w32(out, e.r32(it));
    e.w32(out + 4, e.r32(it + 4));
    e.local_release(m);
    return out;
}
template <class E>
u32 resident_erase_be6760(E& e, u32 s, u32 out, u32 cont, u32 node) {
    return tree_erase(e, kResidentOps, s, out, cont, node, [&](u32 er) { call_v(e, ::game::exe::fn::weapons::BSP_FileStorePayload_Destroy, er + 0xC, {}); });
}
template <class E>
u32 mount_erase_be0080(E& e, u32 s, u32 out, u32 cont, u32 node) {
    return tree_erase(e, kMountOps, s, out, cont, node, [&](u32 er) { str_free(e, er + 0x10); });
}

// ------------------------------------------------------------------ 00BDE9C0 VFS_LogOpenedResource(name, a1, flag)
// ret 0Ch. pos = ReverseFindHeader(name, ".", 7FFFFFFFh) (temp string "." from CE3A70); pos > 0 -> p2 = Reverse
// FindHeader(name, CE7890, pos); "numbered" = p2 > 0 && pos - p2 == 8 && name[p2+1 .. pos) all digits. Log
// (StringBuilder: D684C4 + name + CFD358) when [109CEE8] && [this+79h] && (u8)flag && !numbered. The exe stores pos
// into the stack slot of `name` (dead after the second ReverseFind).
template <class E>
void vfs_log_opened_bde9c0(E& e, u32 s, u32 name, u32 a1, u32 flag) {
    (void)a1;
    const u32 m = e.local_mark();
    const u32 a = e.local(8), sb = e.local(0x20);
    e.w32(a, 0);
    e.w32(a + 4, 0);
    call_v(e, kStrResize, a, {1, 1});
    const u32 p0 = e.r32(a + 4);
    const u32 n0 = e.r32(a);
    if (p0) crt_memcpy(e, p0, ::game::exe::var::strings::dot, n0 + 1);
    const u32 pos = call_i(e, ::game::exe::fn::other::BSP_NativeString_ReverseFindHeader, name, {a, 0x7FFFFFFF});
    if (p0) {
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {p0, n0 + 1, 1});
    }
    bool num = false;
    if ((i32)pos > 0) {
        call_v(e, kStrAssign, a, {::game::exe::var::rdata::rdata_CE7890});
        i32 p2 = (i32)call_i(e, ::game::exe::fn::other::BSP_NativeString_ReverseFindHeader, name, {a, pos});
        str_free(e, a);
        if (p2 > 0 && (i32)pos - p2 == 8) {
            num = true;
            ++p2;
            while (p2 < (i32)pos) {
                const signed char ch = (signed char)e.r8(e.r32(name + 4) + (u32)p2);
                num = num && (ch >= 0x30 && ch <= 0x39);
                ++p2;
                if (!num) break;
            }
        }
    }
    if (e.r32(::game::exe::var::data::data_109CEE8) != 0 && e.r8(s + 0x79) != 0 && (u8)flag != 0 && !num) {
        const u32 b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_Construct, sb, {});
        const u32 b1 = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b, {::game::exe::var::text::FILE_D684C4});
        const u32 b2 = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendHeader, b1, {name});
        call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b2, {::game::exe::var::rdata::rdata_CFD358});
        call_v(e, ::game::exe::fn::other::BSP_StringBuilder_Destroy, sb, {});
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BB5910 PakRegistry_LeaveFileBlock(block) ret 4
// n = ConstructBlockPackageName(ECX &n, EDX block); VFS ResolveExistingName(&n); remove the first registry entry
// (array [this+10h], count [this+14h], entry string at +8) equal to n (len + _stricmp), shift the rest down, count--;
// e = ""; ok = UnmountNativeVfsName(&n, &e) (AL); free e; ok -> DecrementBlockCount, [this+0Ch]--;
// RecomputeBlockActiveByte; free n. (exe `push ebx` before the call is the saved EBX, callee ret 8.)
template <class E>
void pak_leave_block_bb5910(E& e, u32 s, u32 block) {
    const u32 m = e.local_mark();
    const u32 n = e.local(8), t = e.local(8);
    e.call(::game::exe::fn::files::BSP_PakRegistry_ConstructBlockPackageName, n, nullptr, 0, RET_VOID, block);
    call_i(e, ::game::exe::fn::effects::resolveName, e.r32(::game::exe::var::mission::fileSystem), {n});
    i32 i = 0;
    if ((i32)e.r32(s + 0x14) > 0) {
        do {
            const u32 ent = e.r32(e.r32(s + 0x10) + (u32)i * 4);
            const u32 el = e.r32(ent + 8);
            const u32 nl = e.r32(n);
            bool eq = false;
            if (el == nl) {
                u32 r;
                if (el == 0) r = nl ? 0xFFFFFFFFu : 0u;
                else if (nl == 0) r = 1;
                else r = call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(ent + 0xC), e.r32(n + 4)});
                eq = r == 0;
            }
            if (eq) {
                i32 k = i;
                if (k < (i32)e.r32(s + 0x14) - 1) {
                    do {
                        const u32 q = e.r32(s + 0x10) + (u32)k * 4;
                        e.w32(q, e.r32(q + 4));
                        ++k;
                    } while (k < (i32)e.r32(s + 0x14) - 1);
                }
                e.w32(s + 0x14, e.r32(s + 0x14) - 1);
            } else {
                ++i;
            }
        } while (i < (i32)e.r32(s + 0x14));
    }
    e.w32(t, 0);
    e.w32(t + 4, 0);
    str_lit(e, t, ::game::exe::var::strings::dot, 1);
    const u32 ok = call_i(e, ::game::exe::fn::files::BSP_UnmountNativeVfsName, e.r32(::game::exe::var::mission::fileSystem), {n, t}) & 0xFF;
    str_free(e, t);
    if (ok) {
        call_v(e, ::game::exe::fn::scene::VfsProviderManager_DecrementBlockCount, e.r32(::game::exe::var::mission::fileSystem), {});
        e.w32(s + 0xC, e.r32(s + 0xC) - 1);
    }
    call_v(e, ::game::exe::fn::files::BSP_VfsProviderManager_RecomputeBlockActiveByte, e.r32(::game::exe::var::mission::fileSystem), {});
    str_free(e, n);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BD4A70 SaveStorage_FinalizeCompressedArchive()
// ret 0. [this+520h] > 0 -> CompressPendingBlock; free([+50Ch]); blocks = vector<{ptr, len}> at +510h (+4 begin, +8
// end, checked index); buf = new(sum len + 4 * count); every block: u32 len, bytes, XOR first 6 bytes (c7 04 0f 48 fe
// 4c), free(ptr); [+520h] = size; clear vector (0BD3CA0 erase range, checked); [+524h] = 2.
template <class E>
void savestorage_finalize_bd4a70(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 out = e.local(8);
    if ((i32)e.r32(s + 0x520) > 0) call_v(e, ::game::exe::fn::other::BSP_SaveStorage_CompressPendingBlock, s, {});
    call_v(e, kFreeB, 0, {e.r32(s + 0x50C)});
    const u32 v = s + 0x510;
    auto count = [&](u32 b) { return (u32)((i32)(e.r32(v + 8) - b) >> 3); };
    u32 total = 0, i = 0, cnt;
    for (;;) {
        const u32 b = e.r32(v + 4);
        if (b == 0) {
            cnt = 0;
            break;
        }
        if (i >= count(b)) {
            cnt = count(b);
            break;
        }
        if (b == 0 || i >= count(b)) invalid_param(e);
        total += e.r32(e.r32(v + 4) + i * 8 + 4);
        ++i;
    }
    e.w32(s + 0x50C, call_i(e, kNewB, 0, {total + cnt * 4}));
    e.w32(s + 0x520, 0);
    u32 b;
    for (i = 0;; ++i) {
        b = e.r32(v + 4);
        if (b == 0 || i >= count(b)) break;
        if (i >= count(b)) invalid_param(e);
        const u32 blk = e.r32(v + 4) + i * 8;
        const u32 dst = e.r32(s + 0x520) + e.r32(s + 0x50C);
        e.w32(dst, e.r32(blk + 4));
        e.w32(s + 0x520, e.r32(s + 0x520) + 4);
        const u32 len = e.r32(blk + 4), off = e.r32(s + 0x520), src = e.r32(blk);
        crt_memcpy(e, e.r32(s + 0x50C) + off, src, len);
        e.w32(s + 0x520, e.r32(s + 0x520) + e.r32(blk + 4));
        static const u8 kx[6] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C};
        for (u32 k = 0; k < 6; ++k) e.w8(dst + k, e.r8(dst + k) ^ kx[k]);
        call_v(e, kFreeB, 0, {e.r32(blk)});
    }
    const u32 end = e.r32(v + 8);
    if (b > end) invalid_param(e);
    const u32 b2 = e.r32(v + 4);
    if (b2 > e.r32(v + 8)) invalid_param(e);
    call_v(e, ::game::exe::fn::network::function_BD3CA0, v, {out, v, b2, v, end});
    e.w32(s + 0x524, 2);
    e.local_release(m);
}

// ------------------------------------------------------------------ 0098E6D0 std::basic_streambuf::_Xsgetn_s
// (dst, dstsize, count) ret 0Ch -> copied. Loop while count > 0: avail = _Gnavail (098DF50, non-virtual); avail > 0
// -> n = min(avail, count) (signed), memcpy_s(dst, dstsize, *gptr, n) (0BF672C cdecl; dstsize is NOT decreased, like
// the exe), *gcount -= n, *gptr += n; else c = vt[14h]() (uflow), -1 -> stop, *dst++ = (u8)c.
template <class E>
u32 streambuf_xsgetn_98e6d0(E& e, u32 s, u32 dst, u32 dstsize, u32 count) {
    u32 total = 0;
    i32 left = (i32)count;
    while (left > 0) {
        const i32 av = (i32)call_i(e, ::game::exe::fn::scene::function_98DF50, s, {});
        if (av > 0) {
            const u32 n = (u32)(left < av ? left : av);
            call_v(e, ::game::exe::fn::other::fn_BF672C, 0, {dst, dstsize, e.r32(e.r32(s + 0x20)), n});
            const u32 gc = e.r32(s + 0x30);
            e.w32(gc, e.r32(gc) - n);
            total += n;
            dst += n;
            left -= (i32)n;
            const u32 gp = e.r32(s + 0x20);
            e.w32(gp, e.r32(gp) + n);
        } else {
            const u32 c = call_i(e, vfn(e, s, 0x14), s, {});
            if (c == 0xFFFFFFFFu) break;
            ++total;
            e.w8(dst, (u8)c);
            ++dst;
            --left;
        }
    }
    return total;
}


// ------------------------------------------------------------------ 00BD7F50 ArchiveTextWriter_EmitValue(type, value)
// ret 8, ECX unused. Builds the text of one value into O (exe [esp+10h]) with the NativeString children (Assign
// 41E870 = construct from C string, Concat 4261A0 / ConcatFloat 6AF2B0 / ConcatInt 4263B0 (this, &out, rhs) -> &out,
// Append 425E10, AppendInt 4CACA0, AppendFloat 781740, AssignHeader 425F40, DestroyStorage 41DD20, Replace 4CAD40),
// then emits it: [109CEE4] -> EmitCompactEncoded(copy of O by value) (0BD6100, stdcall 8, ECX unused);
// else [109CEE0] -> fwrite(O.ptr | 109CEE5, O.len, 1, file); else SaveStorage_AppendArchiveBytes([109CECC], &O).
// Every exe stack string keeps its exe frame offset inside one Env local F (F + x == exe [esp + x] at depth 0), so
// the child arguments are the same slots as in the exe. Floats go through fld/fstp dword: x87copy (sNaN quiet).
// type 0 = quoted string (two ReplaceSubstrings passes), 1 int, 2 float, 3 bool, 4 hashed ([109CEDC] fastcall),
// 5 vec3, 6 vec2, 7 4x4 matrix, 8 vec4 (copied to F+88h first), 10 raw dword (movss copy), others: empty.
template <class E>
void archive_emit_value_bd7f50(E& e, u32 type, u32 val) {
    const u32 m = e.local_mark();
    const u32 F = e.local(0xA0);
    auto L = [&](u32 x) { return F + x; };
    const u32 O = L(0x10);
    e.w32(O, 0);
    e.w32(O + 4, 0);
    auto assign = [&](u32 x, u32 lit) { call_v(e, kStrAssign, L(x), {lit}); };
    auto destroy = [&](std::initializer_list<u32> xs) { for (u32 x : xs) call_v(e, kStrDestroy, L(x), {}); };
    auto freei = [&](std::initializer_list<u32> xs) { for (u32 x : xs) str_free(e, L(x)); };
    auto concat = [&](u32 self, u32 out, u32 rhs) { return call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, self, {L(out), L(rhs)}); };
    auto concatf = [&](u32 self, u32 out, u32 fb) { return call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatFloat, self, {L(out), x87copy(fb)}); };
    auto append = [&](u32 x) { call_v(e, ::game::exe::fn::other::BSP_NativeString_Append, O, {L(x)}); };
    auto header = [&](u32 r) { call_v(e, ::game::exe::fn::other::BSP_NativeString_AssignHeader, O, {r}); };
    switch (type) {
    case 0: {
        assign(0x38, val);
        assign(0x18, ::game::exe::var::rdata::rdata_D6837C);
        assign(0x28, ::game::exe::var::rdata::rdata_CE7894);
        call_v(e, ::game::exe::fn::other::BSP_String_ReplaceSubstrings, L(0x38), {L(0x28), L(0x18), 0x7FFFFFFF});
        freei({0x28, 0x18});
        assign(0x28, ::game::exe::var::rdata::rdata_D68378);
        assign(0x18, ::game::exe::var::rdata::rdata_CE436C);
        call_v(e, ::game::exe::fn::other::BSP_String_ReplaceSubstrings, L(0x38), {L(0x18), L(0x28), 0x7FFFFFFF});
        freei({0x18, 0x28});
        assign(0x28, ::game::exe::var::rdata::rdata_CE436C);
        assign(0x18, ::game::exe::var::rdata::rdata_CE436C);
        u32 r = concat(O, 0x20, 0x18);
        r = concat(r, 0x30, 0x38);
        r = concat(r, 0x40, 0x28);
        str_copy(e, O, r);
        freei({0x40, 0x30, 0x20, 0x18, 0x28, 0x38});
        break;
    }
    case 1: call_v(e, ::game::exe::fn::other::BSP_NativeString_AppendInt, O, {val}); break;
    case 2: call_v(e, ::game::exe::fn::other::BSP_NativeString_AppendFloat, O, {x87copy(val)}); break;
    case 3:
        assign(0x18, (val & 0xFF) ? ::game::exe::var::text::true_ : ::game::exe::var::text::false_);
        append(0x18);
        freei({0x18});
        break;
    case 4: {
        const u32 h = call_i(e, e.r32(::game::exe::var::mission::numberOfReference), val, {});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_AppendInt, O, {h});
        break;
    }
    case 5: {
        assign(0x18, ::game::exe::var::rdata::rdata_D68374);
        assign(0x40, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x30, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x20, ::game::exe::var::rdata::rdata_D68370);
        u32 r = concat(O, 0x50, 0x20);
        r = concatf(r, 0x58, e.r32(val));
        r = concat(r, 0x60, 0x30);
        r = concatf(r, 0x68, e.r32(val + 4));
        r = concat(r, 0x48, 0x40);
        r = concatf(r, 0x38, e.r32(val + 8));
        r = concat(r, 0x28, 0x18);
        header(r);
        destroy({0x28, 0x38, 0x48, 0x68, 0x60, 0x58, 0x50, 0x20, 0x30, 0x40, 0x18});
        break;
    }
    case 6: {
        assign(0x40, ::game::exe::var::rdata::rdata_D68374);
        assign(0x30, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x20, ::game::exe::var::rdata::rdata_D68370);
        u32 r = concat(O, 0x48, 0x20);
        r = concatf(r, 0x68, e.r32(val));
        r = concat(r, 0x60, 0x30);
        r = concatf(r, 0x58, e.r32(val + 4));
        r = concat(r, 0x50, 0x40);
        header(r);
        destroy({0x50, 0x58, 0x60, 0x68, 0x48, 0x20, 0x30, 0x40});
        break;
    }
    case 7: {
        assign(0x20, ::game::exe::var::rdata::rdata_D68370);
        append(0x20);
        destroy({0x20});
        u32 p = val;
        for (int row = 0; row < 4; ++row) {
            assign(0x20, ::game::exe::var::rdata::rdata_D68370);
            append(0x20);
            destroy({0x20});
            for (int c = 0; c < 4; ++c) {
                assign(0x18, ::game::exe::var::rdata::rdata_CE42FC);
                u32 r = concatf(O, 0x40, e.r32(p));
                r = concat(r, 0x30, 0x18);
                header(r);
                freei({0x30, 0x40, 0x18});
                p += 4;
            }
            assign(0x28, ::game::exe::var::rdata::rdata_D6836C);
            append(0x28);
            freei({0x28});
        }
        assign(0x20, ::game::exe::var::rdata::rdata_CE4CD4);
        append(0x20);
        destroy({0x20});
        break;
    }
    case 8: {
        e.w32(L(0x88), e.r32(val));
        e.w32(L(0x8C), e.r32(val + 4));
        e.w32(L(0x90), e.r32(val + 8));
        e.w32(L(0x94), e.r32(val + 12));
        assign(0x28, ::game::exe::var::rdata::rdata_D68374);
        assign(0x18, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x40, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x30, ::game::exe::var::rdata::rdata_CE42FC);
        assign(0x20, ::game::exe::var::rdata::rdata_D68370);
        u32 r = concat(O, 0x78, 0x20);
        r = concatf(r, 0x80, e.r32(L(0x88)));
        r = concat(r, 0x70, 0x30);
        r = concatf(r, 0x38, e.r32(L(0x8C)));
        r = concat(r, 0x48, 0x40);
        r = concatf(r, 0x68, e.r32(L(0x90)));
        r = concat(r, 0x60, 0x18);
        r = concatf(r, 0x58, e.r32(L(0x94)));
        r = concat(r, 0x50, 0x28);
        header(r);
        destroy({0x50, 0x58, 0x60, 0x68, 0x48, 0x38, 0x70, 0x80, 0x78, 0x20, 0x30, 0x40, 0x18, 0x28});
        break;
    }
    case 10: {
        e.w32(L(0x38), val);
        assign(0x30, ::game::exe::var::rdata::rdata_CE436C);
        assign(0x20, ::game::exe::var::rdata::rdata_CE436C);
        u32 r = concat(O, 0x70, 0x20);
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatInt, r, {L(0x80), e.r32(L(0x38))});
        r = concat(r, 0x78, 0x30);
        header(r);
        destroy({0x78, 0x80, 0x70, 0x20, 0x30});
        break;
    }
    default: break;
    }
    if (e.r8(::game::exe::var::mission::scrambled)) {
        const u32 t = e.local(8);
        e.w32(t, 0);
        e.w32(t + 4, 0);
        str_copy(e, t, O);
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, 0, {e.r32(t), e.r32(t + 4)});
    } else if (const u32 f = e.r32(::game::exe::var::data::data_109CEE0)) {
        u32 p = e.r32(O + 4);
        if (!p) p = ::game::exe::var::data::data_109CEE5;
        call_v(e, ::game::exe::fn::mission::writeToFile, 0, {p, e.r32(O), 1, f});
    } else {
        call_v(e, ::game::exe::fn::mission::appendText, e.r32(::game::exe::var::mission::storage), {O});
    }
    str_free(e, O);
    e.local_release(m);
}

}  // namespace w8
}  // namespace vfsa
