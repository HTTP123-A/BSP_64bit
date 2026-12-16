// mr_rules5_warn_a.h - mission_rules turn 5 part "warn_a" (port_mission_rules_1211 luot 5, 11/12/2026). CHUA THU trong game.
// WarningManager ctor / dtor / RebuildRoster, KillWarning and ConfirmWarning ctors, translated from the capstone
// listings asm/0098a020, 00989a80, 00973f20, 009744c0, 00975540 (bsp_vanilla.exe == bsp_hybrid.exe bytes).
// Same rules as mr_rules.h..4: template<class E>, children stay in the exe (STL node allocators, tree erase-range,
// iterator ++, eh vector ctor/dtor iterators, string ops) and are called with the exe arguments in exe order.
// Helpers reused from mr_rules4_hit.h: hit_kind, hw_append_free / hw_append_destroy / hw_append_inline; str_free (3).
// The exe SEH frames (state bytes) are not rebuilt; checked-iterator traps compare values known equal / different.
#pragma once
#include "mr_rules.h"

namespace mr {

// ------------------------------------------------------------------ small helpers (prefix wa_)
// MSVC _Tree blank head: n = alloc(ecx = tree); tree+4 = n; isnil byte = 1; left/parent/right = n; size = 0
template <class E>
void wa_tree_init(E& e, u32 t, u32 alloc, u32 isnil) {
    const u32 n = call_i(e, alloc, t, {});
    e.w32(t + 4, n);
    e.w8(n + isnil, 1);
    e.w32(n + 4, n);
    e.w32(n, n);
    e.w32(n + 8, n);
    e.w32(t + 8, 0);
}
// tree dtor body: erase(out, {t, [head]}, {t, head}) (ret 14h, exe child) + free(head) + head/size = 0
template <class E>
void wa_tree_destroy(E& e, u32 t, u32 erase, u32 out) {
    const u32 h = e.r32(t + 4);
    call_v(e, erase, t, {out, t, e.r32(h), t, h});
    call_v(e, G_FREE, 0, {e.r32(t + 4)});
    e.w32(t + 4, 0);
    e.w32(t + 8, 0);
}
// std::list clear written inline: head links to itself, size 0, nodes freed (end re-read from L+4 every step)
template <class E>
void wa_list_clear(E& e, u32 L) {
    u32 n = e.r32(e.r32(L + 4));
    e.w32(e.r32(L + 4), e.r32(L + 4));
    {
        const u32 h = e.r32(L + 4);
        e.w32(h + 4, h);
    }
    e.w32(L + 8, 0);
    if (n == e.r32(L + 4)) return;
    for (;;) {
        const u32 nx = e.r32(n);
        call_v(e, G_FREE, 0, {n});
        n = nx;
        if (nx == e.r32(L + 4)) break;
    }
}
// list dtor: clear + free(head) + head = 0
template <class E>
void wa_list_destroy(E& e, u32 L) {
    wa_list_clear(e, L);
    call_v(e, G_FREE, 0, {e.r32(L + 4)});
    e.w32(L + 4, 0);
}
// intrusive ref release: InterlockedDecrement([IAT CE2220], &o->refs) == 0 -> o->vt0() (ecx = o, no args); slot = 0
template <class E>
void wa_ref_release(E& e, u32 slot) {
    const u32 o = e.r32(slot);
    if (!o) return;
    if (call_i(e, e.r32(::game::exe::var::imports::interlockedDecrement), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
    e.w32(slot, 0);
}

// ================================================================== 0098A020 WarningManager_Construct
// thiscall, ret 0 -> eax = this. vtable D1B968; list +28 (96B260), NativeString[0x13] +38 (eh vector ctor iterator
// BF7CD1(p, 8, 13h, 415270, 41DD20), stdcall), trees / lists +D4..+1A4 (blank nodes, isnil byte offset per node
// size), strings +114 / +19C zeroed, 2 WarningEscapeSection (97BBC0) at +11C / +130, refs +190 / +194 = 0,
// lock +24 = CriticalSection_Create (BD1860, no ecx use).
template <class E>
u32 warn_mgr_ctor_98a020(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D1B968);
    e.w32(s + 0x2C, call_i(e, ::game::exe::fn::other::STL_WarningRosterList_AllocateHead, s + 0x28, {}));   // STL_WarningRosterList_AllocateHead
    e.w32(s + 0x30, 0);
    call_v(e, ::game::exe::fn::other::fn_BF7CD1, 0, {s + 0x38, 8, 0x13, ::game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty, ::game::exe::fn::other::BSP_NativeString_DestroyStorage});   // `eh vector constructor iterator'
    wa_tree_init(e, s + 0xD4, ::game::exe::fn::other::STL_WarningTree24_AllocateBlankNode_0096b960, 0x15);
    e.w32(s + 0xE4, call_i(e, ::game::exe::fn::other::STL_WarningMessageList_AllocateHead, s + 0xE0, {}));   // STL_WarningMessageList_AllocateHead
    e.w32(s + 0xE8, 0);
    e.w32(s + 0xF0, call_i(e, ::game::exe::fn::other::STL_WarningMessageList_AllocateHead, s + 0xEC, {}));
    e.w32(s + 0xF4, 0);
    wa_tree_init(e, s + 0xF8, ::game::exe::fn::other::STL_WarningTree36_AllocateBlankNode_0096b9b0, 0x21);
    wa_tree_init(e, s + 0x108, ::game::exe::fn::other::STL_NameVectorMap_AllocateBlankNode, 0x25);
    e.w32(s + 0x114, 0);
    e.w32(s + 0x118, 0);
    call_v(e, ::game::exe::fn::other::BSP_WarningEscapeSection_Construct, s + 0x11C, {});   // WarningEscapeSection_Construct (fn 52, through the exe)
    call_v(e, ::game::exe::fn::other::BSP_WarningEscapeSection_Construct, s + 0x130, {});
    wa_tree_init(e, s + 0x144, ::game::exe::fn::other::STL_WarningTree28_AllocateBlankNode_005826b0, 0x19);
    wa_tree_init(e, s + 0x150, ::game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0x19);
    wa_tree_init(e, s + 0x15C, ::game::exe::fn::other::STL_WarningTree24_AllocateBlankNode_0096baf0, 0x15);
    wa_tree_init(e, s + 0x168, ::game::exe::fn::other::STL_WarningTree32_AllocateBlankNode_0096bb80, 0x1D);
    wa_tree_init(e, s + 0x184, ::game::exe::fn::other::STL_WarningTree32_AllocateBlankNode_0096bbd0, 0x1D);
    e.w32(s + 0x190, 0);
    e.w32(s + 0x194, 0);
    e.w32(s + 0x19C, 0);
    e.w32(s + 0x1A0, 0);
    wa_tree_init(e, s + 0x1A4, ::game::exe::fn::other::STL_WarningTree20_AllocateBlankNode_005a0220, 0x11);
    e.w32(s + 0x24, call_i(e, ::game::exe::fn::effects::newLock, 0, {}));   // CriticalSection_Create
    return s;
}

// ================================================================== 00989A80 WarningManager_Destruct
// thiscall, ret 0 (non-deleting dtor). ClearWaitingQueue (96BF70, ported fn 14, called through the exe), delete the
// Warning* of list +EC (vt0(1), slot = 0, nodes stay), delete the listener objects of every channel list in map +F8
// (outer ++ 96A280, inner ++ 966960 on local iterators {container, node}, object at inner node +14), clear the
// globals [[F8BBCC]+230], F8BF4C, F8A0C4 (G_WARNMGR), unwind + delete the lock (+18 depth: LeaveCS per level,
// DeleteCriticalSection [CE2214], free), then the members in reverse order. Checked-iterator traps: all compare
// values known equal (container of an iterator only ++'d) or known different (loop just tested) -> not kept.
template <class E>
void warn_mgr_dtor_989a80(E& e, u32 s) {
    const u32 mk = e.local_mark();
    const u32 out = e.local(8), O = e.local(8), I = e.local(8);
    e.w32(s, ::game::exe::var::rdata::rdata_D1B968);
    call_v(e, ::game::exe::fn::warningManager::clearWaitingQueue, s, {});   // WarningManager_ClearWaitingQueue
    for (u32 n = e.r32(e.r32(s + 0xF0)); n != e.r32(s + 0xF0); n = e.r32(n)) {
        const u32 x = e.r32(n + 8);
        if (x) {
            call_v(e, vfn(e, x, 0), x, {1});
            e.w32(n + 8, 0);
        }
    }
    e.w32(O, s + 0xF8);
    e.w32(O + 4, e.r32(e.r32(s + 0xFC)));
    for (;;) {
        const u32 on = e.r32(O + 4);
        if (on == e.r32(s + 0xFC)) break;
        e.w32(I, on + 0x14);
        e.w32(I + 4, e.r32(e.r32(on + 0x18)));
        for (;;) {
            const u32 in = e.r32(I + 4);
            if (in == e.r32(e.r32(O + 4) + 0x18)) break;
            const u32 x = e.r32(in + 0x14);
            if (x) {
                call_v(e, vfn(e, x, 0), x, {1});
                e.w32(in + 0x14, 0);
            }
            call_v(e, ::game::exe::fn::other::fn_966960, I, {});   // inner list iterator ++
        }
        call_v(e, 0x96A280, O, {});       // channel map iterator ++
    }
    e.w32(e.r32(G_DIALOG_MIX) + 0x230, 0);
    e.w32(::game::exe::var::data::data_F8BF4C, 0);
    e.w32(G_WARNMGR, 0);
    {
        const u32 cs = e.r32(s + 0x24);
        if (cs) {
            while ((i32)e.r32(cs + 0x18) > 0) {
                e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
                call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
            }
            call_v(e, e.r32(::game::exe::var::imports::deleteCriticalSection), 0, {cs});   // DeleteCriticalSection
            call_v(e, G_FREE, 0, {cs});
            e.w32(s + 0x24, 0);
        }
    }
    wa_tree_destroy(e, s + 0x1A4, ::game::exe::fn::other::fn_5A5E40, out);
    str_free(e, s + 0x19C);
    wa_ref_release(e, s + 0x194);
    wa_ref_release(e, s + 0x190);
    wa_tree_destroy(e, s + 0x184, ::game::exe::fn::other::fn_9735D0, out);
    wa_tree_destroy(e, s + 0x168, 0x988440, out);
    wa_tree_destroy(e, s + 0x15C, ::game::exe::fn::other::fn_971B70, out);
    wa_tree_destroy(e, s + 0x150, ::game::exe::fn::stl::stringScalarTreeEraseRangeN1C, out);
    wa_tree_destroy(e, s + 0x144, ::game::exe::fn::stl::nativeStringIntTreeEraseRange, out);
    call_v(e, ::game::exe::fn::mission::fn_97A190, s + 0x130, {});   // WarningEscapeSection dtor
    call_v(e, ::game::exe::fn::mission::fn_97A190, s + 0x11C, {});
    str_free(e, s + 0x114);
    wa_tree_destroy(e, s + 0x108, ::game::exe::fn::other::fn_8EC550, out);
    wa_tree_destroy(e, s + 0xF8, 0x980270, out);
    wa_list_destroy(e, s + 0xEC);
    wa_list_destroy(e, s + 0xE0);
    wa_tree_destroy(e, s + 0xD4, 0x971770, out);
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x38, 8, 0x13, ::game::exe::fn::other::BSP_NativeString_DestroyStorage});   // `eh vector destructor iterator' (stdcall)
    wa_list_destroy(e, s + 0x28);
    e.local_release(mk);
}

