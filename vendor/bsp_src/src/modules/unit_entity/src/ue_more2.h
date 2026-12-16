// ue_more2.h - remaining unit_entity functions of the port, luot 2 (port_unit_entity_1211, 11/12/2026).
// CHUA THU trong game. Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone).
#pragma once
#include "ue_msg.h"

namespace ue {

constexpr u32 kProjectileBindOwner = ::game::exe::fn::shot::setOwner;       // thiscall(proj)(owner) ret 4
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;                   // cdecl(dst, src, n)
constexpr u32 kNativeStringResize = ::game::exe::fn::other::BSP_NativeString_Resize;       // thiscall(str)(n, keep) ret 8
constexpr u32 kRandomUniform = ::game::exe::fn::random::between;            // ECX = stream, (lo, hi) ret 8 -> st0
constexpr u32 kNamedClassBaseConstruct = ::game::exe::fn::other::NamedClassBase_Construct_00489E60, kNamedClassBaseDestroy = ::game::exe::fn::other::NamedClassBase_Destroy_00489E80;   // thiscall(p)

// ---------------------------------------------------------------- 004B1F90 BSP_WreckClass_Destruct
template <class E> u32 wreck_class_destruct_4b1f90(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CE72CC);
    for (u32 off : {0x38u, 0x34u}) {                                    // 4B1FB5 / 4B1FE3
        const u32 p = e.r32(s + off);
        if (p) {
            ref_release(e, p);
            e.w32(s + off, 0);
        }
    }
    return call_i(e, kNamedClassBaseDestroy, s, {});                    // 4B2012
}

// ---------------------------------------------------------------- 0047A800 BSP_VehicleVisualClass_ConstructFromVehicleClass (p)(vcls)
template <class E> u32 vehicle_visual_class_construct_47a800(E& e, u32 s, u32 vc) {
    call_v(e, kNamedClassBaseConstruct, s, {});
    e.w32(s, ::game::exe::var::rdata::rdata_CE6254);
    e.w32(s + 0x28, vc);
    const u32 name = e.r32(vc + 0x54);
    u32 n = 0;
    if (name) while (e.r8(name + n)) ++n;                               // 47A845 inline strlen
    call_v(e, kNativeStringResize, s + 4, {n, 0});                      // 47A85C
    const u32 buf = e.r32(s + 8);
    if (buf) call_v(e, kMemcpy, 0, {buf, name, e.r32(s + 4)});          // 47A86D
    return s;
}

// ---------------------------------------------------------------- 007C1FB0 BSP_Unit_LongestRackStickTime -> st0
template <class R, class E> float unit_longest_rack_stick_7c1fb0(E& e, u32 s) {
    float best = 0.0f;
    i32 n = 0;
    for (u32 p = e.r32(s + 0x48); p; p = e.r32(p + 0x44)) {             // 7C1FCA
        if (!(call_i(e, vfn(e, p, 0x5C), p, {0x25}) & 0xFF)) continue;
        const float v = (float)call_d(e, vfn(e, p, 0x1F8), p, {});      // 7C1FE5 fstp
        if (!(best > v)) best = v;                                      // 7C1FF1 fcompi; ja
        ++n;
    }
    const i32 k = n - 1 < 0 ? 0 : n - 1;                                // 7C2019 setl / sub / and
    const R prod = (R)((double)e.rf(e.r32(s + 0x538) + 0x1F4) * (double)k);   // 7C202F fimul (exact in double)
    return st<R>(prod + (R)best);                                       // 7C2033 fadd; fstp; fld
}

// ---------------------------------------------------------------- 00489F30 BSP_ClassEntity37_ConstructBase
constexpr u32 kSceneNodeConstruct = ::game::exe::fn::other::BSP_SceneNode_Construct, kSoldierGlobalsGet = ::game::exe::fn::scene::soldierSettings;
template <class R, class E> u32 class_entity37_construct_489f30(E& e, u32 s) {
    call_v(e, kSceneNodeConstruct, s, {});
    e.w32(s, ::game::exe::var::rdata::rdata_CE6490);
    e.w32(s + 0x10, ::game::exe::var::text::tH);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_CE646C);
    e.w32(s + 0x180, 0);
    e.w32(s + 0xC4, 0x37);
    const u32 g1 = call_i(e, kSoldierGlobalsGet, 0, {});                // 489F8A
    const u32 g2 = call_i(e, kSoldierGlobalsGet, 0, {});
    const float hi = st<R>(ld<R>(e, g1 + 0xC) * (R)0.25);               // 489FA2 fmul st(1), st(0) (0.25 exact)
    const float lo = st<R>((R)0.25 * -ld<R>(e, g2 + 0xC));              // 489FB7 fchs; fmulp
    const double r = call_d(e, kRandomUniform, 0, {bitsf(lo), bitsf(hi)});   // 489FC6 ECX = 0
    e.wf(s + 0x17C, (float)r);
    e.w8(s + 0x184, 0);
    return s;
}

// ---------------------------------------------------------------- 00815F30 BSP_UnitAiOrder_PushTurnLimit (o)(pt*, mode, a, b) ret 10h
template <class R, class E> void ai_order_push_turn_limit_815f30(E& e, u32 s, u32 pt, u32 mode, u32 a, u32 b) {
    e.w32(s + 4, 0x40000000u);                                          // 815F43 2.0f
    if (e.r8(s + 0x14) != 0) {
        const float dx = st<R>(ld<R>(e, s + 0x18) - ld<R>(e, pt));      // 815F4E
        const float dz = st<R>(ld<R>(e, s + 0x1C) - ld<R>(e, pt + 4));
        const float d2 = st<R>((R)dz * (R)dz + (R)dx * (R)dx);          // 815F67 (products kept in the register)
        if (d2 > 400.0f) {                                              // 815F7D fcompi 400.0; jbe
            e.w32(s + 0x24, x87copy(e.r32(s + 8)));
            e.w32(s + 0x28, x87copy(e.r32(s + 0xC)));
            e.w32(s + 0x2C, x87copy(e.r32(s + 0x10)));
            e.w8(s + 0x30, e.r8(s + 0x14));
            e.w32(s + 0x34, x87copy(e.r32(s + 0x18)));
            e.w32(s + 0x38, x87copy(e.r32(s + 0x1C)));
            e.w32(s + 0x3C, e.r32(s + 0x20));
            e.w32(s + 0xC, 0);
            e.w32(s + 0x10, ::game::exe::floatBits(1e+03f));                               // 1000.0f
            e.w32(s + 8, 0);
            e.w8(s + 0x14, 0);
            e.w32(s + 0x20, 0);
        }
    }
    e.w8(s + 0x14, 1);                                                  // 815FD9
    e.w32(s + 0x18, x87copy(e.r32(pt)));
    e.w32(s + 0x1C, x87copy(e.r32(pt + 4)));
    e.w32(s + 0x20, mode);
    const u32 cb = x87copy(e.r32(s + 8));
    const float c = fbits(cb);
    if (mode == 1) {                                                    // 815FED
        e.w32(s + 0xC, a);
        e.w32(s + 0x10, b);
        e.w32(s + 8, fbits(a) > c ? a : (c > fbits(b) ? b : cb));
    } else {                                                            // 816040 subss from -0.0f
        const u32 na = bitsf(-0.0f - fbits(a)), nb = bitsf(-0.0f - fbits(b));
        e.w32(s + 0xC, na);
        e.w32(s + 0x10, nb);
        e.w32(s + 8, fbits(nb) > c ? nb : (c > fbits(na) ? na : cb));
    }
}

// ---------------------------------------------------------------- 00455F50 BSP_EntityTrack_FindNearestAction (t)(f) ret 4 -> eax
// std::list at +108h (head node [+10Ch]); iterator stored in +114h/+118h. Nearest by |[[node+8]+4] - f| (< 9999).
// No candidate -> returns the argument bits (ebp keeps the argument), as the exe does.
template <class R, class E> u32 track_find_nearest_action_455f50(E& e, u32 s, u32 f) {
    const u32 lst = s + 0x108;
    const u32 head = e.r32(s + 0x10C);
    if (e.r32(head) == head) return 0;                                  // 455F72
    u32 res = f;
    float best = 9999.0f;                                               // [CE4C04]
    e.w32(s + 0x114, lst);
    e.w32(s + 0x118, e.r32(e.r32(lst + 4)));
    for (;;) {
        const u32 node = e.r32(s + 0x118);
        if (node == e.r32(lst + 4)) break;                              // 455FBB
        const u32 act = e.r32(node + 8);
        const float d = std::fabs(st<R>(ld<R>(e, act + 4) - (R)fbits(f)));   // 455FF4 fsub; fstp; fabs; fstp
        if (best > d) {                                                 // 45600D fcompi; jbe
            res = act;
            best = d;
        }
        e.w32(s + 0x118, e.r32(node));                                  // 4560B8
    }
    return res;
}

