// vfsa_r2.h - vfs/asset port, round 2 (port_vfs_asset_1211 luot 2, claude3, 11/12/2026). CHUA THU trong game.
// Read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here, tools/sites.py).
// Same rules as round 1: every exe child stays in the exe (Env::call), same order and arguments; locals of the exe
// frame that are handed to children are Env locals (the harness maps exe stack and C++ locals to "LOC").
#pragma once
#include "vfsa_common.h"

namespace vfsa {

constexpr u32 kStrCtor = ::game::exe::fn::other::BSP_NativeString_Assign;        // BSP_NativeString_Assign = construct from C string (zeroes first) ret 4
constexpr u32 kStrConcat = ::game::exe::fn::other::BSP_NativeString_Concat;      // BSP_NativeString_Concat thiscall(this, out, rhs) ret 8 -> out = this+rhs
constexpr u32 kStrDestroy = ::game::exe::fn::other::BSP_NativeString_DestroyStorage;     // BSP_NativeString_DestroyStorage thiscall(s) ret
constexpr u32 kIatCreateFileA = ::game::exe::var::imports::createFile, kIatGetLastError = ::game::exe::var::import::kernel32_GetLastError, kIatCreateDirectoryA = ::game::exe::var::imports::createDirectory,
              kIatGetFileSizeEx = ::game::exe::var::imports::fileSize;
constexpr u32 kEmptyStr = ::game::exe::var::data::data_109DC40;      // "" used when NativeString ptr == 0 (PhysicalStream)
constexpr u32 kEmptyStr2 = ::game::exe::var::data::data_109DB6C;     // "" (FileStore)

// inline string literal construct (exe: Resize(s, n, 1); if (ptr) memcpy(ptr, lit, len + 1)); caller zeroed s.
template <class E>
inline void str_lit(E& e, u32 s, u32 lit, u32 n) {
    call_v(e, kStrResize, s, {n, 1});
    const u32 p = e.r32(s + 4);
    if (p) crt_memcpy(e, p, lit, e.r32(s) + 1);
}
// dst = src (inline copy pattern used after Concat: if (dst != src) { Resize(dst, src.len, 1); if (src.len)
// memcpy(dst.ptr, src.ptr, dst.len) }) == str_copy of round 1.

// ------------------------------------------------------------------ 006C0020 archive_write_object(a0, a1, a2) ret 0Ch
// this->vt[0Ch](a0, a1, {4, a2}) (8-byte struct by value; callee pops 10h). EAX of the callee passes through.
template <class E>
u32 archive_write_object_6c0020(E& e, u32 s, u32 a0, u32 a1, u32 a2) {
    return call_i(e, vfn(e, s, 0xC), s, {a0, a1, 4, a2});
}

// ------------------------------------------------------------------ 0084FCE0 Stationary_LoadExplosionResource() ret 0
// once ([this+1Ch]): res = LoadWithGameFactory(NativeString([this+14h] or F87548)) -> [this+18h];
// std::string "explosion" -> LookupNamedPointGroup(res, &s, 0) -> group; pos = group ? 484270(group, &tmp, 0) : F87574;
// [this+2Ch..34h] = pos (fld/fstp: sNaN quieted), [this+1Ch] = 1.
template <class E>
void explosion_load_84fce0(E& e, u32 s) {
    if (e.r8(s + 0x1C)) return;
    const u32 m = e.local_mark();
    u32 name = e.r32(s + 0x14);
    if (!name) name = ::game::exe::var::data::data_F87548;
    const u32 str = e.local(8);
    call_v(e, kStrCtor, str, {name});
    const u32 res = call_i(e, ::game::exe::fn::effect::load, str, {});
    e.w32(s + 0x18, res);
    str_free(e, str);
    // MSVC std::string (0x1C): +4 buf[16] / ptr, +14h size, +18h capacity
    const u32 ss = e.local(0x1C);
    e.w32(ss + 0x18, 0xF);
    e.w32(ss + 0x14, 0);
    e.w8(ss + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_CharacterString_AssignCounted, ss, {::game::exe::var::text::explosion, 9});
    const u32 grp = call_i(e, ::game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, e.r32(s + 0x18), {ss, 0});
    if (e.r32(ss + 0x18) >= 0x10) call_v(e, kFree, 0, {e.r32(ss + 4)});
    e.w32(ss + 0x18, 0xF);
    e.w32(ss + 0x14, 0);
    e.w8(ss + 4, 0);
    u32 v = ::game::exe::var::nowhere;
    if (grp) {
        const u32 tmp = e.local(0xC);
        v = call_i(e, ::game::exe::fn::other::STL_inst_00484270, grp, {tmp, 0});
    }
    e.w32(s + 0x2C, x87copy(e.r32(v)));
    e.w32(s + 0x30, x87copy(e.r32(v + 4)));
    e.w32(s + 0x34, x87copy(e.r32(v + 8)));
    e.w8(s + 0x1C, 1);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BF52A0 PhysicalStream_Open(path, flags) ret 8
// access = flags&1 ? GENERIC_WRITE : GENERIC_READ (exe: sbb/and/add wraps 0xC0000000+0x80000000); share = ~flags&1;
// disposition by flags&0Eh (jump table 0BF54F0): 0->4 2->3 4->2 6->1 8->5, 0Ah/0Ch/0Eh -> flags itself (arg slot kept).
// CreateFileA fails with error 3 (path not found) for a write -> create every directory prefix (strstr "\\" from
// offset 3 = the error code left in ESI by the exe), then CreateFileA again. Handle -> [this+8]; size -> [this+18h]
// (GetFileSizeEx) when the handle is valid; [this+10h] = [this+14h] = 0.
template <class E>
void physstream_open_bf52a0(E& e, u32 s, u32 path, u32 flags) {
    const u32 m = e.local_mark();
    const u32 access = (flags & 1) ? 0x40000000u : 0x80000000u;
    u32 disp;
    switch (flags & 0xE) {
    case 0: disp = 4; break;
    case 2: disp = 3; break;
    case 4: disp = 2; break;
    case 6: disp = 1; break;
    case 8: disp = 5; break;
    default: disp = flags; break;
    }
    const u32 share = (~flags) & 1;
    auto cpath = [&]() { const u32 p = e.r32(path + 4); return p ? p : kEmptyStr; };
    u32 h = iat_call(e, kIatCreateFileA, {cpath(), access, share, 0, disp, 0, 0});
    e.w32(s + 8, h);
    if (h == 0xFFFFFFFFu) {
        const u32 err = iat_call(e, kIatGetLastError, {});
        call_v(e, kLogPrintf, 0, {::game::exe::var::text::Error_code_d_s, err, cpath()});
        if (err == 3 && access == 0x40000000u) {
            u32 pos = err;
            const u32 sub = e.local(8);
            for (;;) {
                const u32 p = e.r32(path + 4);
                if (!p) break;
                u32 off;
                if ((i32)pos < 0) off = 0;
                else if (pos > e.r32(path)) break;
                else off = pos;
                const u32 f = call_i(e, ::game::exe::fn::other::strstr, 0, {p + off, ::game::exe::var::rdata::rdata_CE7894});
                if (!f) break;
                const u32 idx = f - e.r32(path + 4);
                if (idx == 0xFFFFFFFFu) break;
                call_i(e, kStrSubstring, path, {sub, 0, idx});
                pos = idx + 1;
                u32 sp = e.r32(sub + 4);
                if (!sp) sp = kEmptyStr;
                u32 ok = iat_call(e, kIatCreateDirectoryA, {sp, 0});
                u32 err2 = 0;
                if (!ok) err2 = iat_call(e, kIatGetLastError, {});
                if (ok || err2 == 0xB7) {
                    const u32 q = e.r32(sub + 4);
                    if (q) {
                        const u32 n = e.r32(sub);
                        const u32 pool = call_i(e, kPoolGet, 0, {});
                        call_v(e, kPoolReturn, pool, {q, n + 1, 1});
                    }
                    continue;
                }
                u32 q = e.r32(sub + 4);
                if (!q) q = kEmptyStr;
                call_v(e, kLogPrintf, 0, {::game::exe::var::text::Error_code_d_s, err2, q});
                call_v(e, kStrDestroy, sub, {});
                break;
            }
            h = iat_call(e, kIatCreateFileA, {cpath(), 0x40000000u, share, 0, disp, 0, 0});
            e.w32(s + 8, h);
            if (h == 0xFFFFFFFFu) {
                const u32 err3 = iat_call(e, kIatGetLastError, {});
                call_v(e, kLogPrintf, 0, {::game::exe::var::text::Error_code_d_s, err3, cpath()});
            }
        }
    }
    h = e.r32(s + 8);
    if (h != 0xFFFFFFFFu) iat_call(e, kIatGetFileSizeEx, {h, s + 0x18});
    e.w32(s + 0x14, 0);
    e.w32(s + 0x10, 0);
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BDBC70 VFS_ResolveMountCallback(mount, name) ret 8
// mount = {NativeString prefix; +8 provider}. prefix empty: [this+4] = provider->vt24(name, this+8). Else
// t = {}; [this+4] = provider->vt24(name, &t); this+8 = prefix + "/" + t (2 Concat + inline copy), temporaries freed
// (C2, C1, "/", t). Then [this+4] != 0 -> [this+10h] = provider[+10h].
template <class E>
void vfs_resolve_cb_bdbc70(E& e, u32 s, u32 mount, u32 name) {
    const u32 m = e.local_mark();
    if (e.r32(mount) == 0) {
        const u32 pv = e.r32(mount + 8);
        e.w8(s + 4, (u8)call_i(e, vfn(e, pv, 0x24), pv, {name, s + 8}));
    } else {
        const u32 t = e.local(8), sep = e.local(8), c1 = e.local(8), c2 = e.local(8);
        e.w32(t, 0);
        e.w32(t + 4, 0);
        const u32 pv = e.r32(mount + 8);
        e.w8(s + 4, (u8)call_i(e, vfn(e, pv, 0x24), pv, {name, t}));
        call_v(e, kStrCtor, sep, {::game::exe::var::rdata::rdata_CE7898});
        const u32 r1 = call_i(e, kStrConcat, mount, {c1, sep});
        const u32 r2 = call_i(e, kStrConcat, r1, {c2, t});
        str_copy(e, s + 8, r2);
        str_free(e, c2);
        str_free(e, c1);
        str_free(e, sep);
        str_free(e, t);
    }
    if (e.r8(s + 4)) e.w32(s + 0x10, e.r32(e.r32(mount + 8) + 0x10));
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BDC680 VFS_TryConstructedCandidate(name, a, b) ret 0Ch
// cand = *name; cand += a + "." + b (Concat x2, inline append); this->vt[8](&cand) true -> *name = cand. AL = result.
template <class E>
u32 vfs_try_candidate_bdc680(E& e, u32 s, u32 name, u32 a, u32 b) {
    const u32 m = e.local_mark();
    const u32 cand = e.local(8), dot = e.local(8), d = e.local(8), c = e.local(8);
    e.w32(cand, 0);
    e.w32(cand + 4, 0);
    str_copy(e, cand, name);
    e.w32(dot, 0);
    e.w32(dot + 4, 0);
    str_lit(e, dot, ::game::exe::var::strings::dot, 1);
    const u32 r1 = call_i(e, kStrConcat, a, {c, dot});
    const u32 r2 = call_i(e, kStrConcat, r1, {d, b});
    const u32 n = e.r32(r2);
    if (n) {
        const u32 old = e.r32(cand);
        call_v(e, kStrResize, cand, {old + n, 1});
        crt_memcpy(e, e.r32(cand + 4) + old, e.r32(r2 + 4), n);
    }
    str_free(e, d);
    str_free(e, c);
    str_free(e, dot);
    const u32 ok = call_i(e, vfn(e, s, 8), s, {cand}) & 0xFF;
    if (ok) str_copy(e, name, cand);
    str_free(e, cand);
    e.local_release(m);
    return ok ? 1u : 0u;
}

// ------------------------------------------------------------------ 00BE7CD0 FileStore_RequestFile(name, cookie) ret 8
// n = normalized copy of *name (BEE780, ECX = out, EDX = src); not resolvable (VFS 109CEEC) -> 0. Already open
// (this+14h map) or pending (this+20h map) -> 1. Else insert pending pair {n, cookie}; VFS OpenFileOverlapped(&n,
// name, 0BE7B20, 2) ok -> 1, else erase pending, NotifyFailure(-1) -> 0. Debug printfs kept (exe 4254B0, empty).
template <class E>
u32 filestore_request_be7cd0(E& e, u32 s, u32 name, u32 cookie_slot) {
    const u32 m = e.local_mark();
    call_v(e, kLogPrintf, 0, {::game::exe::var::text::cFileStore_RequestFile_entry});
    const u32 n = e.local(8);
    e.call(::game::exe::fn::files::BSP_NativeResourcePath_CopyConstructNormalized, n, nullptr, 0, RET_VOID, name);
    const u32 vfs = e.r32(::game::exe::var::mission::fileSystem);
    const u32 ok = call_i(e, ::game::exe::fn::effects::resolveName, vfs, {n}) & 0xFF;
    call_v(e, kLogPrintf, 0, {::game::exe::var::text::cFileStore_RequestFile_after_getfileloca});
    auto cname = [&]() { const u32 p = e.r32(name + 4); return p ? p : kEmptyStr2; };
    u32 ret = 0;
    if (!ok) {
        call_v(e, kLogPrintf, 0, {::game::exe::var::text::ERROR_cFileStore_RequestFile_file_s_not, cname()});
        str_free(e, n);
        e.local_release(m);
        return 0;
    }
    const u32 it = e.local(8);
    const u32 open = s + 0x14;
    const u32 r = call_i(e, ::game::exe::fn::files::BSP_FileStore_FindNativeOpenName, open, {it, n});
    {
        const u32 c = e.r32(r), node = e.r32(r + 4), head = e.r32(open + 4);
        if (c == 0 || c != open) invalid_param(e);
        if (node != head) {
            u32 p = e.r32(n + 4);
            if (!p) p = kEmptyStr2;
            call_v(e, kLogPrintf, 0, {::game::exe::var::text::WARNING_cFileStore_RequestFile_File_s_al, p});
            str_free(e, n);
            e.local_release(m);
            return 1;
        }
    }
    const u32 pend = s + 0x20;
    call_i(e, ::game::exe::fn::files::BSP_FindNativeFileStorePendingName, pend, {it, n});
    {
        const u32 c = e.r32(it), head = e.r32(pend + 4);
        if (c == 0 || c != pend) invalid_param(e);
        if (e.r32(it + 4) != head) {
            u32 p = e.r32(n + 4);
            if (!p) p = kEmptyStr2;
            call_v(e, kLogPrintf, 0, {::game::exe::var::text::WARNING_cFileStore_RequestFile_File_s_al_D68A54, p});
            str_free(e, n);
            e.local_release(m);
            return 1;
        }
    }
    const u32 cp = e.local(0xC), tmp = e.local(0xC), ins = e.local(8);
    const u32 pr = call_i(e, ::game::exe::fn::scene::ConstructNativeFileStorePendingPair, tmp, {n, cookie_slot});
    call_i(e, ::game::exe::fn::ships::CopyNativeFileStorePendingPair, cp, {pr});
    call_i(e, ::game::exe::fn::files::BSP_InsertNativeFileStorePendingPair, pend, {ins, cp});
    str_free(e, cp);
    str_free(e, tmp);
    const u32 vfs2 = e.r32(::game::exe::var::mission::fileSystem);
    if (call_i(e, ::game::exe::fn::scene::VFS_OpenFileOverlapped, vfs2, {n, name, ::game::exe::fn::scene::FileStore_CompletePendingRequestAdapter, 2}) & 0xFF) {
        str_free(e, n);
        ret = 1;
    } else {
        call_v(e, kLogPrintf, 0, {::game::exe::var::text::ERROR_cFileStore_RequestFile_Overlapped, cname()});
        call_i(e, ::game::exe::fn::scene::EraseNativeFileStorePendingName, pend, {n});
        call_v(e, ::game::exe::fn::scene::NotifyNativeVfsRequestFailure, e.r32(::game::exe::var::mission::fileSystem), {0xFFFFFFFFu});
        str_free(e, n);
        ret = 0;
    }
    e.local_release(m);
    return ret;
}

// ------------------------------------------------------------------ 00469BF0 SceneFile_ReadHeaderBlock(tok, rec, flag, bag0)
// ret 10h, ECX unused. "{" ... "}" block: NextUID (ReadInt into the tok ARG SLOT, ";"), properties (new 114h bag,
// Parse, MergeFrom(SceneRootProps of 0E18678, 1); rec -> AssignExistingFrom(bag0), ApplyHeaderProperties(ECX bag,
// EDX rec, flag); (u8)flag -> ApplyTerrainTextureHeader(rec)), precache (rec -> [rec+905h] = 1; new bag, Parse),
// uniqueID ([rec+1098h] = ReadInt, NO null check on rec like the exe). Bags deleted through vt[0](1).
// argslot: address of the exe's tok argument slot (ReadInt writes its int there); harness/game pass a local.
template <class E>
void scene_read_header_469bf0(E& e, u32 tok, u32 rec, u32 flag, u32 bag0, u32 argslot) {
    auto cmpi = [&](u32 a, u32 b) { return e.call(::game::exe::fn::cString::compareInsensitive, a, nullptr, 0, RET_EAX, b).eax; };
    call_v(e, ::game::exe::fn::text::expectWord, tok, {::game::exe::var::rdata::rdata_CE4D38});
    for (;;) {
        call_i(e, ::game::exe::fn::text::peekWord, tok, {});
        if (e.r8(tok + 0x80A)) break;
        if (e.r8(tok + 5) == 0 && e.r8(tok + 4) == 0) break;
        if (cmpi(call_i(e, ::game::exe::fn::text::peekWord, tok, {}), ::game::exe::var::rdata::rdata_CE4CD4) == 0) break;
        const u32 t = call_i(e, ::game::exe::fn::text::readWord, tok, {});
        if (cmpi(t, ::game::exe::var::text::NextUID) == 0) {
            call_i(e, ::game::exe::fn::text::readInteger, tok, {argslot});
            call_v(e, ::game::exe::fn::text::expectWord, tok, {::game::exe::var::rdata::rdata_CE5698});
            continue;
        }
        u32 bag = 0;
        if (cmpi(t, ::game::exe::var::text::properties) == 0) {
            cmpi(call_i(e, ::game::exe::fn::text::peekWord, tok, {}), ::game::exe::var::rdata::rdata_CE4D38);
            const u32 p = call_i(e, kNew, 0, {0x114});
            if (p) bag = call_i(e, ::game::exe::fn::bag::make, p, {0});
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Parse, bag, {tok, 1, 0});
            const u32 v = call_i(e, ::game::exe::fn::other::BSP_SceneDatabase_LookupNameTableValue, e.r32(::game::exe::var::data::data_E18678), {::game::exe::var::text::SceneRootProps});
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_MergeFrom, bag, {v, 1});
            if (rec) {
                call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AssignExistingFrom, bag, {bag0});
                const u32 fa[1] = {flag};
                e.call(::game::exe::fn::scene::SceneRecord_ApplyHeaderProperties, bag, fa, 1, RET_VOID, rec);
                if ((u8)flag) call_v(e, ::game::exe::fn::render::SceneFile_ApplyTerrainTextureHeader, rec, {});
            }
        } else if (cmpi(t, ::game::exe::var::text::precache) == 0) {
            cmpi(call_i(e, ::game::exe::fn::text::peekWord, tok, {}), ::game::exe::var::rdata::rdata_CE4D38);
            if (rec) e.w8(rec + 0x905, 1);
            const u32 p = call_i(e, kNew, 0, {0x114});
            if (p) bag = call_i(e, ::game::exe::fn::bag::make, p, {0});
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Parse, bag, {tok, 1, 0});
        } else {
            if (cmpi(t, ::game::exe::var::text::uniqueID) == 0) {
                const u32 v = call_i(e, ::game::exe::fn::text::readInteger, tok, {argslot});
                e.w32(rec + 0x1098, v);
                call_v(e, ::game::exe::fn::text::expectWord, tok, {::game::exe::var::rdata::rdata_CE5698});
            }
            continue;
        }
        if (bag) call_v(e, vfn(e, bag, 0), bag, {1});
    }
    call_v(e, ::game::exe::fn::text::expectWord, tok, {::game::exe::var::rdata::rdata_CE4CD4});
}