// ================================================================== 00973F20 WarningManager_RebuildRoster
// thiscall, ret 0. Clears the roster list +28, then for every side record of the game list [[E188A8]+6B4] appends
// (96B4C0 copy node of inner node +C, 96F8C0 size check, links written inline) every entry of its list at +128.
// Iterators {container, node} live in locals: outer ++ 581290, inner ++ 57F510 (exe children). Traps not kept
// (iterator containers are never changed, end tests just done).
template <class E>
void warn_rebuild_roster_973f20(E& e, u32 s) {
    const u32 L = s + 0x28;
    wa_list_clear(e, L);
    const u32 mk = e.local_mark();
    const u32 O = e.local(8), I = e.local(8);
    {
        const u32 c = e.r32(e.r32(G_GAME) + 0x6B4);
        e.w32(O, c);
        e.w32(O + 4, e.r32(e.r32(c + 4)));
    }
    for (;;) {
        const u32 on = e.r32(O + 4);
        if (on == e.r32(e.r32(e.r32(G_GAME) + 0x6B4) + 4)) break;
        const u32 ic = on + 0x128;
        e.w32(I, ic);
        e.w32(I + 4, e.r32(e.r32(on + 0x12C)));
        for (;;) {
            const u32 in = e.r32(I + 4);
            if (in == e.r32(ic + 4)) break;
            const u32 h = e.r32(L + 4);
            const u32 nd = call_i(e, ::game::exe::fn::ai::STL_WarningRosterList_AllocateCopyNode, L, {h, e.r32(h + 4), in + 0xC});   // AllocateCopyNode(next, prev, &v)
            call_v(e, ::game::exe::fn::other::STL_WarningRosterList_IncreaseSizeChecked, L, {1});                                          // IncreaseSizeChecked
            e.w32(h + 4, nd);
            e.w32(e.r32(nd + 4), nd);
            call_v(e, ::game::exe::fn::other::fn_57F510, I, {});   // inner iterator ++
        }
        call_v(e, ::game::exe::fn::shared::fn_581290, O, {});       // outer iterator ++
    }
    e.local_release(mk);
}

