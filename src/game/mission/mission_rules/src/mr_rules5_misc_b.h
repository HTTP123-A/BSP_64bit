// mr_rules5_misc_b.h - mission_rules turn 5 part "misc_b" (fn 155..168), claude3 11/12/2026. CHUA THU trong game.
// Capstone listings: ../asm/<addr>_*.asm (bsp_vanilla.exe == bsp_hybrid.exe). Children stay in the exe (e.call in exe
// order with the exe arguments); 4AB9A0 / 928570 are ported but called through their exe address (hooked -> port).
#pragma once
#include "mr_rules.h"
namespace mr {

// ------------------------------------------------------------------ helpers (prefix mb_)
// MSVC _ftol2 (00BF7420): the game CRT has __sse2_available ([0109EEA4] != 0) -> fstp qword + cvttsd2si
// (truncation; NaN / out of int32 -> 0x80000000). The x87 fallback path (CPUs without SSE2) is not modelled.
inline u32 mb_ftol(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return 0x80000000u;   // NaN / out of range
    return (u32)(i32)v;
}
// list push_back of the exe (66AFA0 new node (head, prev, &val) ret 0Ch, 663190 size += n with length check)
template <class E>
inline void mb_list_push_back(E& e, u32 lst, u32 valp) {
    const u32 head = e.r32(lst + 4);
    const u32 prev = e.r32(head + 4);
    const u32 node = call_i(e, ::game::exe::fn::mission::fn_66AFA0, lst, {head, prev, valp});
    call_v(e, ::game::exe::fn::other::fn_663190, lst, {1});
    e.w32(head + 4, node);
    e.w32(e.r32(node + 4), node);
}
template <class E>
inline double mb_rand(E& e, u32 lo, u32 hi) {     // BD2F10 Random_UniformFloatRange(ecx = 0, lo, hi) ret 8, ST0
    const u32 a[2] = {lo, hi};
    return e.call(::game::exe::fn::random::between, 0, a, 2, RET_ST0).st0;
}

// ================================================================== SupportSites
// 0066E3C0 BSP_SupportSites_RebuildAndFilter: fastcall(ecx = side, edx = src list obj, out, cls, a2), ret 0Ch.
// out.clear(); for each src node: value != 0 -> site = value, else site = first node of the nested list [node+10];
// keep the node value (&node+8) when site->+54 == side (nested: and cls == -1 || CanSupplyClass(site, cls)).
// Traps: src == 0 / src != src never fire (src deref'd first); the `node == head` re-reads are kept literally.
template <class E>
void mb_sites_rebuild_66e3c0(E& e, u32 side, u32 src, u32 out, u32 cls, u32 a2) {
    call_x(e, ::game::exe::fn::hud::BSP_SupportSites_BuildWithIcons, src, a2, {}, RET_VOID);   // BSP_SupportSites_BuildWithIcons (ecx = src, edx = a2)
    call_v(e, ::game::exe::fn::other::STL_List_ClearNested_00665210, out, {});                  // out.clear()
    u32 n = e.r32(e.r32(src + 4));
    for (;;) {
        if (n == e.r32(src + 4)) break;
        if (n == e.r32(src + 4)) invalid_param(e);                 // 66E417
        if (e.r32(n + 8) != 0) {
            if (n == e.r32(src + 4)) invalid_param(e);             // 66E42A
            if (e.r32(e.r32(n + 8) + 0x54) == side) {
                if (n == e.r32(src + 4)) invalid_param(e);         // 66E443
                mb_list_push_back(e, out, n + 8);
            }
        } else {
            if (n == e.r32(src + 4)) invalid_param(e);             // 66E472
            const u32 f = e.r32(e.r32(n + 0x10));
            if (f == e.r32(n + 0x10)) invalid_param(e);            // 66E48A nested list empty
            const u32 site = e.r32(f + 8);
            if (e.r32(site + 0x54) == side) {
                bool ok = true;
                if (cls != 0xFFFFFFFFu) ok = (call_i(e, ::game::exe::fn::other::BSP_SupportSite_CanSupplyClass, site, {cls}) & 0xFF) != 0;   // CanSupplyClass
                if (ok) {
                    if (n == e.r32(src + 4)) invalid_param(e);     // 66E4B7
                    mb_list_push_back(e, out, n + 8);
                }
            }
        }
        if (n == e.r32(src + 4)) invalid_param(e);                 // 66E4E8
        n = e.r32(n);
    }
}

// 0066E510 BSP_SupportSites_Collect: fastcall(ecx = side, edx = out, a0), ret 4. Local std::list L (12 bytes,
// +0 allocator byte untouched, +4 head from 6599C0, +8 size 0).
template <class E>
void mb_sites_collect_66e510(E& e, u32 side, u32 out, u32 a0) {
    const u32 mk = e.local_mark();
    const u32 L = e.local(12);
    const u32 h = call_i(e, ::game::exe::fn::other::fn_6599C0, L, {});
    e.w32(L + 4, h);
    e.w32(L + 8, 0);
    call_v(e, ::game::exe::fn::mission::SupportSites_Build, L, {});                        // BSP_SupportSites_Build
    call_x(e, ::game::exe::fn::mission::SupportSites_Filter, side, L, {out, a0}, RET_VOID); // BSP_SupportSites_Filter (fastcall, ret 8)
    call_v(e, ::game::exe::fn::other::STL_List_ClearNested_006654C0, L, {});                        // clear nested
    call_v(e, G_FREE, 0, {e.r32(L + 4)});
    e.local_release(mk);
}

// 0084CF80 BSP_SupportSite_SquadSizeForClass (thiscall, arg = unit/class obj), ret 4 -> eax.
// list +328 (head ptr +32C) then +31C (head +320): node +8 key == [arg+70] -> [node+10]; none -> 3.
// Traps: all compare with values already known different / non-null (no call in the loops) -> dropped.
template <class E>
u32 mb_squad_size_84cf80(E& e, u32 s, u32 a) {
    for (u32 off : {0x328u, 0x31Cu}) {
        u32 n = e.r32(e.r32(s + off + 4));
        for (;;) {
            if (n == e.r32(s + off + 4)) break;
            if (e.r32(n + 8) == e.r32(a + 0x70)) return e.r32(n + 0x10);
            n = e.r32(n);
        }
    }
    return 3;
}

// ================================================================== small destructors / writers
// 00431210 BSP_GlobalConfigVectorFields_Destroy: 4 vectors (+34, +24, +14, +4): free(first) if != 0, zero 3 dwords.
template <class E>
void mb_cfg_vectors_destroy_431210(E& e, u32 s) {
    for (u32 off : {0x34u, 0x24u, 0x14u, 0x4u}) {
        const u32 p = e.r32(s + off);
        if (p != 0) call_v(e, G_FREE, 0, {p});
        e.w32(s + off, 0);
        e.w32(s + off + 4, 0);
        e.w32(s + off + 8, 0);
    }
}

// 0044C220 BSP_DialogCommandMsg_Write (thiscall, stream), ret 4. WriteBase 44C060 then stream->vtC with two by-value
// 8-byte descriptors {0, 0xCE49A4 (key)} {0, [self+C] or 0xE17BFB ("")} (callee pops 10h). Message bytes = exe.
template <class E>
void mb_dialog_cmd_write_44c220(E& e, u32 s, u32 st) {
    call_v(e, ::game::exe::fn::other::BSP_DialogCommand_WriteBase, s, {st});
    u32 txt = e.r32(s + 0xC);
    if (txt == 0) txt = ::game::exe::var::data::noText;
    call_v(e, vfn(e, st, 0xC), st, {0, ::game::exe::var::text::message, 0, txt});
}

// 004CB2F0 BSP_GameParticipant_DestroyActualStorage (dtor body), ret 0.
template <class E>
void mb_participant_dtor_4cb2f0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CE7794);                                   // vtable
    call_v(e, ::game::exe::fn::mission::GameParticipant_ReleaseReferences, s, {});                           // ReleaseReferences
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0xEC, 8, 3, ::game::exe::fn::other::BSP_NativeString_DestroyStorage});   // eh vector dtor (stdcall, ret 10h): 3 NativeString
    call_v(e, ::game::exe::fn::other::BSP_GameParticipantPairs_DestroyStorage, s + 0x98, {});                    // Pairs_DestroyStorage
    call_v(e, ::game::exe::fn::mission::endLink, s + 0x38, {});                    // ObserverLink_DestroyBase
}

