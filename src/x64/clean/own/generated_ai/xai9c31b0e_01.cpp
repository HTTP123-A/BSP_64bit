// xai9c31b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c31b0e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9c31b0e {
namespace {
// 9C31B0
s32 BotTaskMoveTo_IsCommandStillValid(BotTaskMoveTo* self) {
    auto* child_C = self->field_3F8.field_C.get();
    if (!child_C) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_C, 69);
    if (!result || exe::WeaponDirector_CurrentCommand(result) != game::exe::var::ai::moveOrder) return 0;
    const s32 resolveObject = ::weapons::director::activeTarget(result).found().address;
    if (resolveObject == 0) {
        Object_6 local{};
        callVirtual(self, 3 /* GetTargetPoint */, {&local});
        if (local.field_C == 0) return 0;
        Vec3 place = ::weapons::director::activeTarget(result).position();
        place.x -= local.field_0;
        place.z -= local.field_8;
        const float z = place.z;
        const float x = place.x;
        if (!(1e+04f > z * z + x * x)) return 0;
    }
    else {
        const s32 value_44 = self->field_3F8.field_44;
        if (value_44 == 0 || value_44 != resolveObject) return 0;
    }
    return 1;
}

// 9C33A0
Object_10* BotTaskMoveTo_GetTargetPoint(BotTaskMoveTo* self, Object_10* object) {
    object->field_0 = self->field_3F8.field_48;
    object->field_C = 1;
    object->field_4 = self->field_3F8.field_4C;
    object->field_8 = self->field_3F8.field_50;
    return object;
}

// 9C33D0
void BotApproachMoveTo_Save(BotApproachMoveTo* self, ArchiveWriterRef* archiveWriterRef) {
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_altOffset, 2, self->field_2C});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_closingComplete, 3, self->field_5C});
    Object_12 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_updateTrgPosTimer);
    exe::TimeFreqPair_Write(&self->field_54, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_closingTime, 2, self->field_60});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetpos, 5, &self->field_48});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetentity, 4, self->field_44});
}

// 9C3510
void BotTaskMoveTo_Save(BotTaskMoveTo* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    exe::BotApproachMoveTo_Save(&self->field_3F8, archiveWriterRef);
    exe::BotStateRegistry_WriteCurrent(&self->field_468, &self->field_30C, archiveWriterRef);
}

// 9C3550
float BotTaskMoveTo_WaitValue(BotTaskMoveTo* self) {
    auto* botStateFollow = &self->field_494;
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9C3570
// Every now and then the place is looked up again. The closing in is complete when the unit has been near the place for a while; T: the precision of the game's x87
template <class T> void updateMoveTo(BotApproachMoveTo* self, float dt) {
    const float left = self->field_54.left;
    if (dt >= left) {
        self->field_54.left = static_cast<float>(static_cast<T>(static_cast<T>(self->field_54.period) - dt) + left);
        exe::BotApproach_RefreshTarget(self);
    }
    else self->field_54.left = static_cast<float>(static_cast<T>(left) - dt);
    const auto director = [self] { return callVirtual<WeaponDirector*>(self->field_C.get(), 69); };
    if (director() && ::weapons::director::ordersOf(director()).slots[0].order.address == game::exe::var::ai::moveOrder) {
        self->field_6C = ::weapons::director::ordersOf(director()).slots[0].target.unknown14;
    }
    if (self->field_5C == 0) {
        if (static_cast<T>(exe::GameTuning_GetSingleton()->field_370) * self->field_24 > self->distance_64) self->field_60 = -1.0f;
        else {
            const float x_268 = self->field_8->field_268;
            if (static_cast<T>(static_cast<T>(exe::GameTuning_GetSingleton()->field_370) * self->field_24) + x_268 > self->distance_64) self->field_60 = static_cast<float>(static_cast<T>(self->field_60) - dt);
        }
        if (0.0f > self->field_60) self->field_5C = 1;
        if (self->field_5C == 0) return;
    }
    callVirtual(self, 2);
}
void BotApproachMoveTo_Update(BotApproachMoveTo* self, float dt) {
    if ((cpu().cw & 0x300) == 0) updateMoveTo<float>(self, dt); else updateMoveTo<double>(self, dt);
}

// 9C3990
BotTaskMoveTo* BotTaskMoveTo_ConstructFromStream(BotTaskMoveTo* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 7);
    auto* botApproachMoveTo = &self->field_3F8;
    exe::BotTaskMoveTo_ConstructApproachBlockFromStream(botApproachMoveTo, arg1, arg2);
    auto* botStateRegistry = &self->field_468;
    self->table = kTable_BotTaskMoveTo;
    botApproachMoveTo->field_0 = kTable_BotTaskMoveTo_;
    botStateRegistry->profileWord00 = kTable_BotTaskMoveTo__;
    self->field_548 = 1.0f;
    self->field_54C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    exe::BotApproach_BindToTask(botApproachMoveTo, self);
    return self;
}