// ================================================================== 009744C0 KillWarning_Construct
// KillWarning_Construct(Unit* X) ret 4 -> eax = this. Warning base (973A90), vtable D1B2CC, +6C = X, id string
// this+4 = "kill" (Resize(4, 0) + memcpy D18A84) then suffixes by the relation of X to the local side (803CE0):
// 0 (own unit lost) D08E60 + ship / plane+ambient (+3C = X) / planesquadron / D0CFB8 (vt5C(45h));
// 1 (enemy killed) D08E64 + kind of X, then the killer (X+2C4 when vt5C(2)): its kind [+ "player" when it is the
// current player unit of the local side, +54 = killer] or CEB808; 2 CE5604 + ambient (+3C = X) + ship / plane.
// Exe locals: A = esp+18h (the killer slot esp+14h is overwritten by the inline append of branch 0 - read only
// in branch 1), B = esp+20h. Prolog 55 8B EC 83 E4 F8.
template <class E>
u32 kill_unit_name(E& e, u32 u) {   // ship / plane (vt5C 18h or Fh) / other
    if (hit_kind(e, u, 6)) return ::game::exe::var::text::ship_D186D4;
    if (hit_kind(e, u, 0x18) || hit_kind(e, u, 0xF)) return ::game::exe::var::text::plane_D186CC;
    return ::game::exe::var::text::other;
}
template <class E>
u32 kill_warning_ctor_9744c0(E& e, u32 self, u32 X) {
    const u32 mk = e.local_mark();
    const u32 A = e.local(8), B = e.local(8), S = self + 4;
    call_v(e, ::game::exe::fn::other::BSP_Warning_ConstructBase, self, {});   // Warning_ConstructBase
    e.w32(self, ::game::exe::var::rdata::rdata_D1B2CC);
    e.w32(self + 0x6C, X);
    call_v(e, G_STR_RESIZE, S, {4, 0});
    {
        const u32 p = e.r32(self + 8);
        if (p) call_v(e, G_MEMCPY, 0, {p, ::game::exe::var::text::kill, e.r32(S)});
    }
    u32 att = 0;
    {
        const u32 c = e.r32(X + 0x2C4);
        if (c && hit_kind(e, c, 2)) att = e.r32(X + 0x2C4);
    }
    const u32 g = e.r32(G_GAME);
    const u32 rel = call_x(e, ::game::exe::fn::side::relation, e.r32(e.r32(g + 0x18CC + 4 * e.r32(g + 0x18EC)) + 0x28), X, {});
    if (rel == 0) {
        hw_append_inline(e, S, A, ::game::exe::var::text::own_D08E60);
        if (hit_kind(e, X, 6)) {
            hw_append_inline(e, S, A, ::game::exe::var::text::ship_D186D4);   // "ship"
        } else if (hit_kind(e, X, 0xF)) {
            hw_append_free(e, S, A, ::game::exe::var::text::plane_D186CC);     // "plane"
            hw_append_free(e, S, A, ::game::exe::var::text::ambient);     // "ambient"
            call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x3C, {X});   // ObserverSlot_Set
        } else if (hit_kind(e, X, 0x18)) {
            hw_append_free(e, S, A, ::game::exe::var::text::planesquadron);     // "planesquadron"
        } else if (hit_kind(e, X, 0x45)) {
            hw_append_destroy(e, S, B, ::game::exe::var::text::airfield);
        }
    } else if (rel == 1) {
        hw_append_inline(e, S, B, ::game::exe::var::text::enemy_D08E64);
        const bool cur = (call_i(e, ::game::exe::fn::other::BSP_Unit_IsCurrentPlayerUnit, att, {}) & 0xFF) != 0;   // Unit_IsCurrentPlayerUnit (ecx may be 0)
        const bool flag = cur && e.r32(e.r32(G_GAME) + 0x18EC) == e.r32(X + 0x2D8);
        if (hit_kind(e, X, 6) || hit_kind(e, X, 0x18) || hit_kind(e, X, 0x45)) {
            if (hit_kind(e, X, 6)) hw_append_free(e, S, B, ::game::exe::var::text::ship_D186D4);
            else if (hit_kind(e, X, 0x18)) hw_append_destroy(e, S, B, ::game::exe::var::text::planesquadron);
            else if (hit_kind(e, X, 0x45)) hw_append_destroy(e, S, B, ::game::exe::var::text::airfield);
            if (att && call_i(e, ::game::exe::fn::scene::Entity_LocalRelation, att, {}) == 0) {   // Entity_LocalRelation
                call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x54, {att});
                hw_append_destroy(e, S, B, kill_unit_name(e, att));
                if (flag) hw_append_destroy(e, S, B, ::game::exe::var::text::player);   // "player"
            } else {
                hw_append_free(e, S, B, ::game::exe::var::text::unknown);
            }
        } else if (hit_kind(e, X, 0xF)) {
            hw_append_destroy(e, S, B, ::game::exe::var::text::plane_D186CC);
            hw_append_destroy(e, S, B, ::game::exe::var::text::ambient);
            call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x3C, {att});
            if (att) {
                hw_append_destroy(e, S, B, kill_unit_name(e, att));
                if (flag) hw_append_destroy(e, S, B, ::game::exe::var::text::player);
            }
        }
    } else if (rel == 2) {
        hw_append_free(e, S, B, ::game::exe::var::text::neutral);
        hw_append_free(e, S, B, ::game::exe::var::text::ambient);
        call_v(e, ::game::exe::fn::script::ObserverSlot_Set, self + 0x3C, {X});
        if (hit_kind(e, X, 6)) hw_append_free(e, S, B, ::game::exe::var::text::ship_D186D4);
        else if (hit_kind(e, X, 0xF)) hw_append_destroy(e, S, B, ::game::exe::var::text::plane_D186CC);
    }
    e.local_release(mk);
    return self;
}

