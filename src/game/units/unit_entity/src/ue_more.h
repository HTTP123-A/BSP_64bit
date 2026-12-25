// ue_more.h - small unit_entity functions (getters, casts, constructors, ref releases, forwarders) of the port
// (port_unit_entity_1211, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (asm/lin/<VA>.asm).
#pragma once
#include "ue_update.h"

namespace ue {

constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;            // cdecl free
constexpr u32 kFree2 = ::game::exe::fn::crt::free;           // cdecl free (second CRT entry)

// ---------------------------------------------------------------- casts: o && vt5C(k) ? o : 0
template <class E> inline u32 cast_if_kind(E& e, u32 o, u32 k) {
    if (!o) return 0;
    return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) ? o : 0;
}
template <class E> u32 unit_cast_kind24_465000(E& e, u32 o) { return cast_if_kind(e, o, 0x24); }
template <class E> u32 entity_cast_kind02_523580(E& e, u32 o) { return cast_if_kind(e, o, 0x02); }
template <class E> u32 object_cast_kind2b_889f10(E& e, u32 o) { return cast_if_kind(e, o, 0x2B); }

// ---------------------------------------------------------------- 009FFF20 BSP_Unit_ClassDataForKind5Or18
template <class E> u32 unit_class_data_kind5or18_9fff20(E& e, u32 u) {
    if (call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) return e.r32(u + 0x538);      // 9FFF30
    if (call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) return e.r32(u + 0x35C);   // 9FFF47
    return 0;
}

// ---------------------------------------------------------------- 0084EFE0 BSP_Stationary_GetPartScene
template <class E> u32 stationary_part_scene_84efe0(E& e, u32 s) {
    const u32 p = e.r32(s + 0x19C);
    return p ? e.r32(p + 0x160) : 0;
}

// ---------------------------------------------------------------- 006F5980 BSP_LandFort_GetName -> char*
template <class E> u32 landfort_get_name_6f5980(E& e, u32 f) {
    if (e.r32(f + 0x15C) == 0) return e.r32(e.r32(f + 0x538) + 0x54);  // 6F5999 class name
    const u32 n = e.r32(f + 0x160);
    return n ? n : ::game::exe::var::data::data_E19A60;                                           // 6F5993 "" default
}

// ---------------------------------------------------------------- 006BC120 BSP_AirOpsBlock_OwnerMissingOrTornDown
template <class E> u32 airops_owner_missing_6bc120(E& e, u32 b) {
    const u32 o = e.r32(b + 0x7C);
    return (o && e.r8(o + 0x5D) == 0) ? 0u : 1u;
}

// ---------------------------------------------------------------- 006BA670 BSP_AirOpsBlock_ForwardToTraffic08 (blk)(f)
template <class E> void airops_forward_traffic08_6ba670(E& e, u32 b, u32 f) {
    const u32 t = e.r32(b + 0x3C);
    if (t) call_v(e, vfn(e, t, 8), t, {x87copy(f)});                    // 6BA686 (fld / fstp copy)
}

// ---------------------------------------------------------------- 009D4FE0 BSP_UnitInstance_RaiseSecondaryLoad (u)(f)
template <class E> void unit_raise_secondary_load_9d4fe0(E& e, u32 u, u32 f) {
    if (fbits(f) > e.rf(u + 0x1034)) e.w32(u + 0x1034, f);              // 9D4FEA fcompi; jbe / movss (bits)
}

// ---------------------------------------------------------------- constructors (vtables from the exe)
constexpr u32 kGunDescriptorConstructCommon = ::game::exe::fn::weapons::BSP_GunDescriptor_ConstructCommon, kShipClassConstructBase = ::game::exe::fn::shipClass::construct;
template <class E> u32 construct_catapult_class_442ff0(E& e, u32 p) {
    call_v(e, kGunDescriptorConstructCommon, p, {});
    e.w32(p, ::game::exe::var::rdata::rdata_CE46C0);
    e.w32(p + 0x80, 0xB);
    return p;
}
template <class E> u32 destroyer_class_construct_963b20(E& e, u32 p) {
    call_v(e, kShipClassConstructBase, p, {});
    e.w32(p, ::game::exe::var::rdata::rdata_D1ACF8);
    e.w32(p + 0x6C, ::game::exe::var::rdata::rdata_D1ACF4);
    return p;
}

