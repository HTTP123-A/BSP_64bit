// xai9d31b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9d31b0e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9d31b0e {
namespace {
// 9D31B0
u8 BotStateTorpedoAim_HoldFlag(BotStateTorpedoAim* self) {
    if (self->field_4->field_132 != 0) return self->field_2C;
    return 0;
}

// 9D31D0
bool BotTaskTorpedo_IsAttackState(BotTaskTorpedo* self, BotStateFollow* botStateFollow) {
    if (botStateFollow != &self->field_710 && botStateFollow != &self->field_618 && botStateFollow != &self->field_6D8 && botStateFollow != &self->field_6B4 && botStateFollow != &self->field_740) {
        return false;
    }
    return true;
}

// 9D3210
bool BotTaskTorpedo_IsEngaged(BotTaskTorpedo* self) {
    if (self->items_428[257] == 0 && (part<s32>(self->items_428, 156) == 0 || (self->field_404->field_370 != 2 && (!exe::Unit_IsSquadronFlightLeader(self->unit_3FC) || !(part<float>(self->items_428, 92) * 2.2f > part<float>(self->items_428, 96)))))) {
        return false;
    }
    return true;
}

// 9D3270
bool BotTaskTorpedo_HitNotice(BotTaskTorpedo* self, u32) {
    part<float>(self->items_428, 260) = 0.0f;
    return true;
}

// 9D3280
s32 BotTaskTorpedo_CommandClass() {
    return s32(game::exe::var::ai::withValue);
}

// 9D33A0
BotTaskTorpedo* function_9D33A0(BotTaskTorpedo* self, u32 arg1) {
    auto* botTaskTorpedo = advance(self, -1328);
    exe::BotTaskTorpedo_DestructBody(botTaskTorpedo);
    if (arg1 & 1) exe::free(botTaskTorpedo);
    return botTaskTorpedo;
}

// 9D3EF0
s32 BotTaskTorpedo_IsCommandStillValid(BotTaskTorpedo* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_404, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::withValue || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        auto* resolveObject = as<EntityPose>(::weapons::director::activeTarget(result).resolve());
        EntityPose* entityPose = pointer<EntityPose>(part<s32>(self->items_428, 156));
        if (!entityPose || resolveObject == entityPose) return 1;
    }
    return 0;
}

