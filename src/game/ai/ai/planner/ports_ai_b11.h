// port_ai_1211 lượt 4B (claude3, 11/12/2026): AI cluster ports, batch 11 (small bot / observer / planner helpers).
// Translated from bsp_vanilla.exe machine code (work/asm11/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b9.h"

namespace aip {

// 007B80C0 BSP_Target_FlagE4ClearOrGlobalF874FD: thiscall -> EAX = (byte +E4h == 0 || byte [F874FD] != 0)
template <class M> uint32_t tgt_flage4_7b80c0(M& m, uint32_t t, const uint32_t*) {
    if (m.u8(t + 0xE4) == 0) return 1;
    return m.u8(::game::exe::var::anyHoming) != 0 ? 1u : 0u;
}

// 00960050 BSP_VehicleClass_ConstructDummyTarget: thiscall -> EAX = this (base ctor 749050, vtables D1AA58/D1AA54)
template <class M> uint32_t vc_dummyctor_960050(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::other::BSP_VehicleClass_ConstructBase, t);
    m.w32(t, ::game::exe::var::rdata::rdata_D1AA58);
    m.w32(t + 0x6C, ::game::exe::var::rdata::rdata_D1AA54);
    m.w32(t + 0x140, 0);
    return t;
}

// 009CA0C0 BSP_BotTaskRetreat_TargetPosition: thiscall(task, CommandTarget* out), RET 4 -> EAX = out.
// out = {x +45Ch, 0.0, z +460h, has-pos 1} (SSE copies: bits kept)
template <class M> uint32_t bot_retreatpos_9ca0c0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = a[0];
    uint32_t x = m.u32(t + 0x45C), z = m.u32(t + 0x460);
    m.w32(o, x);
    m.w32(o + 4, 0);
    m.w32(o + 8, z);
    m.w8(o + 0xC, 1);
    return o;
}

// 0074FFE0 BSP_ProximityTrigger_OnTargetGone: thiscall(this = trigger+30h, entity), RET 4.
// When the resolved target (+14h) is the entity: (this-30h)->vt+10h().
template <class M> uint32_t prox_targetgone_74ffe0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = m.call(::game::exe::fn::crew::orderedTarget, t + 0x14);
    if (a[0] != o) return 0;
    uint32_t b = t - 0x30;
    m.call(m.u32(m.u32(b) + 0x10), b);
    return 0;
}

// 006F7FE0 BSP_CommandClass_SetTarget_Construct: thiscall -> EAX = this. Id = ++[E19A68], registered in list E19A6C.
template <class M> uint32_t cmd_settarget_ctor_6f7fe0(M& m, uint32_t t, const uint32_t*) {
    m.w32(t, ::game::exe::var::rdata::rdata_CFB378);
    uint32_t id = m.u32(::game::exe::var::data::data_E19A68) + 1;
    m.w32(::game::exe::var::data::data_E19A68, id);
    m.w32(t + 4, id);
    m.call(::game::exe::fn::other::BSP_CommandList_Append, ::game::exe::var::data::data_E19A6C, {t});
    m.w32(t, ::game::exe::var::rdata::rdata_CFB3A4);
    return t;
}

// 006FB6A0 BSP_UnitDebugInspector_SetTarget: thiscall(inspector, target), RET 4. Observer pair at +1Ch (EDX = this).
template <class M> uint32_t dbg_settarget_6fb6a0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t c = m.u32(t + 0x1C);
    if (c) m.callr(::game::exe::fn::entity::watchEnds, c, t, {});
    uint32_t n = a[0];
    m.w32(t + 0x1C, n);
    if (n) m.callr(::game::exe::fn::entity::watch, n, t, {});
    return 0;
}

// 006C4990 / 006C49D0 / 006FE910 BSP_ObserverMember_SetTarget (three identical copies): thiscall(member, target),
// RET 4 -> EAX = this. Target at +14h; unregister the old one, register the new one (EDX = this).
template <class M> uint32_t obs_settarget_6c4990(M& m, uint32_t t, const uint32_t* a) {
    uint32_t c = m.u32(t + 0x14), n = a[0];
    if (c == n) return t;
    if (c) m.callr(::game::exe::fn::entity::watchEnds, c, t, {});
    m.w32(t + 0x14, n);
    if (n) m.callr(::game::exe::fn::entity::watch, n, t, {});
    return t;
}
template <class M> uint32_t obs_settarget_6c49d0(M& m, uint32_t t, const uint32_t* a) { return obs_settarget_6c4990(m, t, a); }
template <class M> uint32_t obs_settarget_6fe910(M& m, uint32_t t, const uint32_t* a) { return obs_settarget_6c4990(m, t, a); }

