// xai9961d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9961d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9961d0e {
namespace {
// 9961D0
s32 BotConditionTimed_Test(BotConditionTimed* self) {
    if (!(g_F876A4 > self->field_8) && (!self->field_4 || !callVirtual<bool>(self->field_4.get(), 0))) return 0;
    return 1;
}

// 996200
s32 AngleToleranceCondition_IsMet(BotCondition* self) {
    const float result = callVirtualFloat(self->field_4.target.get(), 20);
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(self->field_1C.field_0, result);
    if (!(subtractWrappedAngle > 0.0f)) subtractWrappedAngle = -0.0f - subtractWrappedAngle;
    if (!(self->field_20 > subtractWrappedAngle)) return 0;
    return 1;
}

// 996300
s32 BotCondition_PointDistance_Test(BotCondition* self, s32 extra) {
    auto* target = self->field_4.target.get();
    if (target->worldValid == 0) exe::EntityPose_RefreshWorld(target, extra);
    const float x = floatOf(self->field_1C.field_0) - target->field_FC;
    const float x2 = self->field_24 - target->field_104;
    if (!(x * x + x2 * x2 >= self->field_28)) return 0;
    return 1;
}

// 9963E0
s32 BotConditionSimpleTimed_Save(BotCondition* self, Object_7* object) {
    callVirtual(object, 3, {0, kText_type, 0, kText_simpletimed});
    return callVirtual<s32>(object, 3, {0, kText_timeLeft, 2, self->field_4.vtable - g_F876A4});
}

// 996460
s32 BotConditionTimed_Save(BotConditionTimed* self, Object_8* object) {
    callVirtual(object, 3, {0, kText_type, 0, kText_timed});
    auto* child_4 = self->field_4.get();
    if (child_4) {
        callVirtual(object, 1, {0, kText_decorated});
        callVirtual(child_4, 3, {object});
        callVirtual(object, 2);
    }
    return callVirtual<s32>(object, 3, {0, kText_timeLeft, 2, self->field_8 - g_F876A4});
}

// 996510
s32 BotCondition_PointOffNose_Test(BotCondition* self, s32 extra) {
    auto* target = self->field_4.target.get();
    if (target->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(target, extra);
        target->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&target->field_110, &target->world);
    }
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&self->field_1C, &place, &target->field_110);
    Vector2f vector2f{};
    vector2f.field_0 = place.x;
    vector2f.field_4 = place.z;
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    vector2f.field_0 = place.x * reciprocalLength;
    vector2f.field_4 = reciprocalLength * place.z;
    if (!(std::fabs(vector2f.field_0) > vector2f.field_4)) return 0;
    return 1;
}

// 9965D0
void BotTargetCondition_SaveTargetRef(BotTargetCondition* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, EntityPose* entityPose) {
    TargetObserver& targetObserver = argumentObject<TargetObserver>(3);
    callVirtual(self, 3, {arg1, arg2, 4, targetObserver.target});
    exe::TargetObserver_Destruct(&targetObserver);
}

