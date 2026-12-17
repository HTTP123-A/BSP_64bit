// xeffects8581e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects8581e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects8581e0 {
namespace {
// 8581E0
bool ReturnFalseByte() {
    return false;
}

// 8581F0
void unit_empty_two_b(u32, u32) {

}

// 858200
void NoOp() {

}

// 858210
void unit_empty_zero() {

}

// 859CC0
void SessionMessage_T_GUN_TURN_SYNC_WriteAngleDeltas(SessionMessage* self, BitCursor* bitCursor) {
    if (self->field_1D == 0) return;
    const s32 value = (at<u8>(self, 28) == 0) * 4 + 8;
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(self->field_28, self->field_40->field_8);
    if (!(subtractWrappedAngle > 0.0f)) subtractWrappedAngle = -0.0f - subtractWrappedAngle;
    if (0.01f > subtractWrappedAngle) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        const float addWrappedAngle = exe::Math_AddWrappedAngle(self->field_40->field_8, s32(floatBits(0.001f)));
        self->field_40->field_8 = addWrappedAngle;
    }
    else {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x40490fdb, value);
        self->field_40->field_8 = self->field_28;
    }
    float subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(self->position, self->field_40->field_C);
    if (!(subtractWrappedAngle2 > 0.0f)) subtractWrappedAngle2 = -0.0f - subtractWrappedAngle2;
    if (0.01f > subtractWrappedAngle2) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        const float addWrappedAngle2 = exe::Math_AddWrappedAngle(self->field_40->field_C, s32(floatBits(0.001f)));
        self->field_40->field_C = addWrappedAngle2;
    }
    else {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->position, 0, 1, 0x40490fdb, value);
        self->field_40->field_C = self->position;
    }
    float subtractWrappedAngle3 = exe::Math_SubtractWrappedAngle(self->entries, self->field_40->field_0);
    if (!(subtractWrappedAngle3 > 0.0f)) subtractWrappedAngle3 = -0.0f - subtractWrappedAngle3;
    if (0.01f > subtractWrappedAngle3) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        const float addWrappedAngle3 = exe::Math_AddWrappedAngle(self->field_40->field_0, s32(floatBits(0.001f)));
        self->field_40->field_0 = addWrappedAngle3;
    }
    else {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x40490fdb, value);
        self->field_40->field_0 = self->entries;
    }
    float subtractWrappedAngle4 = exe::Math_SubtractWrappedAngle(self->field_24, self->field_40->field_4);
    if (!(subtractWrappedAngle4 > 0.0f)) subtractWrappedAngle4 = -0.0f - subtractWrappedAngle4;
    if (!(0.01f > subtractWrappedAngle4)) {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x40490fdb, value);
        self->field_40->field_4 = self->field_24;
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_30, 2);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 0);
    const float addWrappedAngle4 = exe::Math_AddWrappedAngle(self->field_40->field_4, s32(floatBits(0.001f)));
    self->field_40->field_4 = addWrappedAngle4;
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_30, 2);
}

// 859FE0
// to polish: 4 places without a name
void SessionMessage_T_GUN_TURN_SYNC_ReadAngleDeltas(SessionMessage* self, s32 arg1) {
    if (self->field_1D == 0) return;
    auto* p = &self->field_36;
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    const s32 value = (at<u8>(self, 28) == 0) * 4 + 8;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x40490fdb, value);
    auto* p2 = &self->field_37;
    exe::BitCursor_ReadBoolean(bitCursor, p2);
    if (*p2 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->position, 0, 1, 0x40490fdb, value);
    auto* p3 = &self->field_34;
    exe::BitCursor_ReadBoolean(bitCursor, p3);
    if (*p3 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x40490fdb, value);
    auto* p4 = &self->field_35;
    exe::BitCursor_ReadBoolean(bitCursor, p4);
    if (*p4 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x40490fdb, value);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_30, 2);
}