// 004F1940 BSP_SpawnPoint_UnregisterFromWorldLists, ret 0 -> eax (0, or EraseNode's eax when found in the 2nd list).
template <class E>
u32 mb_spawnpoint_unregister_4f1940(E& e, u32 s) {
    call_v(e, ::game::exe::fn::entity::leaveWorld, s, {});                           // entity_unlink (fn 10, via exe address)
    u32 w = e.r32(s + 0x30);
    for (u32 n = e.r32(w + 0x34); n != 0; n = e.r32(n + 4)) {
        if (e.r32(n + 8) == s) { call_v(e, ::game::exe::fn::list::erase, w + 0x30, {n}); break; }
    }
    w = e.r32(s + 0x30);
    for (u32 n = e.r32(w + 0x3B8); n != 0; n = e.r32(n + 4)) {
        if (e.r32(n + 8) == s) return call_i(e, ::game::exe::fn::list::erase, w + 0x3B4, {n});
    }
    return 0;
}

// 00750090 BSP_ProximityTrigger_DestructBody, ret 0.
template <class E>
void mb_proximity_dtor_750090(E& e, u32 s) {
    call_v(e, ::game::exe::fn::observer::end, s != 0 ? s + 0x30 : 0, {});      // CallbackOwner_Destroy
    call_v(e, ::game::exe::fn::script::BSP_LuaTrigger_Destruct, s, {});                           // LuaTrigger_Destruct
}

