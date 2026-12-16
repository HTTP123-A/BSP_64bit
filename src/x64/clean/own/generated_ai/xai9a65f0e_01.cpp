// xai9a65f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a65f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a65f0e {
namespace {
// 9A65F0
bool BotTaskDepthCharge_ShouldBreakOff(BotTaskDepthCharge* self) {
    if (!exe::BotTask_BreakOffAllowedForUnit(self)) return false;
    auto* child_48C = self->field_48C.get();
    if (child_48C && child_48C->field_5D == 0) {
        if ((self->field_3F8.aimAltSpread34->field_369 != 0 && g_E17BF2 != 0) || (exe::BotTaskDepthCharge_IsAttackState(self, self->entityPose_310) && self->field_46C != 0)) {
            return false;
        }
        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->field_3F8.dropBalance2c);
        u32 local[3]{};
        auto* result = call<Vec3*>(u32(*self->field_3F8.speedRatio24.get()), &self->field_3F8, {local});
        Vector3 vector3{};
        vector3.field_0 = result->x - worldPositionRefreshed->x;
        vector3.field_4 = result->y - worldPositionRefreshed->y;
        vector3.field_8 = result->z - worldPositionRefreshed->z;
        auto* singleton = exe::GameTuning_GetSingleton(0);
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        if (singleton->field_4B0 * self->field_3F8.bearing4c > lengthFloatThreshold) return false;
    }
    return true;
}

// 9A6820
BotTaskDepthCharge* BotTaskDepthCharge_ConstructFromStream(BotTaskDepthCharge* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 1);
    auto* botApproachDepthCharge = &self->field_3F8;
    exe::BotTaskDepthCharge_ConstructApproachBlockFromStream(botApproachDepthCharge, arg1, arg2);
    auto* botStateRegistry = &self->field_4F4;
    self->state = kTable_BotTaskDepthCharge;
    botApproachDepthCharge->speedRatio24.address = addressOf(pointer<s32>(kTable_BotTaskDepthCharge_));
    botStateRegistry->profileWord00 = kTable_BotTaskDepthCharge__;
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    exe::BotApproach_BindToTask(botApproachDepthCharge, self);
    return self;
}

// 9A68C0
s32 BotTaskDepthCharge_DebugText(BotTaskDepthCharge* self, s32 arg1) {
    Object_11 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4F4, self->entityPose_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9A6970
s32 BotTask_MakeDepthCharge(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskDepthCharge>(allocate(1980u));
    if (!allocate2) return 0;
    return exe::BotTaskDepthCharge_Construct(allocate2, self, extra);
}

// 9A69E0
BotTaskDepthCharge* BotTask_LoadDepthCharge(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskDepthCharge>(allocate(1980u));
    if (!allocate2) return nullptr;
    return exe::BotTaskDepthCharge_ConstructFromStream(allocate2, arg1, arg2);
}

// 9A6A60
void BotTaskDogfight_RegisterStateNames(BotTaskDogfight* self) {
    auto* botStateRegistry = &self->field_104;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_dogfight, &self->field_118);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_dogfight, &self->field_154);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_aim, &self->field_284);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_prepare, &self->field_1EC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_maneuver, &self->field_2AC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_attackrun, &self->field_2EC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_avoid_roll, &self->field_310);
    exe::BotStateRegistry_Add(botStateRegistry, kText_dogfight_avoid_turn, &self->field_338);
}

// 9A6B70
Vec3* BotApproachDogfight_GetTargetPoint(BotApproachDogfight* self, Vec3* to) {
    to->x = self->field_48;
    to->y = self->field_4C;
    to->z = self->field_50;
    return to;
}

// 9A6B90
void BotApproachDogfight_DestructBody(BotApproachDogfight* self) {
    exe::ObserverMember_Cleanup(&self->field_B8);
    exe::FollowObserverMember_Destroy(&self->field_A0);
    exe::CallbackOwner_Destroy(&self->field_2C);
}

// 9A6C10
BotApproachDogfight* BotApproachDogfight_Construct(BotApproachDogfight* self, Object_20* object, Object_21* object2) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object->field_50, singleton->field_650);
    self->field_0 = kTable_BotApproachDogfight;
    auto* callbackOwner = &self->field_2C;
    exe::BotApproachTargetRef_Construct(callbackOwner, object2->field_3D0);
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_AC = 0;
    self->field_B4 = 0;
    self->field_B0 = 1;
    self->field_A0.field_0 = kTable_MotherShipSite;
    auto* observerMember = &self->field_B8;
    exe::ObserverMember_Initialize(observerMember, object2);
    observerMember->field_0 = kTable_AirOps;
    self->field_D4 = 9999.0f;
    self->field_D8 = 9999.0f;
    self->field_DC = 0.0f;
    self->field_E0 = 1.0f;
    self->field_E4 = -1.0f;
    self->field_D0 = 0;
    self->field_E8 = 99.0f;
    exe::BotApproachTargetRef_ResetAimOffset(callbackOwner);
    return self;
}