// ---------------------------------------------------------------- 00954000 BSP_Unit_AssignRoleOwnerDeviceSet2346 (u)(msg) ret 4
constexpr u32 kGunSelectFireMode = ::game::exe::fn::gun::selectMode;        // thiscall(gun)(0, 0) ret 8
constexpr u32 kGunReleasePlayerControl = ::game::exe::fn::weapons::BSP_Gun_ReleasePlayerControl;  // thiscall(gun)
template <class E> void assign_role_device_set2346_954000(E& e, u32 s, u32 m) {
    const bool take = e.r32(m + 0x2C) == 1;
    for (u32 p = e.r32(s + 0x48); p; p = e.r32(p + 0x44)) {
        if (!(call_i(e, vfn(e, p, 0x5C), p, {0x20}) & 0xFF)) continue;
        const u32 k = e.r32(e.r32(p + 0x3F4) + 0x80);
        if (k != 2 && k != 3 && k != 4 && k != 6) continue;
        if (take) {
            call_v(e, vfn(e, p, 0x154), p, {0, e.r32(m + 0x28)});       // 954056
            if (e.r32(e.r32(p + 0x3F4) + 0x80) == 6) call_v(e, kGunSelectFireMode, p, {0, 0});
        } else {
            call_v(e, kGunReleasePlayerControl, p, {});                 // 9540B3
        }
    }
}

// ---------------------------------------------------------------- 0084F750 stationary_apply_class (s)(cls) ret 4
template <class E> void stationary_apply_class_84f750(E& e, u32 s, u32 c) {
    call_v(e, vfn(e, c, 0x10), c, {});
    e.w32(s + 0x178, e.r32(c + 0x18));
    e.w32(s + 0x17C, x87copy(e.r32(c + 0x20)));
    e.w32(s + 0x180, x87copy(e.r32(c + 0x24)));
    const u32 nw = e.r32(c + 0x28), old = e.r32(s + 0x184);
    if (old != nw) {
        e.w32(s + 0x184, nw);
        if (nw) ref_add(e, nw);
        if (old) ref_release(e, old);
    }
    e.w32(s + 0x188, x87copy(e.r32(c + 0x2C)));
    e.w32(s + 0x18C, x87copy(e.r32(c + 0x30)));
    e.w32(s + 0x190, x87copy(e.r32(c + 0x34)));
    e.w32(s + 0x194, e.r32(c + 0x38));
}

// ---------------------------------------------------------------- 009555A0 BSP_Owner_RegisterProjectile (owner)(proj) ret 4
template <class E> void owner_register_projectile_9555a0(E& e, u32 o, u32 p) {
    if (o) call_i(e, vfn(e, o, 0x5C), o, {0xF});                       // 9555AF (result unused)
    call_v(e, kProjectileBindOwner, p, {o});                            // 9555B8
    e.w32(p + 0x14, call_i(e, vfn(e, o + 0x170, 0), o + 0x170, {}));   // 9555CB
    e.w32(p + 0x18, e.r32(o + 0x54));
    u32 r = call_i(e, vfn(e, o, 0x114), o, {});                         // 9555E0
    if (!r) {
        if (!(call_i(e, vfn(e, o, 0x5C), o, {0xF}) & 0xFF)) return;
        const u32 c = e.r32(o + 0x9D4);
        if (!c) return;
        r = call_i(e, vfn(e, c, 0x114), c, {});
        if (!r) return;
    }
    const u32 idx = e.r32(e.r32(p + 4) + 8);                            // 95560D
    e.w32(r + idx * 4 + 0x1D0, e.r32(::game::exe::var::gameTime));
}

// ---------------------------------------------------------------- 006CEFF0 BSP_AirOpsSiteOccupants_OnNotify (occ)(src) ret 4
constexpr u32 kPtrVectorRemove = ::game::exe::fn::planes::function_6CED40;   // ECX = begin, EDX = end, (const T* v) ret 4 -> eax = new end
template <class E> void airops_site_occupants_notify_6ceff0(E& e, u32 s, u32 src) {
    const u32 o = call_i(e, vfn(e, src, 4), src, {});                   // 6CEFFE
    e.call(kObserverUnregisterPair, o, nullptr, 0, RET_VOID, s);        // 6CF006
    const u32 mark = e.local_mark();
    const u32 v = e.local(4);                                           // the argument slot [esp+10h]
    e.w32(v, o);
    const u32 beg = e.r32(s + 0x14);
    const u32 ne = e.call(kPtrVectorRemove, beg, &v, 1, RET_EAX, beg + e.r32(s + 0x18) * 4).eax;   // 6CF01D
    e.local_release(mark);
    const u32 end = e.r32(s + 0x14) + e.r32(s + 0x18) * 4;              // 6CF022 erase(ne, end): nothing after end
    e.w32(s + 0x18, e.r32(s + 0x18) - (u32)((i32)(end - ne) >> 2));    // 6CF057 sar 2
}

// ---------------------------------------------------------------- 0080E000 BSP_UnitAiOrderSlot_Step (o)(dt) ret 4
template <class R, class E> void ai_order_slot_step_80e000(E& e, u32 s, u32 dtb) {
    const float t = e.rf(s + 4);
    if (!(t < 0.0f || t != t)) {                                        // 80E011 comiss; jb
        const float t2 = st<R>((R)t - (R)fbits(dtb));                   // 80E01E
        e.wf(s + 4, t2);
        if (0.0f > t2) {                                                // 80E02D fcomi; jbe
            e.w32(s + 0xC, 0); e.w32(s + 0x10, ::game::exe::floatBits(1e+03f)); e.w32(s + 8, 0);
            e.w8(s + 0x14, 0); e.w32(s + 0x20, 0);
            e.w32(s + 0x28, 0); e.w32(s + 0x2C, ::game::exe::floatBits(1e+03f)); e.w32(s + 0x24, 0);
            e.w8(s + 0x30, 0); e.w32(s + 0x3C, 0);
        }
    }
    const float step = st<R>((R)fbits(dtb) * (R)50.0);                  // 80E069
    const u32 tgtb = x87copy(e.r32(s + 8));
    const float tgt = fbits(tgtb), cur = e.rf(s);
    const float d = st<R>((R)tgt - (R)cur);                             // 80E089
    if (!(d < 0.0f || d != d)) {                                        // 80E095 fcomi 0; jb
        if (d > step) e.wf(s, st<R>((R)cur + (R)step));
        else e.w32(s, tgtb);
    } else {
        if (-d > step) e.wf(s, st<R>((R)cur - (R)step));                // 80E0C4 fchs
        else e.w32(s, tgtb);
    }
}

// ---------------------------------------------------------------- 00924F90 BSP_EntitySetParent (ent)(parent) ret 4
constexpr u32 kAdjustWorldListCounters = ::game::exe::fn::scene::EntityAdjustWorldListCounters;   // thiscall(ent)(a, b) ret 8
constexpr u32 kUnlinkFromSiblingChain = ::game::exe::fn::scene::Entity_UnlinkFromSiblingChain;    // thiscall(list)(ent) ret 4
template <class E> void entity_set_parent_924f90(E& e, u32 s, u32 p) {
    if (e.r32(s + 0x3C) == p) return;
    const u32 b8 = e.r32(s + 0xB8), b4 = e.r32(s + 0xB4);
    if (b8 || b4) call_v(e, kAdjustWorldListCounters, s, {0u - b8, 0u - b4});   // 924FC3
    const u32 cur = e.r32(s + 0x3C);
    call_v(e, kUnlinkFromSiblingChain, cur ? cur + 0x48 : e.r32(e.r32(s + 0x30) + 8), {s});   // 924FDB
    e.w32(s + 0x3C, p);
    const u32 L = p ? p + 0x48 : e.r32(e.r32(s + 0x30) + 8);            // {head, tail, count}
    if (e.r32(L + 8)) e.w32(e.r32(L + 4) + 0x44, s);
    else e.w32(L, s);
    e.w32(s + 0x40, e.r32(L + 4));
    e.w32(L + 4, s);
    e.w32(s + 0x44, 0);
    e.w32(L + 8, e.r32(L + 8) + 1);
    if (b8 || b4) call_v(e, kAdjustWorldListCounters, s, {b8, b4});     // 92503C
}