// 00783230 BSP_SessionTargetHistory_Reset: thiscall(session, float v), RET 4. History h = [+D54h]
// {+4 count, +8 value, +0Ch float*, +10h index, +14h sum}: fill all slots with v (fld/fstp), sum = count * v.
template <class M> uint32_t sess_histreset_783230(M& m, uint32_t t, const uint32_t* a) {
    uint32_t h = m.u32(t + 0xD54);
    m.w32(h + 8, a[0]);
    for (int32_t i = 0; i < (int32_t)m.u32(h + 4); ++i) m.w32(m.u32(h + 0xC) + 4u * (uint32_t)i, x87_pass(m.u32(h + 8)));
    int32_t n = (int32_t)m.u32(h + 4);
    m.w32(h + 0x10, 0);
    m.w32(h + 0x14, fst(xm_mul(m, (double)n, m.f32(h + 8))));
    return 0;
}

// 00782F40 BSP_SessionTargetHistory_Initialize: thiscall(h, int n, float v), RET 8. Allocates n floats (operator new
// BF55BE, size n*4 or -1 on overflow), fills them with v (SSE copies), index = 0, sum = n * v (fild, fmul dword).
template <class M> uint32_t sess_histinit_782f40(M& m, uint32_t t, const uint32_t* a) {
    uint32_t n = a[0];
    m.w32(t + 4, n);
    m.w32(t + 8, a[1]);
    uint64_t sz = (uint64_t)n * 4u;
    uint32_t p = m.call(::game::exe::fn::memory::takeBytes, 0, {(sz >> 32) ? 0xFFFFFFFFu : (uint32_t)sz});
    m.w32(t + 0xC, p);
    for (int32_t i = 0; i < (int32_t)n; ++i) m.w32(m.u32(t + 0xC) + 4u * (uint32_t)i, a[1]);
    m.w32(t + 0x10, 0);
    m.w32(t + 0x14, fst(xm_mul(m, (double)(int32_t)n, a3::bitsf(a[1]))));
    return 0;
}

// 00720FE0 BSP_SessionMessage_ResolveTargetEntity: thiscall(msg) -> EAX. Handle = word +20h (0 = none); below
// [F89A10] it indexes table [F89A54] (base [F89A0C]), otherwise table [F89AA8] (base [F89A60]); entries 16 bytes, +0Ch.
template <class M> uint32_t msg_resolvetarget_720fe0(M& m, uint32_t t, const uint32_t*) {
    uint32_t h = (uint32_t)m.u8(t + 0x20) | ((uint32_t)m.u8(t + 0x21) << 8);
    if (!h) return 0;
    if ((int32_t)h < (int32_t)m.u32(::game::exe::var::data::endOfFirstUnits))
        return m.u32(((h - m.u32(::game::exe::var::planes::lowNumbers)) << 4) + m.u32(::game::exe::var::data::firstUnitTable) + 0xC);
    return m.u32(((h - m.u32(::game::exe::var::planes::highNumbers)) << 4) + m.u32(::game::exe::var::data::secondUnitTable) + 0xC);
}

// 00545C20 TMPL_Rec18Array_IndexOfTarget: thiscall(array {data, count}, rec), RET 4 -> EAX = index of the first
// 18h-byte record whose +14h equals rec+14h, or -1 (signed division by 18h, as the imul 2AAAAAABh sequence).
template <class M> uint32_t rec18_indexof_545c20(M& m, uint32_t t, const uint32_t* a) {
    uint32_t first = m.u32(t);
    uint32_t end = first + m.u32(t + 4) * 0x18u;
    if (first >= end) return 0xFFFFFFFFu;
    uint32_t key = m.u32(a[0] + 0x14);
    for (uint32_t p = first; p < end; p += 0x18)
        if (m.u32(p + 0x14) == key) return (uint32_t)((int32_t)(p - first) / 0x18);
    return 0xFFFFFFFFu;
}

