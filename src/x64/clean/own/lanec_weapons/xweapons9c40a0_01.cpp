// xweapons9c40a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons9c40a0_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons9c40a0 {
namespace {
// 9C40A0
Vec3* dive_bomb_approach_aim_point(BotTaskDiveBomb* self, Vec3* to) {
    to->x = self->field_4C;
    to->y = self->field_50;
    to->z = self->field_54;
    return to;
}

// 9C4200
void BotStateDiveBombAttackRun_Enter(BotStateDiveBombAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 9C44E0
EntityPose* BotStateDiveBombTurnDown_Exit(BotTaskDiveBomb* self) {
    auto* heading1c = self->heading1c.get();
    heading1c->entityPose_4->field_844 = 1;
    return heading1c;
}

// 9C58A0
EntityPose* BotStateDiveBombAimDive_Exit(BotTaskDiveBomb* self) {
    auto* heading1c = self->heading1c.get();
    heading1c->entityPose_4->field_844 = 1;
    return heading1c;
}

// 9C6210
EntityPose* BotStateDiveBombFlyAbove_Exit(BotTaskDiveBomb* self) {
    auto* heading1c = self->heading1c.get();
    heading1c->entityPose_4->field_844 = 1;
    return heading1c;
}

// 9C7260
s32 BotStateDiveBombDone_Exit(BotTaskDiveBomb* self) {
    return exe::BotStateFollow_Exit(self);
}

// 9C79B0
s32 function_9C79B0() {
    return 4;
}

// 9C7FF0
// to polish: 3 places without a name
Unit* BotTaskDiveBomb_DumpRemainingRounds(BotTaskDiveBomb* self) {
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC) {
        unit_3FC = callVirtual<Unit*>(advance(unit_3FC, 1836), 14);
        if (u8(addressOf(unit_3FC)) != 0 && self->field_424 > 0) {
            do {
                unit_3FC = exe::Unit_RequestOrdnanceRelease(self->unit_3FC);
                --self->field_424;
            } while (self->field_424 > 0);
        }
    }
    auto* child_310 = self->field_310.get();
    self->field_424 = 0;
    if (!child_310) return unit_3FC;
    return callVirtual<Unit*>(child_310, 2);
}

// 9C88E0
Object_12* BotTaskDiveBomb_GetTargetPoint(BotTaskDiveBomb* self, Object_12* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9C9E60
s32 BotTaskRetreat_Kind() {
    return 3;
}

// 9C9E70
s32 BotTaskRetreat_Name() {
    return kText_retreat;
}

// 9C9F70
void BotTaskRetreat_SetState(BotTaskRetreat* self, Object_14* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9CA290
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9CA290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ai::BSP_BotTaskRetreat_DestructBody, game::exe::fn::shared::fn_9CA290 + 0x8);  // BotTaskRetreat_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9CA2A8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9CA290 + 0x15);  // _free
at9CA2A8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9CAD90
void BotStateStrafeAttackRun_Enter(BotStateStrafeAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 9CC3E0
s32 BotTaskStrafe_Slot10() {
    return 6;
}

// 9CC3F0
s32 Strafe_GetTypeName() {
    return kText_strafe;
}

// 9CC400
bool BotTaskStrafe_OnHit(BotTaskStrafe* self, u32) {
    self->field_43C = 0.0f;
    return true;
}

// 9CC8F0
void BotTaskStrafe_DebugDraw(BotTaskStrafe* self) {
    exe::function_99B6E0();
    if (self->field_35D == 0) return;
    if (!(g_F8A604 & 1)) {
        global<u32>(game::exe::var::data::data_F8A604) |= 1;
        g_F8A5F4 = 1.0f;
        g_F8A5F8 = 0.0f;
        g_F8A5FC = 0.0f;
        g_F8A600 = 1.0f;
    }
    if (!(g_F8A618 & 1)) {
        global<u32>(game::exe::var::data::data_F8A618) |= 1;
        g_F8A608 = 0.0f;
        g_F8A60C = 0.0f;
        g_F8A610 = 1.0f;
        g_F8A614 = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_24 = self->field_370;
    debugDraw.field_28 = self->field_374;
    debugDraw.field_2C = self->field_378;
    auto* wireSphereMarker = exe::DebugDraw_WireSphereMarker(&debugDraw.field_24, game::exe::var::data::data_F8A608, 1e+01f, game::exe::var::data::data_F8A5F4, 1);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const s32 worldValid = entityPose_3FC->worldValid;
    debugDraw.field_18 = self->field_370;
    debugDraw.field_1C = self->field_374;
    debugDraw.field_20 = self->field_378;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC, wireSphereMarker);
    debugDraw.field_24 = entityPose_3FC->world.field_30 - debugDraw.field_18;
    debugDraw.field_28 = entityPose_3FC->world.field_34 - debugDraw.field_1C;
    debugDraw.field_2C = entityPose_3FC->world.field_38 - debugDraw.field_20;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&debugDraw.field_24);
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    if (entityPose_3FC2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC2, 0);
    auto* object = &entityPose_3FC2->world;
    auto* entityPose_3FC3 = self->entityPose_3FC.get();
    const float x = entityPose_3FC2->world.field_24 * lengthFloatThreshold;
    const float x2 = object->field_28 * lengthFloatThreshold;
    debugDraw.field_0 = lengthFloatThreshold * object->field_20;
    debugDraw.field_4 = x;
    debugDraw.field_8 = x2;
    if (entityPose_3FC3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC3, object);
    const u32 global_F8A5F0 = g_F8A5F0;
    debugDraw.field_18 = debugDraw.field_0 + entityPose_3FC3->world.field_30;
    debugDraw.field_1C = entityPose_3FC3->world.field_34 + debugDraw.field_4;
    debugDraw.field_20 = entityPose_3FC3->world.field_38 + debugDraw.field_8;
    debugDraw.field_0 = debugDraw.field_18;
    debugDraw.field_4 = debugDraw.field_1C;
    debugDraw.field_8 = debugDraw.field_20;
    if (!(global_F8A5F0 & 1)) {
        const u32 value = global_F8A5F0 | 1;
        g_F8A5F0 = value;
        g_F8A5E0 = 1.0f;
        g_F8A5E4 = 1.0f;
        g_F8A5E8 = 1.0f;
        g_F8A5EC = 1.0f;
        if (!(value & 1)) {
            g_F8A5F0 = value | 1;
            g_F8A5E0 = 1.0f;
            g_F8A5E4 = 1.0f;
            g_F8A5E8 = 1.0f;
            g_F8A5EC = 1.0f;
        }
    }
    auto* wireSphereMarker2 = exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A5E0, 1e+01f, game::exe::var::data::data_F8A5E0, 1);
    auto* entityPose_3FC4 = self->entityPose_3FC.get();
    if (entityPose_3FC4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC4, wireSphereMarker2);
    auto* object2 = &entityPose_3FC4->world;
    const float x_9E8 = entityPose_3FC4->field_9E8;
    debugDraw.field_18 = object2->field_10 * x_9E8;
    debugDraw.field_1C = object2->field_14 * x_9E8;
    u32 global_F8A62C = g_F8A62C;
    debugDraw.field_20 = x_9E8 * object2->field_18;
    debugDraw.field_24 = debugDraw.field_18 * lengthFloatThreshold;
    debugDraw.field_28 = debugDraw.field_1C * lengthFloatThreshold;
    debugDraw.field_2C = lengthFloatThreshold * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 * 0.5f;
    debugDraw.field_1C = debugDraw.field_28 * 0.5f;
    debugDraw.field_20 = 0.5f * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 + debugDraw.field_0;
    debugDraw.field_28 = debugDraw.field_1C + debugDraw.field_4;
    debugDraw.field_2C = debugDraw.field_20 + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_24;
    debugDraw.field_10 = debugDraw.field_28;
    debugDraw.field_14 = debugDraw.field_2C;
    if (!(global_F8A62C & 1)) {
        global_F8A62C |= 1;
        g_F8A61C = 0.0f;
        g_F8A62C = global_F8A62C;
        g_F8A620 = 1.0f;
        g_F8A624 = 0.5f;
        g_F8A628 = 1.0f;
    }
    if (!(global_F8A62C & 1)) {
        g_F8A62C = global_F8A62C | 1;
        g_F8A61C = 0.0f;
        g_F8A620 = 1.0f;
        g_F8A624 = 0.5f;
        g_F8A628 = 1.0f;
    }
    const s32 value2 = global<s32>(game::exe::var::data::data_F8A61C);
    const s32 value3 = global<s32>(game::exe::var::data::data_F8A620);
    const s32 value4 = global<s32>(game::exe::var::data::data_F8A624);
    const s32 value5 = global<s32>(game::exe::var::data::data_F8A628);
    auto* lineRgbaFloats = exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value2, value3, value4, value5, value2, value3, value4, value5);
    auto* entityPose_3FC5 = self->entityPose_3FC.get();
    if (entityPose_3FC5->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC5, lineRgbaFloats);
    auto* object3 = &entityPose_3FC5->world;
    const float x_9E4 = entityPose_3FC5->field_9E4;
    debugDraw.field_24 = object3->field_0 * x_9E4;
    debugDraw.field_28 = object3->field_4 * x_9E4;
    u32 global_F8A640 = g_F8A640;
    debugDraw.field_2C = x_9E4 * object3->field_8;
    debugDraw.field_18 = debugDraw.field_24 * lengthFloatThreshold;
    debugDraw.field_1C = debugDraw.field_28 * lengthFloatThreshold;
    debugDraw.field_20 = lengthFloatThreshold * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 * 0.5f;
    debugDraw.field_28 = debugDraw.field_1C * 0.5f;
    debugDraw.field_2C = 0.5f * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 + debugDraw.field_0;
    debugDraw.field_1C = debugDraw.field_28 + debugDraw.field_4;
    debugDraw.field_20 = debugDraw.field_2C + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_18;
    debugDraw.field_10 = debugDraw.field_1C;
    debugDraw.field_14 = debugDraw.field_20;
    if (!(global_F8A640 & 1)) {
        g_F8A630 = 0.0f;
        global_F8A640 |= 1;
        g_F8A634 = 0.5f;
        g_F8A640 = global_F8A640;
        g_F8A638 = 1.0f;
        g_F8A63C = 1.0f;
    }
    if (!(global_F8A640 & 1)) {
        g_F8A630 = 0.0f;
        g_F8A640 = global_F8A640 | 1;
        g_F8A634 = 0.5f;
        g_F8A638 = 1.0f;
        g_F8A63C = 1.0f;
    }
    const s32 value6 = global<s32>(game::exe::var::data::data_F8A630);
    const s32 value7 = global<s32>(game::exe::var::data::data_F8A634);
    const s32 value8 = global<s32>(game::exe::var::data::data_F8A638);
    const s32 value9 = global<s32>(game::exe::var::data::data_F8A63C);
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value6, value7, value8, value9, value6, value7, value8, value9);
}