// ================================================================== round 2, small functions
// 00BD9FA0 VfsProviderManager_IncrementBlockCount() ret: [this+1Ch] += 1, [this+20h] = 1, EAX = 1.
template <class E>
u32 vfs_inc_block_bd9fa0(E& e, u32 s) {
    e.w32(s + 0x1C, e.r32(s + 0x1C) + 1);
    e.w8(s + 0x20, 1);
    return 1;
}
// 00BD4FE0 ArchiveReaderRef_Open(out, a1, a2) ret 0Ch: ArchiveReaderRef_Construct(ECX out, this, a1, a2); EAX = out.
template <class E>
u32 archive_ref_open_bd4fe0(E& e, u32 s, u32 out, u32 a1, u32 a2) {
    call_v(e, ::game::exe::fn::files::BSP_ArchiveReaderRef_Construct, out, {s, a1, a2});
    return out;
}
// 00B89FE0 Resource_CreateInstance / 0071AED0 GameResource_CreateInstanceOwner() ret: p = new(size);
// p ? ctor(ECX p, this) (EAX of the ctor) : 0.
template <class E>
u32 new_construct(E& e, u32 s, u32 size, u32 ctor) {
    const u32 p = call_i(e, kNew, 0, {size});
    if (!p) return 0;
    return call_i(e, ctor, p, {s});
}
// 00A77FF0 SoundStream_CopyName(out) ret 4: *out = {}; out != this+24h -> copy; EAX = out.
template <class E>
u32 sound_copy_name_a77ff0(E& e, u32 s, u32 out) {
    e.w32(out, 0);
    e.w32(out + 4, 0);
    str_copy(e, out, s + 0x24);
    return out;
}
// 00BF5030 PhysicalStream_Read(buf, n, got) ret 0Ch: ReadFile([this+8], buf, n, &k, 0); fails -> VFS
// NotifyFailure([vfs+18h]); 64-bit [this+10h] += k; got -> *got = k; EAX = k. (VFSHOOK replaces the vtable SLOT
// +24h that points here; this body hook only runs when something still calls 0BF5030 directly / VFSHOOK is off.)
template <class E>
u32 physstream_read_bf5030(E& e, u32 s, u32 buf, u32 n, u32 got) {
    const u32 m = e.local_mark();
    const u32 k = e.local(4);
    e.w32(k, 0);
    if (iat_call(e, ::game::exe::var::imports::readFile, {e.r32(s + 8), buf, n, k, 0}) == 0) {
        const u32 vfs = e.r32(::game::exe::var::mission::fileSystem);
        call_v(e, ::game::exe::fn::scene::NotifyNativeVfsRequestFailure, vfs, {e.r32(vfs + 0x18)});
    }
    const u32 kv = e.r32(k);
    const u32 lo = e.r32(s + 0x10);
    e.w32(s + 0x10, lo + kv);
    e.w32(s + 0x14, e.r32(s + 0x14) + (lo + kv < lo ? 1u : 0u));
    if (got) e.w32(got, kv);
    e.local_release(m);
    return kv;
}
// 00BF5090 PhysicalStream_DeletingDestructor(flags) ret 4: vt = D691B0; CloseHandle([this+8]); [this+8] = -1;
// vt = D5C104; RefCounted_DestroyBase; flags&1 -> free(this). EAX = this. (VFSHOOK hooks the vtable slot +04h.)
template <class E>
u32 physstream_delete_bf5090(E& e, u32 s, u32 flags) {
    const u32 h = e.r32(s + 8);
    e.w32(s, ::game::exe::var::rdata::rdata_D691B0);
    iat_call(e, ::game::exe::var::imports::closeHandle, {h});
    e.w32(s + 8, 0xFFFFFFFFu);
    e.w32(s, ::game::exe::vtable::CountedObject);
    call_v(e, ::game::exe::fn::counted::end, s, {});
    if (flags & 1) call_v(e, kFree, 0, {s});
    return s;
}
// 00B7E000 STL_ResourceParserMap_AllocateSentinel() ret: p = new(1Ch); [p] = [p+4] = [p+8] = 0 (each guarded by
// "address != 0" like the exe: p == 0 still writes [4], [8], [18h], [19h] = null page writes, as the exe); EAX = p.
template <class E>
u32 parser_map_sentinel_b7e000(E& e) {
    const u32 p = call_i(e, kNew, 0, {0x1C});
    if (p) e.w32(p, 0);
    if (p + 4) e.w32(p + 4, 0);
    if (p + 8) e.w32(p + 8, 0);
    e.w8(p + 0x18, 1);
    e.w8(p + 0x19, 0);
    return p;
}
// 00717E00 ResourceItemZoneDesc_Destruct(): std::string at +18h (cap +30h >= 10h -> free [+1Ch]; reset), then tail
// jmp ResourceItem_DestroyReferenceBase(ECX this); EAX = its EAX.
template <class E>
u32 zonedesc_destruct_717e00(E& e, u32 s) {
    if (e.r32(s + 0x30) >= 0x10) call_v(e, kFree, 0, {e.r32(s + 0x1C)});
    e.w32(s + 0x30, 0xF);
    e.w32(s + 0x2C, 0);
    e.w8(s + 0x1C, 0);
    return call_i(e, ::game::exe::fn::physics::endResource, s, {});
}
// 00BB6E60 STL_MpakFileVector_Destroy(): begin -> MpakFileRange_Destroy(ECX begin, EDX end, this, this) (exe pushes
// the saved-ECX slot = this), free(begin); begin = end = cap = 0.
template <class E>
void mpak_vec_destroy_bb6e60(E& e, u32 s) {
    const u32 b = e.r32(s + 4);
    if (b) {
        const u32 a[2] = {s, s};
        e.call(::game::exe::fn::files::STL_MpakFileRange_Destroy_00bb6220, b, a, 2, RET_VOID, e.r32(s + 8));
        call_v(e, kFree, 0, {e.r32(s + 4)});
    }
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
}
// 00977000 HitWarning_LoadArchive(ar) ret 4: EntityWarning_LoadArchive(this, ar); ar->vt[10h]({0, D1AFD4},
// {3, this+84h}) (two 8-byte structs by value, callee pops 10h); EAX passes through.
template <class E>
u32 hitwarning_load_977000(E& e, u32 s, u32 ar) {
    call_v(e, ::game::exe::fn::files::BSP_EntityWarning_LoadArchive, s, {ar});
    return call_i(e, vfn(e, ar, 0x10), ar, {0, ::game::exe::var::text::areaexclusion, 3, s + 0x84});
}
// 00BE1D80 VfsSearchGroupList_PushFront(v) ret 4: head = [this+4]; first = [head];
// n = BuyNode(this, first, [first+4], v); BDED80(this, 1); [first+4] = n; [[n+4]] = n; EAX = [n+4].
template <class E>
u32 search_list_push_front_be1d80(E& e, u32 s, u32 v) {
    const u32 first = e.r32(e.r32(s + 4));
    const u32 n = call_i(e, ::game::exe::fn::files::BSP_VfsSearchGroupList_BuyNode, s, {first, e.r32(first + 4), v});
    call_v(e, ::game::exe::fn::other::fn_BDED80, s, {1});
    e.w32(first + 4, n);
    const u32 pv = e.r32(n + 4);
    e.w32(pv, n);
    return pv;
}
// 00B86780 ResourceNodeFactory_CreateGroup(a) ret 4 (ECX unused): p = GroupPool_AllocateStaticRawSlot(ECX 188h);
// p ? Group_Construct(ECX p, a) : 0.
template <class E>
u32 create_group_b86780(E& e, u32 a) {
    const u32 p = call_i(e, ::game::exe::fn::other::BSP_GroupPool_AllocateStaticRawSlot, 0x188, {});
    if (!p) return 0;
    return call_i(e, ::game::exe::fn::other::BSP_Group_Construct, p, {a});
}
// 0071ABB0 ResourceItemAux_Construct() ret: base ctor, vt CFD8FC, 2 empty std::string (+8, +28h), +24h = -1,
// +48h..+50h = 0; EAX = this.
template <class E>
u32 item_aux_construct_71abb0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::physics::startResource, s, {});
    e.w32(s, ::game::exe::var::rdata::rdata_CFD8FC);
    e.w32(s + 0x20, 0xF);
    e.w32(s + 0x1C, 0);
    e.w8(s + 0xC, 0);
    e.w32(s + 0x24, 0xFFFFFFFFu);
    e.w32(s + 0x40, 0xF);
    e.w32(s + 0x3C, 0);
    e.w8(s + 0x2C, 0);
    e.w32(s + 0x48, 0);
    e.w32(s + 0x4C, 0);
    e.w32(s + 0x50, 0);
    return s;
}