// 00809880 BSP_RepairZoneArea_CreateFromProperties: fastcall(ecx = owner, edx = a, props), ret 4 -> eax.
// props->+4 == 1: needs property 0xD09008 with a non-empty string, else 0. new(4Ch) -> 809740 ctor(owner) (new 0 ->
// obj 0), then obj->ResolvePath(a, props) even for obj 0 (like the exe).
template <class E>
u32 mb_repairzone_create_809880(E& e, u32 owner, u32 a, u32 props) {
    if (e.r32(props + 4) == 1) {
        const u32 p = call_i(e, ::game::exe::fn::scenePropertyBag::find, e.r32(props + 8), {::game::exe::var::text::RepairZoneArea});   // ScenePropertyBag_Find
        if (p == 0) return 0;
        const u32 str = call_i(e, ::game::exe::fn::sceneProperty::getStringValue, p, {});                        // GetStringValue
        if (e.r8(str) == 0) return 0;                                       // strlen == 0
        const u32 zone = call_i(e, ::game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, a, {str}), path = zone ? call_i(e, ::game::exe::fn::entity::pathOf, zone, {}) : 0;
        if (path == 0 || (i32)call_i(e, ::game::exe::fn::script::pathPointCountCall, path, {}) < 3) {   // memreview: 809380 reads its points 0 to 2
            x32::glog("scene: RepairZoneArea \"%s\" is no path of 3 points, there is no repair zone", x32::gp<char>(str)); return 0;
        }
    }
    const u32 mem = call_i(e, G_NEW, 0, {0x4C});
    u32 obj = 0;
    if (mem != 0) obj = call_i(e, ::game::exe::fn::ships::RepairZoneArea_Construct, mem, {owner});
    call_v(e, ::game::exe::fn::ships::RepairZoneArea_ResolvePath, obj, {a, props});
    return obj;
}

// 00958E90 new_class_entry_00958e90 (stdcall a0, a1, a2), ret 0Ch -> eax = new 0Ch {a0, a1, ref} (ref = *a2,
// InterlockedIncrement(ref + 4) through IAT [CE221C]).
template <class E>
u32 mb_class_entry_new_958e90(E& e, u32 a0, u32 a1, u32 a2) {
    const u32 n = call_i(e, G_NEW, 0, {0xC});
    if (n != 0) e.w32(n, a0);
    if (n + 4 != 0) e.w32(n + 4, a1);
    if (n + 8 != 0) {
        e.w32(n + 8, 0);
        const u32 r = e.r32(a2);
        if (r != 0) {
            e.w32(n + 8, r);
            call_v(e, e.r32(::game::exe::var::imports::interlockedIncrement), 0, {r + 4});
        }
    }
    return n;
}