// ---------------------------------------------------------------- 0077EED0 BSP_UnitOwnerEntity_Construct (p)(arg) ret 4
constexpr u32 kGameEntityConstruct = ::game::exe::fn::units::constructEntity;       // thiscall(p)(1, arg) ret 8
constexpr u32 kListBuyHead77b960 = ::game::exe::fn::other::STL_List_BuyHeadNode_0077b960, kListBuyHead77b940 = ::game::exe::fn::other::STL_List_BuyHeadNode_0077b940;
constexpr u32 kNetEntityAddPeerHolder = ::game::exe::fn::network::BSP_NetEntity_AddPeerHolder;    // thiscall(p)(0) ret 4
template <class E> u32 unit_owner_entity_construct_77eed0(E& e, u32 s, u32 arg) {
    call_v(e, kGameEntityConstruct, s, {1, arg});
    const u32 d = s + 0x1E4;
    e.w32(d, ::game::exe::var::rdata::rdata_D03D98);
    call_v(e, kEhVectorCtor, 0, {d + 4, 0x34, 3, ::game::exe::fn::other::BSP_ReconDetection_Construct, ::game::exe::fn::other::BSP_ReconDetectionRecord_Destruct});  // 77EF22
    e.w32(d + 0x30, d); e.w32(d + 0x34, 0);
    e.w32(d + 0x64, d); e.w32(d + 0x68, 1);
    e.w32(d + 0x98, d); e.w32(d + 0x9C, 2);
    e.w32(d, ::game::exe::var::rdata::rdata_D03E54);
    e.w32(s, ::game::exe::var::rdata::rdata_D03E80); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D03E68); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D03E60); e.w32(s + 0x170, ::game::exe::var::rdata::rdata_D03E5C);
    e.w32(s + 0x284, 0); e.w8(s + 0x288, 0); e.w32(s + 0x28C, 0); e.w32(s + 0x294, 0);
    e.w32(s + 0x29C, call_i(e, kListBuyHead77b960, s + 0x298, {}));    // 77EF91
    e.w32(s + 0x2A0, 0);
    e.w32(s + 0x2A8, call_i(e, kListBuyHead77b940, s + 0x2A4, {}));    // 77EFA9
    e.w32(s + 0x2AC, 0);
    e.w32(s + 0x2B4, 0); e.w32(s + 0x2B8, 0); e.w32(s + 0x2BC, 0); e.w32(s + 0x2C4, 0);
    e.w8(s + 0x2C0, 1);
    e.w32(s + 0x2B0, ::game::exe::vtable::TargetWatcher);
    e.w16(s + 0x2C8, 0);
    const u32 neg1e10 = 0xD01502F9u;                                    // [CE4ADC] -1e10
    e.w32(s + 0x2E8, ~0u); e.w32(s + 0x2EC, ~0u); e.w32(s + 0x308, 0); e.w32(s + 0x30C, ~0u);
    e.w32(s + 0xC4, 2); e.w32(s + 0x2D8, ~0u); e.w32(s + 0x2E4, neg1e10);
    e.w32(s + 0x2CC, 0x13); e.w32(s + 0x2D0, 2);
    e.w32(s + 0x2F8, 0); e.w32(s + 0x2F4, 0); e.w8(s + 0x2F0, 0); e.w32(s + 0x2FC, 0);
    e.w32(s + 0x300, neg1e10);
    if (e.r32(e.r32(kGame) + 0x1FE4) == 2 && e.r8(::game::exe::var::unitLife::deathsAreSent) == 0) call_v(e, kNetEntityAddPeerHolder, s, {0});   // 77F072
    return s;
}

// ---------------------------------------------------------------- 0074EF20 BSP_LeakManager_WriteZones (m)(writer) ret 4
// writer vt4 = begin(key), vtC = put(key, value), vt8 = end; key / value = 8-byte variant {tag, data} by value
// (tag 0 = const char*, 1 = int, 2 = float, 3 = bool: only the low byte of data is written, upper bytes = stack).
template <class E> void leak_manager_write_zones_74ef20(E& e, u32 s, u32 w) {
    call_v(e, vfn(e, w, 4), w, {0, ::game::exe::var::text::leak});
    for (i32 i = 0; i < (i32)e.r32(s + 0x14); ++i)
        call_v(e, vfn(e, w, 0xC), w, {1, (u32)i, 2, e.r32(e.r32(s + 0x18) + 4 * (u32)i)});
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 4), w, {0, ::game::exe::var::text::water});
    for (i32 i = 0; i < (i32)e.r32(s + 0x14); ++i)
        call_v(e, vfn(e, w, 0xC), w, {1, (u32)i, 2, e.r32(e.r32(s + 0x1C) + 4 * (u32)i)});
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::isWater, 3, (u32)e.r8(s + 0x24)});
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::sumForces, 2, e.r32(s + 0x28)});
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::text::sumLeaks, 2, e.r32(s + 0x2C)});
}

// ---------------------------------------------------------------- 004E7F90 BSP_Entity5C_Construct (p)(arg) ret 4
constexpr u32 kTickRegistrationConstruct = ::game::exe::fn::step::construct;   // thiscall(reg)(owner, 0) ret 8
template <class E> u32 entity5c_construct_4e7f90(E& e, u32 s, u32 arg) {
    call_v(e, kGameEntityConstruct, s, {0, arg});
    call_v(e, kTickRegistrationConstruct, s + 0x1E4, {s, 0});
    e.w32(s, ::game::exe::var::rdata::rdata_CE8D68); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_CE8D4C); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_CE8D44); e.w32(s + 0x170, ::game::exe::var::rdata::rdata_CE8D40);
    e.w32(s + 0x1E4, ::game::exe::var::rdata::rdata_CE8D28);
    e.w32(s + 0x220, 0); e.w32(s + 0x224, 0);
    e.w32(s + 0xC4, 0x5C);
    return s;
}

// ---------------------------------------------------------------- 00A02180 BSP_UnitList_MinSpeed (vec) -> st0
template <class E> float unit_list_min_speed_a02180(E& e, u32 v) {
    float best = 1e10f;                                                 // [CE4970]
    for (u32 it = e.r32(v + 4); it != e.r32(v + 8); it += 4) {
        const u32 u = e.r32(it);
        float x = 0.0f;
        if (call_i(e, vfn(e, u, 0x18), u, {6}) & 0xFF) x = e.rf(u + 0x500);          // A021C9
        else if (call_i(e, vfn(e, u, 0x18), u, {0xF}) & 0xFF) x = e.rf(u + 0x188);   // A021E2
        if (!(x > best)) best = x;                                      // A02203 fcompi; ja (movss bits)
    }
    return best;
}

// ---------------------------------------------------------------- 00812FA0 BSP_UnitOrderRing_BackfillOrder (ring)(a, b, flag, n) ret 10h
template <class E> void order_ring_backfill_812fa0(E& e, u32 s, u32 a, u32 b, u32 flag, u32 n) {
    const i32 g = (i32)e.r32(::game::exe::var::helmDelay);
    const i32 k = g < (i32)n ? g : (i32)n;                              // 812FB4 cmovl
    const u32 head = e.r32(s + 0x144);
    i32 i = (i32)head - k;
    if (i < 0) i += 10;
    const u8 c = (u8)flag;
    auto put = [&](i32 j) {
        const u32 r = s + ((u32)j << 5);
        e.w32(r, a); e.w32(r + 4, b); e.w8(r + 0x1C, c); e.w8(r + 8, 0);
    };
    if ((u32)i != head) {
        do {
            put(i);
            if (++i >= 10) i = 0;
        } while ((u32)i != e.r32(s + 0x144));
    }
    put(i);
}

