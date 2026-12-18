// mr_rules4_handle.h - mission_rules port, turn 4 part "handle" (port_mission_rules_1211, 11/12/2026). CHUA THU game.
//   0094B600 SpawnManager_HandleMessage (thiscall, 2 stack args, ret 8)          fn 72
//   0094BFF0 PowerUp_SpawnRequest       (thiscall, 9 stack args, ret 24h)         fn 73
// Translated from the capstone listings ../asm/0094b600_*.asm, ../asm/0094bff0_*.asm (vanilla == hybrid bytes).
// Children stay in the exe (e.call, exe order, exe arguments): 964790 VehicleClass_GetOrCreate (fastcall ecx = id,
// dl = 1), 944130 spawn_member_construct (NativeString BY VALUE: built in a local then its 2 dwords pushed, like 96DC00),
// 949610 member vector push_back, 949530 EnqueueRequest (14 args, ret 38h), 946D70 member range destroy (ecx = first,
// edx = last, [&vec, tag]), 8F8530 / 8F84D0 SpawnRefFrame ctors, 695870 frame dtor, property bag 8F2260/8EF7C0/8F3710/
// 8F3770/8F3940, pool / string helpers, 943E40, 946970, 946F00, 9FFD20, 4BCA50, 770B50, 951F10, 414DB0, 4C7AA0,
// 41E870, 8F8680, 85DC80.
// Checked-iterator traps that repeat the loop condition (94B71B, 94BAC5, 94BBDB) are dropped; the ones on the
// parallel vectors msg+38 / msg+48 (94B7AE, 94BCBD, 94BD1D) can fire on real data and are kept (the exe then reads on).
// SEH frame / state bytes are not rebuilt. The by-value tag argument of 946D70 is a stack address in the exe
// (94B600: the NativeString slot, here a local) and `self` in 94BFF0.
#pragma once