// ================================================================== ScoreSync
// 0091C650 BSP_ScoreSyncMessage_Apply (thiscall msg), ret 0. rec = [[E188A8]+21A0] + [msg+1C]*284h + 4,
// switch [msg+18] (0..17h, table 91CBD8). Keys of the nested maps are locals (pointer per subscript, callee pop 4).
template <class E>
void mb_score_sync_apply_91c650(E& e, u32 m) {
    const u32 d = e.r32(e.r32(G_GAME) + 0x21A0) + e.r32(m + 0x1C) * 0x284u + 4;
    const u32 kind = e.r32(m + 0x18);
    if (kind > 0x17) return;
    const u32 mk = e.local_mark();
    const u32 L = e.local(16);   // exe [esp+8], [esp+C], [esp+10] (NativeString S = L+8, 8 bytes)
    auto cp = [&](u32 dst, u32 src) { e.w32(d + dst, e.r32(m + src)); };
    auto str_index = [&](u32 off) {   // S = msg+7C; map(d+off)[S] = [msg+188]; ~S
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, L + 8, {m + 0x7C});
        const u32 p = call_i(e, ::game::exe::fn::awards::counterFor, d + off, {L + 8});
        e.w32(p, e.r32(m + 0x188));
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, L + 8, {});
    };
    switch (kind) {
    case 0:
        cp(0, 0x2C); cp(4, 0x30); cp(8, 0x34); cp(0x250, 0x78); cp(0x1E4, 0x68); cp(0x1E8, 0x6C); cp(0x17C, 0x74);
        cp(0x178, 0x70); cp(0x1C8, 0x38); cp(0x1CC, 0x3C); cp(0x1D0, 0x40); cp(0x1D4, 0x44); cp(0x1D8, 0x48);
        cp(0x1DC, 0x4C); cp(0x1E0, 0x50);
        e.w32(d + 0x14, fcopy(e.r32(m + 0x28)));
        e.w32(d + 0xC, fcopy(e.r32(m + 0x20)));
        e.w32(d + 0x10, fcopy(e.r32(m + 0x24)));
        cp(0x184, 0x58); cp(0x180, 0x54); cp(0x188, 0x5C); cp(0x18C, 0x60); cp(0x194, 0x64);
        break;
    case 1: e.w32(d + 0x14, fcopy(e.r32(m + 0x28))); break;
    case 2: str_index(0x18); break;
    case 3: str_index(0x24); break;
    case 4: str_index(0x30); break;
    case 5: str_index(0x3C); break;
    case 6: str_index(0x48); break;
    case 7: str_index(0x54); break;
    case 8: str_index(0x60); break;
    case 9: str_index(0x1EC); break;
    case 10: str_index(0x1F8); break;
    case 19: str_index(0x6C); break;
    case 20: {   // MissionScoring_GrantAward(team, &S, value, 0) ret 10h
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, L + 8, {m + 0x7C});
        call_v(e, ::game::exe::fn::mission::grantAward, e.r32(e.r32(G_GAME) + 0x21A0), {e.r32(m + 0x1C), L + 8, e.r32(m + 0x188), 0});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, L + 8, {});
        break;
    }
    case 11: case 13: {   // map3(d + B4 / C0)[17C][180][184] = [188]
        e.w32(L, e.r32(m + 0x184));
        e.w32(L + 4, e.r32(m + 0x180));
        e.w32(L + 8, e.r32(m + 0x17C));
        u32 p = call_i(e, ::game::exe::fn::script::STL_Map_Subscript_0062C170, d + (kind == 11 ? 0xB4u : 0xC0u), {L + 8});
        p = call_i(e, ::game::exe::fn::script::STL_Map_Subscript_0062BB60, p, {L + 4});
        p = call_i(e, ::game::exe::fn::ai::counterOfCall, p, {L});
        e.w32(p, e.r32(m + 0x188));
        break;
    }
    case 12: case 14: {   // map3(d + 9C / A8)[180][17C][184] = [188]
        e.w32(L + 8, e.r32(m + 0x184));
        e.w32(L + 4, e.r32(m + 0x17C));
        e.w32(L, e.r32(m + 0x180));
        u32 p = call_i(e, ::game::exe::fn::mixed::function_915610, d + (kind == 12 ? 0x9Cu : 0xA8u), {L});
        p = call_i(e, ::game::exe::fn::shared::fn_911890, p, {L + 4});
        p = call_i(e, ::game::exe::fn::ai::counterOfCall, p, {L + 8});
        e.w32(p, e.r32(m + 0x188));
        break;
    }
    case 15: {   // float map(d + 114)[180] = [18C]
        e.w32(L, e.r32(m + 0x180));
        const u32 p = call_i(e, ::game::exe::fn::score::ofKind, d + 0x114, {L});
        e.w32(p, fcopy(e.r32(m + 0x18C)));
        break;
    }
    case 16: {   // map2(d + CC)[17C][180] = [188]
        e.w32(L + 8, e.r32(m + 0x180));
        e.w32(L + 4, e.r32(m + 0x17C));
        u32 p = call_i(e, ::game::exe::fn::shared::fn_911890, d + 0xCC, {L + 4});
        p = call_i(e, ::game::exe::fn::ai::counterOfCall, p, {L + 8});
        e.w32(p, e.r32(m + 0x188));
        break;
    }
    case 17: {   // map(d + D8)[180] = [188]
        e.w32(L + 8, e.r32(m + 0x180));
        const u32 p = call_i(e, ::game::exe::fn::ai::counterOfCall, d + 0xD8, {L + 8});
        e.w32(p, e.r32(m + 0x188));
        break;
    }
    case 18: cp(0x1E0, 0x50); break;
    case 21: case 22: case 23: {   // NativeString by value (built in the argument slots), callee pops 8
        const u32 tgt = kind == 21 ? ::game::exe::fn::missionScoreRecord::setConditionMessage : (kind == 22 ? ::game::exe::fn::missionScoreRecord::setVictoryMessage : ::game::exe::fn::missionScoreRecord::setMessage264);
        const u32 src = m + 0x7C;
        e.call_inplace(::game::exe::fn::other::BSP_NativeString_Assign, &src, 1, 8, tgt, d, RET_VOID);
        break;
    }
    default: break;
    }
    e.local_release(mk);
}