// ---------------------------------------------------------------- 006C88D0 BSP_AirOpsCallbackList8888_OnNotify (lst)(src) ret 4
constexpr u32 kListIterRemove6c8750 = ::game::exe::fn::other::STL_ListIter_Remove_006c8750;   // ECX = out iter pair, EDX = &value, (list, first, list, head) ret 10h
constexpr u32 kListErase6c7030 = ::game::exe::fn::planes::function_6C7030;        // thiscall(list)(out*, lo, hi, list, head) ret 14h
template <class E> void airops_callback_list_notify_6c88d0(E& e, u32 s, u32 src) {
    const u32 o = call_i(e, vfn(e, src, 4), src, {});
    e.call(kObserverUnregisterPair, o, nullptr, 0, RET_VOID, s);
    const u32 mark = e.local_mark();
    const u32 it = e.local(8), val = e.local(4);
    const u32 L = s + 0x14;
    const u32 head = e.r32(s + 0x18);
    e.w32(val, o);
    const u32 a1[4] = {L, e.r32(head), L, head};
    e.call(kListIterRemove6c8750, it, a1, 4, RET_VOID, val);            // 6C8907
    call_v(e, kListErase6c7030, L, {it, e.r32(it), e.r32(it + 4), L, e.r32(s + 0x18)});   // 6C8922
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00811AB0 BSP_UnitInstance_RunShiftedControllerUpdate (sub)(dt) ret 4
// ECX = unit + 310h. x = [+30h] > 1 scales dt; the argument slot is then reused for [unit+308h].
constexpr u32 kUpdatePoseFromBody = ::game::exe::fn::other::BSP_UnitController_UpdatePoseFromBody;   // thiscall(ctrl)(dt) ret 4
template <class R, class E> void run_shifted_controller_update_811ab0(E& e, u32 s, u32 dtb) {
    const float k = e.rf(s + 0x30);
    float dt = fbits(dtb);
    u32 dtbits = dtb;
    if (k > 1.0f) { dt = st<R>((R)k * (R)dt); dtbits = bitsf(dt); }   // 811AC8
    call_v(e, kMatrixCopy4x4X87, s - 0x29C, {s + 0x364});               // 811AE2
    call_v(e, kUpdatePoseFromBody, e.r32(s + 0xD08), {x87copy(dtbits)});   // 811AF5
    const u32 u = s - 0x310;
    call_v(e, vfn(e, u, 0xD8), u, {});                                  // 811B0E
    const float x = e.rf(u + 0x308);
    if (x != 0.0f) {                                                    // 811B1B ucomiss; lahf; test 44h; jnp
        if ((R)e.rf(::game::exe::var::gameTime) + (R)2.0 > (R)x) e.w32(s - 0x18, 0);      // 811B2B fadd 2.0; fcompi
    }
}

// ---------------------------------------------------------------- 004F2660 BSP_LandConvoy_Destruct
constexpr u32 kTrafficRecordDestruct = ::game::exe::fn::other::BSP_TrafficRecord_Destruct, kUnitTickElementDestruct = ::game::exe::fn::other::BSP_UnitTickElement_Destruct, kUnitOwnerEntityDestruct = ::game::exe::fn::other::BSP_UnitOwnerEntity_Destruct;
template <class E> u32 land_convoy_destruct_4f2660(E& e, u32 s) {
    const u32 p = e.r32(s + 0x398);
    if (p) call_v(e, kFree, 0, {p});
    e.w32(s + 0x398, 0); e.w32(s + 0x39C, 0); e.w32(s + 0x3A0, 0);
    call_v(e, kTrafficRecordDestruct, s ? s + 0x344 : 0u, {});
    call_v(e, kUnitTickElementDestruct, s ? s + 0x310 : 0u, {});
    return call_i(e, kUnitOwnerEntityDestruct, s, {});
}

// ---------------------------------------------------------------- 006BCFD0 BSP_AirOpsBlock_ReadQueueRecord (blk)(idx, out*) ret 8 -> al
constexpr u32 kVector20At = ::game::exe::fn::shared::function_6BA7B0;   // thiscall(vec)(i) ret 4 -> eax = &rec (14h bytes)
template <class E> u32 airops_read_queue_record_6bcfd0(E& e, u32 b, u32 idx, u32 out) {
    const u32 cs = e.r32(b + 8);
    if (cs) {
        call_v(e, e.r32(kIatEnterCs), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    u32 ok = 0;
    const u32 beg = e.r32(b + 0xA8);
    if ((i32)idx >= 0 && beg && idx < (u32)((i32)(e.r32(b + 0xAC) - beg) / 20)) {   // 6BD007 /20 (trunc)
        const u32 r = call_i(e, kVector20At, b + 0xA4, {idx});
        const u32 x4 = e.r32(r + 4), x8 = e.r32(r + 8), x10 = e.r32(r + 0x10);
        const u8 cD = e.r8(r + 0xD), cC = e.r8(r + 0xC);
        e.w16(out, e.r16(e.r32(r) + 0x174));
        e.w32(out + 4, x4); e.w32(out + 8, x8);
        e.w8(out + 0xC, cD); e.w8(out + 0xD, cC);                       // bytes swapped as in the exe
        e.w32(out + 0x10, x10);
        ok = 1;
    }
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(kIatLeaveCs), 0, {cs});
    }
    return ok;
}

// ---------------------------------------------------------------- 006E25A0 BSP_ProjectileShot_Destruct
constexpr u32 kObserverMember9348Destruct = ::game::exe::fn::director::destructTargetWatcher;
template <class E> void projectile_shot_destruct_6e25a0(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::ShotPart);
    call_v(e, kObserverMember9348Destruct, s + 0xB4, {});
    call_v(e, kObserverMember9348Destruct, s + 0x98, {});
    for (u32 off : {0x28u, 0x24u}) {
        const u32 p = e.r32(s + off);
        if (p) { ref_release(e, p); e.w32(s + off, 0); }
    }
}

// ---------------------------------------------------------------- 00955970 BSP_Entity_RefreshSceneNodeMatrix
template <class E> void entity_refresh_scene_node_matrix_955970(E& e, u32 s) {
    const u32 node = e.r32(s + 0x4A4);
    if (!node) return;
    if (e.r32(s + 0x3C)) {                                              // 955986 parented: world pose
        if (e.r8(s + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, s, {});
        call_v(e, vfn(e, node, 0x34), node, {s + 0xCC});
        return;
    }
    if (call_i(e, vfn(e, s, 0x8C), s, {}) & 0xFF) {                     // 9559BE
        const u32 mark = e.local_mark();
        const u32 A = e.local(0x40), B = e.local(0x40), C = e.local(0x40);
        for (u32 i = 0; i < 16; ++i) e.w32(A + 4 * i, e.r32(s + 0x74 + 4 * i));   // rep movsd
        const u32 m = call_i(e, vfn(e, s, 0x90), s, {C});               // 9559F0
        const u32 r = call_i(e, kMatrixMultiply4x4, m, {B, A});         // 9559F4
        call_v(e, kMatrixCopy4x4X87, A, {r});                           // 9559FE
        call_v(e, vfn(e, node, 0x38), node, {A});
        e.local_release(mark);
    } else {
        call_v(e, vfn(e, node, 0x38), node, {s + 0x74});                // 955A2E
    }
}

// ---------------------------------------------------------------- 00878F80 BSP_UnitTickableEntity_ReleaseSceneNodes (recursive)
template <class E> void release_scene_nodes_878f80(E& e, u32 s) {
    for (u32 i = 0;; ++i) {
        const u32 beg = e.r32(s + 0x380);
        if (!beg || i >= (u32)((i32)(e.r32(s + 0x384) - beg) >> 2)) break;
        const u32 slot = beg + 4 * i;
        const u32 p = e.r32(slot);
        if (p) {
            call_v(e, vfn(e, p, 4), p, {1});                            // 878FD8 deleting destructor
            e.w32(slot, 0);
        }
    }
    const u32 end = e.r32(s + 0x384), beg = e.r32(s + 0x380);           // 878FE5 erase(begin, end)
    if (beg != end) e.w32(s + 0x384, beg + (u32)((i32)(e.r32(s + 0x384) - end) >> 2) * 4);
    for (u32 c = e.r32(s + 0x48); c; c = e.r32(c + 0x44))               // 879038 children of kind 4
        if (call_i(e, vfn(e, c, 0x5C), c, {4}) & 0xFF) release_scene_nodes_878f80(e, c);
}

// ---------------------------------------------------------------- 00803F30 BSP_Unit_MaxSensorRangeAgainst (u) EDX = target -> st0
template <class E> float unit_max_sensor_range_803f30(E& e, u32 s, u32 tgt) {
    const u32 tbl = e.r32(e.r32(s + 0x538) + 0xB4);
    if (!tbl) return 0.0f;                                              // 803F59 fldz
    const u32 a = call_i(e, vfn(e, tgt + 0x1E4, 4), tgt + 0x1E4, {});   // 803F6D
    const u32 b = call_i(e, vfn(e, s + 0x1E4, 4), s + 0x1E4, {});       // 803F80
    const u32 row = tbl + (a + b * 8) * 12 + 8;
    const u32 beg = e.r32(row), end = beg + e.r32(row + 4) * 28;
    u32 best = 0;                                                       // 0.0f
    for (u32 p = beg; p != end; p += 0x1C) {
        const u32 v = x87copy(e.r32(p));                                // 803FA2 fld / fstp
        if (fbits(v) > fbits(best)) best = v;                           // 803FB0 fcompi; jbe
    }
    return fbits(best);
}

// ---------------------------------------------------------------- 0081C0A0 BSP_Unit_DisplayNameStatic (u) -> char*
// Function-static NativeString {len F8752C, ptr F87530} (guard bit 0 of F87534, atexit CDE2B0); "" = F87528.
constexpr u32 kAtexit = ::game::exe::fn::scene::atEnd;   // cdecl(fn)
template <class E> u32 unit_display_name_static_81c0a0(E& e, u32 s) {
    if (!(e.r32(::game::exe::var::data::data_F87534) & 1)) {
        e.w32(::game::exe::var::data::data_F87534, e.r32(::game::exe::var::data::data_F87534) | 1);
        e.w32(::game::exe::var::data::data_F8752C, 0); e.w32(::game::exe::var::data::data_F87530, 0);
        call_v(e, kAtexit, 0, {::game::exe::fn::mixed::function_CDE2B0});
    }
    u32 name;
    if (e.r32(s + 0x15C) != 0) {
        name = e.r32(s + 0x160);
        if (!name) name = ::game::exe::var::data::data_F87528;
    } else {
        name = e.r32(e.r32(s + 0x538) + 0x54);
    }
    u32 n = 0;
    if (name) while (e.r8(name + n)) ++n;
    call_v(e, kNativeStringResize, ::game::exe::var::data::data_F8752C, {n, 0});
    const u32 p = e.r32(::game::exe::var::data::data_F87530);
    if (!p) return ::game::exe::var::data::data_F87528;
    call_v(e, kMemcpy, 0, {p, name, e.r32(::game::exe::var::data::data_F8752C)});
    const u32 q = e.r32(::game::exe::var::data::data_F87530);
    return q ? q : ::game::exe::var::data::data_F87528;
}

// ---------------------------------------------------------------- 0095DA00 BSP_UnitInstance_AddDamage (u)(f) ret 4
template <class R, class E> void unit_add_damage_95da00(E& e, u32 s, u32 fb) {
    if (e.r32(s + 0x71C) != 0 && e.rf(s + 0x728) > 0.0f) return;      // 95DA14 comiss; ja
    u32 f = x87copy(fb);
    if (e.r32(e.r32(kGame) + 0x1FE4) == 0 && (call_i(e, kUnitIsLocalPlayerRole, s, {0}) & 0xFF)) {
        const u32 g = e.r32(kGame);
        const u32 idx = e.r32(g + 0x1FE4) != 0 ? 2u : e.r32(g + 0x6AC);
        const u32 cfg = call_i(e, kGlobalConfigGet, 0, {});
        const u32 beg = e.r32(cfg + 0x50);
        if (!beg || idx >= (u32)((i32)(e.r32(cfg + 0x54) - beg) >> 2)) invalid_param(e);
        f = bitsf(st<R>(ld<R>(e, e.r32(cfg + 0x50) + 4 * idx) * (R)fbits(fb)));   // 95DA76
    }
    call_v(e, kScaleDamageForPlayerUnit, s, {f});
}

// ---------------------------------------------------------------- 006E7B00 BSP_ProjectileTickableEntity_Construct
constexpr u32 kProjectileShotBaseConstruct = ::game::exe::fn::other::BSP_ProjectileShotBase_Construct;
template <class E> u32 projectile_tickable_construct_6e7b00(E& e, u32 s) {
    call_v(e, kSceneNodeConstruct, s, {});
    call_v(e, kProjectileShotBaseConstruct, s + 0x170, {});
    call_v(e, kTickRegistrationConstruct, s + 0x244, {s, 0});
    e.w32(s, ::game::exe::var::rdata::rdata_CF9DF0); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_CF9DD8); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_CF9DD0);
    e.w32(s + 0x170, ::game::exe::var::rdata::rdata_CF9D90); e.w32(s + 0x244, ::game::exe::var::rdata::rdata_CF9D78);
    e.w32(s + 0xC4, 0x29);
    e.w32(s + 0x23C, s);
    e.wf(s + 0x27C, (float)call_d(e, kRandomUniform, 0, {0, ::game::exe::floatBits(0.1f)}));   // [D7A2F0] 0.1f
    return s;
}