namespace mr {

constexpr u32 G_SPAWN_ID = ::game::exe::var::script::nextRequestNumberValue;   // next spawn request id (wraps > 3E80h to 1)
constexpr u32 F_2500 = ::game::exe::floatBits(2.5e+03f), F_200 = ::game::exe::floatBits(2e+02f), F_100 = ::game::exe::floatBits(1e+02f), F_2000 = ::game::exe::floatBits(2e+03f), F_500 = ::game::exe::floatBits(5e+02f),
              F_10000 = ::game::exe::floatBits(1e+04f), F_4E6 = ::game::exe::floatBits(4e+06f), F_1 = 0x3F800000, F_1000 = ::game::exe::floatBits(1e+03f), F_50 = ::game::exe::floatBits(5e+01f),
              F_PI = 0x40490FDB, F_MPI = 0xC0490FDB;

template <class E>
inline void hm_pool_free(E& e, u32 p, u32 len) {
    const u32 pool = call_i(e, G_POOL_GET, 0, {});
    call_v(e, G_POOL_RET, pool, {p, len + 1, 1});
}
// entity of a net id (movzx word [msg+20]): two tables split at [F89A10] (signed compare)
template <class E>
inline u32 hm_entity_of(E& e, u32 msg) {
    const i32 id = (i32)e.r16(msg + 0x20);
    if (id < (i32)e.r32(::game::exe::var::data::endOfFirstUnits)) return e.r32(((u32)(id - (i32)e.r32(::game::exe::var::planes::lowNumbers)) << 4) + e.r32(::game::exe::var::data::firstUnitTable) + 0xC);
    return e.r32(((u32)(id - (i32)e.r32(::game::exe::var::planes::highNumbers)) << 4) + e.r32(::game::exe::var::data::secondUnitTable) + 0xC);
}
// NativeString in a local from a C string (inline strlen + Resize + memcpy, 94B741..94B77F)
template <class E>
inline void hm_str_from_c(E& e, u32 str, u32 name) {
    u32 n = 0;
    while (e.r8(name + n) != 0) ++n;
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, G_STR_RESIZE, str, {n, 1});
    const u32 buf = e.r32(str + 4);
    if (buf) call_v(e, G_MEMCPY, 0, {buf, name, e.r32(str) + 1});
}
// empty NativeString (Resize(0, 1) + memcpy of "" CE3A0C); returns {len, buf} read right after Resize like the exe
template <class E>
inline void hm_str_empty(E& e, u32 str, u32& len, u32& buf) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, G_STR_RESIZE, str, {0, 1});
    buf = e.r32(str + 4);
    len = e.r32(str);
    if (buf) call_v(e, G_MEMCPY, 0, {buf, ::game::exe::var::strings::empty, len + 1});
}
template <class E>
inline void hm_params(E& e, u32 p, u32 a, u32 b, u32 c, u32 d, u32 z, u32 f, u32 g) {
    e.w32(p, a); e.w32(p + 4, b); e.w32(p + 8, c); e.w32(p + 12, d);
    e.w32(p + 16, z); e.w32(p + 20, f); e.w32(p + 24, g);
}
// tail shared by both branches of 94B600: frame from entity, yaw window +-[ent+33C]/114.6, EnqueueRequest, frame dtor
template <class E>
void hm_enqueue(E& e, u32 self, u32 msg, u32 vec, u32 ent, u32 owner, u32 side, u32 a2, u32 params) {
    const u32 str = e.local(8);
    u32 len = 0, buf = 0;
    hm_str_empty(e, str, len, buf);
    const u32 fr = e.local(0x60);
    const u32 f = call_i(e, ::game::exe::fn::spawnRefFrame::constructFromEntity, fr, {ent});   // SpawnRefFrame_ConstructFromEntity
    const float x = (float)(i32)e.r32(ent + 0x33C);  // FILD + FSTP dword
    // x87 FDIV by the double 114.59999847412109 (= 114.6f): one rounding at PC24, innocuous double rounding at PC53
    const float q = (float)((double)x / 114.59999847412109);
    const float nq = (float)((double)x / -114.59999847412109);
    const u32 rid = e.r32(msg + 0x58);
    call_v(e, ::game::exe::fn::spawnManager::enqueueRequest, self, {vec, rid, f, bitsf(nq), bitsf(q), F_200, F_2500, owner, side, a2, params, str, 0, 0});
    call_v(e, ::game::exe::fn::observer::end, fr, {});                       // CallbackOwner_Destroy (frame)
    if (buf) hm_pool_free(e, buf, len);
}
// member: NativeString(class name) by value -> spawn_member_construct(owner, cls, str); returns bag [member+C]
template <class E>
u32 hm_member(E& e, u32 member, u32 owner, u32 cls) {
    const u32 sv = e.local(8);
    hm_str_from_c(e, sv, e.r32(cls + 0x54));
    call_v(e, ::game::exe::fn::mission::spawn_member_construct, member, {owner, cls, e.r32(sv), e.r32(sv + 4)});   // callee owns the string (ret 10h)
    return e.r32(member + 0xC);
}
template <class E>
inline u32 hm_class(E& e, u32 msg, u32 i) {
    return call_x(e, ::game::exe::fn::unitClass::byNumber, e.r32(e.r32(msg + 0x28) + 4 * i), 1, {});   // VehicleClass_GetOrCreate(id, dl = 1)
}
template <class E>
inline u32 hm_size(E& e, u32 v) {   // (i32)(end - begin) >> 2, 0 when begin == 0
    const u32 b = e.r32(v);
    return b ? (u32)((i32)(e.r32(v + 4) - b) >> 2) : 0u;
}
template <class E>
inline void hm_check(E& e, u32 v, u32 i) {   // kept trap: vector v shorter than msg+28
    const u32 b = e.r32(v);
    if (!b || i >= (u32)((i32)(e.r32(v + 4) - b) >> 2)) invalid_param(e);
}

// ------------------------------------------------------------------ 94B600, client branch (game mode == 2)
template <class E>
void hm_client(E& e, u32 self, u32 msg, u32 a2, u32 side) {
    if (hm_size(e, msg + 0x28) == 0) {
        call_v(e, ::game::exe::fn::mission::SpawnManager_RemoveRequest, self, {e.r32(msg + 0x58)});   // SpawnManager_RemoveRequest
        return;
    }
    const u32 g = e.r32(G_GAME);
    const u32 owner = e.r32(e.r32(g + 0x18CC + 4 * side) + 0x28);
    const u32 ent = hm_entity_of(e, msg);
    const u32 vec = e.local(0x10), member = e.local(0x10), tag = e.local(8);
    e.w32(vec + 4, 0); e.w32(vec + 8, 0); e.w32(vec + 12, 0);
    for (u32 i = 0; e.r32(msg + 0x28) && i < hm_size(e, msg + 0x28); ++i) {
        const u32 cls = hm_class(e, msg, i);
        const u32 bag = hm_member(e, member, owner, cls);
        hm_check(e, msg + 0x38, i);
        call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameEquipment, e.r32(e.r32(msg + 0x38) + 4 * i)});   // AddIntProperty
        call_v(e, ::game::exe::fn::other::fn_949610, vec, {member});                                     // push_back
        if (e.r32(member + 8)) hm_pool_free(e, e.r32(member + 8), e.r32(member + 4));
    }
    const u32 params = e.local(0x1C);
    hm_params(e, params, F_100, F_2000, F_100, F_500, 0, F_10000, F_4E6);
    hm_enqueue(e, self, msg, vec, ent, owner, side, a2, params);
    if (e.r32(vec + 4)) {
        call_x(e, ::game::exe::fn::mission::fn_946D70, e.r32(vec + 4), e.r32(vec + 8), {vec, tag}, RET_VOID);   // destroy range
        call_v(e, G_FREE, 0, {e.r32(vec + 4)});
    }
}

