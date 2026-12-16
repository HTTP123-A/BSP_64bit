// ue_l3_d.h - luot 3 worker d: AirOps (fn 170-189, 6CADD0 last). CHUA THU trong game.
// Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone). Helpers: prefix l3d_. Template<class E>, namespace ue.
// SEH frames of the exe (6C47F0, 6CA410, 6C0B50, 6C7E20, ...) are not rebuilt (same rule as luot 1-2): the exe does
// not throw on these paths; the unwind funclets only run destructors of locals.
#pragma once
#include "ue_env.h"

namespace ue {

constexpr u32 l3d_kEnterCs = ::game::exe::var::imports::enterCriticalSection, l3d_kLeaveCs = ::game::exe::var::imports::leaveCriticalSection;      // IAT EnterCriticalSection / LeaveCriticalSection
constexpr u32 l3d_kGame = ::game::exe::var::theGame;
constexpr u32 l3d_kFree = ::game::exe::fn::ship::deleteSlot, l3d_kFree2 = ::game::exe::fn::crt::free, l3d_kOperatorNew = ::game::exe::fn::memory::takeBytes;
constexpr u32 l3d_kStockAvailable = ::game::exe::fn::planes::stockOf;    // thiscall(ops)(out8*, cls) ret 8 -> eax = out {have, limit}
constexpr u32 l3d_kSlotCapacity = ::game::exe::fn::other::BSP_AirOps_SlotCapacity;      // thiscall(ops)(slot) ret 4 -> eax
constexpr u32 l3d_kPublishSlot = ::game::exe::fn::planes::publishSlot;       // thiscall(ops)(slot) ret 4
constexpr u32 l3d_kCommittedPlanes = ::game::exe::fn::planes::committed;   // thiscall(ops) -> eax
constexpr u32 l3d_kCanFillSlot = ::game::exe::fn::other::BSP_AirOps_CanFillSlot;       // thiscall(ops)(slot, cls, n) ret 0Ch -> al
constexpr u32 l3d_kFillSlot = ::game::exe::fn::planes::fillSlot;          // thiscall(ops)(slot, cls, n) ret 0Ch
constexpr u32 l3d_kVehicleClassGetOrCreate = ::game::exe::fn::unitClass::byNumber;   // ECX = name, DL = create -> eax
constexpr u32 l3d_kBroadcast = ::game::exe::fn::unit::sendToOthers;         // thiscall(owner)(msg, x) ret 8
constexpr u32 l3d_kNotifySlot0C = ::game::exe::fn::entity::runsOut;      // ECX = owner, EDX = code, (x) ret 4
constexpr u32 l3d_kSendToPeer = ::game::exe::fn::network::BSP_Entity_SendMessageToPeer;        // thiscall(owner)(peer, msg) ret 8
constexpr u32 l3d_kSetSlotMsgConstruct = ::game::exe::fn::planes::slotIsSetMessage;       // thiscall(msg)(ops, slot) ret 8
constexpr u32 l3d_kLandingSlotMsgConstruct = ::game::exe::fn::planes::slotMessage;   // thiscall(msg)(ops, slot) ret 8 -> eax = msg
constexpr u32 l3d_kQueueAppendRecord = ::game::exe::fn::other::BSP_AirOpsQueue_AppendRecord;         // thiscall(queue)(rec*) ret 4
constexpr u32 l3d_kSlotRecordCopyConstruct = ::game::exe::fn::planes::copySlot;   // thiscall(dst)(src) ret 4
constexpr u32 l3d_kObserverUnregisterPair = ::game::exe::fn::entity::watchEnds;    // ECX = subject, EDX = pair
constexpr u32 l3d_kCallbackOwnerDestroy = ::game::exe::fn::observer::end;      // thiscall(p)
constexpr u32 l3d_kListClear6c1430 = ::game::exe::fn::other::STL_List_Clear_006c1430;           // thiscall(list)
constexpr u32 l3d_kCsDestroyOwned = ::game::exe::fn::effects::endLock;            // thiscall(p)
constexpr u32 l3d_kListErase6c93f0 = ::game::exe::fn::other::fn_6C93F0;           // thiscall(list)(out*, list, first, list, head) ret 14h

// lock helper of the exe (ScopedLock local {CE37FC, cs}): enter + [cs+18h]++ / [cs+18h]-- + leave
template <class E> inline void l3d_lock(E& e, u32 cs) {
    if (!cs) return;
    call_v(e, e.r32(l3d_kEnterCs), 0, {cs});
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
}
template <class E> inline void l3d_unlock(E& e, u32 cs) {
    if (!cs) return;
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
    call_v(e, e.r32(l3d_kLeaveCs), 0, {cs});
}

// ---------------------------------------------------------------- 006C47F0 BSP_AirOps_ApplySlotSetup (ops)(msg) ret 4
template <class E> void airops_apply_slot_setup_6c47f0(E& e, u32 s, u32 m) {
    const u32 n = e.r32(m + 0x28), x2c = e.r32(m + 0x2C), slot = e.r32(m + 0x20), name = e.r32(m + 0x24);
    u32 cls = 0;
    if (name) cls = e.call(l3d_kVehicleClassGetOrCreate, name, nullptr, 0, RET_EAX, (x2c & 0xFFFFFF00u) | 1u).eax;   // 6C482E mov dl,1
    if ((call_i(e, l3d_kCanFillSlot, s, {slot, cls, n}) & 0xFF) != 0) {
        call_v(e, l3d_kFillSlot, s, {slot, cls, n});
        e.w32(slot * 0x58 + e.r32(s + 0x4C) + 0x10, x2c);
        call_v(e, l3d_kBroadcast, e.r32(s + 0x7C), {m, e.r32(m + 0x14)});
        const u32 a0 = 0;
        e.call(l3d_kNotifySlot0C, e.r32(s + 0x7C), &a0, 1, RET_VOID, 4);
        return;
    }
    const u32 mark = e.local_mark();
    const u32 msg = e.local(0x30);
    call_v(e, l3d_kSetSlotMsgConstruct, msg, {s, slot});                // 6C489A
    const u32 mode = e.r32(e.r32(l3d_kGame) + 0x1FE4);
    if (mode == 1) call_v(e, l3d_kSendToPeer, e.r32(s + 0x7C), {e.r32(m + 0x14), msg});   // 6C48C8
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006CA410 BSP_AirOpsBlock_Destruct (blk)
template <class E> void airops_block_destruct_6ca410(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CF88A0);
    call_v(e, l3d_kCsDestroyOwned, s + 4, {});
    call_v(e, l3d_kCsDestroyOwned, s + 8, {});
    call_v(e, l3d_kCsDestroyOwned, s + 0xC, {});
    for (u32 off : {0x80u, 0x3Cu}) {                                   // 6CA457 / 6CA46B: vt0(1) scalar deleting dtor
        const u32 p = e.r32(s + off);
        if (p) call_v(e, vfn(e, p, 0), p, {1});
    }
    const u32 L = s + 0xEC, head = e.r32(s + 0xF0);
    const u32 mark = e.local_mark();
    call_v(e, l3d_kListErase6c93f0, L, {e.local(8), L, e.r32(head), L, head});   // 6CA498 erase(begin, end)
    e.local_release(mark);
    call_v(e, l3d_kFree, 0, {e.r32(L + 4)});
    e.w32(L + 4, 0);
    e.w32(L + 8, 0);
    call_v(e, l3d_kListClear6c1430, s + 0xC0 + 0x14, {});
    call_v(e, l3d_kCallbackOwnerDestroy, s + 0xC0, {});
    call_v(e, l3d_kListClear6c1430, s + 0xB4, {});
    const u32 a = e.r32(s + 0xA8);
    if (a) call_v(e, l3d_kFree, 0, {a});
    e.w32(s + 0xA8, 0);
    e.w32(s + 0xAC, 0);
    e.w32(s + 0xB0, 0);
    const u32 b = e.r32(s + 0x84 + 0x14);
    if (b) call_v(e, l3d_kFree2, 0, {b});
    call_v(e, l3d_kCallbackOwnerDestroy, s + 0x84, {});
    call_v(e, l3d_kListClear6c1430, s + 0x5C + 0x14, {});
    call_v(e, l3d_kCallbackOwnerDestroy, s + 0x5C, {});
    if (e.r32(s + 0x4C)) {
        for (u32 i = 0; i < e.r32(s + 0x50); ++i) {                    // 6CA546 slot records: vt0(0)
            const u32 r = e.r32(s + 0x4C) + i * 0x58;
            call_v(e, vfn(e, r, 0), r, {0});
        }
        call_v(e, l3d_kFree2, 0, {e.r32(s + 0x4C)});
    }
    call_v(e, 0x65B590, s + 0x40, {});
    call_v(e, ::game::exe::fn::other::BSP_ObserverMember_Cleanup, s + 0x24, {});                                 // BSP_ObserverMember_Cleanup
    call_v(e, ::game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage, s + 0x10, {});                                 // BSP_AwardIndexList_DestroyActualStorage
}

// ---------------------------------------------------------------- 006C0B50 BSP_AirOps_QueueIncoming (ops)(unit) ret 4 -> eax
template <class E> u32 airops_queue_incoming_6c0b50(E& e, u32 s, u32 u) {
    const u32 cs1 = e.r32(s + 4);
    l3d_lock(e, cs1);
    u32 mx = 0, found = 0;
    {
        u32 p = e.r32(s + 0x98);
        const u32 end = p + e.r32(s + 0x9C) * 20;
        bool append = true;
        for (; p != end; p += 0x14) {
            if (e.r32(p) == u) {
                found = e.r32(p + 4);
                append = (found == 0);
                break;
            }
            const u32 c = e.r32(p + 8);
            if ((i32)c >= (i32)mx) mx = c + 1;
        }
        if (append) {
            const u32 mark = e.local_mark();
            const u32 rec = e.local(0x14);
            e.w32(rec, u);
            e.w32(rec + 4, e.r32(s + 0x80));
            e.w32(rec + 8, mx);
            e.w32(rec + 0xC, 0);                                        // 0.0f
            e.w32(rec + 0x10, 0x3F800000u);                             // [D7A24C] 1.0f
            call_v(e, l3d_kQueueAppendRecord, s + 0x84, {rec});         // 6C0C1A
            e.local_release(mark);
        }
    }
    l3d_unlock(e, cs1);
    if (found) return found;
    const u32 cs2 = e.r32(s + 0xC);
    l3d_lock(e, cs2);
    u32 idx = 0;
    for (u32 r = e.r32(s + 0x4C); r != e.r32(s + 0x50) * 0x58 + e.r32(s + 0x4C); r += 0x58, ++idx) {
        if (e.r32(r + 0x28) != u) continue;
        e.w32(r + 0x2C, 4);
        e.w32(r + 0x30, 0);
        if (e.r8(r + 0x34)) {
            e.w32(r + 0x30, ::game::exe::floatBits(5.0f));                               // [CE3850] 5.0f
            e.w8(r + 0x34, 0);
        }
        const u32 a0 = 0;
        e.call(l3d_kNotifySlot0C, e.r32(s + 0x7C), &a0, 1, RET_VOID, 4);   // 6C0CBB
        const u32 mark = e.local_mark();
        const u32 msg = call_i(e, l3d_kLandingSlotMsgConstruct, e.local(0x30), {s, idx});
        call_v(e, l3d_kBroadcast, e.r32(s + 0x7C), {msg, 0});
        e.local_release(mark);
    }
    l3d_unlock(e, cs2);
    return e.r32(s + 0x80);
}

// ---------------------------------------------------------------- 006C0F00 BSP_AirOps_FillSlot (ops)(slot, cls, n) ret 0Ch
template <class E> void airops_fill_slot_6c0f00(E& e, u32 s, u32 slot, u32 cls, u32 n) {
    const u32 r = slot * 0x58 + e.r32(s + 0x4C);
    const u32 old = e.r32(r + 4);
    const u32 mark = e.local_mark();
    const u32 out = e.local(8);
    if ((i32)e.r32(call_i(e, l3d_kStockAvailable, s, {out, cls}) + 4) < (i32)n)
        n = e.r32(call_i(e, l3d_kStockAvailable, s, {out, cls}) + 4);
    if ((i32)call_i(e, l3d_kSlotCapacity, s, {slot}) < (i32)n) n = call_i(e, l3d_kSlotCapacity, s, {slot});
    u32 have = e.r32(call_i(e, l3d_kStockAvailable, s, {out, cls}));
    if (old == cls) have += e.r32(r + 8);
    // take planes from other ready slots (status 1 / 5), last slot first; pass 1: same class only, pass 2: any class
    auto take = [&](bool same_cls) {
        const u32 cs = e.r32(s + 0xC);
        if (cs) {
            call_v(e, e.r32(l3d_kEnterCs), 0, {cs});
            e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
        }
        const u32 cnt = e.r32(s + 0x50);
        if (cs) {
            e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
            call_v(e, e.r32(l3d_kLeaveCs), 0, {cs});
        }
        for (i32 i = (i32)cnt - 1; i >= 0; --i) {
            if ((i32)have >= (i32)n) break;
            if ((u32)i == slot) continue;
            const u32 o = e.r32(s + 0x4C) + (u32)i * 0x58;
            if (same_cls && e.r32(o + 4) != cls) continue;
            const u32 st_ = e.r32(o + 0x2C);
            if (st_ != 1 && st_ != 5) continue;
            const u32 c = e.r32(o + 8);
            u32 t = n - have;
            if ((i32)c < (i32)t) t = c;
            e.w32(o + 8, c - t);
            have += t;
        }
    };
    if ((i32)have < (i32)n) take(true);
    const u32 tot = e.r32(s + 0x58);
    have = tot - call_i(e, l3d_kCommittedPlanes, s, {}) + e.r32(r + 8);
    if ((i32)have < (i32)n) take(false);
    e.local_release(mark);
    if (e.r32(r + 4) != cls) {
        e.w32(r + 4, cls);
        e.w32(r + 0x10, cls ? e.r32(cls + 0x134) : 0u);
    }
    e.w32(r + 8, n);
    if (old != cls) call_v(e, l3d_kPublishSlot, s, {slot});
}

// push_back of a default AirOpsSlotRecord (inline temporary, 6C7EA0 / 6C8460): vt CF6564, pairs CF6514 @14h /
// CF652C @38h; grow 2*cap+2 = new + copy + vt0(0) of the old records + free; then inline destructor of the temporary.
template <class E> void l3d_slots_push_default(E& e, u32 s) {
    const u32 v = s + 0x4C;
    const u32 mark = e.local_mark();
    const u32 t = e.local(0x58);
    for (u32 o = 0; o < 0x58; o += 4) e.w32(t + o, 0);             // padding bytes after +24h/+34h/+48h: stack garbage in the exe
    e.w32(t, ::game::exe::vtable::PlanesSlot);
    e.w32(t + 0xC, 3);
    e.w8(t + 0x24, 1);
    e.w32(t + 0x14, ::game::exe::vtable::SquadronWatcher);
    e.w32(t + 0x2C, 1);
    e.w32(t + 0x30, 0);
    e.w8(t + 0x34, 0);
    e.w8(t + 0x48, 1);
    e.w32(t + 0x38, ::game::exe::vtable::SlotTarget);
    e.w32(t + 0x50, 9);
    e.w32(t + 0x54, s);
    if (e.r32(v + 4) == e.r32(v + 8)) {                            // 6C7F26 full: grow
        const u32 cap = e.r32(v + 8) * 2 + 2;
        e.w32(v + 8, cap);
        const u32 nb = call_i(e, l3d_kOperatorNew, 0, {cap * 0x58});
        for (u32 i = 0; i < e.r32(v + 4); ++i) {
            const u32 d = nb + i * 0x58;
            if (d) call_v(e, l3d_kSlotRecordCopyConstruct, d, {e.r32(v) + i * 0x58});
            const u32 o = e.r32(v) + i * 0x58;
            call_v(e, vfn(e, o, 0), o, {0});
        }
        if (e.r32(v)) call_v(e, l3d_kFree2, 0, {e.r32(v)});
        e.w32(v, nb);
    }
    const u32 d = e.r32(v + 4) * 0x58 + e.r32(v);
    if (d) call_v(e, l3d_kSlotRecordCopyConstruct, d, {t});
    e.w32(v + 4, e.r32(v + 4) + 1);
    e.w32(t, ::game::exe::vtable::PlanesSlot);                                             // inline ~AirOpsSlotRecord of the temporary
    e.w32(t + 0x38, ::game::exe::var::rdata::rdata_CF64AC);
    if (e.r32(t + 0x4C)) e.call(l3d_kObserverUnregisterPair, e.r32(t + 0x4C), nullptr, 0, RET_VOID, t + 0x38);
    call_v(e, l3d_kCallbackOwnerDestroy, t + 0x38, {});
    e.w32(t + 0x14, ::game::exe::var::rdata::rdata_CF6494);
    if (e.r32(t + 0x28)) e.call(l3d_kObserverUnregisterPair, e.r32(t + 0x28), nullptr, 0, RET_VOID, t + 0x14);
    call_v(e, l3d_kCallbackOwnerDestroy, t + 0x14, {});
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006C7E20 BSP_AirOps_ResizeSlots (ops)(n) ret 4
// Grow: inline temporary AirOpsSlotRecord (58h bytes, vt CF6564, pairs CF6514 @14h / CF652C @38h), copy-constructed into
// the vector (grow 2*cap+2 with copy + vt0(0) of the old records), then destroyed inline. Shrink: vt0(0) of the tail.
template <class E> void airops_resize_slots_6c7e20(E& e, u32 s, u32 n) {
    const u32 cs = e.r32(s + 0xC);
    l3d_lock(e, cs);
    while (e.r32(s + 0x50) < n) l3d_slots_push_default(e, s);
    while (e.r32(s + 0x50) > n) {
        e.w32(s + 0x50, e.r32(s + 0x50) - 1);
        const u32 r = e.r32(s + 0x4C) + e.r32(s + 0x50) * 0x58;
        call_v(e, vfn(e, r, 0), r, {0});
    }
    l3d_unlock(e, cs);
}

// ---------------------------------------------------------------- 006C83B0 BSP_AirOps_ApplySlotRecordMessage84 (ops)(msg) ret 4
constexpr u32 l3d_kVehicleClassGetOrCreateThunk = ::game::exe::fn::plane::classOf;   // ECX = name (mov dl,1; jmp 964790), EDX passes through
constexpr u32 l3d_kCheckSquadronHandle = ::game::exe::fn::planes::AirOpsSlot_CheckSquadronHandle;            // thiscall(msg) -> eax
constexpr u32 l3d_kObserverRegisterPair = ::game::exe::fn::entity::watch;           // ECX = subject, EDX = pair
template <class E> void airops_apply_slot_record_msg84_6c83b0(E& e, u32 s, u32 m) {
    const u32 idx = e.r32(m + 0x20);
    if (idx >= e.r32(s + 0x50)) {                                       // 6C83E8 grow the slot vector up to idx
        const u32 cs = e.r32(s + 0xC);
        l3d_lock(e, cs);
        while (idx >= e.r32(s + 0x50)) l3d_slots_push_default(e, s);
        l3d_unlock(e, cs);
    }
    const u32 r = idx * 0x58 + e.r32(s + 0x4C);
    const u32 st_ = e.r32(m + 0x24), name = e.r32(m + 0x28), n = e.r32(m + 0x2C);
    const u32 cls = name ? e.call(l3d_kVehicleClassGetOrCreateThunk, name, nullptr, 0, RET_EAX, m).eax : 0u;
    if (e.r32(r + 4) != cls) {
        e.w32(r + 4, cls);
        e.w32(r + 0x10, cls ? e.r32(cls + 0x134) : 0u);
    }
    const u32 old = e.r32(r + 0x2C);
    e.w32(r + 8, n);
    e.w32(r + 0x10, e.r32(m + 0x30));
    if (old == 2 && st_ == 3) e.w32(r + 0xC, n);
    e.w32(r + 0x2C, st_);
    e.w32(r + 0x30, 0);
    if (e.r8(r + 0x34)) {
        e.w32(r + 0x30, ::game::exe::floatBits(5.0f));                                   // [CE3850] 5.0f
        e.w8(r + 0x34, 0);
    }
    const u32 sq = call_i(e, l3d_kCheckSquadronHandle, m, {});
    const u32 pair = r + 0x14, cur = e.r32(r + 0x28);
    if (cur != sq) {
        if (cur) e.call(l3d_kObserverUnregisterPair, cur, nullptr, 0, RET_VOID, pair);
        e.w32(pair + 0x14, sq);
        if (sq) e.call(l3d_kObserverRegisterPair, sq, nullptr, 0, RET_VOID, pair);
    }
    call_v(e, l3d_kPublishSlot, s, {idx});
}

// ---------------------------------------------------------------- 006D4EB0 BSP_AirOpsStockSnapshot_Read (snap)(bitreader) ret 4
constexpr u32 l3d_kBitReadDword = ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword;    // thiscall(cursor)(out*, bits) ret 8 (*out = 0 then ReadBits)
constexpr u32 l3d_kBitReadWord = ::game::exe::fn::reader::bits;     // thiscall(cursor)(out16*, bits) ret 8
constexpr u32 l3d_kVec12Resize = ::game::exe::fn::planes::fn_6CA010;     // thiscall(vec)(n, T{3 dwords} by value) ret 10h
constexpr u32 l3d_kVec20Resize = ::game::exe::fn::planes::fn_6CA0F0;     // thiscall(vec)(n, T{5 dwords} by value) ret 18h
template <class E> inline void l3d_vec_check(E& e, u32 v, u32 i, i32 esz) {   // checked operator[]: _invalid_parameter_noinfo
    const u32 b = e.r32(v + 4);
    if (!b || i >= (u32)((i32)(e.r32(v + 8) - b) / esz)) call_v(e, ::game::exe::fn::crt::invalidParameter, 0, {});
}
template <class E> void airops_stock_snapshot_read_6d4eb0(E& e, u32 s, u32 rd) {
    const u32 cur = rd + 4;
    const u32 mark = e.local_mark();
    const u32 cnt = e.local(4);
    call_v(e, l3d_kBitReadDword, cur, {s + 4, 6});
    call_v(e, l3d_kBitReadDword, cur, {cnt, 6});
    u32 v = s + 8;
    call_v(e, l3d_kVec12Resize, v, {e.r32(cnt), 0, 0, 0});
    for (u32 i = 0; i < e.r32(cnt); ++i) {
        static const u32 f12[3][2] = {{0, 10}, {4, 8}, {8, 3}};
        for (const auto& f : f12) {
            l3d_vec_check(e, v, i, 12);
            call_v(e, l3d_kBitReadDword, cur, {e.r32(v + 4) + i * 12 + f[0], f[1]});
        }
    }
    call_v(e, l3d_kBitReadDword, cur, {cnt, 6});
    v = s + 0x18;
    call_v(e, l3d_kVec20Resize, v, {e.r32(cnt), 0, 0, 0, 0, 0});
    for (u32 i = 0; i < e.r32(cnt); ++i) {
        static const u32 f20[5][3] = {{0, 10, 0}, {4, 6, 0}, {8, 4, 0}, {0xC, 12, 1}, {0x10, 3, 0}};
        for (const auto& f : f20) {
            l3d_vec_check(e, v, i, 20);
            call_v(e, f[2] ? l3d_kBitReadWord : l3d_kBitReadDword, cur, {e.r32(v + 4) + i * 20 + f[0], f[1]});
        }
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006CCDA0 BSP_AirOps_SlotCommand (ops)(slot, cmd, tgt, x50, commit) ret 14h -> eax
// eax: 0 = no class / bad state, 1 = done (or would be done when commit = 0), 2 = refused.
constexpr u32 l3d_kFreeStockForClass = ::game::exe::fn::planes::leftOf;   // thiscall(ops)(cls) ret 4 -> eax
constexpr u32 l3d_kAssignSlotClass = ::game::exe::fn::planes::setClassOfSlot;     // thiscall(rec)(cls, n) ret 8
constexpr u32 l3d_kSlotSetTarget = ::game::exe::fn::ai::BSP_AirOpsSlot_SetTarget;       // thiscall(rec)(tgt) ret 4
constexpr u32 l3d_kQueueSlot = ::game::exe::fn::planes::queueSlot;           // thiscall(ops)(slot) ret 4
constexpr u32 l3d_kCancelQueuedSlot = ::game::exe::fn::other::BSP_AirOps_CancelQueuedSlot;    // thiscall(ops)(slot) ret 4
constexpr u32 l3d_kHoldFire = ::game::exe::fn::weapons::BSP_WeaponDirector_HoldFire;            // thiscall(director)
constexpr u32 l3d_kCmdTargetFromEntity = ::game::exe::fn::planes::targetOfUnit; // thiscall(ct)(ent, f) ret 8 -> eax
constexpr u32 l3d_kCmdTargetInitPosition = ::game::exe::fn::planes::targetOfPlace;   // thiscall(ct)(pos*, f) ret 8 -> eax
constexpr u32 l3d_kPoseWorldPosRefreshed = ::game::exe::fn::entity::worldPosition;   // thiscall(ent) -> eax = &pos
constexpr u32 l3d_kIssueCommand = ::game::exe::fn::unit::orderGiven;        // thiscall(ent)(cmd_id, ct*, 1) ret 0Ch
constexpr u32 l3d_kTargetWithinRange = ::game::exe::fn::ai::BSP_AirOps_SquadronTargetWithinRange;   // thiscall(sq) -> al
constexpr u32 l3d_kRefreshAirborneCount = ::game::exe::fn::other::BSP_AirOpsSlot_RefreshAirborneCount;    // thiscall(rec)
template <class E> inline void l3d_slot_set_state(E& e, u32 r, u32 st_) {   // [r+2Ch] = st, [r+30h] = 0 or 5.0 once
    e.w32(r + 0x2C, st_);
    e.w32(r + 0x30, 0);
    if (e.r8(r + 0x34)) {
        e.w32(r + 0x30, ::game::exe::floatBits(5.0f));                                   // [CE3850] 5.0f
        e.w8(r + 0x34, 0);
    }
}
template <class E> u32 airops_slot_command_6ccda0(E& e, u32 s, u32 slot, u32 cmd, u32 tgt, u32 x50, u32 commit) {
    const u32 r = slot * 0x58 + e.r32(s + 0x4C);
    const u32 cls = e.r32(r + 4);
    const bool go = (commit & 0xFF) != 0;
    if (!cls) {
        if (go) call_v(e, l3d_kPublishSlot, s, {slot});
        return 0;
    }
    if (cmd == 3 && tgt == 0) return 0;
    const u32 st_ = e.r32(r + 0x2C);
    auto set_target = [&]() {                                           // 6CCE99 / 6CCF12
        call_v(e, l3d_kSlotSetTarget, r, {cmd == 3 ? tgt : 0u});
        e.w32(r + 0x50, x50);
    };
    auto issue = [&](u32 sq, u32 id, bool ent, u32 src) {               // CommandTarget local (18h) + IssueCommand(id, ct, 1)
        const u32 mark = e.local_mark();
        const u32 ct = e.local(0x18);
        const u32 tc = ent ? call_i(e, l3d_kCmdTargetFromEntity, ct, {src, 0})
                           : call_i(e, l3d_kCmdTargetInitPosition, ct, {call_i(e, l3d_kPoseWorldPosRefreshed, sq, {}), 0});
        call_v(e, l3d_kIssueCommand, sq, {id, tc, 1});
        e.local_release(mark);
    };
    if (st_ == 5 || st_ == 1) {
        if (st_ == 5 && cmd == 2) {
            if (!go) return 1;
            const u32 avail = e.r32(s + 0x58) - call_i(e, l3d_kCommittedPlanes, s, {});
            u32 k = call_i(e, l3d_kFreeStockForClass, s, {cls});
            if (!((i32)k < (i32)avail)) k = avail;
            if ((i32)e.r32(r + 0xC) < (i32)k) k = e.r32(r + 0xC);
            l3d_slot_set_state(e, r, 1);
            if ((i32)k > 0) {
                call_v(e, l3d_kAssignSlotClass, r, {cls, k});
            } else {
                if (e.r32(r + 4) != 0) {
                    e.w32(r + 4, 0);
                    e.w32(r + 0x10, 0);
                }
                e.w32(r + 8, 0);
            }
            call_v(e, l3d_kPublishSlot, s, {slot});
            return 1;
        }
        if (st_ == 1 && cmd == 2) return 2;
        if (!go) return 1;
        set_target();
        call_v(e, l3d_kQueueSlot, s, {slot});
        return 1;
    }
    if (st_ == 2) {
        if (cmd == 2) {
            if (go) call_v(e, l3d_kCancelQueuedSlot, s, {slot});
            return 1;
        }
        const bool bl = (e.r32(r + 0x4C) == 0) != (tgt == 0);
        if (go) set_target();
        return bl ? 1u : 2u;
    }
    if (st_ == 3) {
        const u32 sq = e.r32(r + 0x28);
        if (cmd == 2) {
            if (!go) return 1;
            const u32 wd = call_i(e, vfn(e, sq, 0x114), sq, {});
            call_v(e, l3d_kHoldFire, wd, {});
            issue(sq, ::game::exe::var::ship::moveCommand, true, e.r32(s + 0x7C));
            l3d_slot_set_state(e, r, 4);
            call_v(e, l3d_kPublishSlot, s, {slot});
            return 1;
        }
        if (call_i(e, l3d_kTargetWithinRange, sq, {}) & 0xFF) {
            if (cmd != 3) return 2;
            if (!go) return 1;
            issue(sq, ::game::exe::var::orders, true, tgt);
            call_v(e, l3d_kPublishSlot, s, {slot});
            return 1;
        }
        if (cmd != 1) return 2;
        if (!go) return 1;
        issue(sq, ::game::exe::var::ai::moveOrder, false, 0);
        call_v(e, l3d_kPublishSlot, s, {slot});
        return 1;
    }
    if (st_ == 4) {
        if (cmd == 2) return 2;
        if (!go) return 1;
        const u32 sq = e.r32(r + 0x28);
        if (cmd == 3) issue(sq, ::game::exe::var::orders, true, tgt);
        else issue(sq, ::game::exe::var::ai::moveOrder, false, 0);
        call_v(e, l3d_kRefreshAirborneCount, r, {});
        if (e.r32(r + 0x2C) == 2) e.w32(r + 0xC, e.r32(r + 8));
        l3d_slot_set_state(e, r, 3);
        call_v(e, l3d_kPublishSlot, s, {slot});
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------- 006CD810 BSP_AirOps_AiLaunchTick (ops)(dt unused) ret 4
// Every 2 s (game time [F876A4]): AI carrier fills one ready slot (status 1/5) with fighters (class type 13h) when the
// count of launched type-13h squadrons is below [ops+E8h]; else picks a class key from the weighted tree [ops+ECh]
// (random draw) against a local std::map<int,int> of launched planes per type and fills the slot with that type.
constexpr u32 l3d_kSlotStateFromSquadronCmd = ::game::exe::fn::ai::BSP_AirOps_SlotStateFromSquadronCommand;   // thiscall(ops)(slot, 1) ret 8
constexpr u32 l3d_kIntMapBuyHead = ::game::exe::fn::other::fn_6BFDB0;              // thiscall(map) -> eax = head node (18h)
constexpr u32 l3d_kIntMapIndex = ::game::exe::fn::ai::function_6CAB40;                // thiscall(map)(const int* key) ret 4 -> eax = &value
constexpr u32 l3d_kIntMapErase = ::game::exe::fn::other::fn_6C9DC0;                // thiscall(map)(out*, map, first, map, head) ret 14h
constexpr u32 l3d_kTreeIterInc = ::game::exe::fn::other::fn_6BAE90;                // thiscall(it{cont, node})
constexpr u32 l3d_kRandomFraction = ::game::exe::fn::effects::randomFraction;             // ECX = stream -> st0
template <class E> inline void l3d_fill_from_list(E& e, u32 s, u32 slot, bool any_key, u32 key) {   // 6CD993 / 6CDB69
    for (u32 n = e.r32(e.r32(s + 0x44));;) {
        if (n == e.r32(s + 0x44)) return;
        const u32 obj = e.r32(n + 8);
        const u32 k = call_i(e, vfn(e, obj, 0x1C), obj, {});
        if ((any_key ? k == 0x13 : k == key) && (i32)e.r32(n + 0xC) > 0) {
            const u32 c = e.r32(n + 0xC);
            call_v(e, l3d_kFillSlot, s, {slot, e.r32(n + 8), (i32)c < 3 ? c : 3u});
            call_v(e, l3d_kSlotStateFromSquadronCmd, s, {slot, 1});
        }
        if (n == e.r32(s + 0x44)) invalid_param(e);
        n = e.r32(n);
    }
}
template <class R, class E> void airops_ai_launch_tick_6cd810(E& e, u32 s, u32 /*dt*/) {
    if (!e.r32(s + 0xF4)) return;
    const u32 g = e.r32(::game::exe::var::gameTime);
    if (fbits(e.r32(s + 0xF8)) > fbits(g)) return;                     // 6CD850 fcompi; ja
    e.wf(s + 0xF8, st<R>((R)fbits(g) + (R)2.0));                       // fadd qword [D7A308] 2.0
    if (e.r8(s + 0x1C) || e.r8(s + 0x1D)) return;
    const u32 o = e.r32(s + 0x7C);
    if (!o || e.r8(o + 0x5D) || e.r32(s + 0x38)) return;
    u32 cnt = 0;
    for (u32 i = 0; i < e.r32(s + 0x50); ++i) {                        // 6CD8A3 launched type-13h squadrons
        const u32 r = e.r32(s + 0x4C) + i * 0x58;
        if (!e.r32(r + 0x28)) continue;
        const u32 st_ = e.r32(r + 0x2C);
        if (st_ != 3 && st_ != 4) continue;
        const u32 c = e.r32(r + 4);
        if (call_i(e, vfn(e, c, 0x1C), c, {}) != 0x13) continue;
        ++cnt;
        if ((i32)cnt > (i32)e.r32(s + 0xE8) && e.r32(r + 0x2C) == 3) call_v(e, l3d_kSlotStateFromSquadronCmd, s, {i, 1});
    }
    if ((i32)cnt < (i32)e.r32(s + 0xE8)) {
        const u32 base = e.r32(s + 0x4C);
        for (u32 i = 0; i < e.r32(s + 0x50); ++i) {                    // 6CD916
            const u32 st_ = e.r32(base + i * 0x58 + 0x2C);
            if (st_ == 1 || st_ == 5) {
                l3d_fill_from_list(e, s, i, true, 0);
                return;
            }
        }
    }
    u32 slot = 0;
    {
        const u32 base = e.r32(s + 0x4C);
        u32 i = 0;
        for (;; ++i) {                                                  // 6CD950
            if (i >= e.r32(s + 0x50)) return;
            const u32 st_ = e.r32(base + i * 0x58 + 0x2C);
            if (st_ == 1 || st_ == 5) break;
            if (st_ == 2) return;
        }
        slot = i;
    }
    const u32 mark = e.local_mark();
    const u32 key = e.local(4), fr = e.local(4), it = e.local(8), out = e.local(8), map = e.local(12);
    const u32 head = call_i(e, l3d_kIntMapBuyHead, map, {});          // 6CDA17 local std::map<int,int>
    e.w32(map + 4, head);
    e.w8(head + 0x15, 1);
    e.w32(head + 4, head);
    e.w32(head, head);
    e.w32(head + 8, head);
    e.w32(map + 8, 0);
    for (u32 j = 0; j < e.r32(s + 0x50); ++j) {                        // 6CDA50 planes launched per type
        const u32 base = e.r32(s + 0x4C);
        const u32 r = base + j * 0x58;
        if (!e.r32(r + 0x28)) continue;
        const u32 st_ = e.r32(r + 0x2C);
        if (st_ != 3 && st_ != 4) continue;
        const u32 c = e.r32(r + 4);
        const u32 k = call_i(e, vfn(e, c, 0x1C), c, {});
        e.w32(key, k);
        const u32 p = call_i(e, l3d_kIntMapIndex, map, {key});
        e.w32(p, e.r32(p) + e.r32(base + j * 0x58 + 8));
    }
    const u32 tree = s + 0xEC;
    u32 node = 0;
    for (;;) {                                                          // 6CDAA0 weighted draw
        e.wf(fr, (float)call_d(e, l3d_kRandomFraction, 1, {}));
        float acc = 0.0f;
        e.w32(it, tree);
        e.w32(it + 4, e.r32(e.r32(tree + 4)));
        bool picked = false;
        for (;;) {
            const u32 c = e.r32(it), n = e.r32(it + 4);
            if (!c || c != tree) invalid_param(e);
            if (n == e.r32(tree + 4)) break;                            // end: draw again
            if (!c) invalid_param(e);
            if (n == e.r32(c + 4)) invalid_param(e);
            acc = st<R>((R)e.rf(n + 0x10) + (R)acc);
            if (acc >= e.rf(fr)) { picked = true; break; }
            call_v(e, l3d_kTreeIterInc, it, {});
        }
        if (!picked) continue;
        const u32 c = e.r32(it);
        node = e.r32(it + 4);
        if (node == e.r32(c + 4)) invalid_param(e);
        const u32 kp = e.r32(it + 4) + 0xC;
        if ((i32)e.r32(call_i(e, l3d_kIntMapIndex, map, {kp})) <= 0) break;
        if (e.r32(it + 4) == e.r32(c + 4)) invalid_param(e);
        const u32 p = call_i(e, l3d_kIntMapIndex, map, {kp});
        e.w32(p, e.r32(p) - 1);
    }
    {                                                                   // 6CDB69 fill the slot with the drawn type
        const u32 c = e.r32(it);
        for (u32 n = e.r32(e.r32(s + 0x44));;) {
            if (n == e.r32(s + 0x44)) break;
            if (e.r32(it + 4) == e.r32(c + 4)) invalid_param(e);
            const u32 obj = e.r32(n + 8);
            const u32 k = call_i(e, vfn(e, obj, 0x1C), obj, {});
            if (k == e.r32(e.r32(it + 4) + 0xC) && (i32)e.r32(n + 0xC) > 0) {
                const u32 cc = e.r32(n + 0xC);
                call_v(e, l3d_kFillSlot, s, {slot, e.r32(n + 8), (i32)cc < 3 ? cc : 3u});
                call_v(e, l3d_kSlotStateFromSquadronCmd, s, {slot, 1});
            }
            if (n == e.r32(s + 0x44)) invalid_param(e);
            n = e.r32(n);
        }
    }
    const u32 h = e.r32(map + 4);
    call_v(e, l3d_kIntMapErase, map, {out, map, e.r32(h), map, h});   // 6CDC27 ~map
    call_v(e, l3d_kFree, 0, {e.r32(map + 4)});
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006C6630 BSP_AirOpsBlock_GetProperty (ops)(lua, name*) ret 8
// Lua property getter: "<CF8880>" / "<CF86B8>" -> table of the stock list [ops+40h]; "<CF86E8>" -> table of slots;
// "<CF8860>" -> slot count. NativeString locals {len, ptr}: destructor inline = pool ReturnBlock(ptr, len+1, 1).
constexpr u32 l3d_kStricmp = ::game::exe::fn::other::stricmp;            // cdecl(a, b) -> eax
constexpr u32 l3d_kStrEqualsCI = ::game::exe::fn::nativeString::equalsCStringInsensitive;        // thiscall(str)(cstr) ret 4 -> al
constexpr u32 l3d_kStrAssign = ::game::exe::fn::other::BSP_NativeString_Assign;          // thiscall(str)(cstr) ret 4
constexpr u32 l3d_kStrResize = ::game::exe::fn::other::BSP_NativeString_Resize;          // thiscall(str)(n, keep) ret 8
constexpr u32 l3d_kStrFromInt = ::game::exe::fn::other::BSP_NativeString_FromInt;         // thiscall(str)(int) ret 4 -> eax = str
constexpr u32 l3d_kMemcpy = ::game::exe::fn::other::memcpy;             // cdecl(dst, src, n)
constexpr u32 l3d_kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, l3d_kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;   // -> eax / thiscall(pool)(p, n, 1) ret 0Ch
constexpr u32 l3d_kLuaNewTable = ::game::exe::fn::luaObject::newTable;        // thiscall(lua)(out obj*) ret 4
constexpr u32 l3d_kLuaSetNewTableAt = ::game::exe::fn::mission::setTableAtIndex;   // thiscall(obj)(i) ret 4
constexpr u32 l3d_kLuaGetByIndex = ::game::exe::fn::lua::byIndex;      // thiscall(obj)(out obj*, i) ret 8
constexpr u32 l3d_kLuaSetStrInt = ::game::exe::fn::scriptArgs::setField;       // thiscall(obj)(str*, int) ret 8
constexpr u32 l3d_kLuaSetCString = ::game::exe::fn::mission::setTextAtName;      // thiscall(obj)(key, cstr) ret 8
constexpr u32 l3d_kLuaDestruct = ::game::exe::fn::lua::end;        // thiscall(obj)
constexpr u32 l3d_kLuaPushInteger = ::game::exe::fn::planes::pushNumber;     // thiscall(lua)(int) ret 4
constexpr u32 l3d_kScopedCsConstruct = ::game::exe::fn::mixed::ScopedCriticalSection_Construct;  // thiscall(lock)(cs) ret 4
template <class E> inline void l3d_str_free(E& e, u32 str) {            // inline ~NativeString
    const u32 p = e.r32(str + 4);
    if (!p) return;
    const u32 pool = call_i(e, l3d_kPoolGet, 0, {});
    call_v(e, l3d_kPoolReturn, pool, {p, e.r32(str) + 1, 1});
}
template <class E> inline void l3d_set_str_int(E& e, u32 obj, u32 str, u32 key, u32 v) {   // Assign + SetNativeStringInteger + ~
    call_v(e, l3d_kStrAssign, str, {key});
    call_v(e, l3d_kLuaSetStrInt, obj, {str, v});
    l3d_str_free(e, str);
}
template <class E> inline void l3d_str_from_lit(E& e, u32 str, u32 lit, u32 n) {   // inline NativeString(literal of n chars)
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, l3d_kStrResize, str, {n, 1});
    if (e.r32(str + 4)) call_v(e, l3d_kMemcpy, 0, {e.r32(str + 4), lit, e.r32(str) + 1});
}
template <class E> void airops_block_get_property_6c6630(E& e, u32 s, u32 lua, u32 name) {
    const u32 mark = e.local_mark();
    const u32 tab = e.local(0x14), row = e.local(0x14), str = e.local(8), lk = e.local(8);
    bool list = false;
    const u32 cn = e.r32(name + 4);
    if (cn && call_i(e, l3d_kStricmp, 0, {cn, ::game::exe::var::text::planes}) == 0) list = true;
    if (!list && (call_i(e, l3d_kStrEqualsCI, name, {::game::exe::var::text::stock}) & 0xFF)) list = true;
    if (list) {                                                         // 6C6949 stock list
        const u32 cs = e.r32(s + 0xC);
        l3d_lock(e, cs);
        call_v(e, l3d_kLuaNewTable, lua, {tab});
        const u32 L = s + 0x40;
        u32 idx = 1;
        for (u32 n = e.r32(e.r32(s + 0x44));;) {
            if (n == e.r32(L + 4)) break;
            call_v(e, l3d_kLuaSetNewTableAt, tab, {idx});
            call_v(e, l3d_kLuaGetByIndex, tab, {row, idx});
            ++idx;
            l3d_str_from_lit(e, str, ::game::exe::var::text::classid, 7);
            if (n == e.r32(L + 4)) invalid_param(e);
            call_v(e, l3d_kLuaSetStrInt, row, {str, e.r32(e.r32(n + 8) + 0x70)});
            l3d_str_free(e, str);
            l3d_str_from_lit(e, str, ::game::exe::var::text::count, 5);
            if (n == e.r32(L + 4)) invalid_param(e);
            call_v(e, l3d_kLuaSetStrInt, row, {str, e.r32(n + 0xC)});
            l3d_str_free(e, str);
            call_v(e, l3d_kLuaDestruct, row, {});
            if (n == e.r32(L + 4)) invalid_param(e);
            n = e.r32(n);
        }
        call_v(e, l3d_kLuaDestruct, tab, {});
        l3d_unlock(e, cs);
    } else if (call_i(e, l3d_kStrEqualsCI, name, {::game::exe::var::text::slots}) & 0xFF) {   // 6C66A4 slot table
        const u32 cs = e.r32(s + 0xC);
        l3d_lock(e, cs);
        call_v(e, l3d_kLuaNewTable, lua, {tab});
        for (u32 i = 0; i < e.r32(s + 0x50); ++i) {
            const u32 r = e.r32(s + 0x4C) + i * 0x58;
            call_v(e, l3d_kLuaSetNewTableAt, tab, {i + 1});
            call_v(e, l3d_kLuaGetByIndex, tab, {row, i + 1});
            l3d_set_str_int(e, row, str, ::game::exe::var::text::state, e.r32(r + 0x2C));
            if (e.r32(r + 4)) {
                call_v(e, l3d_kStrAssign, str, {::game::exe::var::text::classid});
                call_v(e, l3d_kLuaSetStrInt, row, {str, e.r32(e.r32(r + 4) + 0x70)});
                l3d_str_free(e, str);
                l3d_set_str_int(e, row, str, ::game::exe::var::text::count, e.r32(r + 8));
                l3d_set_str_int(e, row, str, ::game::exe::var::text::equipment, e.r32(r + 0x10));
            }
            const u32 sq = e.r32(r + 0x28);
            if (sq) {
                const u32 f = call_i(e, l3d_kStrFromInt, str, {(u32)e.r16(sq + 0x174)});
                u32 p = e.r32(f + 4);
                if (!p) p = ::game::exe::var::planes::emptyText;
                call_v(e, l3d_kLuaSetCString, row, {::game::exe::var::text::squadron, p});
                l3d_str_free(e, str);
            }
            call_v(e, l3d_kLuaDestruct, row, {});
        }
        call_v(e, l3d_kLuaDestruct, tab, {});
        l3d_unlock(e, cs);
    } else if (call_i(e, l3d_kStrEqualsCI, name, {::game::exe::var::text::numSlots}) & 0xFF) {   // 6C6908 slot count
        call_v(e, l3d_kScopedCsConstruct, lk, {e.r32(s + 0xC)});
        call_v(e, l3d_kLuaPushInteger, lua, {e.r32(s + 0x50)});
        const u32 cs = e.r32(lk + 4);
        l3d_unlock(e, cs);
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 006C3F80 BSP_AirOpsBlock_UpdateFollowRecord (blk)(rec) ret 4
// rec = {unit, f4 dist, f8 out, b0C, b0D, st10}; scans the follow records [blk+A8h] (14h each) under lock [blk+8] and
// writes rec.f8 (throttle factor) from BSP_Math_InterpolateClamped (stdcall 5 floats ret 14h -> st0).
constexpr u32 l3d_kInterpClamped = ::game::exe::fn::math::rampThroughTwo;      // stdcall(a0..a4 floats) ret 14h -> st0
constexpr u32 l3d_kGameTuning = ::game::exe::fn::settings::tuning;         // -> eax
constexpr u32 l3d_kF001 = ::game::exe::floatBits(0.01f);            // [D7A238] 0.01f
template <class R> inline R l3d_dc(u32 hi) {      // double constants = double(float) (CE65D0 0.4f, CEC160 1.2f, ...)
    return (R)(double)fbits(hi);
}
template <class R, class E> void airops_block_update_follow_record_6c3f80(E& e, u32 s, u32 rec) {
    const u32 unit = e.r32(rec);
    if (!(call_i(e, vfn(e, unit + 0x72C, 0x38), unit + 0x72C, {}) & 0xFF) || e.r8(rec + 0xC)) {
        e.w32(rec + 8, 0x3F800000u);                                    // 6C4597 1.0f
        return;
    }
    const u32 st10 = e.r32(rec + 0x10);
    const bool four = st10 == 4, three = st10 == 3;
    const u32 owner = e.r32(unit + 0x9D4);
    const u32 lead = e.r32(owner + 0x3D0);
    const bool self_lead = unit == lead;
    const u8 oflag = e.r8(owner + 0x3B0);
    bool f12 = true;
    if (four || three || oflag || (self_lead && st10 == 2)) f12 = false;
    const u32 r4 = e.r32(rec + 4);
    u32 best = ::game::exe::floatBits(999999.0f), m = ::game::exe::floatBits(999999.0f);                           // [CF87D0] 999999.0f
    u32 cnt = 0;
    const u32 cs = e.r32(s + 8);
    l3d_lock(e, cs);
    for (u32 i = 0;; ++i) {
        const u32 b = e.r32(s + 0xA8);
        if (!b || i >= (u32)((i32)(e.r32(s + 0xAC) - b) / 20)) break;
        for (int k = 0; k < 2; ++k) {                                   // 6C40AF / 6C40E8 checked operator[]
            const u32 bb = e.r32(s + 0xA8);
            if (!bb || i >= (u32)((i32)(e.r32(s + 0xAC) - bb) / 20)) invalid_param(e);
        }
        const u32 er = e.r32(s + 0xA8) + i * 0x14;
        const u32 u = e.r32(er);
        if (!u || u == unit) continue;
        if (!(call_i(e, vfn(e, u + 0x72C, 0x38), u + 0x72C, {}) & 0xFF)) continue;
        if (self_lead && e.r32(u + 0x9D4) == owner) continue;
        if (e.r8(er + 0xC)) continue;
        const u32 xb = e.r32(er + 4);
        if (!(fbits(xb) > 0.0f)) continue;                              // comiss; jbe
        if (four) {
            if (e.r32(er + 0x10) != 4) continue;
        } else if (f12) {
            if (e.r32(u + 0x9D4) != owner) continue;
        } else {
            const u32 t = e.r32(er + 0x10);
            if (t != 3 && t != 4) continue;
        }
        const float d = st<R>((R)fbits(xb) - (R)fbits(r4));            // 6C4196
        bool take;
        if (!self_lead && oflag == 0 && u == lead) {
            take = true;
        } else {
            const float T = e.rf(::game::exe::var::data::data_E08E50);
            if (-T > d) {
                take = true;
            } else if (d > T) {
                take = false;
            } else {
                const u32 a = e.r32(unit + 0x9D8), c = e.r32(u + 0x9D8);
                u8 al;
                if (a != c) al = (i32)a > (i32)c ? 1 : 0;
                else {
                    al = e.r8(rec + 0xD);
                    if (al == e.r8(er + 0xD)) al = (i32)unit < (i32)u ? 1 : 0;
                }
                take = al != 0;
            }
        }
        if (!take) continue;
        const u32 xx = x87copy(e.r32(er + 4));                          // 6C4234
        if (!(fbits(xx) > fbits(best))) best = xx;
        const u32 nd = bitsf(-d);
        const u32 v = (fbits(nd) > fbits(m)) ? m : nd;
        m = (0.0f > fbits(v)) ? 0u : v;
        ++cnt;
    }
    l3d_unlock(e, cs);
    if (cnt == 0) {
        if (!four) {
            e.w32(rec + 8, 0x3F800000u);                                // 6C43F6 1.0f
            return;
        }
        const R sp = (R)call_d(e, vfn(e, unit, 0x38), unit, {});
        const float a = st<R>((R)fbits(r4) / sp);                       // fdivr qword
        const u32 tgt = e.r32(s + 0x3C);
        const float t = st<R>((R)e.rf(::game::exe::var::gameTime) - (R)e.rf(tgt + 0x40));
        const float tc = (0.0f > t) ? 0.0f : t;
        const u32 tun504 = x87copy(e.r32(call_i(e, l3d_kGameTuning, 0, {}) + 0x504));
        const u32 a4 = bitsf(st<R>((R)tc + (R)a));
        const u32 a0 = bitsf(st<R>((R)fbits(tun504) * (R)0.75));
        e.wf(rec + 8, (float)call_d(e, l3d_kInterpClamped, 0, {a0, l3d_kF001, tun504, 0x3F800000u, a4}));
        const R q = (R)fbits(x87copy(e.r32(call_i(e, l3d_kGameTuning, 0, {}) + 0x504))) * (R)0.25;
        if (!(q > (R)a)) return;                                        // jbe
        const R q2 = (R)fbits(x87copy(e.r32(call_i(e, l3d_kGameTuning, 0, {}) + 0x504))) * l3d_dc<R>(::game::exe::floatBits(0.4f));
        if (!(q2 > (R)tc)) {
            if (call_i(e, vfn(e, tgt, 0x30), tgt, {}) & 0xFF) return;
        }
        e.w32(rec + 8, 0);
        return;
    }
    const float sp = (float)call_d(e, vfn(e, unit, 0x38), unit, {});   // 6C441C
    const u32 tun504 = x87copy(e.r32(call_i(e, l3d_kGameTuning, 0, {}) + 0x504));
    const float L = st<R>((R)fbits(tun504) * l3d_dc<R>(::game::exe::floatBits(1.2f)));  // 1.2f
    const float q = st<R>((R)fbits(m) / (R)sp);
    float r1;
    const R lim = (R)L * (four ? l3d_dc<R>(::game::exe::floatBits(0.4f)) : (R)0.5);     // 0.4f / 0.5
    if (lim > (R)q) {
        r1 = 0.0f;
    } else {
        u32 a3, a2, a0;
        if (four) {
            a3 = ::game::exe::floatBits(1.1f);                                           // [CE6448] 1.1f
            a2 = bitsf(st<R>(l3d_dc<R>(::game::exe::floatBits(1.1f)) * (R)L));
            a0 = bitsf(st<R>((R)L * l3d_dc<R>(::game::exe::floatBits(0.7f))));          // 0.7f
        } else {
            a3 = 0x40000000u;                                           // 2.0f
            a2 = bitsf(st<R>((R)1.25 * (R)L));
            a0 = bitsf(st<R>((R)L * (R)0.75));
        }
        r1 = (float)call_d(e, l3d_kInterpClamped, 0, {a0, l3d_kF001, a2, a3, bitsf(q)});
    }
    const float w = st<R>(((R)L * (R)(i32)cnt) * (R)sp + (R)fbits(best));
    const u32 a4 = bitsf(st<R>(((R)fbits(r4) - (R)w) / (R)fbits(r4)));
    const float r2 = (float)call_d(e, l3d_kInterpClamped, 0, {::game::exe::floatBits(-0.15f), l3d_kF001, ::game::exe::floatBits(0.15f), 0x40000000u, a4});
    e.wf(rec + 8, (r2 > r1) ? r1 : r2);
}

}  // namespace ue