// 00996FB0 BSP_BotTargetCondition_Load: thiscall(cond, stream), RET 4. stream->vt+14h(key {0, D1EA94}) (2 dwords by
// value) and, when it returns AL != 0, LoadTarget 996F50 (ECX = stream, EDX = cond+4, same key by value).
template <class M> uint32_t bot_tgtcond_load_996fb0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t s = a[0];
    if (!(uint8_t)m.call(m.u32(m.u32(s) + 0x14), s, {0, ::game::exe::var::text::pID})) return 0;
    m.callr(::game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget, s, t + 4, {0, ::game::exe::var::text::pID});
    return 0;
}

// 009C3CA0 BSP_BotTaskMoveToFactory_Create: (ECX unused), stack (stream, a2), RET 8 -> EAX = new 550h-byte task
// constructed from the stream (9C3990), or 0.
template <class M> uint32_t bot_movetofactory_9c3ca0(M& m, uint32_t, const uint32_t* a) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x550});
    if (!p) return 0;
    return m.call(::game::exe::fn::ai::BotTaskMoveTo_ConstructFromStream, p, {a[0], a[1]});
}

// 009BBF60 BSP_BotTaskSplitS_Create: (ECX = owner) -> EAX = new 404h-byte SplitS task (9BBAD0) or 0.
template <class M> uint32_t bot_splits_create_9bbf60(M& m, uint32_t c, const uint32_t*) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x404});
    if (!p) return 0;
    return m.call(::game::exe::fn::ai::BotTaskSplitS_Construct, p, {c});
}

// 009C3BE0 BSP_BotTask_MakeMoveTo: fastcall(ECX = owner, EDX = command) -> EAX = new 550h-byte MoveTo task or 0.
// a[0] = EDX.
template <class M> uint32_t bot_makemoveto_9c3be0(M& m, uint32_t c, const uint32_t* a) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x550});
    if (!p) return 0;
    uint32_t tg = m.call(::game::exe::fn::ai::BSP_MoveToTarget_CreateFromCommand, a[0]);
    return m.call(::game::exe::fn::ai::BSP_BotTaskMoveTo_Construct, p, {c, tg});
}

// 009BBFC0 BSP_BotTaskLeaveAlone_Create: fastcall(ECX, EDX) -> EAX = new 418h-byte LeaveAlone task (9BB640(ECX, EDX))
// or 0. a[0] = EDX.
template <class M> uint32_t bot_leavealone_create_9bbfc0(M& m, uint32_t c, const uint32_t* a) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, 0, {0x418});
    if (!p) return 0;
    return m.call(::game::exe::fn::ai::BotTaskLeaveAlone_Construct, p, {c, a[0]});
}

// 009CA130 BSP_BotTaskRetreat_Tick: thiscall(task, float dt), RET 4. Zone timer (+3F8h approach block: +42Ch period,
// +430h remaining): when dt >= remaining reload (remaining + (period - dt)) and refresh zone + target; else count
// down. Then Arm(dt) and the current state's vt+0Ch(dt).
template <class M> uint32_t bot_retreattick_9ca130(M& m, uint32_t t, const uint32_t* a) {
    uint32_t z = t + 0x3F8;
    float tv = q(m.u32(t + 0x430));
    float dt = q(a[0]);
    if ((double)dt >= (double)tv) {                       // fcomi st(1); jb (less or unordered) -> else
        float pr = m.f32(z + 0x34);
        double r1;
        { float r; r1 = a3::x87_nan2(dt, pr, r, true) ? (double)r : x87_reg(m, (double)pr - (double)dt); }
        m.w32(z + 0x38, fst(xr_add(m, (double)tv, r1)));
        m.call(::game::exe::fn::other::BSP_BotApproachZone_RefreshZone, z);
        m.call(::game::exe::fn::ai::BSP_BotApproachZone_RefreshTarget, z);
    } else {
        m.w32(z + 0x38, fst(xr_sub(m, (double)tv, (double)dt)));
    }
    m.call(::game::exe::fn::ai::BSP_BotTaskRetreat_Arm, t, {qb(dt)});
    uint32_t s = m.u32(t + 0x310);
    m.call(m.u32(m.u32(s) + 0xC), s, {qb(q(a[0]))});
    return 0;
}