// ================================================================== PointAnnouncement
// 004AB9A0 BSP_PointAnnouncement_PickWeightedEntry (thiscall), ret 0 -> eax = entry*.
// vector<entry*> at +18/+1C, n = size; r = ftol(Random(0, (float)[+10])); walk while r <= w(i): r -= w(i).
// Index traps never fire (0 <= i < n, n > 0 checked, vector unchanged) -> dropped.
template <class E>
u32 mb_pick_weighted_4ab9a0(E& e, u32 s) {
    const u32 b = e.r32(s + 0x18);
    if (b == 0) return 0;
    const i32 n = (i32)(e.r32(s + 0x1C) - b) >> 2;
    if (n == 0) return 0;
    const u32 hi = bitsf((float)(i32)e.r32(s + 0x10));   // cvtsi2ss
    i32 r = (i32)mb_ftol(mb_rand(e, 0u, hi));             // lo = fldz/fstp = +0
    i32 i = 0;
    for (; i < n; ++i) {
        const i32 w = (i32)e.r32(e.r32(e.r32(s + 0x18) + 4u * (u32)i) + 8);
        if (w < r) break;
        r -= w;
    }
    if (i == n) i = n - 1;
    return e.r32(e.r32(s + 0x18) + 4u * (u32)i);
}

// 0049C000 BSP_PointAnnouncement_Construct_Provisional (thiscall a0 parent, a1 pos vec3*, a2 offset vec3*,
// a3 table name), ret 10h -> eax = self. Element 4Ch of vector self+20 (+24 first, +28 last): x87 template R.
template <class E>
inline void mb_pa_chk(E& e, u32 v, u32 i) {   // vector<4Ch> index trap (checked iterator), can fire on data
    const u32 b = e.r32(v + 4);
    if (b == 0 || i >= (u32)((i32)(e.r32(v + 8) - b) / 76)) invalid_param(e);
}
inline i32 mb_sign(float v) { return v < 0.0f ? -1 : (v > 0.0f ? 1 : 0); }   // NaN -> 0 (fcomi / comiss unordered)
// FSIN / FCOS: result rounded to the precision control; finite |x| >= 2^63 -> C2 set, ST0 unchanged (x87);
// +-inf -> invalid, NaN (real CPU; Unicorn/QEMU keeps the inf like a huge operand -> harness avoids inf there).
template <class R>
inline double mb_trig(double x, bool is_sin) {
    if (std::isfinite(x) && std::fabs(x) >= 9223372036854775808.0) return x;
    const double r = is_sin ? std::sin(x) : std::cos(x);
    return sizeof(R) == 4 ? (double)(float)r : r;
}

constexpr u32 MB_PI = 0x40490FDB, MB_NPI = 0xC0490FDB;   // [D7A264] 3.14159274, [CE684C] -3.14159274
constexpr u32 MB_TEN = ::game::exe::floatBits(1e+01f), MB_NTEN = ::game::exe::floatBits(-1e+01f); // [CE38B8] 10, [CE6848] -10