// ------------------------------------------------------------------ 94B600, host branch: admission checks
// returns false = drop the message (jump to the epilog)
template <class R, class E>
bool hm_admit(E& e, u32 self, u32 msg, u32 side) {
    const u32 g = e.r32(G_GAME);
    if (e.r32(g + 0x1FE4) != 0 && call_i(e, ::game::exe::fn::session::gameMode, g, {}) > 3) {   // Game_GetEffectiveGameMode (unsigned)
        if (side > 7) return true;
        const double sum = e.call(::game::exe::fn::spawnManager::sumRequestValue, self, &side, 1, RET_ST0).st0;   // SumRequestValue
        if (sum > 0.0) return false;
        for (u32 n = e.r32(e.r32(e.r32(G_GAME) + 0x19CC) + 0x34); n; n = e.r32(n + 4)) {
            const u32 u = e.r32(n + 8);
            if (e.r8(u + 0x5C) == 0 || e.r8(u + 0x5D) != 0 || e.r8(u + 0x60) != 0 || e.r8(u + 0x5E) != 0) continue;
            if (call_i(e, ::game::exe::fn::mission::lossSlot, u, {}) != side) continue;   // Unit_LossCountingSlot
            if ((call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) && e.r32(e.r32(u + 0x3D0) + 0x900) != 7) continue;
            if ((call_i(e, vfn(e, u, 0x5C), u, {0xF}) & 0xFF) == 0) return false;
        }
        return true;
    }
    float sum = 0.0f;
    for (u32 i = 0; e.r32(msg + 0x28) && i < hm_size(e, msg + 0x28); ++i) {
        const u32 cls = hm_class(e, msg, i);
        sum = (float)xadd<R>((double)(i32)e.r32(cls + 0x124), (double)sum);   // FILD + FADD dword + FSTP dword
    }
    const double pts = e.call(::game::exe::fn::mission::supportPoints, side, nullptr, 0, RET_ST0).st0;   // player_support_points (ecx = side)
    return !((double)sum > pts);
}