// 9A70E0
BotStateDogfightAttackRun* BotStateDogfightAttackRun_Construct(BotStateDogfightAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateDogfightAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9A7650
void BotTaskDogfight_SetTarget(BotTaskDogfight* self, Observer* observer) {
    if (self->field_A0.observer_14.get() != observer) {
        auto* observer_14 = self->field_A0.observer_14.get();
        auto* object = &self->field_A0;
        if (observer_14 != observer) {
            if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = addressOf(observer);
            if (observer) exe::Observer_RegisterPair(observer, object);
        }
    }
    auto* botApproachTargetRef = &self->field_2C;
    exe::BotApproachTargetRef_SetTarget(botApproachTargetRef, self->field_A0.observer_14);
    exe::BotApproachTargetRef_ResetAimOffset(botApproachTargetRef);
    exe::PilotBot_OpportunisticRocketSetTarget(self->pilotBot_20, observer, g_F87574, g_F87578, g_F8757C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskDepthCharge_ShouldBreakOff), "auto_ai", "BotTaskDepthCharge_ShouldBreakOff", GAME_MEMBER(BotTaskDepthCharge_ShouldBreakOff)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_ConstructFromStream), "auto_ai", "BotTaskDepthCharge_ConstructFromStream", GAME_MEMBER(BotTaskDepthCharge_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_DebugText), "auto_ai", "BotTaskDepthCharge_DebugText", GAME_MEMBER(BotTaskDepthCharge_DebugText)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeDepthCharge), "auto_ai", "BotTask_MakeDepthCharge", GAME_REGISTERS(BotTask_MakeDepthCharge)},
    {EXE_ROW(fn::ai::BotTask_LoadDepthCharge), "auto_ai", "BotTask_LoadDepthCharge", GAME_STDCALL(BotTask_LoadDepthCharge)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_RegisterStateNames), "auto_ai", "BotTaskDogfight_RegisterStateNames", GAME_MEMBER(BotTaskDogfight_RegisterStateNames)},
    {EXE_ROW(fn::ai::BotApproachDogfight_GetTargetPoint), "auto_ai", "BotApproachDogfight_GetTargetPoint", GAME_MEMBER(BotApproachDogfight_GetTargetPoint)},
    {EXE_ROW(fn::other::BSP_BotApproachDogfight_DestructBody), "auto_ai", "BotApproachDogfight_DestructBody", GAME_MEMBER(BotApproachDogfight_DestructBody)},
    {EXE_ROW(fn::other::BSP_BotApproachDogfight_Construct), "auto_ai", "BotApproachDogfight_Construct", GAME_MEMBER(BotApproachDogfight_Construct)},
    {EXE_ROW(fn::ai::BSP_BotStateDogfightAttackRun_Construct), "auto_ai", "BotStateDogfightAttackRun_Construct", GAME_MEMBER(BotStateDogfightAttackRun_Construct)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_SetTarget), "auto_ai", "BotTaskDogfight_SetTarget", GAME_MEMBER(BotTaskDogfight_SetTarget)},
};
extern "C" const x32::Fn k3a_009A6820 = GAME_MEMBER(BotTaskDepthCharge_ConstructFromStream); extern "C" void k3_009A6820(x32::Cpu& c) { k3a_009A6820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A6970 = GAME_REGISTERS(BotTask_MakeDepthCharge); extern "C" void k3_009A6970(x32::Cpu& c) { k3a_009A6970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A6A60 = GAME_MEMBER(BotTaskDogfight_RegisterStateNames); extern "C" void k3_009A6A60(x32::Cpu& c) { k3a_009A6A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A6B90 = GAME_MEMBER(BotApproachDogfight_DestructBody); extern "C" void k3_009A6B90(x32::Cpu& c) { k3a_009A6B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A6C10 = GAME_MEMBER(BotApproachDogfight_Construct); extern "C" void k3_009A6C10(x32::Cpu& c) { k3a_009A6C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A70E0 = GAME_MEMBER(BotStateDogfightAttackRun_Construct); extern "C" void k3_009A70E0(x32::Cpu& c) { k3a_009A70E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A7650 = GAME_MEMBER(BotTaskDogfight_SetTarget); extern "C" void k3_009A7650(x32::Cpu& c) { k3a_009A7650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