// ---------------------------------------------------------------- 00929E50 BSP_TickableGameEntity_Construct
constexpr u32 kCollisionNodeInitFields = ::game::exe::fn::app::BSP_CollisionNode_InitFields;
constexpr u32 kTickableEntityListHead = ::game::exe::var::data::data_F89AD8;   // most recent TickableGameEntity (back-linked at +340h / +344h)
template <class E> u32 tickable_entity_construct_929e50(E& e, u32 s) {
    call_v(e, kSceneNodeConstruct, s, {});
    call_v(e, kTickRegistrationConstruct, s + 0x170, {s, 0});
    e.w32(s + 0x1A4, ::game::exe::var::rdata::rdata_CE89DC);
    e.w32(s + 0x1C0, s ? s + 0x1C4 : 0u);
    for (u32 i = 0; i < 3; ++i) e.w32(s + 0x1B4 + 4 * i, e.r32(kZeroVec + 4 * i));   // movss copies
    for (u32 i = 0; i < 3; ++i) e.w32(s + 0x1A8 + 4 * i, x87copy(e.r32(s + 0x1B4 + 4 * i)));
    e.w32(s + 0x1C4, ::game::exe::vtable::Node);
    call_v(e, kCollisionNodeInitFields, s + 0x1C4, {});
    e.w32(s + 0x1C4 + 0x4C, s);
    e.w32(s, ::game::exe::var::rdata::rdata_D19500); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D194E4); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D194DC);
    e.w32(s + 0x170, ::game::exe::var::rdata::rdata_D194C4); e.w32(s + 0x1A4, ::game::exe::var::rdata::rdata_D194B8); e.w32(s + 0x1C4, ::game::exe::var::text::eN_D194A8);
    for (u32 o = 0x324; o <= 0x338; o += 4) e.w32(s + o, 0);
    e.w32(s + 0x388, ::game::exe::floatBits(6e+01f));                                      // [CEB4B0] 60.0f
    e.w32(s + 0xC4, 0x58);
    e.w32(s + 0x354, 0); e.w32(s + 0x350, 0); e.w32(s + 0x34C, 0);
    e.w8(s + 0x384, 0); e.w8(s + 0x385, 0);
    e.w32(s + 0x38C, 0);
    e.w32(s + 0x340, e.r32(kTickableEntityListHead));
    e.w32(s + 0x344, 0);
    const u32 h = e.r32(kTickableEntityListHead);
    if (h) e.w32(h + 0x344, s);
    e.w32(kTickableEntityListHead, s);
    return s;
}

// ---------------------------------------------------------------- 006F3FE0 BSP_GarrisonVector_Reserve (vec)(n) ret 4
// vec {data, size, cap}, element 64h: CopyConstruct into the new buffer, destroy the old elements, free.
constexpr u32 kGarrisonEntryCopyConstruct = ::game::exe::fn::other::BSP_GarrisonEntry_CopyConstruct;   // thiscall(dst)(src) ret 4
template <class E> void garrison_vector_reserve_6f3fe0(E& e, u32 v, u32 n) {
    if ((i32)n < 1) n = 1;
    if ((i32)e.r32(v + 8) >= (i32)n) return;
    const u32 nb = call_i(e, kOperatorNew, 0, {n * 0x64});
    for (i32 i = 0; i < (i32)e.r32(v + 4); ++i) {
        const u32 d = nb + (u32)i * 0x64;
        if (d) call_v(e, kGarrisonEntryCopyConstruct, d, {e.r32(v) + (u32)i * 0x64});
    }
    for (i32 i = 0; i < (i32)e.r32(v + 4); ++i) {
        const u32 x = e.r32(v) + (u32)i * 0x64;
        const u32 c = e.r32(x + 0x58);
        if (c) call_v(e, vfn(e, c, 0), c, {1});                         // 6F409D
        e.w32(x, ::game::exe::vtable::WeaponGroupWatcher);
        const u32 sub = e.r32(x + 0x14);
        if (sub) e.call(kObserverUnregisterPair, sub, nullptr, 0, RET_VOID, x);
        call_v(e, kCallbackOwnerDestroy, x, {});
    }
    call_v(e, kFree2, 0, {e.r32(v)});
    e.w32(v, nb);
    e.w32(v + 8, n);
}