// ---------------------------------------------------------------- destructors
constexpr u32 kPartEntryPointersResizeCleared = ::game::exe::fn::other::BSP_UnitPartEntryPointers_ResizeCleared;   // thiscall(v)(n) ret 4
template <class E> void part_entry_ptrs_destroy_711000(E& e, u32 v) {
    call_v(e, kPartEntryPointersResizeCleared, v, {0});
    call_v(e, kFree2, 0, {e.r32(v)});
}
// 006BDD80 airbase message: scalar deleting destructor (vtable reset to the base message, free on flag bit 0)
template <class E> u32 airbase_message_delete_6bdd80(E& e, u32 m, u32 flags) {
    e.w32(m, ::game::exe::vtable::Message);
    if (flags & 1) call_v(e, kFree, 0, {m});
    return m;
}
constexpr u32 kUnitVehicleBaseDestruct = ::game::exe::fn::unitLife::destructShip;
template <class E> u32 mdestroyer_sdtor_6fe570(E& e, u32 p, u32 flags) {
    call_v(e, kUnitVehicleBaseDestruct, p, {});
    if (flags & 1) call_v(e, kFree2, 0, {p});
    return p;
}
constexpr u32 kStlListClear6c1430 = ::game::exe::fn::other::STL_List_Clear_006c1430, kCallbackOwnerDestroy = ::game::exe::fn::observer::end;
template <class E> u32 airops_callback_list_destruct_6c5000(E& e, u32 p) {
    call_v(e, kStlListClear6c1430, p + 0x14, {});
    return call_i(e, kCallbackOwnerDestroy, p, {});                    // 6C500E tail jmp
}

// ---------------------------------------------------------------- 006EF860 BSP_Object_AcceptsRuntimeTypeToken stdcall(tok)
template <class E> u32 accepts_rtt_token_6ef860(E& e, u32 tok) {
    for (u32 a = ::game::exe::var::describeType::base2; a != ::game::exe::var::data::data_1090040; a += 4)
        if (e.r32(a) == tok) return 1;
    return 0;
}

// ---------------------------------------------------------------- 0070F090 BSP_UnitPartNode_SphereOverlapForward
constexpr u32 kCollisionNodeSphereOverlapDefault = ::game::exe::fn::other::BSP_CollisionNode_SphereOverlapDefault;   // thiscall(node)(a0, f, a2, a3) ret 10h -> al
template <class E> u32 partnode_sphere_overlap_70f090(E& e, u32 n, u32 a0, u32 f, u32 a2, u32 a3) {
    return (call_i(e, kCollisionNodeSphereOverlapDefault, n, {a0, x87copy(f), a2, a3}) & 0xFF) ? 1u : 0u;
}

// ---------------------------------------------------------------- 0080DF90 BSP_UnitInstanceSkill_SetLevel (u)(lvl)
constexpr u32 kUnitSkillApplyLevel = ::game::exe::fn::planes::setSkill;   // thiscall(u)(lvl) ret 4
template <class E> void unit_skill_set_level_80df90(E& e, u32 u, u32 lvl) {
    const u32 s = e.r32(u + 0x3B4);
    if (s) call_v(e, vfn(e, s, 0x18), s, {lvl});
    call_v(e, kUnitSkillApplyLevel, u, {lvl});
}

// ---------------------------------------------------------------- 00923870 BSP_EntityPlaceAndCommit (ent)(a, b, c)
template <class E> void entity_place_commit_923870(E& e, u32 o, u32 a, u32 b, u32 c) {
    call_v(e, vfn(e, o, 0x98), o, {a, b, c});
    call_v(e, vfn(e, o, 0xA0), o, {});
}

// ---------------------------------------------------------------- 00711080 BSP_UnitPartInstance_ReleaseSelectedSet
template <class E> void part_release_selected_711080(E& e, u32 slot) {
    const u32 p = e.r32(slot);
    if (!p) return;
    ref_release(e, p);
    e.w32(slot, 0);
}

// ---------------------------------------------------------------- 00740270 BSP_EntityLifeRef_Release (owner)(ref)
constexpr u32 kPointerArrayEraseValue = ::game::exe::fn::scene::PointerArray_EraseValue;   // thiscall(arr)(const T* v) ret 4
template <class E> void life_ref_release_740270(E& e, u32 o, u32 r) {
    const u32 mark = e.local_mark();
    const u32 slot = e.local(4);                                        // the argument slot ([esp+8])
    e.w32(slot, r);
    call_v(e, kPointerArrayEraseValue, o + 4, {slot});
    const u32 p = e.r32(slot);                                          // 74027E reread
    e.local_release(mark);
    if (p) ref_release(e, p);
}

