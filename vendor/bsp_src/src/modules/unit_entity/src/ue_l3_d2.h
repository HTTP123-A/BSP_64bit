// ue_l3_d2.h - luot 3 worker d2: 006CADD0 BSP_AirOps_LoadFromScene (fn 181-189). CHUA THU trong game.
// Translated from bsp_vanilla.exe (asm/lin/006cadd0.asm, capstone). Reuses the l3d_ helpers of ue_l3_d.h.
//
// 6CADD0 (ops)(src) ret 4 has 3 modes by src->[4]:
//   1 = scene property bag ([src+8]), 2 = snapshot object (vcall [src+8]->14h), 3 = Lua saved data (LuaReader).
// All 3 modes ported. Mode 3 builds the LuaPlus LuaObject IN PLACE in the outgoing argument area
// (SEntity_GetSavedEntityLuaData(out = esp) then LuaReader_Construct by value, ret 14h; LuaObjects are tracked by
// address) -> l3e_saved_lua_reader of ue_l3_e.h (Game32Env runs the exact exe sequence in asm).
#pragma once
#include "ue_l3_d.h"
#include "ue_l3_e.h"   // l3e_saved_lua_reader: LuaObject built in the argument slot (Game32Env asm)

namespace ue {

constexpr u32 l3d2_kBagFind = ::game::exe::fn::scenePropertyBag::find;            // thiscall(bag)(const char* key) ret 4 -> eax = prop {.., +4 type, +0C value}
constexpr u32 l3d2_kFormat32 = ::game::exe::fn::other::BSP_FormatToBuffer32;           // cdecl(char buf[32], fmt, int)
constexpr u32 l3d2_kRegisterPartyStock = ::game::exe::fn::planes::BSP_AirOps_RegisterPartyPlaneStock; // thiscall(bag)
constexpr u32 l3d2_kAddStock = ::game::exe::fn::planes::addStock;           // thiscall(ops)(cls, n) ret 8
constexpr u32 l3d2_kSetStockX = ::game::exe::fn::other::fn_6BF430;          // thiscall(ops)(cls, x) ret 8
constexpr u32 l3d2_kSnapStockCount = ::game::exe::fn::planes::function_6BC190;     // thiscall(snap) -> eax
constexpr u32 l3d2_kSnapSlotCount = ::game::exe::fn::planes::function_6BC270;      // thiscall(snap) -> eax

template <class E> inline u32 l3d2_find(E& e, u32 bag, u32 key) { return call_i(e, l3d2_kBagFind, bag, {key}); }

template <class E> inline void l3d2_clear_slots(E& e, u32 s) {         // 6CAE4B / 6CB408: vt0(0) of every slot, count = 0
    const u32 v = s + 0x4C;
    if (!e.r32(v + 4)) return;
    for (u32 p = e.r32(v); p != e.r32(v + 4) * 0x58 + e.r32(v); p += 0x58) call_v(e, vfn(e, p, 0), p, {0});
    e.w32(v + 4, 0);
}

template <class E> inline void l3d2_slot_state(E& e, u32 r, u32 st_) {   // [r+2Ch] = st, [r+30h] = 0 / 5.0 once
    e.w32(r + 0x2C, st_);
    e.w32(r + 0x30, 0);
    if (e.r8(r + 0x34)) {
        e.w32(r + 0x30, ::game::exe::floatBits(5.0f));
        e.w8(r + 0x34, 0);
    }
}

// ---------------------------------------------------------------- mode 1: scene property bag
template <class E> void l3d2_load_bag(E& e, u32 s, u32 src) {
    const u32 bag = e.r32(src + 8);
    call_v(e, l3d2_kRegisterPartyStock, bag, {});
    const u32 cs = e.r32(s + 0xC);
    l3d_lock(e, cs);
    const u32 n = e.r32(l3d2_find(e, bag, ::game::exe::var::text::NumSlots) + 0xC);
    l3d2_clear_slots(e, s);
    for (i32 k = (i32)n; k > 0; --k) l3d_slots_push_default(e, s);
    e.w32(s + 0x58, e.r32(l3d2_find(e, bag, ::game::exe::var::text::MaxInAirPlanes) + 0xC));
    const u32 mark = e.local_mark();
    const u32 buf = e.local(0x20);
    for (u32 k = 1; (i32)k <= 12; ++k) {                                // 6CB0D0 stock entries
        call_v(e, l3d2_kFormat32, 0, {buf, ::game::exe::var::text::PlaneStock_d, k});
        const u32 b = l3d2_find(e, bag, buf);
        if (!b || e.r32(b + 4) != 6) continue;
        const u32 sub = e.r32(b + 0xC);
        if (!sub) continue;
        const u32 name = e.r32(l3d2_find(e, sub, ::game::exe::var::planes::nameType) + 0xC);
        const u32 cnt = e.r32(l3d2_find(e, sub, ::game::exe::var::text::Count) + 0xC);
        const u32 x = e.r32(l3d2_find(e, sub, ::game::exe::var::text::SquadLimit) + 0xC);
        if (!cnt) continue;
        const u32 cls = e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, 1).eax;
        call_v(e, l3d2_kAddStock, s, {cls, cnt});
        call_v(e, l3d2_kSetStockX, s, {cls, x});
    }
    for (u32 idx = 0;; ++idx) {                                         // 6CB176 slots
        const u32 cs2 = e.r32(s + 0xC);
        l3d_lock(e, cs2);
        const u32 cnt = e.r32(s + 0x50);
        l3d_unlock(e, cs2);
        if ((i32)idx >= (i32)cnt) break;
        call_v(e, l3d2_kFormat32, 0, {buf, ::game::exe::var::text::Slot_d, idx + 1});
        const u32 b = l3d2_find(e, bag, buf);
        if (!b || e.r32(b + 4) != 6) continue;
        const u32 sub = e.r32(b + 0xC);
        if (!sub) continue;
        const u32 name = e.r32(l3d2_find(e, sub, ::game::exe::var::planes::nameType) + 0xC);
        const u32 num = e.r32(l3d2_find(e, sub, ::game::exe::var::text::Count) + 0xC);
        const u32 x10 = e.r32(l3d2_find(e, sub, ::game::exe::var::text::Arm) + 0xC);
        const u32 f = l3d2_find(e, sub, ::game::exe::var::text::FakeAllocated);
        const bool launched = f && e.r32(f + 4) == 3 && e.r8(f + 0xC) != 0;
        if (!num) continue;
        const u32 cls = e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, 1).eax;
        call_v(e, l3d_kFillSlot, s, {idx, cls, num});
        e.w32(e.r32(s + 0x4C) + idx * 0x58 + 0x10, x10);
        if (launched) l3d2_slot_state(e, e.r32(s + 0x4C) + idx * 0x58, 6);
    }
    e.local_release(mark);
    l3d_unlock(e, cs);
}