// ---------------------------------------------------------------- 0092F930 BSP_UnitController_UpdatePoseFromBody (ctrl)(dt) ret 4
constexpr u32 kDynBodyInterpolatedTransform = ::game::exe::fn::shared::fn_C43EA0;   // thiscall(body)(out3x4*, f) ret 8 -> eax
constexpr u32 kExtractBasisAngles = ::game::exe::fn::matrix::extractNormalizedBasisAngles;             // ECX = m, EDX = &a, (&b, &c) ret 8
constexpr u32 kSceneNodeInvalidateSubtreePose = ::game::exe::fn::entity::forgetWorld; // thiscall(node)
template <class R, class E> void ctrl_update_pose_from_body_92f930(E& e, u32 c, u32 dtb) {
    const u32 mark = e.local_mark();
    const u32 M = e.local(0x40), T = e.local(0x40), a8 = e.local(4), aC = e.local(4), a10 = e.local(4);
    if (e.r8(c + 0x14) != 0) {                                          // 92F939 attached: entity world matrix
        const u32 u = e.r32(c + 0x1C);
        if (e.r8(u + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, u, {});
        call_v(e, kMatrixCopy4x4X87, M, {u + 0xCC});
    } else {
        const float q = st<R>((R)fbits(dtb) / (R)0.05f);                // 92F971 fdiv [D0DE84]
        const u32 r = call_i(e, kDynBodyInterpolatedTransform, e.r32(c + 0x2C), {T, bitsf(q)});
        call_v(e, kDynTransformExpand, r, {M});                         // 92F993
    }
    u32 u = e.r32(c + 0x1C);
    if (e.r8(u + 0x61) != 0) {                                          // 92F99B keep yaw only
        e.call(kExtractBasisAngles, M, std::initializer_list<u32>{aC, a10}.begin(), 2, RET_VOID, a8);
        e.w32(aC, e.r32(u + 0xFAC));
        const u32 ty = e.r32(M + 0x34);
        static const u32 kId[16] = {0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0, 0, 0, 0, 0x3F800000u};
        for (u32 i = 0; i < 16; ++i) e.w32(T + 4 * i, kId[i]);
        call_v(e, kMatrixCopy4x4X87, M, {T});                           // 92FA50
        call_v(e, kMatrixSetRotationFromEuler, M,
               {x87copy(e.r32(a8)), x87copy(e.r32(aC)), x87copy(e.r32(a10))});   // 92FA73
        u = e.r32(c + 0x1C);
        e.w32(M + 0x30, e.r32(u + 0xFB0));
        e.w32(M + 0x34, ty);
        e.w32(M + 0x38, e.r32(u + 0xFB8));
    }
    call_v(e, kMatrixCopy4x4X87, u + 0x74, {M});                        // 92FAB4
    u = e.r32(c + 0x1C);
    e.w8(u + 0xC8, 0);
    e.w8(u + 0x10C, 0);
    for (u32 n = e.r32(u + 0x48); n; n = e.r32(n + 0x44)) call_v(e, kSceneNodeInvalidateSubtreePose, n, {});
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0087C700 BSP_DamageableClass_Destruct
constexpr u32 kListErase87ae70 = ::game::exe::fn::scene::listErase87ae70;            // thiscall(list)(out*, list, first, list, head) ret 14h
constexpr u32 kSizedPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;               // -> eax
constexpr u32 kSizedPoolReturnBlock = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;       // thiscall(pool)(p, n, 1) ret 0Ch
constexpr u32 kPointsArrayReserve = ::game::exe::fn::other::BSP_PointsArray_ReserveCapacity;         // thiscall(arr)(n) ret 4
constexpr u32 kDestroyEffectVector = ::game::exe::fn::other::BSP_DamageableClass_DestroyEffectVector;        // thiscall(vec)
constexpr u32 kReleaseOwnerRows = ::game::exe::fn::other::BSP_DamageableClass_ReleaseOwnerRows;           // ECX = begin, EDX = end, (vec*, cls) ret 8
template <class E> void pool_return(E& e, u32 p, u32 len) {
    const u32 pool = call_i(e, kSizedPoolGet, 0, {});
    call_v(e, kSizedPoolReturnBlock, pool, {p, len + 1, 1});
}
template <class E> void damageable_class_destruct_87c700(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D0E13C);
    const u32 p = e.r32(s + 0x54);
    if (p) { call_v(e, kFree2, 0, {p}); e.w32(s + 0x54, 0); }
    const u32 q = e.r32(s + 0x50);
    if (q) { ref_release(e, q); e.w32(s + 0x50, 0); }
    const u32 L = s + 0x60, head = e.r32(s + 0x64);                     // 87C764 list clear
    const u32 mark = e.local_mark();
    call_v(e, kListErase87ae70, L, {e.local(8), L, e.r32(head), L, head});
    e.local_release(mark);
    call_v(e, kFree, 0, {e.r32(L + 4)});
    e.w32(L + 4, 0); e.w32(L + 8, 0);
    if (e.r32(s + 0x5C)) pool_return(e, e.r32(s + 0x5C), e.r32(s + 0x58));   // 87C79F
    if (e.r32(s + 0x3C)) pool_return(e, e.r32(s + 0x3C), e.r32(s + 0x38));   // 87C7C1
    if ((i32)e.r32(s + 0x30) < 0) call_v(e, kPointsArrayReserve, s + 0x28, {0});   // 87C7E7
    e.w32(s + 0x2C, 0);                                                 // 87C7F1 count down to 0
    call_v(e, kFree2, 0, {e.r32(s + 0x28)});
    call_v(e, kDestroyEffectVector, s + 0x18, {});
    const u32 b = e.r32(s + 0xC);
    if (b) {
        e.call(kReleaseOwnerRows, b, std::initializer_list<u32>{s + 8, s}.begin(), 2, RET_VOID, e.r32(s + 0x10));
        call_v(e, kFree, 0, {e.r32(s + 0xC)});
    }
    e.w32(s + 0xC, 0); e.w32(s + 0x10, 0); e.w32(s + 0x14, 0);
    e.w32(s, ::game::exe::vtable::EffectsCounted);                                                 // 87C850 RefCounted_DestroyBase (inline)
}

// ---------------------------------------------------------------- 0074DCC0 BSP_LandVehicle_Construct (p)(arg) ret 4
constexpr u32 kUnitGameObjectConstruct = ::game::exe::fn::unitLife::constructBuilding;   // thiscall(p)(arg, 0) ret 8
template <class E> u32 land_vehicle_construct_74dcc0(E& e, u32 s, u32 arg) {
    call_v(e, kUnitGameObjectConstruct, s, {arg, 0});
    e.w32(s, ::game::exe::var::rdata::rdata_CFFDE0); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_CFFDC8); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_CFFDC0); e.w32(s + 0x170, ::game::exe::var::rdata::rdata_CFFDBC);
    e.w32(s + 0x1E4, ::game::exe::var::rdata::rdata_CFFDB4); e.w32(s + 0x310, ::game::exe::var::rdata::rdata_CFFD9C); e.w32(s + 0x38C, ::game::exe::var::rdata::rdata_CFFD98);
    e.w32(s + 0x72C, 0); e.w32(s + 0x730, 0); e.w32(s + 0x734, 0);
    e.w32(s + 0xC4, 0x19);
    return s;
}