// ---------------------------------------------------------------- 006E6BB0 BSP_Projectile_BindOwner (proj)(owner)
constexpr u32 kAttackerHandleRepoint = ::game::exe::fn::mission::AttackerHandle_Repoint;   // thiscall(h)(owner) ret 4
constexpr u32 kObserverUnregisterPair = ::game::exe::fn::entity::watchEnds;  // ECX = subject, EDX = pair
constexpr u32 kObserverRegisterPair = ::game::exe::fn::entity::watch;    // ECX = subject, EDX = pair
template <class E> void projectile_bind_owner_6e6bb0(E& e, u32 p, u32 owner) {
    if (e.r8(e.r32(p + 0xCC) + 0x5D) != 0) return;                     // 6E6BBD
    if (!owner) return;
    call_v(e, kAttackerHandleRepoint, p + 0x98, {owner});               // 6E6BD0
    const u32 cur = e.r32(p + 0xC8);
    const u32 pair = p + 0xB4;
    if (cur != owner) {
        if (cur) e.call(kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);   // 6E6BEB
        e.w32(pair + 0x14, owner);                                      // 6E6BF4 ([p+C8h])
        e.call(kObserverRegisterPair, owner, nullptr, 0, RET_VOID, pair);            // 6E6BF7
    }
    e.w32(p + 0x94, ::game::exe::floatBits(3.0f));                                       // 6E6BFC 3.0f
}