// ------------------------------------------------------------------ 94B600, host branch: build + enqueue
template <class R, class E>
void hm_host(E& e, u32 self, u32 msg, u32 a2, u32 side) {
    const u32 g = e.r32(G_GAME);
    const u32 p = e.r32(g + 0x18CC + 4 * side);
    const u32 owner = e.r32(p + 0x28);
    const u32 ses = g + 0x1EF0;
    if (e.r32(ses + 0xF4) == 1 && e.r8(ses + 0x29C) == 0 && e.r32(p + 0x50) != 0)
        call_v(e, ::game::exe::fn::mission::sendToPeer, ses, {e.r32(p + 0x50), msg});   // Session_SendMessageToNonlocalPeer
    const u32 ent = hm_entity_of(e, msg);
    const u32 vec = e.local(0x10), member = e.local(0x10);
    e.w32(vec + 4, 0); e.w32(vec + 8, 0); e.w32(vec + 12, 0);
    u32 cur = 0;   // float bits, max of [cls+A0]
    for (u32 i = 0; e.r32(msg + 0x28) && i < hm_size(e, msg + 0x28); ++i) {
        const u32 cls = hm_class(e, msg, i);
        const u32 bag = hm_member(e, member, owner, cls);
        call_v(e, ::game::exe::fn::other::BSP_SpawnSpec_SetField0C_Provisional, call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameOwnerPlayer}), {side});   // Find + SetField0C
        if ((i32)e.r32(msg + 0x1C) >= 0)
            call_v(e, ::game::exe::fn::other::BSP_SpawnSpec_SetField0C_Provisional, call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameSkill}), {e.r32(msg + 0x1C)});
        if (call_i(e, vfn(e, cls, 0x18), cls, {0xF}) & 0xFF) {
            hm_check(e, msg + 0x48, i);
            call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameWingCount, e.r32(e.r32(msg + 0x48) + 4 * i)});
            call_v(e, ::game::exe::fn::bag::addFloat, bag, {::game::exe::var::planes::nameVelocity, fcopy(e.r32(cls + 0x18C))});   // AddFloatProperty
            u32 v;
            if (e.r32(msg + 0x38) && hm_size(e, msg + 0x38)) {
                hm_check(e, msg + 0x38, i);
                v = e.r32(e.r32(msg + 0x38) + 4 * i);
            } else {
                v = (i32)call_i(e, ::game::exe::fn::shared::fn_951F10, cls, {}) > 0 ? 1u : 0u;
            }
            call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameEquipment, v});
        } else if (call_i(e, vfn(e, cls, 0x18), cls, {6}) & 0xFF) {
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, bag, {::game::exe::var::text::TorpedoDirector, 1});   // AddBoolProperty
            call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::text::CamoColor, 1});
        }
        call_v(e, ::game::exe::fn::bag::addFloat, bag, {::game::exe::var::text::ResourceUsage, bitsf((float)(i32)e.r32(cls + 0x124))});   // cvtsi2ss
        if (e.r8(msg + 0x56) != 0) call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameAutoAttack, (u32)e.r16(msg + 0x54)});
        call_v(e, ::game::exe::fn::other::fn_949610, vec, {member});
        if (e.rf(cls + 0xA0) > fbits(cur)) cur = e.r32(cls + 0xA0);   // FCOMI ja: NaN keeps cur (raw movss copy)
        if (e.r32(member + 8)) hm_pool_free(e, e.r32(member + 8), e.r32(member + 4));
    }
    const float c = (float)xmul<R>((double)fbits(cur), 1.5);
    const float r = 50.0 > (double)c ? 50.0f : c;
    const float sq = (float)xmul<R>((double)c, (double)c);
    const u32 params = e.local(0x1C);
    hm_params(e, params, bitsf(c), bitsf(c), bitsf(r), bitsf(r), 0, bitsf(sq), bitsf(sq));
    hm_enqueue(e, self, msg, vec, ent, owner, side, a2, params);
    const u32 first = e.r32(vec + 4);
    if (first) {
        const u32 last = e.r32(vec + 8);
        for (u32 q = first; q != last; q += 0x10)
            if (e.r32(q + 8)) hm_pool_free(e, e.r32(q + 8), e.r32(q + 4));
        call_v(e, G_FREE, 0, {first});
    }
}

template <class R, class E>
void spawn_handle_msg_94b600_t(E& e, u32 self, u32 msg, u32 a2) {
    const u32 mk = e.local_mark();
    const u32 side = e.r32(msg + 0x18);
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) {
        hm_client(e, self, msg, a2, side);
    } else {
        u32 id = e.r32(G_SPAWN_ID);
        if (id > 0x3E80) id = 1;
        e.w32(G_SPAWN_ID, id + 1);
        e.w32(msg + 0x58, id);
        if (hm_admit<R>(e, self, msg, side)) hm_host<R>(e, self, msg, a2, side);
    }
    e.local_release(mk);
}
// 0094B600 SpawnManager_HandleMessage(msg, a2) ret 8
template <class E>
void spawn_handle_msg_94b600(E& e, u32 self, u32 msg, u32 a2) {
    if (pc_mode() == PC53) spawn_handle_msg_94b600_t<double>(e, self, msg, a2);
    else spawn_handle_msg_94b600_t<float>(e, self, msg, a2);
}