// 9966C0
BotCondition* function_9966C0(BotCondition* self, u32 arg1) {
    exe::TargetObserver_Destruct(&self->field_4);
    self->field_0 = kTable_BotCondition;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 996720
BotConditionTurnTo* BotConditionTurnTo_Construct(BotConditionTurnTo* self, s32 arg1, float x2, float x3, float x4, float x5) {
    exe::BotCondition_ConstructBase(self, arg1);
    self->field_0 = kTable_BotConditionTurnTo;
    self->field_1C = x2;
    self->field_20 = x3;
    self->field_24 = x4;
    self->field_28 = x5;
    return self;
}

// 996BB0
s32 BotCondition_LoadFromReader(s32 arg1, s32 arg2, s32 arg3) {
    BotCondition& botCondition = argumentObject<BotCondition>(1);
    const s32 fromArchive = exe::BotCondition_CreateFromArchive(&botCondition);
    exe::ArchiveReaderRef_Destroy(&botCondition);
    return fromArchive;
}

// 996D00
s32 BotConditionTurnAway_Save(BotCondition* self, Object_13* object) {
    exe::BotTargetCondition_Save(self, object);
    callVirtual(object, 3, {0, kText_type, 0, kText_turnAway});
    return callVirtual<s32>(object, 3, {0, kText_pos, 5, &self->field_1C});
}

// 996D70
s32 BotConditionTurnToHeading_Save(BotCondition* self, Object_13* object) {
    exe::BotTargetCondition_Save(self, object);
    callVirtual(object, 3, {0, kText_type, 0, kText_turnToHdg});
    callVirtual(object, 3, {0, kText_heading, 2, self->field_1C.field_0});
    return callVirtual<s32>(object, 3, {0, kText_angle, 2, self->field_20});
}

// ---- functions whose arguments come in registers
void enter_996300(Cpu& c) { enterPrivate(c, 0, [&] { return BotCondition_PointDistance_Test(incoming<BotCondition*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_996510(Cpu& c) { enterPrivate(c, 0, [&] { return BotCondition_PointOffNose_Test(incoming<BotCondition*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotConditionTimed_Test), "auto_ai", "BotConditionTimed_Test", GAME_MEMBER(BotConditionTimed_Test)},
    {EXE_ROW(fn::ai::AngleToleranceCondition_IsMet), "auto_ai", "AngleToleranceCondition_IsMet", GAME_MEMBER(AngleToleranceCondition_IsMet)},
    {s32(game::exe::fn::other::BSP_BotCondition_PointDistance_Test), "auto_ai", "BotCondition_PointDistance_Test", enter_996300},
    {EXE_ROW(fn::ai::BotConditionSimpleTimed_Save), "auto_ai", "BotConditionSimpleTimed_Save", GAME_MEMBER(BotConditionSimpleTimed_Save)},
    {EXE_ROW(fn::ai::BotConditionTimed_Save), "auto_ai", "BotConditionTimed_Save", GAME_MEMBER(BotConditionTimed_Save)},
    {s32(game::exe::fn::other::BSP_BotCondition_PointOffNose_Test), "auto_ai", "BotCondition_PointOffNose_Test", enter_996510},
    {EXE_ROW(fn::ai::BSP_BotTargetCondition_SaveTargetRef), "auto_ai", "BotTargetCondition_SaveTargetRef", GAME_MEMBER(BotTargetCondition_SaveTargetRef)},
    {EXE_ROW(fn::ai::function_9966C0), "auto_ai", "function_9966C0", GAME_MEMBER(function_9966C0)},
    {EXE_ROW(fn::other::BSP_BotConditionTurnTo_Construct), "auto_ai", "BotConditionTurnTo_Construct", GAME_MEMBER(BotConditionTurnTo_Construct)},
    {EXE_ROW(fn::other::BSP_BotCondition_LoadFromReader), "auto_ai", "BotCondition_LoadFromReader", GAME_STDCALL(BotCondition_LoadFromReader)},
    {EXE_ROW(fn::ai::BotConditionTurnAway_Save), "auto_ai", "BotConditionTurnAway_Save", GAME_MEMBER(BotConditionTurnAway_Save)},
    {EXE_ROW(fn::ai::BotConditionTurnToHeading_Save), "auto_ai", "BotConditionTurnToHeading_Save", GAME_MEMBER(BotConditionTurnToHeading_Save)},
};
extern "C" const x32::Fn k3a_00996BB0 = GAME_STDCALL(BotCondition_LoadFromReader); extern "C" void k3_00996BB0(x32::Cpu& c) { k3a_00996BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00996720 = GAME_MEMBER(BotConditionTurnTo_Construct); extern "C" void k3_00996720(x32::Cpu& c) { k3a_00996720(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