// 9C3A60
s32 BotTaskMoveTo_Describe(BotTaskMoveTo* self, s32 arg1) {
    Object_13 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_468, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9C3B10
BotTaskMoveToForAttackMove* BotTaskMoveToForAttackMove_Construct(BotTaskMoveToForAttackMove* self, BotTask* botTask, s32 arg2) {
    exe::BotTaskMoveTo_Construct(self, botTask, arg2);
    auto* botApproach = &self->field_3F8;
    self->field_0 = kTable_BotTaskMoveToForAttackMove;
    botApproach->field_0 = kTable_BotTaskMoveToForAttackMove_;
    self->field_468 = kTable_BotTaskMoveToForAttackMove__;
    exe::BotApproach_BindToTask(botApproach, self);
    return self;
}

// 9C3C40
BotTaskMoveToForAttackMove* BotTask_MakeMoveToForAttackMove(BotTask* self, MoveToTarget* moveToTarget) {
    auto* allocate2 = as<BotTaskMoveToForAttackMove>(allocate(1360u));
    if (!allocate2) return nullptr;
    auto* construct = exe::BotTaskMoveToForAttackMove_Construct(allocate2, self, exe::MoveToTarget_CreateFromCommand(moveToTarget));
    return construct;
}

// 9C3DA0
void BotTaskDiveBombApproach_RedrawAimError(BotTaskDiveBombApproach* self) {
    auto* child_14 = self->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_30, child_14->field_30);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_34, child_14->field_34);
    Vec3 place{};
    place.x = uniformFloatRange;
    auto* botApproachTargetRef = &self->field_30;
    place.z = uniformFloatRange2;
    place.y = 0.0f;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    const float x_58 = self->field_14->field_58;
    botApproachTargetRef->field_50 = x_58;
    botApproachTargetRef->field_4C = x_58;
    botApproachTargetRef->field_48 = x_58;
    botApproachTargetRef->field_41 = 1;
    auto* child_142 = self->field_14.get();
    const float x_74 = child_142->field_74;
    const float x_78 = child_142->field_78;
    const float x_7C = child_142->field_7C;
    botApproachTargetRef->field_64 = child_142->field_70;
    botApproachTargetRef->field_68 = x_74;
    botApproachTargetRef->field_6C = x_78;
    botApproachTargetRef->field_70 = x_7C;
    auto* child_143 = self->field_14.get();
    self->field_C8 = exe::Random_UniformFloatRange(1, -0.0f - child_143->field_2C, child_143->field_2C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskMoveTo_IsCommandStillValid), "auto_ai", "BotTaskMoveTo_IsCommandStillValid", GAME_MEMBER(BotTaskMoveTo_IsCommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_GetTargetPoint), "auto_ai", "BotTaskMoveTo_GetTargetPoint", GAME_MEMBER(BotTaskMoveTo_GetTargetPoint)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveTo_Save), "auto_ai", "BotApproachMoveTo_Save", GAME_MEMBER(BotApproachMoveTo_Save)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_Save), "auto_ai", "BotTaskMoveTo_Save", GAME_MEMBER(BotTaskMoveTo_Save)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_WaitValue), "auto_ai", "BotTaskMoveTo_WaitValue", GAME_MEMBER(BotTaskMoveTo_WaitValue)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveTo_Update), "auto_ai", "BotApproachMoveTo_Update", GAME_MEMBER(BotApproachMoveTo_Update)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_ConstructFromStream), "auto_ai", "BotTaskMoveTo_ConstructFromStream", GAME_MEMBER(BotTaskMoveTo_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_Describe), "auto_ai", "BotTaskMoveTo_Describe", GAME_MEMBER(BotTaskMoveTo_Describe)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveToForAttackMove_Construct), "auto_ai", "BotTaskMoveToForAttackMove_Construct", GAME_MEMBER(BotTaskMoveToForAttackMove_Construct)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeMoveToForAttackMove), "auto_ai", "BotTask_MakeMoveToForAttackMove", GAME_REGISTERS(BotTask_MakeMoveToForAttackMove)},
    {EXE_ROW(fn::render::BSP_BotTaskDiveBombApproach_RedrawAimError), "auto_ai", "BotTaskDiveBombApproach_RedrawAimError", GAME_MEMBER(BotTaskDiveBombApproach_RedrawAimError)},
};
extern "C" const x32::Fn k3a_009C33D0 = GAME_MEMBER(BotApproachMoveTo_Save); extern "C" void k3_009C33D0(x32::Cpu& c) { k3a_009C33D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C3B10 = GAME_MEMBER(BotTaskMoveToForAttackMove_Construct); extern "C" void k3_009C3B10(x32::Cpu& c) { k3a_009C3B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C3C40 = GAME_REGISTERS(BotTask_MakeMoveToForAttackMove); extern "C" void k3_009C3C40(x32::Cpu& c) { k3a_009C3C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C3DA0 = GAME_MEMBER(BotTaskDiveBombApproach_RedrawAimError); extern "C" void k3_009C3DA0(x32::Cpu& c) { k3a_009C3DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