// ------------------------------------------------------------------ 0094BFF0 PowerUp_SpawnRequest ret 24h
// (side, cls, unit, a4 = int prop, a5 = bool prop, a6 (+174 word), a7, a8, a9 -> EnqueueRequest). No PC-dependent op:
// the only x87 arithmetic is float - float (exact as float at PC24 and PC53).
template <class E>
void powerup_spawn_request_94bff0(E& e, u32 self, u32 side, u32 cls, u32 unit, u32 a4, u32 a5, u32 a6, u32 a7,
                                  u32 a8, u32 a9) {
    const u32 mk = e.local_mark();
    const u32 owner = e.r32(e.r32(e.r32(G_GAME) + 0x18CC + 4 * side) + 0x28);
    if (e.r8(unit + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, unit, {});   // EntityPose_RefreshWorld
    const u32 out = e.local(0x30);
    call_v(e, ::game::exe::fn::other::BSP_World_GetBorderZoneApproach, e.r32(G_GAME), {out, unit + 0xFC, F_500, 0xFFFFFFFFu});   // World_GetBorderZoneApproach
    const u32 vec = e.local(0x10), member = e.local(0x10), sv = e.local(8);
    e.w32(vec + 4, 0); e.w32(vec + 8, 0); e.w32(vec + 12, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, sv, {e.r32(cls + 0x54)});   // NativeString_Assign (by-value argument)
    call_v(e, ::game::exe::fn::mission::spawn_member_construct, member, {owner, cls, e.r32(sv), e.r32(sv + 4)});
    const u32 bag = e.r32(member + 0xC);
    call_v(e, ::game::exe::fn::other::BSP_SpawnSpec_SetField0C_Provisional, call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameOwnerPlayer}), {8});
    if (call_i(e, vfn(e, cls, 0x18), cls, {0xF}) & 0xFF) {
        call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameWingCount, 3});
        call_v(e, ::game::exe::fn::bag::addFloat, bag, {::game::exe::var::planes::nameVelocity, fcopy(e.r32(cls + 0x18C))});
        call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameEquipment, a4});
        call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, bag, {::game::exe::var::text::ReloadEnabled, a5});
    }
    call_v(e, ::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameAutoAttack, (u32)e.r16(a6 + 0x174)});
    call_v(e, ::game::exe::fn::other::fn_949610, vec, {member});
    // translation matrix: identity, row 3 = out+10..18
    const u32 m = e.local(0x40);
    for (u32 k = 0; k < 16; ++k) e.w32(m + 4 * k, (k % 5) == 0 ? F_1 : 0u);
    e.w32(m + 0x30, e.r32(out + 0x10));
    e.w32(m + 0x34, e.r32(out + 0x14));
    e.w32(m + 0x38, e.r32(out + 0x18));
    const u32 fr = e.local(0x60), c = e.local(0x40);
    const u32 f1 = call_i(e, ::game::exe::fn::spawnRefFrame::constructFromMatrix, fr, {m});   // SpawnRefFrame_ConstructFromMatrix
    const u32 src = call_i(e, ::game::exe::fn::spawnRefFrame::getMatrix, f1, {});   // GetMatrix
    for (u32 k = 0; k < 16; ++k) e.w32(c + 4 * k, e.r32(src + 4 * k));   // rep movsd
    call_v(e, ::game::exe::fn::observer::end, fr, {});
    const float dx = e.rf(out + 0x1C) - e.rf(c + 0x30);
    const float dy = e.rf(out + 0x20) - e.rf(c + 0x34);
    e.w32(c + 0x34, F_1000);
    const float dz = e.rf(out + 0x24) - e.rf(c + 0x38);
    e.wf(c + 0x20, dx);
    e.wf(c + 0x24, dy);
    e.wf(c + 0x28, dz);
    call_v(e, ::game::exe::fn::math::makeSquare, c, {});   // Matrix_OrthonormalizeBasisRows
    const u32 str = e.local(8);
    u32 len = 0, buf = 0;
    hm_str_empty(e, str, len, buf);
    const u32 f2 = call_i(e, ::game::exe::fn::spawnRefFrame::constructFromMatrix, fr, {c});
    const u32 params = e.local(0x1C);
    hm_params(e, params, F_100, F_2000, F_100, F_500, 0, F_10000, F_4E6);
    u32 id = e.r32(G_SPAWN_ID);
    if (id > 0x3E80) id = 1;
    e.w32(G_SPAWN_ID, id + 1);
    call_v(e, ::game::exe::fn::spawnManager::enqueueRequest, self, {vec, id, f2, F_MPI, F_PI, F_200, F_2500, owner, side, a7, params, str, a8, a9});
    call_v(e, ::game::exe::fn::observer::end, fr, {});
    if (buf) hm_pool_free(e, buf, len);
    if (e.r32(member + 8)) hm_pool_free(e, e.r32(member + 8), e.r32(member + 4));
    if (e.r32(vec + 4)) {
        call_x(e, ::game::exe::fn::mission::fn_946D70, e.r32(vec + 4), e.r32(vec + 8), {vec, self}, RET_VOID);
        call_v(e, G_FREE, 0, {e.r32(vec + 4)});
    }
    e.local_release(mk);
}

}  // namespace mr