// ---------------------------------------------------------------- 0042BA00 BSP_Entity_GetWorldPosition (ent)(out) -> eax
template <class E> u32 entity_world_position_42ba00(E& e, u32 o, u32 out) {
    if (e.r8(o + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, o, {});   // 42BA0C
    e.w32(out, x87copy(e.r32(o + 0xFC)));
    e.w32(out + 4, x87copy(e.r32(o + 0x100)));
    e.w32(out + 8, x87copy(e.r32(o + 0x104)));
    return out;
}

// ---------------------------------------------------------------- 006F1F90 BSP_CommandBuilding_CaptureRingFill -> st0
template <class R, class E> float capture_ring_fill_6f1f90(E& e, u32 c) {
    const i32 n = (i32)e.r32(c + 0x7A4);
    if (!n) return 0.0f;                                                // 6F1F9E fldz
    // 6F1FA8 fidiv dword (signed): the int is exact in the x87 register -> divide in double (exact operands, one
    // rounding to 53 bits; the second rounding to 24 bits at PC24 is innocuous for a quotient), then FSTP float.
    return st<R>((R)((double)e.rf(c + 0x7A8) / (double)n));
}

// ---------------------------------------------------------------- 0074E7B0 BSP_UnitLeakManager_Construct (flooding)
template <class E> u32 leak_manager_construct_74e7b0(E& e, u32 m) {
    e.w32(m + 0x38, ::game::exe::floatBits(2e+02f));                                       // 200.0 (0xCE386C)
    e.w32(m + 0x3C, ::game::exe::floatBits(6e+01f));                                       // 60.0 (0xCEB4B0)
    e.w32(m, ::game::exe::var::rdata::rdata_D00514);
    e.w32(m + 0x1C, 0); e.w32(m + 0x18, 0); e.w32(m + 0x20, 0);
    e.w8(m + 0x24, 0);
    e.w32(m + 0x28, 0); e.w32(m + 0x2C, 0);
    return m;
}

// ---------------------------------------------------------------- 00808200 BSP_SensorTableRow_Construct (7 cells of 0Ch)
constexpr u32 kEhVectorCtor = ::game::exe::fn::other::fn_BF7CD1;   // stdcall(p, size, n, ctor, dtor) ret 14h
template <class E> u32 sensor_row_construct_808200(E& e, u32 r) {
    call_v(e, kEhVectorCtor, 0, {r, 0xC, 7, ::game::exe::fn::scene::SensorEntryList_Construct, ::game::exe::fn::other::BSP_SensorEntryList_Destroy});
    e.w32(r + 0x54, 0); e.w32(r + 0x58, 0); e.w32(r + 0x5C, 0);
    return r;
}

// ---------------------------------------------------------------- 0095FFC0 BSP_VehicleClass_ConstructLandVehicle
constexpr u32 kVehicleClassConstructBase = ::game::exe::fn::other::BSP_VehicleClass_ConstructBase;
template <class E> u32 land_vehicle_class_construct_95ffc0(E& e, u32 p) {
    call_v(e, kVehicleClassConstructBase, p, {});
    e.w32(p, ::game::exe::var::rdata::rdata_D1AA18);
    e.w32(p + 0x6C, ::game::exe::var::rdata::rdata_D1AA14);
    for (u32 o : {0x138u, 0x140u, 0x144u, 0x148u, 0x14Cu}) e.w32(p + o, 0);
    return p;
}

// ---------------------------------------------------------------- 006F8A00 BSP_CommandClass_Cruise_Construct
constexpr u32 kCommandIdCounter = ::game::exe::var::data::data_E19A68, kCommandList = ::game::exe::var::data::data_E19A6C;
constexpr u32 kCommandListAppend = ::game::exe::fn::other::BSP_CommandList_Append;   // thiscall(list)(cmd) ret 4
template <class E> u32 command_cruise_construct_6f8a00(E& e, u32 p) {
    e.w32(p, ::game::exe::var::rdata::rdata_CFB378);
    const u32 id = e.r32(kCommandIdCounter) + 1;
    e.w32(kCommandIdCounter, id);
    e.w32(p + 4, id);
    call_v(e, kCommandListAppend, kCommandList, {p});
    e.w32(p, ::game::exe::var::rdata::rdata_CFB554);
    return p;
}

// ---------------------------------------------------------------- 00442AE0 BSP_Device_ApplyScaledDamage (dev)(f)
// Single player, owner unit of kind 5 played by the local player: f *= difficulty damage scale (GlobalConfig+4Ch
// table, index [game+6ACh]); then 0x87D730 ScaleDamageForPlayerUnit(dev, f).
constexpr u32 kUnitIsLocalPlayerRole = ::game::exe::fn::unit::isLocalPlayersRole;     // thiscall(u)(0) ret 4 -> al
constexpr u32 kGlobalConfigGet = ::game::exe::fn::score::settings;           // -> eax
constexpr u32 kConfigDamageScale = ::game::exe::fn::script::function_43F880;         // thiscall(cfg+4Ch)(idx) ret 4 -> float*
constexpr u32 kScaleDamageForPlayerUnit = ::game::exe::fn::other::BSP_UnitInstance_ScaleDamageForPlayerUnit;  // thiscall(dev)(f) ret 4
template <class R, class E> void device_apply_scaled_damage_442ae0(E& e, u32 d, u32 fb) {
    u32 f = x87copy(fb);                                                // 442B42 fld / 442B49 fstp
    if (e.r32(e.r32(kGame) + 0x1FE4) == 0) {                            // 442AEF
        const u32 u = e.r32(d + 0x3C);
        if ((call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) &&              // 442AFB
            (call_i(e, kUnitIsLocalPlayerRole, e.r32(d + 0x3C), {0}) & 0xFF)) {   // 442B06
            const u32 g = e.r32(kGame);
            const u32 idx = e.r32(g + 0x1FE4) != 0 ? 2u : e.r32(g + 0x6AC);   // 442B1C / 442B23
            const u32 cfg = call_i(e, kGlobalConfigGet, 0, {});         // 442B29
            const u32 p = call_i(e, kConfigDamageScale, cfg + 0x4C, {idx});   // 442B32
            f = bitsf(st<R>(ld<R>(e, p) * (R)fbits(fb)));               // 442B37 fld [eax]; fmul arg; fstp arg
        }
    }
    call_v(e, kScaleDamageForPlayerUnit, d, {f});                       // 442B4C
}

// ---------------------------------------------------------------- 009565A0 BSP_UnitSkill_ApplyLevel (sk)(lvl)
// sk is a sub-object (unit = sk - 344h); children chain from [sk-344h] via +44h get vt1C4(lvl) when kind 20h.
template <class E> void unit_skill_apply_level_9565a0(E& e, u32 sk, u32 lvl) {
    if (e.r8(sk - 0x32F) != 0) return;                                  // 9565A3
    e.w32(sk + 4, lvl);                                                 // 9565B9
    const u32 c = e.r32(sk + 0x350);
    if (c) call_v(e, vfn(e, c, 0x18), c, {lvl});                        // 9565C4
    for (u32 p = e.r32(sk - 0x344); p; p = e.r32(p + 0x44)) {           // 9565C6 / 9565EC
        if (call_i(e, vfn(e, p, 0x5C), p, {0x20}) & 0xFF) call_v(e, vfn(e, p, 0x1C4), p, {lvl});
    }
}

// ---------------------------------------------------------------- 00954580 entity_reset_impulse
constexpr u32 kMatrixCopy4x4X87 = ::game::exe::fn::other::BSP_Matrix_Copy4x4X87;   // thiscall(dst)(src) ret 4
constexpr u32 kZeroVec = ::game::exe::var::nowhere;            // global vec3 (zero)
template <class E> void entity_reset_impulse_954580(E& e, u32 s) {
    e.w8(s + 0x4D8, 0);
    call_v(e, kMatrixCopy4x4X87, s + 0x4E0, {s + 0x74});                // 954594
    for (u32 base : {0x4C0u, 0x4CCu}) {                                 // 954599.. / 9545ED..
        e.w32(s + base, e.r32(kZeroVec));
        e.w32(s + base + 4, e.r32(kZeroVec + 4));
        e.w32(s + base + 8, e.r32(kZeroVec + 8));
        const u32 dst = base == 0x4C0u ? 0x4A8u : 0x4B4u;
        e.w32(s + dst, x87copy(e.r32(s + base)));                       // fld / fstp copies
        e.w32(s + dst + 4, x87copy(e.r32(s + base + 4)));
        e.w32(s + dst + 8, x87copy(e.r32(s + base + 8)));
    }
    e.w32(s + 0x4DC, 0);
}

// ---------------------------------------------------------------- 006F8960 MoveTo_DefaultWords (cmd)(out[4]) -> eax
// Function-static {0, 0, 1, 1} (guard bit 0 of 0xE19A8C), copied to out.
template <class E> u32 moveto_default_words_6f8960(E& e, u32 out) {
    if (!(e.r32(::game::exe::var::data::data_E19A8C) & 1)) {                                       // 6F8965
        e.w32(::game::exe::var::data::data_E19A8C, e.r32(::game::exe::var::data::data_E19A8C) | 1);
        e.w32(::game::exe::var::data::data_E19A7C, 0); e.w32(::game::exe::var::data::data_E19A80, 0);
        e.w32(::game::exe::var::data::data_E19A84, 0x3F800000u); e.w32(::game::exe::var::data::data_E19A88, 0x3F800000u);
    }
    for (u32 i = 0; i < 4; ++i) e.w32(out + 4 * i, e.r32(::game::exe::var::data::data_E19A7C + 4 * i));
    return out;
}

// ---------------------------------------------------------------- 006F9070 BSP_CommandClass_Disband_Construct
template <class E> u32 command_disband_construct_6f9070(E& e, u32 p) {
    e.w32(p, ::game::exe::var::rdata::rdata_CFB378);
    const u32 id = e.r32(kCommandIdCounter) + 1;
    e.w32(kCommandIdCounter, id);
    e.w32(p + 4, id);
    call_v(e, kCommandListAppend, kCommandList, {p});
    e.w32(p, ::game::exe::var::rdata::rdata_CFB67C);
    return p;
}

// ---------------------------------------------------------------- 006BC690 BSP_AirOpsSlotRecord_Destruct
constexpr u32 kObserverRefDestruct = ::game::exe::fn::other::BSP_ObserverRef_Destruct_00653400, kObserverMemberCleanup = ::game::exe::fn::other::BSP_ObserverMember_Cleanup;
template <class E> u32 airops_slot_record_destruct_6bc690(E& e, u32 r) {
    e.w32(r, ::game::exe::vtable::PlanesSlot);
    call_v(e, kObserverRefDestruct, r + 0x38, {});
    return call_i(e, kObserverMemberCleanup, r + 0x14, {});
}

// ---------------------------------------------------------------- 006F5A50 BSP_CommandBuilding_RegisterInWorldLists
constexpr u32 kRegisterInParentEntityList = ::game::exe::fn::entity::enterWorld, kUnitListPushBack = ::game::exe::fn::list::append;   // thiscall(list)(ent) ret 4
template <class E> u32 command_building_register_6f5a50(E& e, u32 b) {
    call_v(e, kRegisterInParentEntityList, b, {});
    u32 r = 0;
    for (u32 off : {0x30u, 0x48u, 0x54u, 0x15Cu, 0x168u}) r = call_i(e, kUnitListPushBack, e.r32(b + 0x30) + off, {b});
    return r;
}

// ---------------------------------------------------------------- 006D3620 / 006DFFC0 detach from world lists
constexpr u32 kUnlinkFromParentList = ::game::exe::fn::entity::leaveWorld, kUnitListEraseNode = ::game::exe::fn::list::erase;   // thiscall(list)(node) ret 4
template <class E> void unit_list_erase_value(E& e, u32 u, u32 off) {
    const u32 list = e.r32(u + 0x30) + off;
    for (u32 n = e.r32(list + 4); n; n = e.r32(n + 4)) {
        if (e.r32(n + 8) == u) {
            call_v(e, kUnitListEraseNode, list, {n});
            return;
        }
    }
}
// memreview: a building that a script takes away (Kill of a yard, an airfield, a command building) is freed three steps later. Its hangars (forts, master +738h) and the
// paratroopers who took it (+48Ch) are things of their own and kept its address: the next hit on a hangar, the death of a man called through it.
template <class E> void forget_building(E& e, u32 u) {
    if (!e.r8(u + 0x5E)) return;                                        // it only changes its place in the world
    const auto forget = [&](u32 list, u32 owner) {                      // list: last node +4h; node: previous +4h, thing +8h
        for (u32 n = e.r32(e.r32(u + 0x30) + list + 4); n; n = e.r32(n + 4))
            if (const u32 place = e.r32(n + 8) + owner; e.r32(place) == u) e.w32(place, 0);
    };
    forget(0x15C, 0x738);                                               // forts
    forget(0x264, 0x48C);                                               // paratroopers
}
template <class E> void unit_detach_early_6d3620(E& e, u32 u) {
    forget_building(e, u);
    call_v(e, kUnlinkFromParentList, u, {});
    unit_list_erase_value(e, u, 0x30);
    unit_list_erase_value(e, u, 0x48);
}
template <class E> void unit_detach_mid_6dffc0(E& e, u32 u) {
    unit_detach_early_6d3620(e, u);                                     // 6DFFC3 (port)
    unit_list_erase_value(e, u, 0x54);
    unit_list_erase_value(e, u, 0x60);
}

// ---------------------------------------------------------------- 006EBFF0 BSP_MCatapult_FireIfReady -> al
constexpr u32 kGunFireIfReady = ::game::exe::fn::gun::fires;                 // thiscall(gun) -> al
constexpr u32 kCatapultFireMsgConstruct = ::game::exe::fn::network::SessionMessage_CATAPULT_FIRE_Construct;       // thiscall(msg)(launcher, f) ret 8 -> eax = msg
constexpr u32 kSessionOwnerBroadcast = ::game::exe::fn::unit::sendToOthers;          // thiscall(owner)(msg, 0) ret 8
template <class E> u32 catapult_fire_if_ready_6ebff0(E& e, u32 c) {
    const u32 r = call_i(e, kGunFireIfReady, c, {}) & 0xFF;             // 6EC00C
    if (r && e.r32(e.r32(kGame) + 0x1FE4) == 1) {                       // 6EC01C multiplayer host
        const u32 mark = e.local_mark();
        const u32 msg = e.local(0x28);
        const u32 m = call_i(e, kCatapultFireMsgConstruct, msg, {e.r32(c + 0x4A8), x87copy(e.r32(c + 0x48C))});
        call_v(e, kSessionOwnerBroadcast, c, {m, 0});                   // 6EC04C
        e.local_release(mark);
    }
    return r;
}

// ---------------------------------------------------------------- 0084B000 BSP_ProjectileHitMessage_Construct (m)(a, b, pv0, pv1)
constexpr u32 kSessionMessageConstructBase = ::game::exe::fn::message::construct;   // thiscall(m)(type) ret 4
template <class E> u32 projectile_hit_msg_construct_84b000(E& e, u32 m, u32 a, u32 b, u32 p0, u32 p1) {
    call_v(e, kSessionMessageConstructBase, m, {0xBA});
    e.w16(m + 0x18, 0);
    e.w8(m + 0x1A, 0);
    e.w32(m + 0x1C, a);
    e.w32(m, ::game::exe::var::rdata::rdata_D02D80);
    e.w32(m + 0x20, b);
    e.w32(m + 4, 1);
    for (u32 i = 0; i < 3; ++i) e.w32(m + 0x24 + 4 * i, x87copy(e.r32(p0 + 4 * i)));
    for (u32 i = 0; i < 3; ++i) e.w32(m + 0x30 + 4 * i, x87copy(e.r32(p1 + 4 * i)));
    e.w32(m + 4, 1);
    return m;
}

// ---------------------------------------------------------------- 006C1170 BSP_AirOps_SetSlotClassAndCount (ops)(slot, cls, n)
constexpr u32 kAirOpsStockAvailable = ::game::exe::fn::planes::stockOf;   // thiscall(ops)(out*, cls) ret 8
constexpr u32 kAirOpsPublishSlot = ::game::exe::fn::planes::publishSlot;      // thiscall(ops)(slot) ret 4
template <class E> void airops_set_slot_class_6c1170(E& e, u32 ops, u32 slot, u32 cls, u32 n) {
    const u32 r = slot * 0x58 + e.r32(ops + 0x4C);
    const u32 old = e.r32(r + 4);
    const u32 mark = e.local_mark();
    call_i(e, kAirOpsStockAvailable, ops, {e.local(8), cls});           // 6C1190 (result unused)
    e.local_release(mark);
    if (e.r32(r + 4) != cls) {                                          // 6C1195
        e.w32(r + 4, cls);
        e.w32(r + 0x10, cls ? e.r32(cls + 0x134) : 0u);
    }
    e.w32(r + 8, n);
    if (old != cls) call_v(e, kAirOpsPublishSlot, ops, {slot});         // 6C11C0
}

// ---------------------------------------------------------------- 006F2FB0 BSP_CommandBuilding_ReleasePadUnderLock (b)(unit, pad)
constexpr u32 kIatEnterCs = ::game::exe::var::imports::enterCriticalSection, kIatLeaveCs = ::game::exe::var::imports::leaveCriticalSection;
constexpr u32 kBuildingPadOccupant = ::game::exe::fn::ai::buildingPadOccupant;      // thiscall(pad) -> eax
constexpr u32 kReleaseUnitPads = ::game::exe::fn::other::BSP_CommandBuilding_ReleaseUnitPads;          // thiscall(b)(unit) ret 4
constexpr u32 kBuildingPadSetOccupant = ::game::exe::fn::buildingPad::setOccupant;   // thiscall(pad)(unit) ret 4
template <class E> void building_release_pad_6f2fb0(E& e, u32 b, u32 unit, u32 pad) {
    if (pad && call_i(e, kBuildingPadOccupant, pad, {}) == unit) return;   // 6F2FC3
    const u32 cs = e.r32(b + 0x764);
    call_v(e, e.r32(kIatEnterCs), 0, {cs});                             // 6F2FD4 EnterCriticalSection
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    call_v(e, kReleaseUnitPads, b, {unit});
    if (pad) call_v(e, kBuildingPadSetOccupant, pad, {unit});
    const u32 cs2 = e.r32(b + 0x764);                                   // 6F2FF3 reread
    e.w32(cs2 + 0x18, e.r32(cs2 + 0x18) - 1);
    call_v(e, e.r32(kIatLeaveCs), 0, {cs2});                            // 6F2FFE LeaveCriticalSection
}

// ---------------------------------------------------------------- 00747000 BSP_LandFort_Allocate (cls)(arg) -> eax
// operator_new == 0: the exe calls SetVehicleClass(0) and writes [0+354h] (crash) -- reproduced as is.
constexpr u32 kLandFortConstruct = ::game::exe::fn::other::BSP_LandFort_Construct;   // thiscall(p)(arg) ret 4 -> eax
constexpr u32 kUnitSetVehicleClass = ::game::exe::fn::unit::setVehicleClass; // thiscall(u)(cls) ret 4
template <class E> u32 landfort_allocate_747000(E& e, u32 cls, u32 arg) {
    u32 p = call_i(e, kOperatorNew, 0, {0x758});
    call_v(e, kMemset, 0, {p, 0, 0x758});
    p = p ? call_i(e, kLandFortConstruct, p, {arg}) : 0u;               // 74704D
    call_v(e, kUnitSetVehicleClass, p, {cls});                          // 747063
    e.w32(p + 0x354, cls);
    return p;
}

}  // namespace ue