// ================================================================== 00975540 ConfirmWarning_Construct
// ConfirmWarning_Construct(Unit* X, NativeString* what) ret 8 -> eax = this. EntityWarning base (973BA0(X, 0)),
// vtables D1B380 / +6C D1B368; ship: id = D1B44C (Resize(0Bh, 0) + memcpy); plane squadron (vt5C 18h): id = D1B43C
// + what (append inline), + "player" when what equals CFB614 or CFB5D4 (425850, case-insensitive) and [X+3CC] == 1.
template <class E>
u32 confirm_warning_ctor_975540(E& e, u32 self, u32 X, u32 what) {
    const u32 S = self + 4;
    call_v(e, ::game::exe::fn::mission::makeUnitWarning, self, {X, 0});   // EntityWarning_ConstructBase
    e.w32(self, ::game::exe::var::rdata::rdata_D1B380);
    e.w32(self + 0x6C, ::game::exe::var::rdata::rdata_D1B368);
    if (hit_kind(e, X, 6)) {
        call_v(e, G_STR_RESIZE, S, {0xB, 0});
        const u32 p = e.r32(S + 4);
        if (p) call_v(e, G_MEMCPY, 0, {p, ::game::exe::var::text::confirmship, e.r32(S)});
        return self;
    }
    if (!hit_kind(e, X, 0x18)) return self;
    call_v(e, G_STR_ASSIGN_C, S, {::game::exe::var::text::confirmplane});
    {
        const u32 n = e.r32(what);
        if (n) {
            const u32 old = e.r32(S);
            call_v(e, G_STR_RESIZE, S, {old + n, 1});
            call_v(e, G_MEMCPY, 0, {e.r32(S + 4) + old, e.r32(what + 4), n});
        }
    }
    if ((call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, what, {::game::exe::var::text::land}) & 0xFF) == 0 && (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, what, {::game::exe::var::text::retreat}) & 0xFF) == 0)
        return self;
    if (e.r32(X + 0x3CC) != 1) return self;
    const u32 mk = e.local_mark();
    hw_append_free(e, S, e.local(8), ::game::exe::var::text::player);   // "player"
    e.local_release(mk);
    return self;
}

}  // namespace mr