// 9D4230
// to polish: long
void BotTaskTorpedo_DebugDraw(BotTaskTorpedo* self) {
    exe::function_99B6E0();
    if (!(g_F8A654 & 1)) {
        global<u32>(game::exe::var::data::data_F8A654) |= 1;
        g_F8A644 = 1.0f;
        g_F8A648 = 1.0f;
        g_F8A64C = 1.0f;
        g_F8A650 = 1.0f;
    }
    if (!(g_F8A67C & 1)) {
        global<u32>(game::exe::var::data::data_F8A67C) |= 1;
        g_F8A66C = 0.0f;
        g_F8A670 = 1.0f;
        g_F8A674 = 0.0f;
        g_F8A678 = 1.0f;
    }
    struct { DebugDraw part; u8 rest[8]; } debugDraw_{};
    DebugDraw& debugDraw = debugDraw_.part;
    const s32 wireSphereMarker = exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(*self->field_3F8.field_0.get()), &self->field_3F8, {&debugDraw.field_30}), game::exe::var::data::data_F8A66C, 1e+01f, game::exe::var::data::data_F8A644, 0);
    EntityPose* entityPose = pointer<EntityPose>(part<s32>(self->items_428, 156));
    if (!entityPose) return;
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, wireSphereMarker);
    debugDraw.field_0 = entityPose->field_FC;
    debugDraw.field_4 = entityPose->field_100;
    debugDraw.field_8 = entityPose->field_104;
    debugDraw.field_4 = 2e+01f;
    s32 value = 0;
    Object_11 local{};
    s32 lineRgbaFloats{};
    do {
        float x = 1.5707964f - float(value) * 3.1415927f / 18.0f;
        if (0.0f > x) x += 6.2831855f;
        debugDraw.field_30 = float(std::cos(double(x)));
        const float x2 = float(std::sin(double(x)));
        const float x3 = part<s32>(self->items_428, 52) != value ? 7e+02f : 1e+03f;
        debugDraw.field_10 = 2e+01f;
        debugDraw.field_24 = debugDraw.field_30 * x3;
        debugDraw.field_2C = x3 * x2;
        debugDraw.field_18 = debugDraw.field_24 + debugDraw.field_0;
        debugDraw.field_20 = debugDraw.field_2C + debugDraw.field_8;
        debugDraw.field_C = debugDraw.field_18;
        debugDraw.field_14 = debugDraw.field_20;
        if (value == 0) {
            s32 global_F8A660{};
            s32 global_F8A664{};
            if (self->items_428[0] == u8(value)) {
                if (!(g_F8A668 & 1)) {
                    global<u32>(game::exe::var::data::data_F8A668) |= 1;
                    g_F8A658 = 1.0f;
                    g_F8A65C = 0.0f;
                    global<float>(game::exe::var::data::data_F8A660) = 0.0f;
                    global<float>(game::exe::var::data::data_F8A664) = 1.0f;
                }
                if (!(g_F8A654 & 1)) {
                    global<u32>(game::exe::var::data::data_F8A654) |= 1;
                    g_F8A644 = 1.0f;
                    g_F8A648 = 1.0f;
                    g_F8A64C = 1.0f;
                    g_F8A650 = 1.0f;
                }
                local.field_0 = global<s32>(game::exe::var::data::data_F8A658);
                global_F8A660 = g_F8A660;
                local.field_4 = global<s32>(game::exe::var::data::data_F8A65C);
                global_F8A664 = g_F8A664;
            }
            else {
                if (!(g_F8A67C & 1)) {
                    global<u32>(game::exe::var::data::data_F8A67C) |= 1;
                    g_F8A66C = 0.0f;
                    g_F8A670 = 1.0f;
                    g_F8A674 = 0.0f;
                    g_F8A678 = 1.0f;
                }
                if (!(g_F8A654 & 1)) {
                    global<u32>(game::exe::var::data::data_F8A654) |= 1;
                    g_F8A644 = 1.0f;
                    g_F8A648 = 1.0f;
                    g_F8A64C = 1.0f;
                    g_F8A650 = 1.0f;
                }
                local.field_0 = global<s32>(game::exe::var::data::data_F8A66C);
                global_F8A660 = global<s32>(game::exe::var::data::data_F8A674);
                local.field_4 = global<s32>(game::exe::var::data::data_F8A670);
                global_F8A664 = global<s32>(game::exe::var::data::data_F8A678);
            }
            local.field_8 = global_F8A660;
            local.field_C = global_F8A664;
            const s32 value_8 = local.field_8;
            const s32 value_C = local.field_C;
            lineRgbaFloats = exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, global<s32>(game::exe::var::data::data_F8A644), global<s32>(game::exe::var::data::data_F8A648), global<s32>(game::exe::var::data::data_F8A64C), global<s32>(game::exe::var::data::data_F8A650), local.field_0, local.field_4, value_8, value_C);
        }
        else {
            s32 global_F8A6642{};
            s32 value2{};
            s32 value3{};
            s32 global_F8A6602{};
            if (self->items_428[value] == 0) {
                const u32 value4 = global<u32>(game::exe::var::data::data_F8A668);
                if (!(value4 & 1)) {
                    const u32 value5 = value4 | 1;
                    global<u32>(game::exe::var::data::data_F8A668) = value5;
                    g_F8A658 = 1.0f;
                    g_F8A65C = 0.0f;
                    global<float>(game::exe::var::data::data_F8A660) = 0.0f;
                    global<float>(game::exe::var::data::data_F8A664) = 1.0f;
                    if (!(value5 & 1)) {
                        global<u32>(game::exe::var::data::data_F8A668) = value5 | 1;
                        g_F8A658 = 1.0f;
                        g_F8A65C = 0.0f;
                        global<float>(game::exe::var::data::data_F8A660) = 0.0f;
                        global<float>(game::exe::var::data::data_F8A664) = 1.0f;
                    }
                }
                value2 = global<s32>(game::exe::var::data::data_F8A658);
                value3 = global<s32>(game::exe::var::data::data_F8A65C);
                global_F8A6602 = g_F8A660;
                global_F8A6642 = g_F8A664;
            }
            else {
                const u32 value6 = global<u32>(game::exe::var::data::data_F8A67C);
                if (!(value6 & 1)) {
                    const u32 value7 = value6 | 1;
                    global<u32>(game::exe::var::data::data_F8A67C) = value7;
                    g_F8A66C = 0.0f;
                    g_F8A670 = 1.0f;
                    g_F8A674 = 0.0f;
                    g_F8A678 = 1.0f;
                    if (!(value7 & 1)) {
                        global<u32>(game::exe::var::data::data_F8A67C) = value7 | 1;
                        g_F8A66C = 0.0f;
                        g_F8A670 = 1.0f;
                        g_F8A674 = 0.0f;
                        g_F8A678 = 1.0f;
                    }
                }
                value2 = global<s32>(game::exe::var::data::data_F8A66C);
                value3 = global<s32>(game::exe::var::data::data_F8A670);
                global_F8A6602 = global<s32>(game::exe::var::data::data_F8A674);
                global_F8A6642 = global<s32>(game::exe::var::data::data_F8A678);
            }
            lineRgbaFloats = exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value2, value3, global_F8A6602, global_F8A6642, value2, value3, global_F8A6602, global_F8A6642);
        }
        ++value;
    } while (value < 36);
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit_3FC, lineRgbaFloats);
    float x4 = 1.5707964f - part<float>(self->items_428, 48);
    debugDraw.field_0 = unit_3FC->worldPosition;
    debugDraw.field_4 = unit_3FC->field_100;
    debugDraw.field_8 = unit_3FC->field_104;
    if (0.0f > x4) x4 += 6.2831855f;
    debugDraw.field_30 = float(std::cos(double(x4)));
    const u32 value8 = global<u32>(game::exe::var::data::data_F8A668);
    debugDraw.field_18 = debugDraw.field_30 * 5e+01f;
    debugDraw.field_1C = 0.0f * 5e+01f;
    debugDraw.field_20 = 5e+01f * float(std::sin(double(x4)));
    debugDraw.field_24 = debugDraw.field_18 + debugDraw.field_0;
    debugDraw.field_28 = debugDraw.field_1C + debugDraw.field_4;
    debugDraw.field_2C = debugDraw.field_20 + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_24;
    debugDraw.field_10 = debugDraw.field_28;
    debugDraw.field_14 = debugDraw.field_2C;
    if (!(value8 & 1)) {
        const u32 value9 = value8 | 1;
        global<u32>(game::exe::var::data::data_F8A668) = value9;
        g_F8A658 = 1.0f;
        g_F8A65C = 0.0f;
        global<float>(game::exe::var::data::data_F8A660) = 0.0f;
        global<float>(game::exe::var::data::data_F8A664) = 1.0f;
        if (!(value9 & 1)) {
            global<u32>(game::exe::var::data::data_F8A668) = value9 | 1;
            g_F8A658 = 1.0f;
            g_F8A65C = 0.0f;
            global<float>(game::exe::var::data::data_F8A660) = 0.0f;
            global<float>(game::exe::var::data::data_F8A664) = 1.0f;
        }
    }
    const s32 value10 = global<s32>(game::exe::var::data::data_F8A658);
    const s32 value11 = global<s32>(game::exe::var::data::data_F8A65C);
    const s32 global_F8A6603 = g_F8A660;
    const s32 global_F8A6643 = g_F8A664;
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value10, value11, global_F8A6603, global_F8A6643, value10, value11, global_F8A6603, global_F8A6643);
}