// ------------------------------------------------------------------ 00B7FF80 ResourceNameTree_InsertAt(out, addleft, where, val)
// ret 10h. std::map _Insert: node +0 left +4 parent +8 right, +18h color (0 red 1 black), +19h isnil.
// size >= 15555554h -> std::length_error thrown through the exe (AssignCounted / 411700 / _CxxThrowException); kept
// as exe calls (never reached: needs 357M entries). Rebalance written step by step in exe order; rotations
// 0B7D5F0 (left) / 0B7CBD0 (right) stay in the exe except the inline left rotation of the right-hand branch.
template <class E>
u32 nametree_insert_b7ff80(E& e, u32 s, u32 out, u32 addleft, u32 where, u32 val) {
    if (e.r32(s + 8) >= 0x15555554u) {
        const u32 m = e.local_mark();
        const u32 str = e.local(0x1C), ex = e.local(0x24);
        e.w32(str + 0x18, 0xF);
        e.w32(str + 0x14, 0);
        e.w8(str + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_CharacterString_AssignCounted, str, {::game::exe::var::text::map_set_T_too_long, 0x13});
        call_v(e, ::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, ex, {str});
        e.w32(ex, ::game::exe::var::rdata::rdata_D69260);
        call_v(e, ::game::exe::fn::other::fn_BF6885, 0, {ex, ::game::exe::var::rdata::rdata_D83F98});   // _CxxThrowException: does not return in the game
        e.local_release(m);
        return 0;
    }
    u32 head = e.r32(s + 4);
    const u32 nn = call_i(e, ::game::exe::fn::scene::ResourceNameTree_AllocateNode, s, {head, where, head, val, 0});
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
                    call_v(e, ::game::exe::fn::files::BSP_RotateNativeResourceCacheLeft, s, {x});
                }
                e.w8(e.r32(x + 4) + 0x18, 1);
                e.w8(e.r32(e.r32(x + 4) + 4) + 0x18, 0);
                call_v(e, ::game::exe::fn::files::BSP_RotateNativeResourceCacheRight, s, {e.r32(e.r32(x + 4) + 4)});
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
                    call_v(e, ::game::exe::fn::files::BSP_RotateNativeResourceCacheRight, s, {x});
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