// 9CCE90
Object_27* BotTaskStrafe_TargetRecord(BotTaskStrafe* self, Object_27* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9CD0D0
void BotTaskStrafe_Stop(BotTaskStrafe* self) {
    auto* child_310 = self->field_310.get();
    if (child_310) callVirtual(child_310, 2);
    const float global_F87574 = g_F87574;
    const float global_F87578 = g_F87578;
    const float global_F8757C = g_F8757C;
    if (self->field_3B0.observer_14) {
        auto* observer_14 = self->field_3B0.observer_14.get();
        auto* object = &self->field_3B0;
        if (observer_14) {
            exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = 0;
        }
    }
    self->field_3A4 = global_F87574;
    self->field_3A8 = global_F87578;
    self->field_3AC = global_F8757C;
    self->field_3C8 = 0;
}

// 9CD2E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9CD2E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ai::BSP_BotTaskStrafe_DestructBody, game::exe::fn::shared::fn_9CD2E0 + 0x8);  // BotTaskStrafe_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9CD2F8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9CD2E0 + 0x15);  // _free
at9CD2F8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9CD520
void function_9CD520(TakeoffTask* self) {
    self->field_18 = 0;
}

// 9CD530
void function_9CD530() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::dive_bomb_approach_aim_point), "lanec_weapons", "dive_bomb_approach_aim_point", GAME_MEMBER(dive_bomb_approach_aim_point)},
    {EXE_ROW(fn::weapons::BotStateDiveBombAttackRun_Enter), "lanec_weapons", "BotStateDiveBombAttackRun_Enter", GAME_MEMBER(BotStateDiveBombAttackRun_Enter)},
    {EXE_ROW(fn::weapons::BotStateDiveBombTurnDown_Exit), "lanec_weapons", "BotStateDiveBombTurnDown_Exit", GAME_MEMBER(BotStateDiveBombTurnDown_Exit)},
    {EXE_ROW(fn::weapons::BotStateDiveBombAimDive_Exit), "lanec_weapons", "BotStateDiveBombAimDive_Exit", GAME_MEMBER(BotStateDiveBombAimDive_Exit)},
    {EXE_ROW(fn::weapons::BotStateDiveBombFlyAbove_Exit), "lanec_weapons", "BotStateDiveBombFlyAbove_Exit", GAME_MEMBER(BotStateDiveBombFlyAbove_Exit)},
    {EXE_ROW(fn::weapons::BotStateDiveBombDone_Exit), "lanec_weapons", "BotStateDiveBombDone_Exit", GAME_MEMBER(BotStateDiveBombDone_Exit)},
    {EXE_ROW(fn::weapons::function_9C79B0), "lanec_weapons", "function_9C79B0", GAME_STDCALL(function_9C79B0)},
    {EXE_ROW(fn::weapons::BotTaskDiveBomb_DumpRemainingRounds), "lanec_weapons", "BotTaskDiveBomb_DumpRemainingRounds", GAME_MEMBER(BotTaskDiveBomb_DumpRemainingRounds)},
    {EXE_ROW(fn::weapons::BotTaskDiveBomb_GetTargetPoint), "lanec_weapons", "BotTaskDiveBomb_GetTargetPoint", GAME_MEMBER(BotTaskDiveBomb_GetTargetPoint)},
    {EXE_ROW(fn::weapons::BotTaskRetreat_Kind), "lanec_weapons", "BotTaskRetreat_Kind", GAME_STDCALL(BotTaskRetreat_Kind)},
    {EXE_ROW(fn::weapons::BotTaskRetreat_Name), "lanec_weapons", "BotTaskRetreat_Name", GAME_STDCALL(BotTaskRetreat_Name)},
    {EXE_ROW(fn::weapons::BotTaskRetreat_SetState), "lanec_weapons", "BotTaskRetreat_SetState", GAME_MEMBER(BotTaskRetreat_SetState)},
    {s32(game::exe::fn::shared::fn_9CA290), "lanec_weapons", "sub_9CA290", enter_9CA290},
    {EXE_ROW(fn::weapons::BotStateStrafeAttackRun_Enter), "lanec_weapons", "BotStateStrafeAttackRun_Enter", GAME_MEMBER(BotStateStrafeAttackRun_Enter)},
    {EXE_ROW(fn::weapons::BotTaskStrafe_Slot10), "lanec_weapons", "BotTaskStrafe_Slot10", GAME_STDCALL(BotTaskStrafe_Slot10)},
    {EXE_ROW(fn::weapons::Strafe_GetTypeName), "lanec_weapons", "Strafe_GetTypeName", GAME_STDCALL(Strafe_GetTypeName)},
    {EXE_ROW(fn::weapons::BotTaskStrafe_OnHit), "lanec_weapons", "BotTaskStrafe_OnHit", GAME_MEMBER(BotTaskStrafe_OnHit)},
    {EXE_ROW(fn::weapons::BotTaskStrafe_DebugDraw), "lanec_weapons", "BotTaskStrafe_DebugDraw", GAME_MEMBER(BotTaskStrafe_DebugDraw)},
    {EXE_ROW(fn::weapons::BotTaskStrafe_TargetRecord), "lanec_weapons", "BotTaskStrafe_TargetRecord", GAME_MEMBER(BotTaskStrafe_TargetRecord)},
    {EXE_ROW(fn::weapons::BotTaskStrafe_Stop), "lanec_weapons", "BotTaskStrafe_Stop", GAME_MEMBER(BotTaskStrafe_Stop)},
    {s32(game::exe::fn::shared::fn_9CD2E0), "lanec_weapons", "sub_9CD2E0", enter_9CD2E0},
    {EXE_ROW(fn::weapons::function_9CD520), "lanec_weapons", "function_9CD520", GAME_MEMBER(function_9CD520)},
    {EXE_ROW(fn::weapons::function_9CD530), "lanec_weapons", "function_9CD530", GAME_STDCALL(function_9CD530)},
};
const bool installed = install(rows);
}  // namespace
}