// 9D4970
float BotTaskTorpedo_MemberPlacementValue(BotTaskTorpedo* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    auto* botStateFollow = &self->field_580;
    if (botStateFollow_310 == botStateFollow) return exe::BotStateFollow_WaitValue(botStateFollow);
    auto* botStateFollow2 = &self->field_740;
    if (botStateFollow_310 != botStateFollow2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow2);
}

// 9D49A0
bool BotTaskTorpedo_ArmOrdnanceRelease(BotTaskTorpedo* self) {
    if (self->items_428[258] != 0) {
        if (self->botStateFollow_310.get() == &self->field_740) {
            self->field_7D8 = 4.0f;
        }
        else if (!exe::BotTaskTorpedo_IsEngaged(self)) return exe::BotTask_RequestOrdnanceReleaseBase(self);
    }
    return true;
}

// 9D4C90
// to polish: 2 places without a name
s32 BotTaskTorpedo_Describe(BotTaskTorpedo* self, s32 arg1) {
    Object_14 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_530, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    local.field_18 = 15u;
    local.field_14 = 0;
    part<u8>(local.field_4, 0) = 0;
    const float timeToTarget = exe::BotApproachTorpedo_TimeToTarget(&self->field_3F8);
    const s32 value = lowWord(timeToTarget);
    const s32 value2 = highWord(timeToTarget);
    struct { Object_15 part; u8 rest[255]; } local2_{};
    Object_15& local2 = local2_.part;
    exe::FormatString256(&local2, kText_dr_f_dir_d_lr_d_d, value, value2, part<s32>(self->items_428, 52), part<s32>(self->items_428, 56), part<s32>(self->items_428, 60));
    auto* object = &local2;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (object->field_0 == 0) {
            exe::STL_String_AppendPtrCount(arg1, &local2, s32(addressOf(object2) - addressOf(advance(&local2, 1))));
            return arg1;
        }
        object = object2;
    }
}