// 85B7D0
bool Gun_CanBearAtRange(Gun* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    Object_6& local2 = argumentObject<Object_6>(1);
    auto* gunClass = self->gunClass.get();
    const s32 value_80 = gunClass->field_80;
    if (value_80 != 8) {
        const s32 value_0 = bitsOf(local2.field_0);
        if (local2.field_8 > pointer<Object_8>(value_0)->field_60) return false;
        if (value_80 == 7) {
            local2.field_8 = g_E0B588 * 0.5f;
            if (exe::TurningGun_FilterHeadingToTraverse(self, extra, local2.field_4, local2.field_8) == 3.4028235e+38f) return false;
        }
        else {
            float local{};
            local = 0.0f;
            local2.field_0 = local2.field_4;
            if (gunClass->field_80 == 9 || exe::Gun_IsArtilleryKind(self)) {
                struct { Math part; u8 rest[8]; } math_{};
                Math& math = math_.part;
                auto* headingToDirectionXZ = exe::Math_HeadingToDirectionXZ(&math, local2.field_4);
                const float x_8 = local2.field_8;
                local2.field_4 = headingToDirectionXZ->y * x_8;
                local2.field_8 = headingToDirectionXZ->z * x_8;
                Vec3 place{};
                place.x = x_8 * headingToDirectionXZ->x;
                place.y = local2.field_4;
                place.z = local2.field_8;
                if (!exe::Gun_SolveGravityArc(0, &place, game::exe::var::nowhere, pointer<Object_8>(value_0)->field_50, &local, &local2)) return false;
                local2.field_0 = -0.0f - local2.field_0;
            }
            const s32 local3 = bitsOf(local);
            if (!exe::TurningGun_CanReachAngles(self, extra, exe::Math_AddWrappedAngle(local2.field_0, s32(floatBits(0.05235988f))), local3)) return false;
            const s32 local4 = bitsOf(local);
            if (!exe::TurningGun_CanReachAngles(self, extra, exe::Math_SubtractWrappedAngle(local2.field_0, s32(floatBits(0.05235988f))), local4)) {
                return false;
            }
        }
    }
    return true;
}

// 85EA40
s32 SensorCategory_Underwater() {
    return 4;
}

// 85EAC0
s32 WaterMine_ForwardSlot198To194(WaterMine* self, float x1) {
    return callVirtual<s32>(self, 101, {x1});
}

// 85EB60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_85EB60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D0D130;
    memory<u32>(esi + 0x10) = game::exe::var::rdata::rdata_D0D114;
    memory<u32>(esi + 0x24) = game::exe::var::rdata::rdata_D0D10C;
    memory<u32>(esi + 0x170) = game::exe::var::rdata::rdata_D0D108;
    memory<u32>(esi + 0x1E4) = game::exe::var::rdata::rdata_D0D100;
    memory<u32>(esi + 0x310) = game::exe::var::rdata::rdata_D0D0C0;
    memory<u32>(esi + 0x3E4) = game::exe::var::rdata::rdata_D0D0A8;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_BombProjectile_Destruct, game::exe::fn::shared::fn_85EB60 + 0x44);  // BombProjectile_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at85EBB4;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_85EB60 + 0x51);  // _free_00bf6989
at85EBB4:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 8605C0
// to polish: 6 places without a name
void DebugDraw_AabbWireframe(DebugDraw* self, Object_11* object) {
    DebugDraw debugDraw{};
    const s32 value = s32(addressOf(&debugDraw) - addressOf(self));
    float local[3]{};
    const s32 value2 = s32(addressOf(local) - addressOf(self));
    s32 value3 = 2;
    auto* debugDraw2 = self;
    s32 value4 = 3;
    s32 value_8{};
    s32 value_C{};
    float x_C{};
    float x_C2{};
    s32 value_0{};
    s32 value_4{};
    s32 value_82{};
    s32 value_C2{};
    s32 value_02{};
    s32 value_42{};
    for (;;) {
        const s32 value6 = (value3 - 1) % 3;
        const s32 value5 = value3 % 3;
        s32 value7 = 0;
        s32 value8 = 0;
        for (;;) {
            at<float>(debugDraw2, value) = debugDraw2->items_0[0];
            at<float>(debugDraw2, value2) = debugDraw2->items_C[0];
            if (value7 == 0) {
                x_C2 = self->items_C[value6];
            }
            else {
                x_C2 = at<float>(self, value6 * 4);
            }
            local[value6] = x_C2;
            at<float>(&debugDraw, value6 * 4) = x_C2;
            if (value8 == 0) {
                x_C = self->items_C[value5];
            }
            else {
                x_C = at<float>(self, value5 * 4);
            }
            value_0 = object->field_0;
            value_4 = object->field_4;
            value_82 = object->field_8;
            value_C2 = object->field_C;
            value_02 = object->field_0;
            value_42 = object->field_4;
            value_8 = object->field_8;
            value_C = object->field_C;
            local[value5] = x_C;
            at<float>(&debugDraw, value5 * 4) = x_C;
            exe::DebugDraw_LineRgbaFloats(&debugDraw, local, value_02, value_42, value_8, value_C, value_0, value_4, value_82, value_C2);
            ++value8;
            if (value8 >= 2) {
                ++value7;
                if (value7 >= 2) break;
                value8 = 0;
            }
        }
        ++value3;
        debugDraw2 = advance(debugDraw2, 4);
        const s32 value9 = value4 - 1;
        if (value4 == 1) return;
        value4 = value9;
    }
}