// 009FAF90 BSP_BotApproachTargetRef_OnTargetDestroyed: thiscall(ref, object), RET 4. When object->vt+4() is the
// tracked entity (+18h): freeze its world position into +1Ch (pose refresh, TransformAffinePoint 4142E0 of +CCh)
// and clear the reference (+40h, +18h, +14h, +41h).
template <class M> uint32_t bot_tgtref_destroyed_9faf90(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = a[0];
    uint32_t e = m.call(m.u32(m.u32(o) + 4), o);
    uint32_t ent = m.u32(t + 0x18);
    if (e != ent) return 0;
    if (m.u8(ent + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, ent);
    uint32_t L = m.local(12);
    m.call(::game::exe::fn::ship::showImpact, t + 0x1C, {L, ent + 0xCC});
    uint32_t x = m.u32(L), y = m.u32(L + 4), z = m.u32(L + 8);
    m.w32(t + 0x1C, x);
    m.w32(t + 0x20, y);
    m.w32(t + 0x24, z);
    m.w8(t + 0x40, 0);
    m.w32(t + 0x18, 0);
    m.w32(t + 0x14, 0);
    m.w8(t + 0x41, 0);
    return 0;
}

// 009F7590 BSP_SquadronAutoTarget_Construct: thiscall(at, owner, squadron), RET 8 -> EAX = this.
template <class M> uint32_t sq_autotarget_ctor_9f7590(M& m, uint32_t t, const uint32_t* a) {
    m.w32(t + 4, a[0]);
    m.w32(t, ::game::exe::var::rdata::rdata_D21C00);
    m.w32(t + 8, a[1]);
    m.w32(t + 0x10, t);
    m.w32(t + 0xC, ::game::exe::var::rdata::rdata_D21BC8);
    m.w32(t + 0x18, t);
    m.w32(t + 0x14, ::game::exe::var::rdata::rdata_D21B98);
    m.call(::game::exe::fn::ai::BSP_AutoTargetFilterC_Construct, t + 0x1C, {t});
    m.w8(t + 0x28, 0);
    m.w32(t + 0x30, t + 0x14);
    m.w32(t + 0x34, 0);
    m.w32(t + 0x2C, t);
    m.w32(t + 0x38, 0);
    m.w8(t + 0x3C, 0);
    m.w8(t + 0x3D, 0);
    m.w8(t + 0x3E, 0);
    return t;
}

// 00A03A60 BSP_Ai_ClearTree00F8A744: static, RET 0. Clears the std::map at F8A740 (erase subtree 96BD60 of the
// root, reset head links, size F8A748 = 0), then the 8 maps F8A750..F8A7AC (12 bytes each): walk the left spine
// (node byte +15h = nil flag), erasing each right subtree and freeing the node, then reset head and size.
template <class M> uint32_t ai_cleartree_a03a60(M& m, uint32_t, const uint32_t*) {
    m.call(::game::exe::fn::other::fn_96BD60, ::game::exe::var::ai::hintsForAllValue, {m.u32(m.u32(::game::exe::var::data::data_F8A744) + 4)});
    uint32_t h = m.u32(::game::exe::var::data::data_F8A744);
    m.w32(h + 4, h);
    h = m.u32(::game::exe::var::data::data_F8A744);
    m.w32(::game::exe::var::data::data_F8A748, 0);
    m.w32(h, h);
    h = m.u32(::game::exe::var::data::data_F8A744);
    m.w32(h + 8, h);
    for (uint32_t s = ::game::exe::var::ai::hintsOfPartyValue; s < ::game::exe::var::data::data_F8A7B0; s += 0xC) {
        uint32_t bp = m.u32(m.u32(s + 4) + 4);
        uint32_t d = bp;
        if (m.u8(bp + 0x15) == 0) {
            do {
                m.call(::game::exe::fn::other::fn_96BD60, s, {m.u32(d + 8)});
                d = m.u32(d);
                m.call(::game::exe::fn::ship::deleteSlot, 0, {bp});
                bp = d;
            } while (m.u8(d + 0x15) == 0);
        }
        uint32_t hh = m.u32(s + 4);
        m.w32(hh + 4, hh);
        hh = m.u32(s + 4);
        m.w32(s + 8, 0);
        m.w32(hh, hh);
        hh = m.u32(s + 4);
        m.w32(hh + 8, hh);
    }
    return 0;
}

// 00A1EFC0 BSP_AiPlanner_DefendConstruct / 00A1F500 BSP_AiPlanner_DuelConstruct: thiscall(planner, owner), RET 4
// -> EAX = this. Base ctor A1EE50, vtable, name string (+14h NativeString) assigned through a temporary
// NativeString {len, data} (resize 41DD40, memcpy BF7680, returned to SizedStoragePool 419CC0/BD1510).
template <class M> uint32_t aip_named_ctor(M& m, uint32_t t, uint32_t owner, uint32_t vt, uint32_t str, uint32_t len) {
    m.call(::game::exe::fn::ai::BSP_AiPlanner_ConstructBase, t, {owner});
    m.w32(t, vt);
    uint32_t S = m.local(8);
    m.w32(S, 0);
    m.w32(S + 4, 0);
    m.call(::game::exe::fn::other::BSP_NativeString_Resize, S, {len, 1});
    uint32_t data = m.u32(S + 4);
    uint32_t n = m.u32(S);
    if (data) m.call(::game::exe::fn::other::memcpy, 0, {data, str, n + 1});
    uint32_t d = t + 0x14;
    m.call(::game::exe::fn::other::BSP_NativeString_Resize, d, {n, 1});
    if (n) m.call(::game::exe::fn::other::memcpy, 0, {m.u32(d + 4), data, m.u32(d)});
    if (data) {
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {data, n + 1, 1});
    }
    return t;
}
template <class M> uint32_t aip_defendctor_a1efc0(M& m, uint32_t t, const uint32_t* a) {
    return aip_named_ctor(m, t, a[0], ::game::exe::vtable::DefendPlanner, ::game::exe::var::text::Defend, 6);
}
template <class M> uint32_t aip_duelctor_a1f500(M& m, uint32_t t, const uint32_t* a) {
    return aip_named_ctor(m, t, a[0], ::game::exe::vtable::DuelPlanner, ::game::exe::var::text::Duel, 4);
}