// 9D4DB0
void BotTaskTorpedo_DestructBody(BotTaskTorpedo* self) {
    auto* botApproachTorpedo = !self ? nullptr : &self->field_3F8;
    exe::BotTaskTorpedo_DestructApproachBlock(botApproachTorpedo);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateTorpedoAim_HoldFlag), "auto_ai", "BotStateTorpedoAim_HoldFlag", GAME_MEMBER(BotStateTorpedoAim_HoldFlag)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_IsAttackState), "auto_ai", "BotTaskTorpedo_IsAttackState", GAME_MEMBER(BotTaskTorpedo_IsAttackState)},
    {EXE_ROW(fn::weapons::BSP_BotTaskTorpedo_IsEngaged), "auto_ai", "BotTaskTorpedo_IsEngaged", GAME_MEMBER(BotTaskTorpedo_IsEngaged)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_HitNotice), "auto_ai", "BotTaskTorpedo_HitNotice", GAME_MEMBER(BotTaskTorpedo_HitNotice)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_CommandClass), "auto_ai", "BotTaskTorpedo_CommandClass", GAME_STDCALL(BotTaskTorpedo_CommandClass)},
    {EXE_ROW(fn::ai::function_9D33A0), "auto_ai", "function_9D33A0", GAME_MEMBER(function_9D33A0)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_IsCommandStillValid), "auto_ai", "BotTaskTorpedo_IsCommandStillValid", GAME_MEMBER(BotTaskTorpedo_IsCommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_DebugDraw), "auto_ai", "BotTaskTorpedo_DebugDraw", GAME_MEMBER(BotTaskTorpedo_DebugDraw)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_MemberPlacementValue), "auto_ai", "BotTaskTorpedo_MemberPlacementValue", GAME_MEMBER(BotTaskTorpedo_MemberPlacementValue)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_ArmOrdnanceRelease), "auto_ai", "BotTaskTorpedo_ArmOrdnanceRelease", GAME_MEMBER(BotTaskTorpedo_ArmOrdnanceRelease)},
    {EXE_ROW(fn::ai::BotTaskTorpedo_Describe), "auto_ai", "BotTaskTorpedo_Describe", GAME_MEMBER(BotTaskTorpedo_Describe)},
    {EXE_ROW(fn::weapons::BSP_BotTaskTorpedo_DestructBody), "auto_ai", "BotTaskTorpedo_DestructBody", GAME_MEMBER(BotTaskTorpedo_DestructBody)},
};
extern "C" const x32::Fn k3a_009D3210 = GAME_MEMBER(BotTaskTorpedo_IsEngaged); extern "C" void k3_009D3210(x32::Cpu& c) { k3a_009D3210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D4DB0 = GAME_MEMBER(BotTaskTorpedo_DestructBody); extern "C" void k3_009D4DB0(x32::Cpu& c) { k3a_009D4DB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