template <class R, class E>
u32 mb_pa_ctor_49c000_t(E& e, u32 s, u32 a0, u32 pos, u32 ofs, u32 tbl) {
    call_v(e, ::game::exe::fn::other::BSP_ListChildNode_Construct, s, {a0});                        // ListChildNode_Construct
    const u32 v = s + 0x20;
    e.w32(s, ::game::exe::var::rdata::rdata_CE6850);
    e.w32(v + 4, 0);
    e.w32(v + 8, 0);
    e.w32(v + 0xC, 0);
    e.w32(s + 4, 2);
    const u32 t = call_x(e, ::game::exe::fn::ships::BSP_ShipExplosion_ReadPartsTable, tbl, 1, {});      // ReadPartsTable fastcall (ecx = name, dl = 1)
    if (t == 0) return s;
    const u32 lo = bitsf((float)(i32)e.r32(t + 8)), hi = bitsf((float)(i32)e.r32(t + 0xC));
    const i32 cnt = (i32)mb_ftol(mb_rand(e, lo, hi));
    if (cnt == 0) return s;
    {   // 495E20 vector resize(cnt, T val): val = 4Ch of uninitialised exe stack (harness masks) -> zeros here
        u32 a[20] = {};
        a[0] = (u32)cnt;
        e.call(::game::exe::fn::mission::fn_495E20, v, a, 20, RET_VOID);
    }
    if (cnt <= 0) return s;
    for (i32 i = 0; i < cnt; ++i) {
        const u32 ui = (u32)i, off = ui * 0x4C;
        const u32 ent = call_i(e, ::game::exe::fn::other::BSP_PointAnnouncement_PickWeightedEntry, t, {});     // PickWeightedEntry (fn 161, via exe address)
        u32 D = e.r32(ent + 4);
        const float r44 = st<double>(mb_rand(e, fcopy(e.r32(D + 0x38)), fcopy(e.r32(D + 0x3C))));
        mb_pa_chk(e, v, ui); e.wf(e.r32(v + 4) + off + 0x44, r44);
        mb_pa_chk(e, v, ui); e.w8(e.r32(v + 4) + off + 0x48, 1);
        mb_pa_chk(e, v, ui); e.w32(e.r32(v + 4) + off + 4, e.r32(ent + 4));
        mb_pa_chk(e, v, ui); e.w32(e.r32(v + 4) + off, 0);
        mb_pa_chk(e, v, ui);
        {
            const u32 el = e.r32(v + 4) + off + 8;
            e.w32(el, fcopy(e.r32(pos)));
            e.w32(el + 4, fcopy(e.r32(pos + 4)));
            e.w32(el + 8, fcopy(e.r32(pos + 8)));
        }
        const float g0 = st<double>(mb_rand(e, MB_NPI, MB_PI));
        const float g1 = st<double>(mb_rand(e, MB_NPI, MB_PI));
        const float g2 = st<double>(mb_rand(e, MB_NPI, MB_PI));
        mb_pa_chk(e, v, ui);
        {
            const u32 el = e.r32(v + 4) + off + 0x20;
            e.wf(el, g0);
            e.wf(el + 4, g1);
            e.wf(el + 8, g2);
        }
        const i32 s18 = mb_sign(st<double>(mb_rand(e, MB_NTEN, MB_TEN)));
        const i32 s14 = mb_sign(st<double>(mb_rand(e, MB_NTEN, MB_TEN)));
        const i32 s10 = mb_sign(st<double>(mb_rand(e, MB_NTEN, MB_TEN)));
        D = e.r32(ent + 4);
        const float w0 = st<double>(xmul<R>(mb_rand(e, fcopy(e.r32(D + 0x40)), fcopy(e.r32(D + 0x44))), (double)s10));
        D = e.r32(ent + 4);
        const float w1 = st<double>(xmul<R>(mb_rand(e, fcopy(e.r32(D + 0x40)), fcopy(e.r32(D + 0x44))), (double)s14));
        D = e.r32(ent + 4);
        const float w2 = st<double>(xmul<R>(mb_rand(e, fcopy(e.r32(D + 0x40)), fcopy(e.r32(D + 0x44))), (double)s18));
        mb_pa_chk(e, v, ui);
        {
            const u32 el = e.r32(v + 4) + off + 0x2C;
            e.wf(el, w0);
            e.wf(el + 4, w1);
            e.wf(el + 8, w2);
        }
        D = e.r32(ent + 4);
        const float h0 = st<double>(mb_rand(e, fcopy(e.r32(D + 0x48)), fcopy(e.r32(D + 0x4C))));
        D = e.r32(ent + 4);
        const float h1 = st<double>(mb_rand(e, fcopy(e.r32(D + 0x48)), fcopy(e.r32(D + 0x4C))));
        D = e.r32(ent + 4);
        const float h2 = st<double>(mb_rand(e, fcopy(e.r32(D + 0x48)), fcopy(e.r32(D + 0x4C))));
        mb_pa_chk(e, v, ui);
        {
            const u32 el = e.r32(v + 4) + off + 0x38;
            e.wf(el, h0);
            e.wf(el + 4, h1);
            e.wf(el + 8, h2);
        }
        const float yaw = st<double>(mb_rand(e, MB_NPI, MB_PI));
        D = e.r32(ent + 4);
        const float pit = st<double>(mb_rand(e, fcopy(e.r32(D + 0x30)), fcopy(e.r32(D + 0x34))));
        D = e.r32(ent + 4);
        const float rad = st<double>(mb_rand(e, fcopy(e.r32(D + 0x28)), fcopy(e.r32(D + 0x2C))));
        const float sy = st<double>(mb_trig<R>(yaw, true));
        const float cp = st<double>(mb_trig<R>(pit, false));
        const float x = st<double>(xmul<R>(xmul<R>(cp, sy), rad));
        const float cy = st<double>(mb_trig<R>(yaw, false));
        const float z = st<double>(xmul<R>(xmul<R>(cp, cy), rad));
        const float sp = st<double>(mb_trig<R>(pit, true));
        const float y = st<double>(xmul<R>(sp, rad));
        mb_pa_chk(e, v, ui); e.wf(e.r32(v + 4) + off + 0x14, x);
        mb_pa_chk(e, v, ui); e.wf(e.r32(v + 4) + off + 0x18, y);
        mb_pa_chk(e, v, ui); e.wf(e.r32(v + 4) + off + 0x1C, z);
        mb_pa_chk(e, v, ui);
        {
            const u32 el = e.r32(v + 4) + off + 0x14;
            e.wf(el, st<double>(xadd<R>(e.rf(ofs), e.rf(el))));
            e.wf(el + 4, st<double>(xadd<R>(e.rf(el + 4), e.rf(ofs + 4))));
            e.wf(el + 8, st<double>(xadd<R>(e.rf(el + 8), e.rf(ofs + 8))));
        }
    }
    return s;
}
template <class E>
u32 mb_pa_ctor_49c000(E& e, u32 s, u32 a0, u32 pos, u32 ofs, u32 tbl) {
    return pc_mode() == PC53 ? mb_pa_ctor_49c000_t<double>(e, s, a0, pos, ofs, tbl)
                             : mb_pa_ctor_49c000_t<float>(e, s, a0, pos, ofs, tbl);
}

