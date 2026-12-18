// vfsa_vfs.h - VFS mount tree / name resolution / open port (port_vfs_asset_1211, 11/12/2026). CHUA THU game.
// VfsManager: +18 last mount index (-1), +24/+28/+2C open counters, +3C/+40 mount tree (std::map: head node at [+40],
// node: +0 left +4 parent +8 right +10 mount record {prefix NativeString, +8 provider*}, +21 is-nil byte).
#pragma once
#include "vfsa_common.h"

namespace vfsa {

constexpr u32 kAdvanceMountIt = ::game::exe::fn::files::BSP_VFS_AdvanceMountIterator, kNormalize = ::game::exe::fn::effects::normalizePath, kVisitMounts = ::game::exe::fn::files::BSP_VFS_VisitMatchingMounts;

// 00BD97E0 BSP_VFS_AdvanceMountIterator (map iterator ++). it = {container*, node*}. plain ret.
template <class E>
void mount_iter_advance_bd97e0(E& e, u32 it) {
    if (e.r32(it) == 0) invalid_param(e);
    u32 n = e.r32(it + 4);
    if (e.r8(n + 0x21)) { invalid_param(e); return; }   // exe: tail jmp to _invalid_parameter_noinfo
    u32 c = e.r32(n + 8);
    if (e.r8(c + 0x21) == 0) {
        u32 l = e.r32(c);
        while (e.r8(l + 0x21) == 0) { c = l; l = e.r32(c); }
        e.w32(it + 4, c);
        return;
    }
    u32 p = e.r32(n + 4);
    while (e.r8(p + 0x21) == 0 && e.r32(it + 4) == e.r32(p + 8)) {
        e.w32(it + 4, p);
        p = e.r32(p + 4);
    }
    e.w32(it + 4, p);
}
// 00BDA130 BSP_VfsMountTree_IteratorPreIncrement: ++it; return it.
template <class E>
u32 mount_iter_preinc_bda130(E& e, u32 it) {
    call_v(e, kAdvanceMountIt, it, {});
    return it;
}
// 00BD9530 BSP_VfsMountTree_RotateRight(node) ret 4 -> EAX = old left child. this = tree {?, head*}.
template <class E>
u32 mount_tree_rotate_right_bd9530(E& e, u32 t, u32 x) {
    const u32 y = e.r32(x);
    e.w32(x, e.r32(y + 8));
    const u32 yr = e.r32(y + 8);
    if (e.r8(yr + 0x21) == 0) e.w32(yr + 4, x);
    e.w32(y + 4, e.r32(x + 4));
    const u32 head = e.r32(t + 4);
    if (x == e.r32(head + 4)) {
        e.w32(head + 4, y);
    } else {
        const u32 p = e.r32(x + 4);
        if (x == e.r32(p + 8)) e.w32(p + 8, y);
        else e.w32(p, y);
    }
    e.w32(y + 8, x);
    e.w32(x + 4, y);
    return y;
}
// 00BDB0B0 BSP_VFS_TickProviders: for each mount, provider ([node+18h]) vt+28h(). plain ret.
template <class E>
void vfs_tick_providers_bdb0b0(E& e, u32 s) {
    const u32 cont = s + 0x3C;
    const u32 it = e.local(8);
    e.w32(it, cont);
    e.w32(it + 4, e.r32(e.r32(s + 0x40)));
    for (;;) {
        const u32 ic = e.r32(it), node = e.r32(it + 4);
        const u32 end = e.r32(cont + 4);
        if (ic == 0 || ic != cont) invalid_param(e);
        if (node == end) break;
        if (ic == 0) invalid_param(e);
        if (node == e.r32(ic + 4)) invalid_param(e);
        const u32 prov = e.r32(node + 0x18);
        call_v(e, vfn(e, prov, 0x28), prov, {});
        mount_iter_advance_bd97e0(e, it);
    }
}
// 00BD90D0 BSP_VFS_ExistsMountCallback(mount, name) ret 8 -> EAX; [this+4] = AL. provider vt+10h(name).
template <class E>
u32 vfs_exists_cb_bd90d0(E& e, u32 s, u32 mount, u32 name) {
    const u32 prov = e.r32(mount + 8);
    const u32 r = call_i(e, vfn(e, prov, 0x10), prov, {name});
    e.w8(s + 4, (u8)r);
    return r;
}
// 00BDA690 BSP_VFS_OpenMountCallback(mount, name) ret 8 -> EAX. Debug print when [[109CEEC]+20h] && mount+0Ch && !(mode&1);
// [this+4] = provider vt+8(name, mode [this+8]); if found [this+0Ch] = [mount+0Ch] (AL takes that byte).
template <class E>
u32 vfs_open_cb_bda690(E& e, u32 s, u32 mount, u32 name) {
    const u32 g = e.r32(::game::exe::var::mission::fileSystem);
    if (e.r8(g + 0x20) && e.r8(mount + 0xC) && !(e.r8(s + 8) & 1)) {
        u32 p = e.r32(name + 4);
        if (!p) p = ::game::exe::var::data::data_109CEF0;
        call_v(e, kLogPrintf, s, {::game::exe::var::text::ERROR_Missing_file_from_pak_files_s, p});
    }
    const u32 prov = e.r32(mount + 8);
    u32 r = call_i(e, vfn(e, prov, 8), prov, {name, e.r32(s + 8)});
    e.w32(s + 4, r);
    if (r) {
        const u8 b = e.r8(mount + 0xC);
        e.w8(s + 0xC, b);
        r = (r & 0xFFFFFF00u) | b;
    }
    return r;
}
// 00BD9F00 BSP_VfsFileDateVisitor_HasDate -> EAX = any of [this+4..+14h] != 0.
template <class E>
u32 vfs_date_has_bd9f00(E& e, u32 s) {
    for (u32 o = 4; o <= 0x14; o += 4)
        if (e.r32(s + o)) return 1;
    return 0;
}

// 00BEE690 BSP_Path_NormalizeResourceName (this = NativeString, plain ret): lowercase (004BCC00), '\' -> '/', trim
// spaces both ends via Substring (00469840) into a local, assign back, free the local.
template <class E>
void path_normalize_bee690(E& e, u32 s) {
    call_v(e, kStrLower, s, {});
    const u32 len = e.r32(s);
    for (i32 i = 0; i < (i32)len; ++i) {
        const u32 p = e.r32(s + 4) + (u32)i;
        if (e.r8(p) == 0x5C) e.w8(p, 0x2F);
    }
    const u32 n = e.r32(s);
    u32 b = 0;
    if (n != 0) {
        const u32 p = e.r32(s + 4);
        while (e.r8(p + b) == 0x20) {
            ++b;
            if (b >= n) break;
        }
    }
    i32 j = (i32)n - 1;
    if (j > 0) {
        const u32 p = e.r32(s + 4);
        while (e.r8(p + (u32)j) == 0x20) {
            --j;
            if (j <= 0) break;
        }
    }
    const u32 T = e.local(8);
    const u32 r = call_i(e, kStrSubstring, s, {T, b, (u32)(j - (i32)b + 1)});
    if (s != r) {
        call_v(e, kStrResize, s, {e.r32(r), 1});
        if (e.r32(r) != 0) crt_memcpy(e, e.r32(s + 4), e.r32(r + 4), e.r32(s));
    }
    str_free(e, T);
}

// 00BDF4C0 BSP_VFS_ResolveExistingName(name) ret 4 -> AL. name normalized in place; copy kept for the diagnostic.
template <class E>
u32 vfs_resolve_existing_bdf4c0(E& e, u32 s, u32 name) {
    call_v(e, kNormalize, name, {});
    const u32 C = e.local(8);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    const u32 bl = call_i(e, ::game::exe::fn::files::BSP_VFS_ResolveOrderedCandidates, s, {name}) & 0xFFu;
    if (bl) call_v(e, ::game::exe::fn::files::BSP_VFS_BuildSuccessfulSearchDiagnostic, s, {C, name});
    str_free(e, C);
    return bl;
}
// 00BDD440 BSP_VFS_ExistsInMounts(name) ret 4 -> AL. Visitor {vt D68398, u8 found} through VisitMatchingMounts.
template <class E>
u32 vfs_exists_bdd440(E& e, u32 s, u32 name) {
    const u32 C = e.local(8), V = e.local(8);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    call_v(e, kNormalize, C, {});
    e.w32(V, ::game::exe::var::rdata::rdata_D68398);
    e.w8(V + 4, 0);
    call_v(e, kVisitMounts, s, {C, V});
    const u32 bl = e.r8(V + 4);
    e.w32(V, ::game::exe::var::rdata::rdata_D68380);
    str_free(e, C);
    return bl;
}
// 00BDD6E0 BSP_VFS_ResolveInMounts(name, out) ret 8 -> AL. Visitor {vt D683F4, u8 found, NativeString path, -1}
// (14h bytes, destroyed by 00BDB680); found -> out = visitor path.
template <class E>
u32 vfs_resolve_bdd6e0(E& e, u32 s, u32 name, u32 out) {
    const u32 C = e.local(8), V = e.local(0x14);
    e.w32(V, ::game::exe::var::rdata::rdata_D683F4);
    e.w8(V + 4, 0);
    e.w32(V + 8, 0);
    e.w32(V + 0xC, 0);
    e.w32(V + 0x10, 0xFFFFFFFFu);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    call_v(e, kNormalize, C, {});
    call_v(e, kVisitMounts, s, {C, V});
    const bool found = e.r8(V + 4) != 0;
    if (found && out != V + 8) {
        call_v(e, kStrResize, out, {e.r32(V + 8), 1});
        if (e.r32(V + 8) != 0) crt_memcpy(e, e.r32(out + 4), e.r32(V + 0xC), e.r32(out));
    }
    str_free(e, C);
    call_v(e, ::game::exe::fn::files::BSP_VfsDeviceRouteVisitor_Destroy, V, {});
    return found ? 1u : 0u;
}
// 00BDF310 BSP_VFS_OpenResource(name, mode) ret 8 -> EAX stream (0 = not found). Visitor {vt D6838C, result, mode,
// +0C mount (set by the visitor)}; mode&1 = probe only (counts [+24h]), else log (00BDE9C0), [+28h]++,
// [+2Ch] += stream vt+2Ch(0) (size); not found and !(mode&1): debug print + [[109CEEC]+90h]() (error hook).
template <class E>
u32 vfs_open_bdf310(E& e, u32 s, u32 name, u32 mode) {
    const u32 C = e.local(8), V = e.local(0x10);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    call_v(e, kNormalize, C, {});
    call_v(e, ::game::exe::fn::scene::VFS_ApplyFirstAlias, s, {C});
    e.w32(V, ::game::exe::var::rdata::rdata_D6838C);
    e.w32(V + 4, 0);
    e.w32(V + 8, mode);
    call_v(e, kVisitMounts, s, {C, V});
    const u32 res = e.r32(V + 4);
    if (res == 0) {
        if (!(mode & 1)) {
            u32 p = e.r32(name + 4);
            if (!p) p = ::game::exe::var::data::data_109CEF0;
            call_v(e, kLogPrintf, s, {::game::exe::var::text::ERROR_Failed_to_open_s, p});
            const u32 g = e.r32(::game::exe::var::mission::fileSystem);
            call_v(e, e.r32(g + 0x90), g, {});
        }
    } else if (mode & 1) {
        e.w32(s + 0x24, e.r32(s + 0x24) + 1);
    } else {
        call_v(e, ::game::exe::fn::files::BSP_VFS_LogOpenedResource, e.r32(::game::exe::var::mission::fileSystem), {C, res, e.r32(V + 0xC)});
        e.w32(s + 0x28, e.r32(s + 0x28) + 1);
        const u32 sz = call_i(e, vfn(e, res, 0x2C), res, {0});
        e.w32(s + 0x2C, e.r32(s + 0x2C) + sz);
    }
    e.w32(V, ::game::exe::var::rdata::rdata_D68380);
    str_free(e, C);
    return res;
}

// 00BDD0A0 BSP_VFS_VisitMatchingMounts(name, visitor) ret 8. [this+18h] = -1; for each mount whose prefix P matches
// (P empty, or name longer than P, name[0..|P|) ==i P and name[|P|] == '/'): relative = name[|P|+1..] (or name),
// visitor vt+4(mount record, &relative); stop when visitor vt+8() returns nonzero.
template <class E>
void vfs_visit_mounts_bdd0a0(E& e, u32 s, u32 name, u32 vis) {
    const u32 C = e.local(8), S = e.local(8), S2 = e.local(8), Rn = e.local(8), it = e.local(8);
    e.w32(s + 0x18, 0xFFFFFFFFu);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    const u32 cont = s + 0x3C;
    e.w32(it, cont);
    e.w32(it + 4, e.r32(e.r32(s + 0x40)));
    for (;;) {
        const u32 ic = e.r32(it), node = e.r32(it + 4);
        const u32 end = e.r32(cont + 4);
        if (ic == 0 || ic != cont) invalid_param(e);
        if (node == end) break;
        if (ic == 0) invalid_param(e);
        if (node == e.r32(ic + 4)) invalid_param(e);
        const u32 rec = node + 0x10;
        const u32 pl = e.r32(rec);
        bool match;
        bool freeS = false;
        if (pl == 0) {
            match = true;
        } else if (e.r32(C) <= pl) {
            match = false;
        } else {
            const u32 sub = call_i(e, kStrSubstring, C, {S, 0, pl});
            freeS = true;
            const u32 eq = call_i(e, kStrEqualsI, sub, {rec}) & 0xFFu;
            match = eq && e.r8(e.r32(C + 4) + e.r32(rec)) == 0x2F;
        }
        if (freeS) str_free(e, S);
        if (match) {
            u32 src = C;
            bool freeS2 = false;
            if (e.r32(rec) != 0) {
                src = call_i(e, kStrSubstring, C, {S2, e.r32(rec) + 1, 0x7FFFFFFF});
                freeS2 = true;
            }
            e.w32(Rn, 0);
            e.w32(Rn + 4, 0);
            str_copy(e, Rn, src);
            if (freeS2) str_free(e, S2);
            if (e.r32(it + 4) == e.r32(e.r32(it) + 4)) invalid_param(e);
            call_v(e, vfn(e, vis, 4), vis, {rec, Rn});
            const u32 done = call_i(e, vfn(e, vis, 8), vis, {}) & 0xFFu;
            str_free(e, Rn);
            if (done) break;
        }
        mount_iter_advance_bd97e0(e, it);
    }
    str_free(e, C);
}

}  // namespace vfsa