// 009C3000 BSP_BotTaskMoveTo_Construct: thiscall(task, owner, target), RET 8 -> EAX = this. Base ctor (kind 7),
// approach block +3F8h, vtables, +548h = 1.0, +54Ch = -Random(0, 1), initial state by flight-leader / +454h,
// bind approach, free the target object.
template <class M> uint32_t bot_movetoctor_9c3000(M& m, uint32_t t, const uint32_t* a) {
    uint32_t own = a[0], tg = a[1];
    m.call(::game::exe::fn::ai::BSP_BotTask_ConstructBase, t, {own, 7});
    uint32_t ap = t + 0x3F8;
    m.call(::game::exe::fn::ai::BotTaskMoveTo_ConstructApproachBlock, ap, {own, tg});
    m.w32(t, ::game::exe::var::rdata::rdata_D20B68);
    m.w32(ap, ::game::exe::var::rdata::rdata_D20B58);
    m.w32(t + 0x468, ::game::exe::var::rdata::rdata_D20B54);
    m.w32(t + 0x548, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    float r = m.callf(::game::exe::fn::random::between, 1, {0x00000000u, 0x3F800000u});
    m.w32(t + 0x54C, qb(r) ^ 0x80000000u);
    uint32_t s;
    if ((uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC)))
        s = m.u8(t + 0x454) ? t + 0x52C : t + 0x47C;
    else
        s = t + 0x494;
    m.w32(t + 0x310, s);
    m.call(m.u32(m.u32(s) + 4), s);
    m.call(::game::exe::fn::ai::BSP_BotApproach_BindToTask, ap, {t});
    m.call(::game::exe::fn::ship::deleteSlot, 0, {tg});
    return t;
}