// ---------------------------------------------------------------- 00743F90 BSP_LandFort_SendCreateMessage (f)(peer) ret 4
constexpr u32 kLandFortCreateMsgConstruct = ::game::exe::fn::network::SessionMessage_LANDFORT_CREATE_Construct;   // thiscall(msg)(cls70, fort) ret 8 -> eax
constexpr u32 kEntitySendMessageToPeer = ::game::exe::fn::network::BSP_Entity_SendMessageToPeer;      // thiscall(ent)(peer, msg) ret 8 (tail jmp 770B50)
constexpr u32 kNetEntityCreateMsgDestruct = ::game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct;   // thiscall(msg)
template <class E> void landfort_send_create_message_743f90(E& e, u32 s, u32 peer) {
    const u32 mark = e.local_mark();
    const u32 msg = e.local(0x118);
    const u32 m = call_i(e, kLandFortCreateMsgConstruct, msg, {e.r32(e.r32(s + 0x538) + 0x70), s});
    call_v(e, kEntitySendMessageToPeer, s, {peer, m});
    e.w32(msg, ::game::exe::var::rdata::rdata_CFF358);
    e.w32(msg + 0x110, ::game::exe::var::rdata::rdata_CFF354);
    call_v(e, kNetEntityCreateMsgDestruct, msg, {});
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006CF520 BSP_AirOpsSite_QueueOriginLocal (site)(out) ret 4
constexpr u32 kMatrixBuildAffineInverse = ::game::exe::fn::math::invertAffine;   // ECX = out inverse, EDX = m
constexpr u32 kPickHangarEntryPath = ::game::exe::fn::planes::pathOut;         // thiscall(field) -> eax
constexpr u32 kScenePathPointToWorld = ::game::exe::fn::planes::pointOfPath;       // thiscall(path)(out*, 0) ret 8 -> eax
template <class E> inline void entity_inverse_world(E& e, u32 u) {     // 6CF52A / 741E9E
    if (e.r8(u + 0x10C) == 0) {
        call_v(e, kEntityPoseRefreshWorld, u, {});
        e.w8(u + 0x10C, 1);
        e.call(kMatrixBuildAffineInverse, u + 0x110, nullptr, 0, RET_VOID, u + 0xCC);
    }
}
template <class E> void airops_site_queue_origin_local_6cf520(E& e, u32 s, u32 out) {
    const u32 u = e.r32(s + 0x44);
    entity_inverse_world(e, u);
    const u32 mark = e.local_mark();
    const u32 R = e.local(12), L = e.local(12);
    const u32 path = call_i(e, kPickHangarEntryPath, e.r32(s + 0x44), {});
    const u32 w = call_i(e, kScenePathPointToWorld, path, {L, 0});
    call_v(e, kVector3fTransformAffinePoint, w, {R, u + 0x110});
    for (u32 i = 0; i < 3; ++i) e.w32(out + 4 * i, e.r32(R + 4 * i));
    e.local_release(mark);
}

// ---------------------------------------------------------------- 004CEE30 BSP_NativeUnitRegistry_GrowCount (v)(n) ret 4
constexpr u32 kCharStringAssignCounted = ::game::exe::fn::other::BSP_CharacterString_AssignCounted, kLogicErrorConstruct = ::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, kCxxThrow = ::game::exe::fn::other::fn_BF6885;
template <class E> u32 native_registry_grow_count_4cee30(E& e, u32 v, u32 n) {
    if (0x3FFFFFFFu - e.r32(v + 8) < n) {                               // 4CEE5A: std::length_error (never in game)
        const u32 str = e.local(0x1C), exc = e.local(0x28);
        e.w32(str + 0x18, 0xF); e.w32(str + 0x14, 0); e.w8(str + 4, 0);
        call_v(e, kCharStringAssignCounted, str, {::game::exe::var::text::list_T_too_long, 0x10});
        call_v(e, kLogicErrorConstruct, exc, {str});
        e.w32(exc, ::game::exe::var::rdata::rdata_D69260);
        call_v(e, kCxxThrow, 0, {exc, ::game::exe::var::rdata::rdata_D83F98});
    }
    const u32 r = e.r32(v + 8) + n;
    e.w32(v + 8, r);
    return r;
}

// ---------------------------------------------------------------- 00927AD0 BSP_Entity_GetPropertyUnitCommand (ent)(lua, key) ret 8 -> al
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;                 // cdecl(a, b)
constexpr u32 kWeaponDirectorCurrentCommand = ::game::exe::fn::director::currentOrder;
constexpr u32 kLuaPushCString = ::game::exe::fn::script::BSP_LuaObject_PushCString;          // thiscall(lua)(s) ret 4
template <class E> u32 entity_get_property_unit_command_927ad0(E& e, u32 s, u32 lua, u32 key) {
    const u32 k = e.r32(key + 4);
    if (!k) return 0;
    if (call_i(e, kStricmp, 0, {k, ::game::exe::var::text::unitcommand}) != 0) return 0;           // 927AE4 (al = sete)
    const u32 d = call_i(e, vfn(e, s, 0x114), s, {});
    if (!d) return 0;
    const u32 c = call_i(e, kWeaponDirectorCurrentCommand, d, {});
    const u32 name = c ? call_i(e, vfn(e, c, 4), c, {}) : ::game::exe::var::text::nocommand;
    return call_i(e, kLuaPushCString, lua, {name});
}

// ---------------------------------------------------------------- 0070F7D0 BSP_UnitPartInstance_FindSpatialParent -> eax
template <class E> u32 part_find_spatial_parent_70f7d0(E& e, u32 s) {
    const u32 o = e.r32(s + 0x164);
    if (!(call_i(e, vfn(e, o, 0x5C), o, {0x1E}) & 0xFF)) return 0;
    for (u32 p = e.r32(e.r32(s + 0x164) + 0x3C); p; p = e.r32(p + 0x3C)) {
        if (!call_i(e, vfn(e, p, 0xB0), p, {})) continue;
        const u32 q = call_i(e, vfn(e, p, 0xB0), p, {});                // 70F81A (called twice)
        if (e.r8(q + 0x158) != 0) return q;
    }
    return 0;
}

// ---------------------------------------------------------------- 00741E90 BSP_Entity_SetWorldPoseMatrix (ent)(m*) ret 4
template <class E> void entity_set_world_pose_matrix_741e90(E& e, u32 s, u32 m) {
    const u32 par = e.r32(s + 0x3C);
    const u32 mark = e.local_mark();
    u32 src = m;
    if (par) {
        entity_inverse_world(e, par);
        src = call_i(e, kMatrixMultiply4x4, m, {e.local(0x40), par + 0x110});   // 741ED6
    }
    call_v(e, kMatrixCopy4x4X87, s + 0x74, {src});
    e.local_release(mark);
    e.w8(s + 0xC8, 0);
    e.w8(s + 0x10C, 0);
    for (u32 c = e.r32(s + 0x48); c; c = e.r32(c + 0x44)) call_v(e, kSceneNodeInvalidateSubtreePose, c, {});
}

// ---------------------------------------------------------------- 0087D730 BSP_UnitInstance_ScaleDamageForPlayerUnit (u)(f) ret 4
constexpr u32 kUnitApplyDamage = ::game::exe::fn::ship::applyDamage;   // thiscall(u)(f) ret 4
template <class R, class E> void unit_scale_damage_player_87d730(E& e, u32 s, u32 fb) {
    const u32 g = e.r32(kGame);
    const u32 mp = e.r32(g + 0x1FE4);
    u32 f = x87copy(fb);
    bool scale = mp != 0;
    if (!scale) {
        const u32 pu = e.r32(g + e.r32(g + 0x18EC) * 4 + 0x18CC);
        scale = e.r32(s + 0x54) == e.r32(pu + 0x28);
    }
    if (scale) {
        const u32 idx = mp != 0 ? 2u : e.r32(g + 0x6AC);
        const u32 cfg = call_i(e, kGlobalConfigGet, 0, {});
        const u32 beg = e.r32(cfg + 0x20);
        if (!beg || idx >= (u32)((i32)(e.r32(cfg + 0x24) - beg) >> 2)) invalid_param(e);
        f = bitsf(st<R>(ld<R>(e, e.r32(cfg + 0x20) + 4 * idx) * (R)fbits(fb)));
    }
    call_v(e, kUnitApplyDamage, s, {f});
}

// ---------------------------------------------------------------- 007112E0 BSP_UnitPartEntry_Destroy
constexpr u32 kPartEffectPointersResize = ::game::exe::fn::other::BSP_UnitPartEffectPointers_Resize;   // thiscall(v)(n) ret 4
template <class E> void part_entry_destroy_7112e0(E& e, u32 s) {
    for (i32 i = 0; i < (i32)e.r32(s + 8); ++i) {
        const u32 p = e.r32(e.r32(s + 4) + 4 * (u32)i);
        if (!p) continue;
        call_v(e, kPointEffectStopChildren, p, {});
        e.w8(p + 9, 1);
        e.w32(e.r32(s + 4) + 4 * (u32)i, 0);
    }
    call_v(e, kPartEffectPointersResize, s + 4, {0});
    call_v(e, kFree2, 0, {e.r32(s + 4)});
}

// ---------------------------------------------------------------- 006CDC70 BSP_AirOps_Update (ops)(dt) ret 4
constexpr u32 kAirOpsDrainAssignQueue = ::game::exe::fn::other::BSP_AirOps_DrainAssignQueue, kAirOpsUpdateSlots = ::game::exe::fn::other::BSP_AirOps_UpdateSlots, kAirOpsCompactQueue = ::game::exe::fn::other::BSP_AirOpsBlock_CompactQueueRecords;
constexpr u32 kAirOpsQueuedSlotWait = ::game::exe::fn::other::BSP_AirOps_QueuedSlotWait, kAirOpsPullReadyPlane = ::game::exe::fn::planes::BSP_AirOps_PullReadyPlane, kAirOpsTickLandingQueue = ::game::exe::fn::planes::BSP_AirOpsBlock_TickLandingQueue;
constexpr u32 kAirOpsRepublishSpotted = ::game::exe::fn::other::BSP_AirOps_RepublishSpottedSlot, kAirOpsAiLaunchTick = ::game::exe::fn::other::BSP_AirOps_AiLaunchTick;
template <class E> void airops_update_6cdc70(E& e, u32 s, u32 dtb) {
    const u32 dt = x87copy(dtb);
    call_v(e, kAirOpsDrainAssignQueue, s, {});
    call_v(e, kAirOpsUpdateSlots, s, {dt});
    call_v(e, kAirOpsCompactQueue, s, {});
    if (e.r32(e.r32(kGame) + 0x1FE4) == 2) return;                     // 6CDC93 MP client
    const u32 t = e.r32(s + 0x3C);
    if (t) call_v(e, vfn(e, t, 4), t, {dt});
    call_v(e, kAirOpsQueuedSlotWait, s, {dt});
    call_v(e, kAirOpsPullReadyPlane, s, {dt});
    call_v(e, kAirOpsTickLandingQueue, s, {dt});
    const u32 o = e.r32(s + 0x7C);
    if (e.r8(s + 0x1C) == 0 && e.r8(s + 0x1D) == 0 && o && e.r8(o + 0x5D) == 0) call_v(e, kAirOpsRepublishSpotted, s, {dt});
    call_v(e, kAirOpsAiLaunchTick, s, {dt});
}

// ---------------------------------------------------------------- 006C0E70 BSP_AirOps_CanFillSlot (ops)(slot, cls, n) ret 0Ch -> al
constexpr u32 kAirOpsClassLimit = ::game::exe::fn::other::fn_6BF3E0;   // thiscall(ops)(cls) ret 4 -> eax
constexpr u32 kAirOpsSlotCapacity = ::game::exe::fn::other::BSP_AirOps_SlotCapacity; // thiscall(ops)(slot) ret 4 -> eax
template <class E> u32 airops_can_fill_slot_6c0e70(E& e, u32 s, u32 slot, u32 cls, u32 n) {
    const u32 st_ = e.r32(e.r32(s + 0x4C) + slot * 0x58 + 0x2C);
    if (st_ != 1 && st_ != 5) return 0;
    if (!cls) return 1;
    if ((i32)n > (i32)call_i(e, kAirOpsClassLimit, s, {cls})) return 0;
    const u32 mark = e.local_mark();
    const u32 r = call_i(e, kAirOpsStockAvailable, s, {e.local(8), cls});
    const bool over = (i32)n > (i32)e.r32(r + 4);
    e.local_release(mark);
    if (over) return 0;
    return (i32)n <= (i32)call_i(e, kAirOpsSlotCapacity, s, {slot}) ? 1u : 0u;
}

// ---------------------------------------------------------------- 004B1540 BSP_SoldierRegistry_Destroy (static std::map)
constexpr u32 kSoldierRegistryGet = ::game::exe::fn::units::soldierClasses, kSoldierRegistryIterInc = ::game::exe::fn::other::SoldierRegistry_IteratorIncrement_004AFB50, kSoldierRegistryDestroySubtree = ::game::exe::fn::other::STL_SoldierRegistry_DestroySubtree_004B0600;
template <class E> void soldier_registry_destroy_4b1540(E& e, u32 /*ecx unused (static map)*/ = 0) {
    const u32 mark = e.local_mark();
    const u32 it = e.local(8);                                          // {container, node}
    u32 reg = call_i(e, kSoldierRegistryGet, 0, {});
    e.w32(it, reg + 4);
    e.w32(it + 4, e.r32(e.r32(reg + 8)));
    for (;;) {
        reg = call_i(e, kSoldierRegistryGet, 0, {});                    // 4B1560
        const u32 node = e.r32(it + 4);
        if (node == e.r32(reg + 8)) break;
        const u32 o = e.r32(node + 0x14);
        if (o) {
            call_v(e, vfn(e, o, 0), o, {1});
            e.w32(node + 0x14, 0);
        }
        call_v(e, kSoldierRegistryIterInc, it, {});
    }
    e.local_release(mark);
    reg = call_i(e, kSoldierRegistryGet, 0, {});
    const u32 m = reg + 4;
    call_v(e, kSoldierRegistryDestroySubtree, m, {e.r32(e.r32(reg + 8) + 4)});
    const u32 h = e.r32(m + 4);
    e.w32(h + 4, h);
    e.w32(m + 8, 0);
    e.w32(e.r32(m + 4), e.r32(m + 4));
    const u32 h2 = e.r32(m + 4);
    e.w32(h2 + 8, h2);
}

// ---------------------------------------------------------------- 00815440 BSP_UnitOrderRecord_ConstructClamped (r)(a, b, flag) ret 0Ch
template <class E> u32 order_record_construct_clamped_815440(E& e, u32 s, u32 a, u32 b, u32 flag) {
    e.w32(s + 0x14, 0x40000000u); e.w32(s + 0xC, 0x40000000u);
    e.w32(s + 0x18, 0xC0000000u); e.w32(s + 0x10, 0xC0000000u);
    auto clamp = [&](u32 v, u32 lo_off, u32 hi_off) -> u32 {
        const u32 lo = x87copy(e.r32(s + lo_off));
        if (fbits(lo) > fbits(v)) return lo;
        const u32 hi = x87copy(e.r32(s + hi_off));
        return fbits(v) > fbits(hi) ? hi : v;
    };
    e.w32(s, clamp(a, 0x10, 0xC));
    const u32 y = clamp(b, 0x18, 0x14);
    e.w8(s + 0x1C, (u8)flag);
    e.w32(s + 4, y);
    return s;
}

// ---------------------------------------------------------------- 006C7490 BSP_AirOps_LaunchStart (ops)(slot, arg) ret 8
constexpr u32 kAirOpsBuildLaunchSquadron = ::game::exe::fn::ai::BSP_AirOps_BuildLaunchSquadron;   // thiscall(ops)(arg, slot+1, cls70, n, x10, x4C, x50) ret 1Ch
constexpr u32 kSceneNodeEnable = ::game::exe::fn::planes::enableNode;             // thiscall(node)(0) ret 4
template <class E> void airops_launch_start_6c7490(E& e, u32 s, u32 slot, u32 arg) {
    const u32 r = slot * 0x58 + e.r32(s + 0x4C);
    const u32 sq = call_i(e, kAirOpsBuildLaunchSquadron, s,
                          {arg, slot + 1, e.r32(e.r32(r + 4) + 0x70), e.r32(r + 8), e.r32(r + 0x10), e.r32(r + 0x4C),
                           e.r32(r + 0x50)});
    if (e.r32(r + 0x2C) == 2) e.w32(r + 0xC, e.r32(r + 8));
    e.w32(r + 0x2C, 3);
    e.w32(r + 0x30, 0);
    if (e.r8(r + 0x34)) {
        e.w32(r + 0x30, ::game::exe::floatBits(5.0f));                                   // [CE3850] 5.0f
        e.w8(r + 0x34, 0);
    }
    const u32 pair = r + 0x14, cur = e.r32(r + 0x28);
    if (cur != sq) {
        if (cur) e.call(kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
        e.w32(pair + 0x14, sq);
        if (sq) e.call(kObserverRegisterPair, sq, nullptr, 0, RET_VOID, pair);
    }
    call_v(e, kSceneNodeEnable, sq, {0});
    call_v(e, kAirOpsPublishSlot, s, {slot});
}

// ---------------------------------------------------------------- 008127E0 BSP_Unit_RefreshFirepowerRatios
template <class R, class E> void unit_refresh_firepower_ratios_8127e0(E& e, u32 s) {
    static constexpr u32 tab[4][3] = {{::game::exe::fn::other::BSP_Unit_LiveArtilleryBarrels, 0x103C, 0x101C}, {::game::exe::fn::other::BSP_Unit_AaMountCount, 0x1040, 0x1020},
                                  {::game::exe::fn::weapons::BSP_Unit_LiveTorpedoBarrels, 0x1044, 0x1024}, {::game::exe::fn::other::BSP_Unit_LiveDepthChargeBarrels, 0x1048, 0x1028}};
    for (const auto& t : tab) {
        float v = 0.0f;
        if (e.rf(s + t[1]) != 0.0f)                                     // ucomiss; lahf; test 44h; jnp
            v = st<R>((R)call_d(e, t[0], s, {}) / ld<R>(e, s + t[1]));
        e.wf(s + t[2], v);
    }
    const u32 al = (e.r8(s + 0x9E5) == 0 && e.rf(s + 0x9D8) != 0.0f) ? 1u : 0u;
    e.wf(s + 0x1014, st<R>(ld<R>(e, s + 0x9DC) * (R)al));               // 8128C3 fild; fmulp
}

// ---------------------------------------------------------------- 0087C2D0 BSP_DamageableSectionVector_InsertChecked (v)(out*, cont, it, val) ret 10h
constexpr u32 kSectionVectorInsertCount = ::game::exe::fn::other::BSP_DamageableSectionVector_InsertCount;   // thiscall(v)(cont, it, n, val) ret 10h
template <class E> u32 section_vector_insert_checked_87c2d0(E& e, u32 s, u32 out, u32 cont, u32 it, u32 val) {
    const u32 b = e.r32(s + 4);
    i32 idx = 0;
    if (b && (i32)(e.r32(s + 8) - b) / 48 != 0) idx = (i32)(it - b) / 48;   // 87C31E
    call_v(e, kSectionVectorInsertCount, s, {cont, it, 1, val});
    e.w32(out + 4, e.r32(s + 4) + (u32)idx * 48);
    e.w32(out, s);
    return out;
}

// ---------------------------------------------------------------- 0087C870 BSP_DamageableSectionVector_Append (v)(val) ret 4
constexpr u32 kSectionUninitializedFill = ::game::exe::fn::app::BSP_DamageableSection_UninitializedFill;   // ECX = dst, EDX = n, (val, vec, val, alloc) ret 10h
template <class E> void section_vector_append_87c870(E& e, u32 s, u32 val) {
    const u32 b = e.r32(s + 4);
    const u32 n = b ? (u32)((i32)(e.r32(s + 8) - b) / 48) : 0u;
    if (b && n < (u32)((i32)(e.r32(s + 0xC) - b) / 48)) {
        const u32 end = e.r32(s + 8);
        const u32 a[4] = {val, s, val, 0};                              // 4th = empty allocator byte (stack)
        e.call(kSectionUninitializedFill, end, a, 4, RET_VOID, 1);
        e.w32(s + 8, end + 0x30);
        return;
    }
    const u32 mark = e.local_mark();
    section_vector_insert_checked_87c2d0(e, s, e.local(8), s, e.r32(s + 8), val);   // 87C903 (ported child)
    e.local_release(mark);
}

}  // namespace ue