// ================================================================== SystemOptions
// 0073C3B0 BSP_SystemOptions_ProbeHardware (no args), ret 0. Startup check of the registry hardware record vs the
// probed HardwareInfo; on a change builds a localized report and MessageBoxW(YES/NO), YES -> write options.txt,
// then rewrites the registry values. The exe frame is 11070h bytes (_chkstk); F = exe esp after push ebx/esi and
// every local keeps its exe offset (char C[400h] at F+30, wchar buffers 1000h at F+430/2430/4430/6430/8430/A430,
// HardwareInfo at F+C430, NativeStrings S2 = F+1C, S1 = F+28, byte F+B, dwords F+C/10/14/18/24).
// Quirk kept: the final report is formatted into F+42C (4 bytes below the W0 buffer, inside C) but MessageBoxW shows
// F+430, i.e. the report without its first 2 wchar - exactly as the exe.
// The SEH trylevel byte (exe [F+11074]) is not written (no SEH rebuilt). native64: own hardware config, see HOOK_NOTES.
constexpr u32 MB_PROBE_FRAME = 0x11070;
template <class E>
inline void mb_wclear(E& e, u32 w) {   // mov word [w], 0 + memset(w + 2, 0, 1FFEh) (cdecl)
    e.w16(w, 0);
    call_v(e, ::game::exe::fn::other::memset, 0, {w + 2, 0, 0x1FFE});
}
template <class E>
void mb_probe_hw_73c3b0(E& e) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(MB_PROBE_FRAME);
    const u32 C = F + 0x30, HI = F + 0xC430;
    const u32 W0 = F + 0x430, W5 = F + 0x2430, W2 = F + 0x4430, W3 = F + 0x6430, W1 = F + 0x8430, W4 = F + 0xA430;
    e.w32(F + 0x10, 0);
    e.w32(F + 0xC, 0);
    e.w32(F + 0x18, 0);
    e.w8(C, 0);
    call_v(e, ::game::exe::fn::other::memset, 0, {C + 1, 0, 0x3FF});
    e.w32(F + 0x24, 0x400);
    u32 ok = call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_ReadQword, ::game::exe::var::text::MemSize, F + 0x10, {}) & 0xFF;          // ReadQword "MemSize"
    ok += call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_ReadQword, ::game::exe::var::text::CPUSpeed, F + 0xC, {}) & 0xFF;              // "CPUSpeed"
    ok += call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_ReadQword, ::game::exe::var::text::GPUDeviceID, F + 0x18, {}) & 0xFF;             // "GPUDeviceID"
    const u32 al4 = call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_ReadString, ::game::exe::var::text::SoundDevice, C, {F + 0x24}) & 0xFF;  // ReadString "SoundDevice" (ret 4)
    ok += al4;
    if (ok != 4) { e.local_release(mk); return; }
    const u32 lang = call_i(e, ::game::exe::fn::other::BSP_SystemOptions_ReadLanguageFromOptions, al4, {});                          // ReadLanguageFromOptions (ecx = al)
    call_v(e, ::game::exe::fn::other::BSP_HardwareInfo_Construct, HI, {lang});                                        // HardwareInfo_Construct
    u32 cnt = 0;
    mb_wclear(e, W1);
    const u32 gid = call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, HI, {});                            // GpuDeviceId
    const u32 mbtwc = e.r32(::game::exe::var::import::kernel32_MultiByteToWideChar);                                      // MultiByteToWideChar (stdcall)
    if (gid != e.r32(F + 0x18)) {
        cnt = 1;
        e.w32(F + 0x1C, call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_GpuDeviceName, e.r32(F + 0x18), {}));          // GpuDeviceName(old id)
        const u32 id2 = call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, HI, {});
        e.w32(F + 0x14, call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_GpuDeviceName, id2, {}));
        mb_wclear(e, W0);
        call_v(e, mbtwc, 0, {0, 0, e.r32(F + 0x1C), 0x1000, W0, 0x1000});
        mb_wclear(e, W3);
        call_v(e, mbtwc, 0, {0, 0, e.r32(F + 0x14), 0x1000, W3, 0x1000});
        const u32 fmt = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 2, {});                   // localized text (ecx lang, edx id)
        call_x(e, ::game::exe::fn::other::BSP_LocalizedMessage_Format, 0, 0x1000, {W1, fmt, W0, W3}, RET_VOID);       // swprintf(buf, edx = count, ...) cdecl
    }
    mb_wclear(e, W2);
    e.w32(F + 0x14, call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, F + 0x28, {C}));                   // S1 = C
    const u32 snd = call_i(e, ::game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, HI, {});                            // SoundDeviceName
    const u32 s2 = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, F + 0x1C, {snd});                    // S2 = name
    e.w8(F + 0xB, (u8)call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, s2, {e.r32(F + 0x14)}));         // S2 != S1 (case-insensitive)
    if (e.r32(F + 0x20) != 0) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {e.r32(F + 0x20), e.r32(F + 0x1C) + 1, 1});
    }
    if (e.r32(F + 0x2C) != 0) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {e.r32(F + 0x2C), e.r32(F + 0x28) + 1, 1});
    }
    if (e.r8(F + 0xB) != 0) {
        ++cnt;
        mb_wclear(e, W3);
        call_v(e, mbtwc, 0, {0, 0, C, 0x1000, W3, 0x1000});
        mb_wclear(e, W0);
        const u32 snd2 = call_i(e, ::game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, HI, {});
        call_v(e, mbtwc, 0, {0, 0, snd2, 0x1000, W0, 0x1000});
        const u32 fmt = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 3, {});
        call_x(e, ::game::exe::fn::other::BSP_LocalizedMessage_Format, 0, 0x1000, {W2, fmt, W3, W0}, RET_VOID);
    }
    mb_wclear(e, W4);
    if (call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, HI, {}) != e.r32(F + 0xC)) {                    // CpuSpeed
        ++cnt;
        const u32 cur = call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, HI, {});
        const u32 old = e.r32(F + 0xC);
        const u32 fmt = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 4, {});
        call_x(e, ::game::exe::fn::other::BSP_LocalizedMessage_Format, 0, 0x1000, {W4, fmt, old, cur}, RET_VOID);
    }
    mb_wclear(e, W5);
    if (call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_MemorySize, HI, {}) != e.r32(F + 0x10)) {                   // MemorySize
        ++cnt;
        const u32 cur = call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_MemorySize, HI, {});
        const u32 old = e.r32(F + 0x10);
        const u32 fmt = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 5, {});
        call_x(e, ::game::exe::fn::other::BSP_LocalizedMessage_Format, 0, 0x1000, {W5, fmt, old, cur}, RET_VOID);
    }
    if ((i32)cnt > 0) {
        mb_wclear(e, W0);
        const u32 fmt7 = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 7, {});
        call_x(e, ::game::exe::fn::other::BSP_LocalizedMessage_Format, 0, 0x1000, {F + 0x42C, ::game::exe::var::rdata::rdata_CFF128, W1, W2, W4, W5, fmt7}, RET_VOID);   // "%s%s%s%s\n%s"
        const u32 title = call_x(e, ::game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, lang, 6, {});
        if (call_i(e, e.r32(::game::exe::var::import::user32_MessageBoxW), 0, {0, W0, title, 0x34}) == 6)       // MessageBoxW(MB_YESNO|ICON) == IDYES
            call_v(e, ::game::exe::fn::other::BSP_HardwareInfo_WriteDefaultOptionsFile, HI, {::game::exe::var::text::options_txt});                            // WriteDefaultOptionsFile("options.txt")
        call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_WriteDword, ::game::exe::var::text::MemSize, call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_MemorySize, HI, {}), {}, RET_VOID);   // WriteDword MemSize
        call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_WriteDword, ::game::exe::var::text::CPUSpeed, call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, HI, {}), {}, RET_VOID);   // CPUSpeed
        call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_WriteDword, ::game::exe::var::text::GPUDeviceID, call_i(e, ::game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, HI, {}), {}, RET_VOID);   // GPUDeviceID
        call_x(e, ::game::exe::fn::other::BSP_HardwareRegistry_WriteString, ::game::exe::var::text::SoundDevice, call_i(e, ::game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, HI, {}), {}, RET_VOID);   // WriteString SoundDevice
    }
    {   // ~HardwareInfo (inline)
        const u32 p14 = e.r32(HI + 0x14);
        if (p14 != 0) call_v(e, G_FREE, 0, {p14});
        const u32 p4 = e.r32(HI + 4);
        e.w32(HI + 0x14, 0);
        e.w32(HI + 0x18, 0);
        e.w32(HI + 0x1C, 0);
        if (p4 != 0) call_v(e, G_FREE, 0, {p4});
    }
    e.local_release(mk);
}

}  // namespace mr