// 861260
void DebugDraw_TextAtWorldPoint(DebugDraw* self, Object_12* object) {
    Object_13 local{};
    if (exe::Camera_ProjectWorldToScreenXY(self, &local, 2, 1) != 0) {
        s32 value_4 = object->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F875BC;
        exe::DiagnosticPrintf(g_E188A8, local.field_0, local.field_4, value_4);
    }
}

// 861B40
s32 GunneryTargetRecord_OnObserveeDestroyed(GunneryTargetRecord* self, s32 arg1) {
    if (arg1 == self->field_1C) self->field_1C = 0;
    return arg1;
}

// 861B90
s32 aa_pick_no_target() {
    return 0;
}

// 861BE0
bool aa_pick_accept_category(u32) {
    return true;
}

// 862750
UnitGunneryAi* Vt00D0D314_ScalarDeletingDestruct(UnitGunneryAi* self, u32 arg1) {
    self->field_0 = kTable_Vt00D0D314;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8627F0
UnitGunneryAi* Vt00D0D31C_ScalarDeletingDestruct(UnitGunneryAi* self, u32 arg1) {
    self->field_0 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 864510
void UnitGunneryAi_VSlot60_NoOp(u32) {

}

// 864520
void gunnery_empty_one(u32) {

}

// 864530
u8 gunnery_empty_three(s32 extra, u32, u32, u32) {
    return u8(extra);
}

// 864540
u8 gunnery_empty_zero(s32 extra) {
    return u8(extra);
}

// 8665F0
Object_16* EffectDeletionList_CreateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_16>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 86B7B0
bool EffectComponent_RestartFalse() {
    return false;
}

// 86B7C0
bool EffectComponent_Slot0CFalse() {
    return false;
}

// 86B7D0
bool EffectComponent_AdmitAlways(u32, u32) {
    return true;
}

// ---- functions whose arguments come in registers
void enter_85B7D0(Cpu& c) { enterPrivate(c, 3, [&] { return Gun_CanBearAtRange(incoming<Gun*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }
void enter_864530(Cpu& c) { enterPrivate(c, 3, [&] { return gunnery_empty_three(incoming<s32>(c.eax), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1), incomingArgument<u32>(c, 2)); }); }
void enter_864540(Cpu& c) { enterPrivate(c, 0, [&] { return gunnery_empty_zero(incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ReturnFalseByte), "lanec_effects", "ReturnFalseByte", GAME_STDCALL(ReturnFalseByte)},
    {EXE_ROW(fn::effects::unit_empty_two_b), "lanec_effects", "unit_empty_two_b", GAME_STDCALL(unit_empty_two_b)},
    {EXE_ROW(fn::effects::NoOp), "lanec_effects", "NoOp", GAME_STDCALL(NoOp)},
    {EXE_ROW(fn::effects::unit_empty_zero), "lanec_effects", "unit_empty_zero", GAME_STDCALL(unit_empty_zero)},
    {EXE_ROW(fn::effects::SessionMessage_T_GUN_TURN_SYNC_WriteAngleDeltas), "lanec_effects", "SessionMessage_T_GUN_TURN_SYNC_WriteAngleDeltas", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_WriteAngleDeltas)},
    {EXE_ROW(fn::effects::SessionMessage_T_GUN_TURN_SYNC_ReadAngleDeltas), "lanec_effects", "SessionMessage_T_GUN_TURN_SYNC_ReadAngleDeltas", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_ReadAngleDeltas)},
    {s32(game::exe::fn::weapons::BSP_Gun_CanBearAtRange), "lanec_effects", "Gun_CanBearAtRange", enter_85B7D0},
    {EXE_ROW(fn::effects::SensorCategory_Underwater), "lanec_effects", "SensorCategory_Underwater", GAME_STDCALL(SensorCategory_Underwater)},
    {EXE_ROW(fn::effects::WaterMine_ForwardSlot198To194), "lanec_effects", "WaterMine_ForwardSlot198To194", GAME_MEMBER(WaterMine_ForwardSlot198To194)},
    {s32(game::exe::fn::shared::fn_85EB60), "lanec_effects", "sub_85EB60", enter_85EB60},
    {EXE_ROW(fn::render::BSP_DebugDraw_AabbWireframe), "lanec_effects", "DebugDraw_AabbWireframe", GAME_REGISTERS(DebugDraw_AabbWireframe)},
    {EXE_ROW(fn::render::BSP_DebugDraw_TextAtWorldPoint), "lanec_effects", "DebugDraw_TextAtWorldPoint", GAME_REGISTERS(DebugDraw_TextAtWorldPoint)},
    {EXE_ROW(fn::effects::GunneryTargetRecord_OnObserveeDestroyed), "lanec_effects", "GunneryTargetRecord_OnObserveeDestroyed", GAME_MEMBER(GunneryTargetRecord_OnObserveeDestroyed)},
    {EXE_ROW(fn::effects::aa_pick_no_target), "lanec_effects", "aa_pick_no_target", GAME_STDCALL(aa_pick_no_target)},
    {EXE_ROW(fn::effects::aa_pick_accept_category), "lanec_effects", "aa_pick_accept_category", GAME_STDCALL(aa_pick_accept_category)},
    {EXE_ROW(fn::effects::Vt00D0D314_ScalarDeletingDestruct), "lanec_effects", "Vt00D0D314_ScalarDeletingDestruct", GAME_MEMBER(Vt00D0D314_ScalarDeletingDestruct)},
    {EXE_ROW(fn::effects::Vt00D0D31C_ScalarDeletingDestruct), "lanec_effects", "Vt00D0D31C_ScalarDeletingDestruct", GAME_MEMBER(Vt00D0D31C_ScalarDeletingDestruct)},
    {EXE_ROW(fn::effects::UnitGunneryAi_VSlot60_NoOp), "lanec_effects", "UnitGunneryAi_VSlot60_NoOp", GAME_STDCALL(UnitGunneryAi_VSlot60_NoOp)},
    {EXE_ROW(fn::effects::gunnery_empty_one), "lanec_effects", "gunnery_empty_one", GAME_STDCALL(gunnery_empty_one)},
    {s32(game::exe::fn::weapons::BSP_gunnery_empty_three_00864530), "lanec_effects", "gunnery_empty_three", enter_864530},
    {s32(game::exe::fn::weapons::BSP_gunnery_empty_zero_00864540), "lanec_effects", "gunnery_empty_zero", enter_864540},
    {EXE_ROW(fn::effects::EffectDeletionList_CreateNode), "lanec_effects", "EffectDeletionList_CreateNode", GAME_STDCALL(EffectDeletionList_CreateNode)},
    {EXE_ROW(fn::effects::EffectComponent_RestartFalse), "lanec_effects", "EffectComponent_RestartFalse", GAME_STDCALL(EffectComponent_RestartFalse)},
    {EXE_ROW(fn::effects::EffectComponent_Slot0CFalse), "lanec_effects", "EffectComponent_Slot0CFalse", GAME_STDCALL(EffectComponent_Slot0CFalse)},
    {EXE_ROW(fn::effects::EffectComponent_AdmitAlways), "lanec_effects", "EffectComponent_AdmitAlways", GAME_STDCALL(EffectComponent_AdmitAlways)},
};
extern "C" const x32::Fn k3a_00861260 = GAME_REGISTERS(DebugDraw_TextAtWorldPoint); extern "C" void k3_00861260(x32::Cpu& c) { k3a_00861260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