// 009ACFC0 BSP_BotStateDropKamikazeAttackRun_Tick: thiscall(state, float dt unused), RET 4.
// Copies the run speed to the pilot, then commands cruise altitude with InterpolateClamped(height / speed).
template <class M> uint32_t bot_kamikazerun_9acfc0(M& m, uint32_t t, const uint32_t*) {
    uint32_t P = m.u32(t + 4);
    uint32_t C = m.u32(P + 0x18);
    m.w32(C + 0x2C0, x87_pass(m.u32(P + 0xB8)));
    m.w32(C + 0x2CC, 2);
    uint32_t P2 = m.u32(t + 4);
    uint32_t tmp = x87_pass(m.u32(P2 + 0xB4));
    uint32_t v = (m.f64(::game::exe::var::rdata::rdata_CF0DD8) > (double)a3::bitsf(tmp)) ? tmp : m.u32(::game::exe::var::rdata::rdata_CFFD60);
    uint32_t E = m.u32(P2 + 4);
    if (m.u8(E + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, E);
    uint32_t w = fst(x87_reg(m, m.f64(::game::exe::var::rdata::rdata_D1F8D0) - (double)q(m.u32(E + 0x100))));
    uint32_t u = (m.f64(::game::exe::var::rdata::rdata_CE3938) > (double)q(w)) ? m.u32(::game::exe::var::rdata::rdata_CEB4D4) : w;
    uint32_t P3 = m.u32(t + 4);
    uint32_t qv = x87_pass(fst(xm_div(m, (double)q(u), a3::bitsf(v))));
    float r = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0)), x87_pass(m.u32(::game::exe::var::rdata::rdata_CE7804)),
                                    x87_pass(m.u32(::game::exe::var::rdata::rdata_CF6560)), 0x3F800000u, qv});
    m.call(::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, t + 4, {x87_pass(m.u32(P3 + 0xA8)), x87_pass(m.u32(P3 + 0xAC)), tmp, qb(r)});
    uint32_t c2 = m.u32(m.u32(t + 4) + 0x18);
    m.w32(c2 + 0x278, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    m.w8(c2 + 0x27C, 1);
    m.w32(c2 + 0x2A8, 0);
    m.w8(c2 + 0x2AC, 1);
    m.w32(c2 + 0x2D8, 0);
    return 0;
}

// 009B9AF0 BSP_BotTaskImmelmann_Tick: thiscall(task, float dt unused), RET 4. Pitch command (+294h) from
// cos(roll) * pitch-rate - speed * K (phase != 2), control flags, phase 0 -> 1 unless |pitch| > K and |roll| < K3,
// phase -> 2 above roll CE7D20, retire when phase 2 and roll < CE3990; +2E4h &= FBh (dword).
template <class M> uint32_t bot_immelmann_9b9af0(M& m, uint32_t t, const uint32_t*) {
    if (m.u32(t + 0x3F8) != 2) {
        uint32_t A = m.u32(t + 0x2F4);
        float b = q(m.u32(A + 0xB50));
        uint32_t roll = m.u32(A + 0xC64);
        float f = q(m.u32(A + 0xC68));
        float c = q(a3::fbits(m.fcosf(q(roll))));
        double x1 = xm_mul(m, (double)c, f);
        double x2 = x87_reg(m, (double)b * m.f64(::game::exe::var::rdata::rdata_CE3D10));
        m.w32(t + 0x294, fst(xr_sub(m, x1, x2)));
    } else {
        m.w32(t + 0x294, 0);
    }
    m.w8(t + 0x298, 1);
    m.w32(t + 0x2D0, 0);
    m.w32(t + 0x288, 0);
    m.w8(t + 0x28C, 1);
    m.w32(t + 0x2D8, 0);
    m.w32(t + 0x27C, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    m.w8(t + 0x280, 1);
    m.w32(t + 0x2AC, 0);
    m.w8(t + 0x2B0, 1);
    m.w32(t + 0x2DC, 0);
    if (m.u32(t + 0x3F8) == 0) {
        uint32_t A = m.u32(t + 0x2F4);
        float ap = a3::bitsf(m.u32(A + 0xC68) & 0x7FFFFFFFu);
        bool to1 = true;
        if (ap > m.f32(::game::exe::var::rdata::rdata_CEC724)) {
            float ar = q(m.u32(A + 0xC64) & 0x7FFFFFFFu);
            if (m.f64(::game::exe::var::rdata::rdata_CE3938) > (double)ar) to1 = false;
        }
        if (!to1) {
            m.w32(t + 0x2A0, 0);
            m.w8(t + 0x2A4, 1);
            m.w32(t + 0x2D4, 0);
            return 0;
        }
        m.w32(t + 0x3F8, 1);
    }
    m.w32(t + 0x2A0, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    m.w8(t + 0x2A4, 1);
    m.w32(t + 0x2D4, 0);
    uint32_t A = m.u32(t + 0x2F4);
    if (m.f32(A + 0xC64) > m.f32(::game::exe::var::rdata::rdata_CE7D20)) m.w32(t + 0x3F8, 2);
    if (m.u32(t + 0x3F8) == 2 && m.f32(::game::exe::var::rdata::rdata_CE3990) > m.f32(A + 0xC64)) m.call(::game::exe::fn::ai::BSP_BotTask_Retire, t);
    m.w32(t + 0x2E4, m.u32(t + 0x2E4) & 0xFBu);
    return 0;
}

}  // namespace aip