// ---------------------------------------------------------------- mode 2: snapshot object
template <class E> void l3d2_load_snapshot(E& e, u32 s, u32 src) {
    const u32 bag = e.r32(src + 8);
    const u32 o = call_i(e, vfn(e, bag, 0x14), bag, {});
    if (!o) return;
    const u32 cs = e.r32(s + 0xC);
    l3d_lock(e, cs);
    e.w32(s + 0x58, e.r32(o + 4));
    auto chk = [&](u32 bo, i32 esz, u32 j) {                            // checked operator[] of o's vectors
        const u32 b = e.r32(o + bo);
        if (!b || j >= (u32)((i32)(e.r32(o + bo + 4) - b) / esz)) invalid_param(e);
    };
    for (u32 j = 0; (i32)j < (i32)call_i(e, l3d2_kSnapStockCount, o, {}); ++j) {   // 6CB32D stock entries (0Ch)
        chk(0xC, 12, j);
        const u32 name = e.r32(e.r32(o + 0xC) + j * 12);
        chk(0xC, 12, j);
        const u32 cnt = e.r32(e.r32(o + 0xC) + j * 12 + 4);
        chk(0xC, 12, j);
        const u32 x = e.r32(e.r32(o + 0xC) + j * 12 + 8);
        const u32 cls = e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, 1).eax;
        call_v(e, l3d2_kAddStock, s, {cls, cnt});
        call_v(e, l3d2_kSetStockX, s, {cls, x});
    }
    l3d2_clear_slots(e, s);
    for (u32 k = 0; (i32)k < (i32)call_i(e, l3d2_kSnapSlotCount, o, {}); ++k) l3d_slots_push_default(e, s);
    for (u32 j = 0; j < e.r32(s + 0x50); ++j) {                        // 6CB696 slot records (14h)
        chk(0x1C, 20, j);
        const u32 name = e.r32(e.r32(o + 0x1C) + j * 20);
        chk(0x1C, 20, j);
        const u32 num = e.r32(e.r32(o + 0x1C) + j * 20 + 4);
        chk(0x1C, 20, j);
        const u32 x10 = e.r32(e.r32(o + 0x1C) + j * 20 + 8);
        chk(0x1C, 20, j);
        const u32 h = e.r16(e.r32(o + 0x1C) + j * 20 + 0xC);           // entity handle -> squadron
        u32 sq;
        if ((i32)h < (i32)e.r32(::game::exe::var::data::endOfFirstUnits)) sq = e.r32(((h - e.r32(::game::exe::var::planes::lowNumbers)) << 4) + e.r32(::game::exe::var::data::firstUnitTable) + 0xC);
        else sq = e.r32(((h - e.r32(::game::exe::var::planes::highNumbers)) << 4) + e.r32(::game::exe::var::data::secondUnitTable) + 0xC);
        chk(0x1C, 20, j);
        const u32 st_ = e.r32(e.r32(o + 0x1C) + j * 20 + 0x10);
        const u32 cls = name ? e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, 1).eax : 0u;
        call_v(e, l3d_kFillSlot, s, {j, cls, num});
        e.w32(e.r32(s + 0x4C) + j * 0x58 + 0x10, x10);
        const u32 pair = e.r32(s + 0x4C) + j * 0x58 + 0x14;
        const u32 cur = e.r32(pair + 0x14);
        if (cur != sq) {
            if (cur) e.call(l3d_kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
            e.w32(pair + 0x14, sq);
            if (sq) e.call(l3d_kObserverRegisterPair, sq, nullptr, 0, RET_VOID, pair);
        }
        const u32 r = e.r32(s + 0x4C) + j * 0x58;
        if (e.r32(r + 0x2C) == 2 && st_ == 3) e.w32(r + 0xC, e.r32(r + 8));
        l3d2_slot_state(e, r, st_);
    }
    l3d_unlock(e, cs);
}