// ------------------------------------------------------------------ 00A86150 SoundStream_UpdateLevels(dt) ret 4 (x87)
// gain = [F8BBD8]+50h ? 0 : st([+6Ch] * [+4Ch]). Three level arrays float[64] A1 (exe esp+120h), A2 (+220h),
// A3 (+320h), zeroed. Per row r (12 bytes, [this+48h] x [this+4Ch]) with speaker entry t (14h bytes from
// [[this+3Ch]+8]+8: +0 count, +4 index, +8 type): AdvanceRow(r, dt) (exe child, dt through fld/fstp), then
//   type 1: v = r.v*[+0Ch]*[+14h]*[res+14h]*gain -> A3[i] A1[i] A2[i]
//   type 2: A1[i] = 0, A2[i+1] = 0, v -> A1[i+1] A2[i] A3[i+1] A3[i]
//   else  : k = 0..count-1: v_k = r.v*[+0Ch]*[+14h]*[res+14h]*gain -> A1[i+k] A2[i+k] A3[i+k]
// then if [this+20h] == 2 && channel [this+44h]: mode = [F8BBD8]->vt8(); FMOD Channel::setSpeakerLevels (0C2DECC,
// stdcall) with n = [res+18h]: mode 1 -> (0, A3); 2 -> (0, A2), (1, A1); 4 -> (2, A3); else Z = float[64] zero
// (32 movss + memset 80h) -> (2..5, Z, 6), then (0, A2), (1, A1).
// !! NO BOUND CHECK in the exe: index + count > 64 (type 2: index > 62) writes past A1 into A2/A3 and past A3 into
// the saved registers / return address (stack, not heap). Port: arrays live in one Env local (A1|A2|A3 + 100h slack),
// in-buffer overlaps behave like the exe; a write past the slack is dropped (the exe would smash its frame).
// vfsa_diag = 1: one line per entry with index + count > 64 (reason level_index_overflow). Data source: speaker
// layout tables of the sound resource.
template <class R, class E>
void sound_update_levels_a86150(E& e, u32 s, u32 dt) {
    const u32 m = e.local_mark();
    const u32 A = e.local(0x400);        // A1 = A, A2 = A + 100h, A3 = A + 200h, slack A + 300h .. A + 400h
    const u32 Z = e.local(0x100);
    u32 sys = e.r32(::game::exe::var::mission::sounds);
    const float gain = e.r8(sys + 0x50) ? 0.0f : st<R>(x87_mul((R)fbits(x87copy(e.r32(sys + 0x6C))), (R)fbits(x87copy(e.r32(sys + 0x4C)))));
    for (u32 i = 0; i < 0x300; i += 4) e.w32(A + i, 0);   // order of the 3 rep stosd: A2, A1, A3 (no overlap)
    auto put = [&](u32 arr, u32 idx, u32 bits) {
        const u32 off = arr * 0x100 + idx * 4;           // u32 wrap like the exe address arithmetic
        if (off < 0x400) e.w32(A + off, bits);
    };
    u32 row = e.r32(s + 0x48);
    const u32 end = row + e.r32(s + 0x4C) * 12;
    if (row != end) {
        u32 t = e.r32(e.r32(s + 0x3C) + 8) + 8;
        const u32 dtb = x87copy(dt);
        do {
            call_i(e, ::game::exe::fn::files::BSP_SoundStream_AdvanceRow, row, {dtb});
            const u32 type = e.r32(t + 8);
            const u32 idx = e.r32(t + 4);
            const i32 cnt = (i32)e.r32(t);
            if (vfsa_diag) {
                const u32 need = type == 1 ? 1u : type == 2 ? 2u : (cnt > 0 ? (u32)cnt : 0u);
                if (need && (idx > 64 || need > 64 - idx)) diag_log(e, ::game::exe::fn::files::BSP_SoundStream_UpdateLevels, t, idx, need, 0, 4);
            }
            if (type == 1 || type == 2) {
                const u32 res = e.r32(s + 0x3C);
                R x = x87_mul((R)fbits(x87copy(e.r32(row + 4))), (R)fbits(x87copy(e.r32(s + 0xC))));   // each op rounds to R
                x = x87_mul(x, (R)fbits(x87copy(e.r32(s + 0x14))));
                x = x87_mul(x, (R)fbits(x87copy(e.r32(res + 0x14))));
                x = x87_mul(x, (R)gain);
                const float v = st<R>(x);
                const u32 vb = bitsf(v);
                if (type == 1) {
                    put(2, idx, vb);
                    put(0, idx, vb);
                    put(1, idx, vb);
                } else {
                    put(0, idx, 0);
                    put(1, idx + 1, 0);
                    put(0, idx + 1, vb);
                    put(1, idx, vb);
                    put(2, idx + 1, vb);
                    put(2, idx, vb);
                }
            } else if (cnt > 0) {
                const float a = fbits(x87copy(e.r32(s + 0xC)));
                const float b = fbits(x87copy(e.r32(s + 0x14)));
                const u32 res = e.r32(s + 0x3C);
                for (i32 k = 0; k < cnt; ++k) {
                    R x = x87_mul((R)fbits(x87copy(e.r32(row + 4))), (R)a);
                    x = x87_mul(x, (R)b);
                    x = x87_mul(x, (R)fbits(x87copy(e.r32(res + 0x14))));
                    x = x87_mul(x, (R)gain);
                    const float v = st<R>(x);
                    const u32 vb = bitsf(v);
                    put(0, idx + k, vb);
                    put(1, idx + k, vb);
                    put(2, idx + k, vb);
                    if ((u32)k * 4 > 0x400) break;              // beyond the slack: the exe has crashed by now
                }
            }
            row += 12;
            t += 0x14;
        } while (row != end);
        sys = e.r32(::game::exe::var::mission::sounds);
    }
    if (e.r32(s + 0x20) != 2 || e.r32(s + 0x44) == 0) { e.local_release(m); return; }
    const u32 mode = call_i(e, vfn(e, sys, 8), sys, {});
    auto lv = [&](u32 spk, u32 buf, u32 n) { call_i(e, 0xC2DECC, 0, {e.r32(s + 0x44), spk, buf, n}); };
    auto n18 = [&]() { return e.r32(e.r32(s + 0x3C) + 0x18); };
    if (mode == 1) {
        lv(0, A + 0x200, n18());
    } else if (mode == 4) {
        lv(2, A + 0x200, n18());
    } else {
        if (mode != 2) {
            for (u32 i = 0; i < 0x80; i += 4) e.w32(Z + i, 0);
            crt_memset(e, Z + 0x80, 0, 0x80);
            lv(2, Z, 6);
            lv(3, Z, 6);
            lv(4, Z, 6);
            lv(5, Z, 6);
        }
        lv(0, A + 0x100, n18());
        lv(1, A, n18());
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00A789C0 StreamedDialogManager_Update(dt) ret 4 (x87)
// StepTowards(this+220h, [+224h], st([+228h]*dt)); 2 dialogs (this+8, +0Ch): LogicalDialog_Update(d, dt, [+220h]).
// [+215h] -> done. Per dialog d (not [d+50h]): stream [d+4]: [d+4Eh] && state [s+20h] not 0/3 -> RequestFade;
// state 3 -> callback [this+230h](ECX = CopyName(s)) when set, release s (InterlockedDecrement [s+4], 0 -> vt0()),
// [d+4] = 0; candidate = last d with ![d+4Eh] && ([d+4] || [d+4Ch]) (kept in the exe's dt ARG SLOT, index in a local).
// No candidate: current [[this+4]] state 0/3 -> release + slot = 0; else log + RequestStop. Candidate: ![c+4Ch] and
// ([c+4] == 0 or == current) -> done; current -> log + RequestFade, still playing -> done; log, LogicalDialog_Start(c),
// slot = [c+4] (+1 ref, old -1 ref). Debug printf 4254B0 kept (2 or 3 args).
template <class R, class E>
void dialog_update_a789c0(E& e, u32 s, u32 dt) {
    const u32 m = e.local_mark();
    const u32 name = e.local(8);
    const u32 dtq = x87copy(dt);
    const float v = st<R>(x87_mul((R)fbits(x87copy(e.r32(s + 0x228))), (R)fbits(x87copy(dt))));
    call_v(e, ::game::exe::fn::math::stepTowards, s + 0x220, {x87copy(e.r32(s + 0x224)), bitsf(v)});
    for (u32 i = 0; i < 2; ++i) call_v(e, ::game::exe::fn::other::BSP_LogicalDialog_Update, e.r32(s + 8 + 4 * i), {dtq, x87copy(e.r32(s + 0x220))});
    if (e.r8(s + 0x215)) { e.local_release(m); return; }
    const u32 slot = e.r32(s + 4);
    u32 cidx = 0, cand = 0;
    auto release = [&](u32 obj) {
        if (iat_call(e, kIatInterlockedDec, {obj + 4}) == 0) call_v(e, e.r32(e.r32(obj)), obj, {});
    };
    auto log_name = [&](u32 fmt) {
        const u32 r = call_i(e, ::game::exe::fn::files::BSP_SoundStream_CopyName, e.r32(slot), {name});
        u32 p = e.r32(r + 4);
        if (!p) p = ::game::exe::var::data::data_F8BBD0;
        call_v(e, kLogPrintf, 0, {fmt, p});
        str_free(e, name);
    };
    for (u32 i = 0; i < 2; ++i) {
        const u32 dp = s + 8 + 4 * i;
        u32 d = e.r32(dp);
        if (e.r32(d + 0x50) != 0) continue;
        u32 st_ = e.r32(d + 4);
        if (st_) {
            if (e.r8(d + 0x4E)) {
                const u32 a = e.r32(st_ + 0x20);
                if (a != 0 && a != 3) call_v(e, ::game::exe::fn::files::BSP_SoundStream_RequestFade, st_, {});
            }
            if (e.r32(e.r32(e.r32(dp) + 4) + 0x20) == 3) {
                const u32 cb = e.r32(s + 0x230);
                if (cb) {
                    const u32 r = call_i(e, ::game::exe::fn::files::BSP_SoundStream_CopyName, e.r32(e.r32(dp) + 4), {name});
                    call_v(e, cb, r, {});
                    str_free(e, name);
                }
                const u32 d2 = e.r32(dp);
                const u32 o = e.r32(d2 + 4);
                if (o) {
                    release(o);
                    e.w32(d2 + 4, 0);
                }
            }
        }
        d = e.r32(dp);
        if (e.r8(d + 0x4E) == 0 && (e.r32(d + 4) != 0 || e.r8(d + 0x4C) != 0)) {
            cand = d;
            cidx = i;
        }
    }
    if (!cand) {
        const u32 cur = e.r32(slot);
        if (cur) {
            const u32 a = e.r32(cur + 0x20);
            if (a == 0 || a == 3) {
                release(cur);
                e.w32(slot, 0);
            } else {
                log_name(::game::exe::var::text::Stopping_phys_ch_without_logical_ch_s);
                call_v(e, ::game::exe::fn::files::BSP_SoundStream_RequestStop, e.r32(slot), {});
            }
        }
        e.local_release(m);
        return;
    }
    if (e.r8(cand + 0x4C) == 0) {
        const u32 ns = e.r32(cand + 4);
        if (ns == 0 || ns == e.r32(slot)) { e.local_release(m); return; }
    }
    if (e.r32(slot)) {
        log_name(::game::exe::var::text::Fade_out_current_physical_ch_s);
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_RequestFade, e.r32(slot), {});
        const u32 cur = e.r32(slot);
        if (cur) {
            const u32 a = e.r32(cur + 0x20);
            if (a != 0 && a != 3) { e.local_release(m); return; }
        }
    }
    call_v(e, kLogPrintf, 0, {::game::exe::var::text::Copying_logical_ch_d_to_physical_ch_d, cidx, 0});
    call_v(e, ::game::exe::fn::sound::LogicalDialog_Start, cand, {});
    const u32 old = e.r32(slot);
    const u32 ns = e.r32(cand + 4);
    if (old != ns) {
        e.w32(slot, ns);
        if (ns) iat_call(e, kIatInterlockedInc, {ns + 4});
        if (old) release(old);
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00BB7C50 MpakProvider_LoadDirectory() ret 0
// Reads the 16-byte header through stream [this+14h] vt24 (H: 4 magic, u32 a, u32 b, u16 nfiles, u16 ndirs),
// buf = new(a + b + 4) (0BF55BE), reads a + b + 4 bytes. Magic compares of the exe have no effect (result unused): not
// ported (reads only). Files (cursor buf + 4): per file skip 2, u32 off, u32 size, u8 flag, string (MpakCursor
// ReadString 0BB5630, length byte + C string), FileRecord_Construct(name, size, off, flag) -> push_back [this+1Ch]
// (0BB7A20), u16 n + n x u32 v -> last record's int vector push_back(v + a + 10h) (inline fast path / 0A40D60 Insert,
// checked iterators -> 0BF6713). Dirs (cursor + 4): record {"" , empty vector} -> push_back [this+2Ch] (0BB7BA0),
// name = ReadString, u16 n + n strings appended (4CDC20). free(buf).
// No bound check on any count / length against the buffer size (OUT-OF-BOUNDS READS on a bad .mpak, no writes: every
// write goes through vector push_back / NativeString Resize). Kept identical.
// memreview: do all records of the table (files, 4 bytes, folders) lie inside it? The same steps as the reader below, nothing is made
constexpr u32 kMpakTableMost = 0x4000000;                                    // 64 MB: more than any table of names
template <class E>
bool mpak_table_fits(E& e, u32 p, u32 end, u32 nfiles, u32 ndirs) {
    auto take = [&](unsigned long long n) { if (n > end - p) return false; p += (u32)n; return true; };
    auto count = [&](u32& n) { if (end - p < 2) return false; n = (u32)e.r8(p) | ((u32)e.r8(p + 1) << 8); p += 2; return true; };
    auto name = [&] {                                                        // length, letters, 0
        if (p >= end) return false;
        const u32 letters = e.r8(p);
        return end - p >= letters + 2 && e.r8(p + 1 + letters) == 0 && take(letters + 2);
    };
    u32 n = 0;
    for (u32 f = 0; f < nfiles; ++f)
        if (!take(2 + 9) || !name() || !count(n) || !take(4ull * n)) return false;
    if (!take(4)) return false;
    for (u32 d = 0; d < ndirs; ++d) {
        if (!name() || !count(n)) return false;
        while (n-- != 0) if (!name()) return false;
    }
    return true;
}
template <class E>
void mpak_load_directory_bb7c50(E& e, u32 s) {
    const u32 m = e.local_mark();
    const u32 H = e.local(0x10), cur = e.local(4), name = e.local(8), rec = e.local(0x24), val = e.local(4),
              itout = e.local(8), s0 = e.local(8), nm2 = e.local(8);
    auto le32 = [&](u32 a) { return (u32)e.r8(a) | ((u32)e.r8(a + 1) << 8) | ((u32)e.r8(a + 2) << 16) | ((u32)e.r8(a + 3) << 24); };
    auto le16 = [&](u32 a) { return (u32)e.r8(a) | ((u32)e.r8(a + 1) << 8); };
    u32 st = e.r32(s + 0x14);
    call_i(e, vfn(e, st, 0x24), st, {H, 0x10, 0});
    const u32 a = le32(H + 4);
    const u32 size = a + le32(H + 8);
    u32 nfiles = le16(H + 0xC);
    u32 ndirs = le16(H + 0xE);
    // memreview: a cut or damaged archive: the exe took lengths and counts as they stand and read on behind the table
    if (const unsigned long long whole = (unsigned long long)a + le32(H + 8); whole > kMpakTableMost) {
        x32::glog("mpak: an archive has a table of %llu bytes, it is damaged and stays empty", whole);
        e.local_release(m);
        return;
    }
    const u32 buf = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {size + 4});
    for (u32 i = 0; i < size + 4; ++i) e.w8(buf + i, 0);              // a file that ends early leaves the rest as it is
    st = e.r32(s + 0x14);
    call_i(e, vfn(e, st, 0x24), st, {buf, size + 4, 0});
    if (!mpak_table_fits(e, buf + 4, buf + 4 + size, nfiles, ndirs)) {
        x32::glog("mpak: the table of an archive ends before its %u files and %u folders, it is damaged and stays empty", nfiles, ndirs);
        nfiles = ndirs = 0;
    }
    u32 p = buf + 4;
    const u32 files = s + 0x1C;
    for (u32 f = 0; f < nfiles; ++f) {
        p += 2;
        const u32 off = le32(p);
        const u32 sz = le32(p + 4);
        const u32 flag = e.r8(p + 8) != 0 ? 1u : 0u;
        p += 9;
        e.w32(cur, p);
        call_i(e, ::game::exe::fn::files::BSP_MpakCursor_ReadString, cur, {name});
        call_i(e, ::game::exe::fn::scene::MpakFileRecord_Construct, rec, {name, sz, off, flag});
        call_v(e, ::game::exe::fn::files::STL_MpakFileVector_PushBack_00bb7a20, files, {rec});
        const u32 vb = e.r32(rec + 0x18);
        if (vb) call_v(e, kFree, 0, {vb});
        e.w32(rec + 0x18, 0);
        e.w32(rec + 0x1C, 0);
        e.w32(rec + 0x20, 0);
        str_free(e, rec);
        p = e.r32(cur);
        const u32 n2 = le16(p);
        p += 2;
        for (u32 k = 0; k < n2; ++k) {
            u32 end = e.r32(files + 8);
            const u32 v = le32(p) + size + 0x10;
            p += 4;
            if (e.r32(files + 4) > end) invalid_param(e);
            {
                const u32 last = end - 0x24;
                if (last > e.r32(files + 8) || last < e.r32(files + 4)) invalid_param(e);
            }
            u32 r = end - 0x24;
            if (r >= e.r32(files + 8)) invalid_param(e);
            const u32 b = e.r32(r + 0x18);
            const u32 vec = r + 0x14;
            e.w32(val, v);
            const u32 n = b ? (u32)((i32)(e.r32(vec + 8) - b) >> 2) : 0u;
            if (b && n < (u32)((i32)(e.r32(vec + 0xC) - b) >> 2)) {
                const u32 q = e.r32(vec + 8);
                e.w32(q, v);
                e.w32(vec + 8, q + 4);
            } else {
                const u32 q = e.r32(vec + 8);
                if (b > q) invalid_param(e);
                call_i(e, ::game::exe::fn::other::BSP_StlVectorInt_Insert, vec, {itout, vec, q, val});
            }
        }
        str_free(e, name);
    }
    p += 4;                       // dirs magic (compare has no effect)
    e.w32(cur, p);
    const u32 dirs = s + 0x2C;
    for (u32 d = 0; d < ndirs; ++d) {
        e.w32(s0, 0);
        e.w32(s0 + 4, 0);
        str_lit(e, s0, ::game::exe::var::strings::empty, 0);
        const u32 s0p = e.r32(s0 + 4), s0n = e.r32(s0);
        e.w32(rec, 0);
        e.w32(rec + 4, 0);
        call_v(e, kStrResize, rec, {s0n, 1});
        if (s0n) crt_memcpy(e, e.r32(rec + 4), s0p, e.r32(rec));
        e.w32(rec + 8, 0);
        e.w32(rec + 0xC, 0);
        e.w32(rec + 0x10, 0);
        call_v(e, ::game::exe::fn::files::STL_MpakDirectoryVector_PushBack_00bb7ba0, dirs, {rec});
        call_v(e, ::game::exe::fn::stringArray::resize, rec + 8, {0});
        call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(rec + 8)});
        str_free(e, rec);
        if (s0p) {
            const u32 pool = call_i(e, kPoolGet, 0, {});
            call_v(e, kPoolReturn, pool, {s0p, s0n + 1, 1});
        }
        const u32 end = e.r32(dirs + 8);
        if (e.r32(dirs + 4) > end) invalid_param(e);
        {
            const u32 last = end - 0x14;
            if (last > e.r32(dirs + 8) || last < e.r32(dirs + 4)) invalid_param(e);
        }
        const u32 r = end - 0x14;
        if (r >= e.r32(dirs + 8)) invalid_param(e);
        const u32 got = call_i(e, ::game::exe::fn::files::BSP_MpakCursor_ReadString, cur, {name});
        str_copy(e, r, got);
        str_free(e, name);
        p = e.r32(cur);
        const u32 n3 = le16(p);
        p += 2;
        e.w32(cur, p);
        for (u32 k = 0; k < n3; ++k) {
            const u32 g = call_i(e, ::game::exe::fn::files::BSP_MpakCursor_ReadString, cur, {nm2});
            call_v(e, ::game::exe::fn::stringArray::append, r + 8, {g});
            str_free(e, nm2);
        }
    }
    call_v(e, kFree, 0, {buf});
    e.local_release(m);
}

}  // namespace vfsa
