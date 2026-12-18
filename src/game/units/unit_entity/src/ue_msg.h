// ue_msg.h - message handlers of the unit_entity port (port_unit_entity_1211 luot 2, 11/12/2026). CHUA THU trong game.
// 0095ABE0 BSP_Unit_HandleMessage and 00821E80 BSP_UnitInstance_HandleMessage: both dispatch through a byte table +
// jump table in the exe (msg type byte [m+10h] - 4Bh). Ported as a C++ switch for NATIVE ONLY; NOT hooked in the hybrid
// (coordinator 11/12: jump-table handlers stay in the exe). Harness cases are nohook (exe <-> C++ compare only).
#pragma once
#include "ue_aim.h"

namespace ue {

// ---------------------------------------------------------------- leaves inlined (exe side runs the real code)
// 0080F710 BSP_SessionMessage_SenderControlSlot: [m+14h] ? [[m+14h]+20h] : 8.
template <class E> inline u32 sender_slot_80f710(E& e, u32 m) {
    const u32 p = e.r32(m + 0x14);
    return p ? e.r32(p + 0x20) : 8u;
}
// 00521E30 BSP_EntityHandleTable_Resolve (ECX low word = handle): two 16-byte-record tables, eax = record+0Ch.
template <class E> inline u32 handle_resolve_521e30(E& e, u32 h16) {
    const i32 h = (i32)(h16 & 0xFFFF);
    if (h < (i32)e.r32(::game::exe::var::data::endOfFirstUnits)) return e.r32(((u32)(h - (i32)e.r32(::game::exe::var::planes::lowNumbers)) << 4) + e.r32(::game::exe::var::data::firstUnitTable) + 0xC);
    return e.r32(((u32)(h - (i32)e.r32(::game::exe::var::planes::highNumbers)) << 4) + e.r32(::game::exe::var::data::secondUnitTable) + 0xC);
}

// ---------------------------------------------------------------- 0095ABE0 BSP_Unit_HandleMessage (unit)(msg) -> al
constexpr u32 kAssignDeviceSet156 = ::game::exe::fn::ships::Unit_AssignRoleOwnerDeviceSet156, kAssignDeviceSet2346 = ::game::exe::fn::other::BSP_Unit_AssignRoleOwnerDeviceSet2346;   // thiscall(u)(msg) ret 4
constexpr u32 kAssignCollectionA = ::game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA, kAssignCollectionB = ::game::exe::fn::ships::Unit_AssignRoleOwnerCollectionB;
constexpr u32 kApplyGunAimMessage = ::game::exe::fn::unit::applyGunAim;
constexpr u32 kNativeStringAssign = ::game::exe::fn::other::BSP_NativeString_Assign;       // thiscall(str)(const char*) ret 4
constexpr u32 kNativeStringDestroy = ::game::exe::fn::other::BSP_NativeString_DestroyStorage;      // thiscall(str)
constexpr u32 kWarningManager = ::game::exe::var::missionEvents;
constexpr u32 kWarningFireFailure = ::game::exe::fn::other::BSP_WarningManager_FireFailure;       // thiscall(mgr)(unit, str*, f) ret 0Ch
constexpr u32 kEntityHandleMessageFallback = ::game::exe::fn::other::BSP_Entity_HandleMessageFallback;   // thiscall(ent)(msg) ret 4 -> al
template <class E> u32 unit_handle_message_95abe0(E& e, u32 s, u32 m) {
    switch (e.r8(m + 0x10)) {
    case 0x4B: {                                                        // 95AC1D
        if (e.r8(m + 0x20) != 0) {
            call_v(e, vfn(e, s, 0x144), s, {e.r32(m + 0x28)});
            return 1;
        }
        if ((e.r8(m + 0x24) & 1) && e.r32(m + 0x2C) == 1) e.w8(s + 0x6E8, 1);   // 95AC47
        const u32 f = e.r32(m + 0x24);                                  // 95AC5A
        if ((f & 4) || f == 8) call_v(e, kAssignDeviceSet156, s, {m});
        else if (f & 0x10) call_v(e, kAssignDeviceSet2346, s, {m});
        else if (f & 0x20) call_v(e, kAssignCollectionA, s, {m});
        else if (f & 0x80) call_v(e, kAssignCollectionB, s, {m});      // 95ACA9 test cl, cl; jns
        return 1;
    }
    case 0x4C: return 1;                                                // 95ACD1
    case 0x79: call_v(e, kApplyGunAimMessage, s, {m}); return 1;        // 95ACE5
    case 0x7D: {                                                        // 95AD01
        e.w8(s + 0x720, 1);
        if ((call_i(e, vfn(e, s, 0x5C), s, {0x45}) & 0xFF) || (call_i(e, vfn(e, s, 0x5C), s, {0x46}) & 0xFF)) {
            const u32 mark = e.local_mark();
            const u32 str = e.local(8);                                 // NativeString [esp+8]
            call_v(e, kNativeStringAssign, str, {::game::exe::var::text::InferiorFailure});            // 95AD2F
            const u32 f = x87copy(e.r32(s + 0x728));                    // 95AD34 fld / fstp
            call_v(e, kWarningFireFailure, e.r32(kWarningManager), {s, str, f});   // 95AD52
            call_v(e, kNativeStringDestroy, str, {});                   // 95AD63
            e.local_release(mark);
        }
        return 1;
    }
    case 0x7E:                                                          // 95AD7C
        e.w8(s + 0x720, 0);
        e.w32(s + 0x728, 0);
        return 1;
    case 0x7F: {                                                        // 95ADA2: out slot = the msg arg slot
        const u32 mark = e.local_mark();
        const u32 slot = e.local(4);
        e.w32(slot, 0);
        call_v(e, vfn(e, s, 0x2C), s, {e.r32(m + 0x1C), e.r32(s + 0x58), slot});
        e.local_release(mark);
        return 1;
    }
    case 0x80: {                                                        // 95ADD4
        const u32 mark = e.local_mark();
        const u32 slot = e.local(4);
        e.w32(slot, 0);
        call_v(e, vfn(e, s, 0x2C), s, {e.r32(s + 0x54), e.r32(m + 0x1C), slot});
        e.local_release(mark);
        return 1;
    }
    default:                                                            // 95AE06
        return call_i(e, kEntityHandleMessageFallback, s, {m});
    }
}

// ---------------------------------------------------------------- 00821E80 BSP_UnitInstance_HandleMessage (unit)(msg) -> al
constexpr u32 kUnitHandleMessage = ::game::exe::fn::ship::handleMessage;          // thiscall(u)(msg) ret 4 (port above, called through the exe)
constexpr u32 kBackfillHelmOrder = ::game::exe::fn::ships::BSP_UnitInstance_BackfillHelmOrder;          // thiscall(u)(msg) ret 4
constexpr u32 kAddLaunchedChild = ::game::exe::fn::other::BSP_UnitInstance_AddLaunchedChild;           // thiscall(u)(ent) ret 4
constexpr u32 kSetTorpedoStock = ::game::exe::fn::unitInstance::setTorpedoStock, kDetachPart = ::game::exe::fn::other::BSP_UnitInstance_DetachPart;   // thiscall(u)(x) ret 4
constexpr u32 kOnBreakupMessage = ::game::exe::fn::unitInstance::onBreakupMessage, kOnDeathMessage = ::game::exe::fn::other::BSP_UnitInstance_OnDeathMessage;   // thiscall(u)
constexpr u32 kRepairSetSectionFailureEffect = ::game::exe::fn::effects::RepairTask_SetSectionFailureEffect;   // thiscall(u+A20h)(a, b, byte) ret 0Ch
constexpr u32 kRepairAddWater = ::game::exe::fn::ai::BSP_RepairTask_AddWaterSeconds, kRepairSetWater = ::game::exe::fn::ai::BSP_RepairTask_SetWaterSeconds;    // thiscall(u+A20h)(f) ret 4
constexpr u32 kRepairAddFire = ::game::exe::fn::ai::BSP_RepairTask_AddFireSeconds, kRepairSetFire = ::game::exe::fn::ai::BSP_RepairTask_SetFireSeconds;
constexpr u32 kRepairSetHullEnabled = ::game::exe::fn::ships::BSP_RepairTask_SetHullRepairEnabled, kRepairSetPriority = ::game::exe::fn::ai::BSP_RepairTask_SetRepairPriority;   // thiscall(u+A20h)(x) ret 4
constexpr u32 kRepairSettingsApply = ::game::exe::fn::ships::BSP_ShipRepairSettingsMessage_ApplyToUnit;        // thiscall(msg)(u) ret 4
constexpr u32 kKamikazeDetonate = ::game::exe::fn::other::BSP_UnitInstance_KamikazeDetonate;           // thiscall(u)(ent, vec*) ret 8
constexpr u32 kLeakAddAtPoint = ::game::exe::fn::other::BSP_LeakManager_AddLeakAtPoint;             // thiscall(u+10D4h)(f, vec*) ret 8
constexpr u32 kLeakClearAll = ::game::exe::fn::other::BSP_LeakManager_ClearAllZones;               // thiscall(u+10D4h)
constexpr u32 kLeakLoadZones = ::game::exe::fn::other::BSP_LeakManager_LoadZoneArray;              // thiscall(u+10D4h)(n, p) ret 8
constexpr u32 kAddHullTorque = ::game::exe::fn::camera_and_input::UnitController_AddHullTorque;              // thiscall(ctrl)(vec*) ret 4 (tail jmp C35330)
constexpr u32 kNarrowToClass6 = ::game::exe::fn::camera_and_input::Entity_NarrowToClass6;             // thiscall(ent) -> eax
constexpr u32 kHeadingToDirXZ = ::game::exe::fn::other::BSP_Math_HeadingToDirectionXZ;             // thiscall(vec3*)(f) ret 4
constexpr u32 kBulletAcquire = ::game::exe::fn::shot::classOf;              // ECX = holder*, EDX = class id -> eax = holder*
constexpr u32 kHolderRelease = ::game::exe::fn::other::fn_4404F0;              // thiscall(holder*)
constexpr u32 kBombSetVisible = ::game::exe::fn::shot::setVisible;             // thiscall(bomb)(1) ret 4
template <class R, class E> u32 unit_instance_handle_message_821e80(E& e, u32 s, u32 m) {
    switch (e.r8(m + 0x10)) {
    case 0x4B: call_i(e, kUnitHandleMessage, s, {m}); return 1;        // 821EEA
    case 0x4C: return 1;
    case 0x6A: case 0x6B: case 0x6C: call_v(e, vfn(e, s, 0x220), s, {m}); return 1;   // 822120
    case 0x6D: case 0x6E: call_v(e, vfn(e, s, 0x224), s, {m}); return 1;              // 822140
    case 0x6F: call_v(e, kRepairSettingsApply, m, {s}); return 1;      // 822160
    case 0x70: {                                                        // 82217D
        const u32 h = handle_resolve_521e30(e, e.r16(m + 0x1C));
        call_v(e, kKamikazeDetonate, s, {h, m + 0x20});
        return 1;
    }
    case 0x7A: e.w32(s + 0x1130, e.r8(m + 0x20) ? 5u : 0u); return 1;   // 82226F neg; sbb; and 5
    case 0x7B: {                                                        // 821F05
        const u32 vt = e.r32(s);
        const u32 slot = sender_slot_80f710(e, m);
        call_v(e, e.r32(vt + 0x208), s, {x87copy(e.r32(m + 0x20)), slot});
        return 1;
    }
    case 0x7C: {                                                        // 821F37
        const u32 h = handle_resolve_521e30(e, e.r16(m + 0x20));
        if (h) call_v(e, kAddLaunchedChild, s, {h});
        return 1;
    }
    case 0x8E:                                                          // 821EBE
        if (e.r32(s + 0x1B0) == sender_slot_80f710(e, m)) call_v(e, kBackfillHelmOrder, s, {m});
        return 1;
    case 0x8F: {                                                        // 822294
        const u32 h = handle_resolve_521e30(e, e.r16(m + 0x1C));
        const u32 c6 = call_i(e, kNarrowToClass6, h, {});
        const u32 o = e.r32(s + 0x740);
        if (o) call_v(e, vfn(e, o, 0x28), o, {c6, e.r32(m + 0x20)});
        return 1;
    }
    case 0x90: {                                                        // 8221A7 fild; (+2^32 if < 0); fmul 10.0
        const i32 v = (i32)e.r32(m + 0x1C);
        float f;
        if (v >= 0) f = st<R>((R)((double)v * 10.0));                   // exact in double: one rounding to R
        else f = st<R>((R)((double)v + 4294967296.0) * (R)10.0);        // fadd rounds to R, then fmul
        call_v(e, kLeakAddAtPoint, s + 0x10D4, {bitsf(f), m + 0x20});
        return 1;
    }
    case 0x91: call_v(e, kLeakClearAll, s + 0x10D4, {}); return 1;      // 8221ED
    case 0x92: call_v(e, kLeakLoadZones, s + 0x10D4, {e.r32(m + 0x1C), m + 0x20}); return 1;   // 82220D
    case 0x93: {                                                        // 822235
        const u32 mark = e.local_mark();
        const u32 v = e.local(12);
        e.w32(v, e.r32(m + 0x1C)); e.w32(v + 4, e.r32(m + 0x20)); e.w32(v + 8, e.r32(m + 0x24));
        call_v(e, kAddHullTorque, e.r32(s + 0x1018), {v});
        e.local_release(mark);
        return 1;
    }
    case 0x94: call_v(e, vfn(e, s, 0x238), s, {}); return 1;            // 821F61
    case 0x95: e.w32(s + 0x1124, x87copy(e.r32(m + 0x1C))); return 1;  // 821F80
    case 0x96: call_v(e, kSetTorpedoStock, s, {e.r32(m + 0x20)}); return 1;
    case 0x98: call_v(e, kOnBreakupMessage, s, {}); return 1;
    case 0x99: call_v(e, kDetachPart, s, {e.r32(m + 0x20)}); return 1;
    case 0x9A: call_v(e, kOnDeathMessage, s, {}); return 1;
    case 0x9B:                                                          // 822010
        call_v(e, kRepairSetSectionFailureEffect, s + 0xA20, {e.r32(m + 0x20), e.r32(m + 0x24), (u32)e.r8(m + 0x28)});
        return 1;
    case 0x9D: {                                                        // 8222CF drop bomb
        const u32 mark = e.local_mark();
        const u32 dir = e.local(12);                                    // [esp+14h]
        const u32 slot = e.local(4);                                    // holder (exe: the msg arg slot)
        call_v(e, kHeadingToDirXZ, dir, {x87copy(e.r32(m + 0x20))});
        const u32 hp = e.call(kBulletAcquire, slot, nullptr, 0, RET_EAX, 0x3F).eax;   // 8222E8
        const u32 obj = e.r32(hp);
        const u32 r = call_i(e, vfn(e, obj, 0x20), obj, {0, e.r32(m + 0x1C), m + 0x24, dir, 1, 0, 0});   // 822311
        const u32 bomb = r ? r - 0x310 : 0u;
        call_v(e, kHolderRelease, slot, {});                            // 82232D
        if (bomb) {
            call_v(e, kBombSetVisible, bomb, {1});
            call_v(e, vfn(e, bomb + 0x310, 0x34), bomb + 0x310, {::game::exe::var::nowhere, ::game::exe::var::nowhere});
            e.w32(bomb + 0x32C, e.r32(s + 0x180));
        }
        e.local_release(mark);
        return 1;
    }
    case 0x9E: {                                                        // 82203D water / fire seconds
        const u32 k = e.r32(m + 0x24);
        if (k > 1) return 1;
        const bool add = e.r8(m + 0x20) != 0;
        const u32 f = x87copy(e.r32(m + 0x1C));
        const u32 t = k == 1 ? (add ? kRepairAddWater : kRepairSetWater) : (add ? kRepairAddFire : kRepairSetFire);
        call_v(e, t, s + 0xA20, {f});
        return 1;
    }
    case 0x9F: call_v(e, kRepairSetHullEnabled, s + 0xA20, {(u32)e.r8(m + 0x1C)}); return 1;
    case 0xA0: call_v(e, kRepairSetPriority, s + 0xA20, {e.r32(m + 0x1C)}); return 1;
    default:                                                            // 82237B
        return call_i(e, kUnitHandleMessage, s, {m});
    }
}

}  // namespace ue