// ---------------------------------------------------------------- mode 3: Lua saved data (6CB894..6CC5A3)
// Locals mirror the exe frame F (esp after the 4 register pushes): L + F offset, so a field the reader does not write
// keeps its previous value exactly as in the exe. Reader R = F+44h (vt CE44FC, LuaObject vector R+4: begin R+8, end R+0Ch).
// Keys/out descriptors are 8-byte structs passed by value {tag, value}: tag 0 = string key, 1 = int, 2 = float,
// 3 = bool (byte), 4 = object; ReadField(R)(key, out) ret 10h, ReadFieldOrDefault(R)(key, out, def) ret 18h, vt+10h = ReadField.
constexpr u32 l3d2_kEnterKey = ::game::exe::fn::saved::enterKey, l3d2_kHasKey = ::game::exe::fn::script::BSP_LuaReader_HasKey, l3d2_kReadField = ::game::exe::fn::saved::readField;
constexpr u32 l3d2_kReadFieldOrDefault = ::game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, l3d2_kLeaveKey = ::game::exe::fn::saved::leaveKey, l3d2_kLuaObjectDestruct = ::game::exe::fn::lua::end;
constexpr u32 l3d2_kList10BuyNode = ::game::exe::fn::shared::makeValueNode, l3d2_kList10IncSize = ::game::exe::fn::other::valueListGrow;   // list [ops+10h] of dwords
constexpr u32 l3d2_kList40BuyNode = ::game::exe::fn::menu::STL_List_BuyNode12, l3d2_kList40IncSize = ::game::exe::fn::other::fn_6C8930;   // list [ops+40h] of {cls, n, x}
constexpr u32 l3d2_kTrackRecordAdd = ::game::exe::fn::other::fn_6CAA10;                                   // thiscall(vec [ops+A4h])(rec*) ret 4
template <class E> void l3d2_load_lua(E& e, u32 s, u32 L) {
    const u32 R = L + 0x44;
    auto enter = [&](u32 t, u32 v) { call_v(e, l3d2_kEnterKey, R, {t, v}); };
    auto has = [&](u32 t, u32 v) { return (call_i(e, l3d2_kHasKey, R, {t, v}) & 0xFF) != 0; };
    auto leave = [&]() { call_v(e, l3d2_kLeaveKey, R, {}); };
    auto rd = [&](u32 key, u32 t, u32 dst) { call_v(e, l3d2_kReadField, R, {0, key, t, dst}); };
    auto rdv = [&](u32 key, u32 t, u32 dst) { call_v(e, vfn(e, R, 0x10), R, {0, key, t, dst}); };   // vt+10h
    l3e_saved_lua_reader(e, e.r32(s + 0x7C), R);                       // 6CB8A0..6CB8B3
    enter(0, ::game::exe::var::text::airBase);
    if (has(0, ::game::exe::var::text::readySlots)) {                                            // 6CB904 list [ops+10h]
        enter(0, ::game::exe::var::text::readySlots);
        for (e.w32(L + 0x14, 0); has(1, e.r32(L + 0x14)); e.w32(L + 0x14, e.r32(L + 0x14) + 1)) {
            call_v(e, l3d2_kReadField, R, {1, e.r32(L + 0x14), 1, L + 0x34});   // key {1, i} -> out {1, &F34}
            const u32 lst = s + 0x10, head = e.r32(s + 0x14);            // inline push_back
            const u32 nd = call_i(e, l3d2_kList10BuyNode, lst, {head, e.r32(head + 4), L + 0x34});
            e.w32(L + 0x20, nd);
            call_v(e, l3d2_kList10IncSize, lst, {1});
            e.w32(head + 4, e.r32(L + 0x20));
            e.w32(e.r32(e.r32(L + 0x20) + 4), e.r32(L + 0x20));
        }
        leave();
    }
    const u32 cs1 = e.r32(s + 4);                                       // 6CB9BB queue [ops+84h]
    l3d_lock(e, cs1);
    if (has(0, ::game::exe::var::text::landingSquadrons)) {
        enter(0, ::game::exe::var::text::landingSquadrons);
        for (u32 i = 0; has(1, i); ++i) {
            enter(1, i);
            rdv(::game::exe::var::text::squadronID, 4, L + 0x34);
            rd(::game::exe::var::text::waitingPos, 1, L + 0x20);
            leave();
            const u32 rec = L + 0xC8;
            e.w32(rec, e.r32(L + 0x34));
            e.w32(rec + 4, e.r32(s + 0x80));
            e.w32(rec + 8, e.r32(L + 0x20));
            e.w32(rec + 0xC, 0);
            e.w32(rec + 0x10, 0x3F800000u);
            call_v(e, l3d_kQueueAppendRecord, s + 0x84, {rec});
        }
        leave();
    }
    l3d_unlock(e, cs1);
    const u32 cs2 = e.r32(s + 8);                                       // 6CBB31 tracked records [ops+A4h]
    l3d_lock(e, cs2);
    if (has(0, ::game::exe::var::text::landingPlanes)) {
        enter(0, ::game::exe::var::text::landingPlanes);
        for (u32 i = 0; has(1, i); ++i) {
            enter(1, i);
            rdv(::game::exe::var::text::planeID, 4, L + 0x34);
            rd(::game::exe::var::text::distance, 2, L + 0x20);
            rd(::game::exe::var::text::speedmul, 2, L + 0x38);
            rd(::game::exe::var::text::leftside, 3, L + 0x1F);
            rd(::game::exe::var::text::abort, 3, L + 0x67);
            rdv(::game::exe::var::text::state, 1, L + 0x28);
            leave();
            const u32 rec = L + 0xC8;
            e.w8(rec + 0xD, e.r8(L + 0x1F));
            e.w32(rec, e.r32(L + 0x34));
            e.w32(rec + 4, e.r32(L + 0x20));
            e.w32(rec + 8, e.r32(L + 0x38));
            e.w32(rec + 0x10, e.r32(L + 0x28));
            e.w8(rec + 0xC, e.r8(L + 0x67));
            call_v(e, l3d2_kTrackRecordAdd, s + 0xA4, {rec});
        }
        leave();
    }
    l3d_unlock(e, cs2);
    rdv(::game::exe::var::text::launchingSquadronID, 4, L + 0x34);                                         // 6CBD7C squadron pair [ops+24h]
    {
        const u32 sq = e.r32(L + 0x34), pair = s + 0x24, cur = e.r32(s + 0x38);
        if (cur != sq) {
            if (cur) e.call(l3d_kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
            e.w32(pair + 0x14, sq);
            if (sq) e.call(l3d_kObserverRegisterPair, sq, nullptr, 0, RET_VOID, pair);
        }
    }
    rd(::game::exe::var::text::maxInAirPlanes, 1, s + 0x58);
    call_v(e, l3d2_kReadFieldOrDefault, R, {0, ::game::exe::var::text::runwayFailure, 3, s + 0x1C, 3, 0});   // default bool false (byte)
    call_v(e, l3d2_kReadFieldOrDefault, R, {0, ::game::exe::var::text::hangarFailure, 3, s + 0x1D, 3, 0});
    call_v(e, l3d2_kReadFieldOrDefault, R, {0, ::game::exe::var::text::suppplanetypes, 1, s + 0x20, 1, 3});
    const u32 cs3 = e.r32(s + 0xC);                                     // 6CBEC9 slots
    e.w32(L + 0x10, cs3);
    l3d_lock(e, cs3);
    if (has(0, ::game::exe::var::text::slots)) {
        enter(0, ::game::exe::var::text::slots);
        e.w32(L + 0x18, 0);
        for (u32 j = 0;; ++j) {
            e.w32(L + 0x24, j);
            if (!has(1, j)) break;
            if (!(e.r32(s + 0x50) > j)) l3d_slots_push_default(e, s);
            const u32 base = e.r32(s + 0x4C);
            enter(1, j);
            rd(::game::exe::var::text::classID, 1, L + 0x34);
            rd(::game::exe::var::text::count, 1, L + 0x20);
            rd(::game::exe::var::text::equipment, 1, L + 0x6C);
            rdv(::game::exe::var::text::squadronID, 4, L + 0x38);
            rdv(::game::exe::var::text::targetID, 4, L + 0x14);
            rdv(::game::exe::var::text::state, 1, L + 0x68);
            const u32 name = e.r32(L + 0x34);
            const u32 cls = name ? e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, 1).eax : 0u;
            const u32 r = base + e.r32(L + 0x18);
            if (e.r32(r + 4) != cls) {
                e.w32(r + 4, cls);
                e.w32(r + 0x10, cls ? e.r32(cls + 0x134) : 0u);
            }
            e.w32(r + 8, e.r32(L + 0x20));
            e.w32(r + 0x10, e.r32(L + 0x6C));
            const u32 sq = e.r32(L + 0x38);
            if (sq) {
                const u32 pair = r + 0x14, cur = e.r32(pair + 0x14);
                if (cur != sq) {
                    if (cur) e.call(l3d_kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
                    e.w32(pair + 0x14, sq);
                    e.call(l3d_kObserverRegisterPair, sq, nullptr, 0, RET_VOID, pair);
                }
            }
            {
                const u32 v = e.r32(L + 0x14), pair = r + 0x38, cur = e.r32(r + 0x4C);
                if (cur != v) {
                    if (cur) e.call(l3d_kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
                    e.w32(pair + 0x14, v);
                    if (v) e.call(l3d_kObserverRegisterPair, v, nullptr, 0, RET_VOID, pair);
                }
            }
            const u32 st_ = e.r32(L + 0x68);
            if (e.r32(r + 0x2C) == 2 && st_ == 3) e.w32(r + 0xC, e.r32(r + 8));
            l3d2_slot_state(e, r, st_);
            leave();
            e.w32(L + 0x18, e.r32(L + 0x18) + 0x58);
        }
        leave();
    }
    l3d_unlock(e, cs3);
    if (has(0, ::game::exe::var::text::stock)) {                                            // 6CC3F2 list [ops+40h]
        enter(0, ::game::exe::var::text::stock);
        for (e.w32(L + 0x14, 0); has(1, e.r32(L + 0x14)); e.w32(L + 0x14, e.r32(L + 0x14) + 1)) {
            enter(1, e.r32(L + 0x14));
            rd(::game::exe::var::text::classID, 1, L + 0x6C);
            rd(::game::exe::var::text::count, 1, L + 0x68);
            rd(::game::exe::var::text::squadLimit, 1, L + 0x10);
            leave();
            const u32 cls = e.call(l3d_kVehicleClassGetOrCreateThunk, e.r32(L + 0x6C), nullptr, 0, RET_EAX, 1).eax;
            const u32 rec = L + 0xC8;
            e.w32(rec + 8, e.r32(L + 0x10));
            e.w32(rec, cls);
            e.w32(rec + 4, e.r32(L + 0x68));
            const u32 lst = s + 0x40, head = e.r32(lst + 4);
            const u32 nd = call_i(e, l3d2_kList40BuyNode, lst, {head, e.r32(head + 4), rec});
            call_v(e, l3d2_kList40IncSize, lst, {1});
            e.w32(head + 4, nd);
            e.w32(e.r32(nd + 4), nd);
        }
        leave();
    }
    leave();                                                            // 6CC55C: the outer key CF88BC
    e.w32(R, ::game::exe::vtable::LuaReader);                                                 // inline ~LuaReader
    const u32 b = e.r32(R + 8);
    if (b) {
        for (u32 p = b, end = e.r32(R + 0xC); p != end; p += 0x14) call_v(e, l3d2_kLuaObjectDestruct, p, {});
        call_v(e, l3d_kFree, 0, {e.r32(R + 8)});
    }
}

// ---------------------------------------------------------------- 006CADD0 BSP_AirOps_LoadFromScene (ops)(src) ret 4
template <class E> void airops_load_from_scene_6cadd0(E& e, u32 s, u32 src) {
    const u32 mode = e.r32(src + 4);
    if (mode == 1) l3d2_load_bag(e, s, src);
    else if (mode == 2) l3d2_load_snapshot(e, s, src);
    else if (mode == 3) {
        const u32 mark = e.local_mark();
        l3d2_load_lua(e, s, e.local(0xF0));
        e.local_release(mark);
    }
}

}  // namespace ue
