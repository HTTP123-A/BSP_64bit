// xai9d0c10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9d0c10e_calls.h"
#include "own/shared/attack_trace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9d0c10e {
namespace {
// 9D0C10
void BotStateTorpedoGoAway_UpdateGeometry(BotStateTorpedoGoAway* self) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_90 = bitsOf(child_4->field_90);
    const s32 value_24 = bitsOf(self->field_24);
    struct { Object_2 part; u8 rest[8]; } local_{};
    Object_2& local = local_.part;
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_4, 0, {&local}), child_42, value_24, &self->field_2C, value_90, s32(floatBits(0.8f)));
    auto* child_43 = self->field_4.get();
    local.field_C = 6e+01f;
    local.field_10 = 5e+01f;
    local.field_14 = 9e+01f;
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    exe::Bot_NearFieldUnitAvoidanceProbe(child_43->bot_C, child_43->field_4, &local.field_C, &local.field_24, &local.field_18, &local, 0);
    const float x = -local.field_24 * local.field_1C * local.field_20;
    float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(flyToPointHeading, callVirtualFloat(self->field_4->field_4.get(), 20));
    if (-0.5235988f > subtractWrappedAngle) {
        subtractWrappedAngle = -0.5235988f;
    }
    else if (subtractWrappedAngle > 0.5235988f) subtractWrappedAngle = 0.5235988f;
    if ((subtractWrappedAngle > 0.0f && 0.0f > x) || (0.0f > subtractWrappedAngle && x > 0.0f)) {
        subtractWrappedAngle = x * 0.69813174f + subtractWrappedAngle;
    }
    self->field_18 = exe::Math_AddWrappedAngle(callVirtualFloat(self->field_4->field_4.get(), 20), subtractWrappedAngle);
}

// 9D0D90
// to polish: block left with break
BotApproachTorpedo* BotStateTorpedoGoAway_Enter(BotTaskTorpedo* self) {
    const s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
    const float x = yes ? 1.0f : -1.0f;
    float largestAaGunRange{};
    do {
        self->field_2C = x;
        auto* singleton = exe::GameTuning_GetSingleton(self);
        auto* unit_CC = self->botApproachTorpedo_4->unit_CC.get();
        const float x_438 = singleton->field_438;
        if (unit_CC && callVirtual<bool>(unit_CC, 23, {5})) {
            largestAaGunRange = exe::Unit_LargestAaGunRange(unit_CC);
            if (!(x_438 > largestAaGunRange)) break;
        }
        largestAaGunRange = x_438;
    } while (false);
    self->field_24 = exe::Random_UniformFloatRange(1, 1.0f, s32(floatBits(1.15f))) * largestAaGunRange;
    exe::BotStateTorpedoGoAway_UpdateGeometry(self);
    auto* botApproachTorpedo_4 = self->botApproachTorpedo_4.get();
    float x_394{};
    if (botApproachTorpedo_4->field_132 == 0) {
        x_394 = botApproachTorpedo_4->planeSquadron_C->field_394;
    }
    else {
        const float x2 = botApproachTorpedo_4->field_78 + botApproachTorpedo_4->field_74;
        x_394 = exe::Random_UniformFloatRange(1, 5e+01f, 1e+02f) + x2;
    }
    self->field_1C = x_394;
    auto* planeSquadron_14 = self->botApproachTorpedo_4->planeSquadron_14.get();
    self->field_28 = exe::Random_UniformFloatRange(1, planeSquadron_14->field_10, planeSquadron_14->field_14);
    auto* botApproachTorpedo_42 = self->botApproachTorpedo_4.get();
    self->field_34 = 0.0f;
    self->field_30 = 0.0f;
    const float x3 = botApproachTorpedo_42->field_78 + botApproachTorpedo_42->field_74 + 3e+01f;
    if (!(x3 > 5e+01f)) {
        self->field_20 = x3;
        return botApproachTorpedo_42;
    }
    self->field_20 = 5e+01f;
    return botApproachTorpedo_42;
}

// 9D1350
BotApproachTorpedo* BotStateTorpedoAim_Exit(BotTaskTorpedo* self) {
    auto* botApproachTorpedo_4 = self->botApproachTorpedo_4.get();
    botApproachTorpedo_4->field_A8 = 0;
    return botApproachTorpedo_4;
}

// 9D1360
void BotApproachTorpedo_UpdateRunTime(BotApproachTorpedo* self, PlaneSquadron* planeSquadron) {
    auto* entityPose_4 = self->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, planeSquadron);
    const float x_100 = entityPose_4->field_100;
    const float result = callVirtualFloat(self->entityPose_4.get(), 14);
    float dropFallTime = exe::Weapon_DropFallTime(self->entityPose_4, x_100);
    const float x = dropFallTime * result;
    self->field_A0 = x;
    const float torpedoRunValue = exe::WeaponController_TorpedoRunValue(self->entityPose_4);
    float x2 = (result - torpedoRunValue) / 8e+01f;
    if (0.0f > x2) x2 = 0.0f;
    const float x3 = (result + torpedoRunValue) * 0.5f * x2;
    const float x4 = !(15.0f > self->field_134) ? self->field_7C : self->field_80;
    float x_90 = self->field_90;
    if (!(x4 > x_90)) x_90 = x4;
    const float x5 = x_90 - x;
    if (x5 >= 0.0f) {
        if (x3 > x5) {
            dropFallTime = x5 / x3 * x2 + dropFallTime;
        }
        else {
            dropFallTime = x2 + dropFallTime + (x5 - x3) / torpedoRunValue;
        }
    }
    float x6 = self->field_9C + dropFallTime;
    if (0.0f > x6) x6 = 0.0f;
    self->field_98 = x6;
}

// 9D1500
float BotApproachTorpedo_TimeToTarget(BotApproachTorpedo* self) {
    const float x_90 = self->field_90;
    const float x_134 = self->field_134;
    const float x = !(15.0f > x_134) ? self->field_7C : self->field_80;
    const float x2 = x_90 / x;
    if (x2 > 1.0f) {
        const float x3 = !(15.0f > x_134) ? self->field_7C : self->field_80;
        if (6e+02f > x3) {
            const float x4 = !(15.0f > x_134) ? self->field_7C : self->field_80;
            return (x_90 - x4) / 6e+02f + 1.0f;
        }
    }
    return x2;
}

// 9D15D0
bool BotStateTorpedoAim_Enter(BotTaskTorpedo* self) {
    exe::BotApproachTorpedo_RedrawAimError(self->botApproachTorpedo_4);
    self->botApproachTorpedo_4->field_A8 = 1;
    part<u8>(self->field_24, 0) = 0;
    part<u8>(self->field_2C, 0) = 0;
    return false;
}

// 9D2390
void BotTaskTorpedo_DestructApproachBlock(BotTaskTorpedo* self, s32 extra) {
    auto* landSharedState = &self->field_348;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    exe::LandSharedState_Destroy(&self->field_318, extra);
    exe::LandSharedState_Destroy(&self->field_2E0, extra);
    exe::LandSharedState_Destroy(&self->field_2BC, extra);
    auto* landSharedState2 = &self->field_220;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    auto* landSharedState3 = &self->field_188;
    exe::FollowObserverMember_Destroy(&landSharedState3->field_18);
    exe::LandSharedState_Destroy(landSharedState3, extra);
    exe::LandMoveToState_Destroy(&self->field_14C);
    auto* botStateRegistry = !self ? nullptr : &self->field_138;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_B4);
}

// 9D2530
void BotStateTorpedoDonePrepare_Enter(BotStateTorpedoDone* self) {
    self->field_98 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* planeSquadron_C = self->field_4.botApproachTorpedo_0->planeSquadron_C.get();
    planeSquadron_C->field_3E4 = 2;
    exe::PlaneSquadron_AssignFormationIndices(planeSquadron_C);
    self->field_8C = 1.0f;
}

// 9D2720
void BotStateTorpedoDonePrepare_Tick(BotStateTorpedoDone* self, float x1) {
    exe::BotStateFollow_Tick(self, x1);
    auto* botApproachTorpedo_0 = self->field_4.botApproachTorpedo_0.get();
    auto* planeSquadron_C = botApproachTorpedo_0->planeSquadron_C.get();
    auto* carrier = planeSquadron_C->carrier.get();
    auto* pilotBot = &self->field_4;
    Math math{};
    Vector2f vector2f{};
    if (self->field_98 > 0.0) {
        botApproachTorpedo_0->field_A4 = 3;
        pilotBot->botApproachTorpedo_0->field_1C->field_40 = float(0.0);
        pilotBot->botApproachTorpedo_0->field_18->field_2C8 = float(0.30000001192092896);
        const double value = float(double(self->field_98) - x1);
        self->field_98 = float(value);
        if (0.0 >= value) {
            exe::BotStateTorpedoPrepare_ReleaseGated(self, 0);
            self->field_98 = float(-1.0);
        }
        if (self->field_98 > 0.0) {
            auto* updateRunTime = exe::BotApproachTorpedo_UpdateRunTime(pilotBot->botApproachTorpedo_0);
            auto* botApproachTorpedo_02 = pilotBot->botApproachTorpedo_0.get();
            auto* entityPose_4 = botApproachTorpedo_02->entityPose_4.get();
            if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, updateRunTime);
            auto* result = callVirtual<Vec3*>(botApproachTorpedo_02, 0 /* GetAimPoint */, {&vector2f});
            vector2f.field_C = float(double(result->x) - entityPose_4->field_FC);
            auto* entityPose_42 = pilotBot->botApproachTorpedo_0->entityPose_4.get();
            vector2f.field_14 = float(double(result->z) - entityPose_4->field_104);
            double value2 = float(1.5707963705062866 - float(std::atan2(vector2f.field_14, vector2f.field_C)));
            if (0.0 > value2) value2 = float(value2 + 6.2831854820251465);
            double subtractWrappedAngle = exe::Math_SubtractWrappedAngle(value2, callVirtualFloat(entityPose_42, 20));
            if (!(subtractWrappedAngle > 0.0)) subtractWrappedAngle = -0.0 - subtractWrappedAngle;
            auto* botApproachTorpedo_03 = pilotBot->botApproachTorpedo_0.get();
            math.field_0 = exe::BotApproachTorpedo_TimeToTarget(botApproachTorpedo_03);
            if (attack_trace::listener) attack_trace::listener->torpedo(self, math.field_0, subtractWrappedAngle, false);
            const double value_0 = math.field_0;
            if (!(value_0 > 2.5) && !(subtractWrappedAngle > 1.3962634801864624)) {
                if (1.5 > math.field_0) {
                    at<double>(&vector2f, 0) = subtractWrappedAngle;
                    const double interpolateClamped = exe::Math_InterpolateClamped(0.5f, 0x3f860a92, s32(floatBits(1.2f)), s32(floatBits(0.2617994f)), value_0);
                    if (interpolateClamped > at<double>(&vector2f, 0)) {
                        auto* entityPose_43 = botApproachTorpedo_03->entityPose_4.get();
                        if (0.5235987901687622 > entityPose_43->field_C68) {
                            exe::Unit_RequestOrdnanceRelease(entityPose_43);
                            auto* botApproachTorpedo_04 = pilotBot->botApproachTorpedo_0.get();
                            --botApproachTorpedo_04->field_2C;
                            self->field_98 = float(-1.0);
                            return;
                        }
                    }
                }
                auto* child_18 = botApproachTorpedo_03->field_18.get();
                child_18->field_2BC = float(0.0);
                child_18->field_2D0 = 2;
                auto* botApproachTorpedo_05 = pilotBot->botApproachTorpedo_0.get();
                if (1.0 > self->field_98) {
                    auto* child_182 = botApproachTorpedo_05->field_18.get();
                    child_182->field_2C4 = float(0.0);
                    child_182->field_2CC = 1;
                }
                else {
                    exe::PilotBot_CommandHeadingToPoint(pilotBot, callVirtual<s32>(botApproachTorpedo_05, 0 /* GetAimPoint */, {&vector2f.field_C}));
                }
            }
            else {
                exe::Unit_RequestOrdnanceRelease(botApproachTorpedo_03->entityPose_4);
                auto* botApproachTorpedo_06 = pilotBot->botApproachTorpedo_0.get();
                --botApproachTorpedo_06->field_2C;
            }
        }
    }
    else if (carrier) {
        if (carrier->worldValid == 0) exe::EntityPose_RefreshWorld(carrier, planeSquadron_C);
        auto* result2 = callVirtual<Vec3*>(botApproachTorpedo_0, 0 /* GetAimPoint */, {&vector2f});
        auto* botApproachTorpedo_07 = pilotBot->botApproachTorpedo_0.get();
        vector2f.field_C = float(double(result2->x) - carrier->field_FC);
        vector2f.field_14 = float(double(result2->z) - carrier->field_104);
        vector2f.field_0 = vector2f.field_C;
        vector2f.field_4 = vector2f.field_14;
        const double lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
        auto* planeSquadron_14 = botApproachTorpedo_07->planeSquadron_14.get();
        const double value3 = float(lengthWithCutoff / float(double(planeSquadron_14->isSquadron) * botApproachTorpedo_07->field_24));
        if (carrier->worldValid == 0) exe::EntityPose_RefreshWorld(carrier, planeSquadron_14);
        math.field_0 = carrier->field_100;
        const double value4 = float(exe::Math_InterpolateClamped(1.5e+02f, 1.0f, 5e+02f, 3.0f, math.field_0) * value3);
        if (300.0 > math.field_0 && 3.5 > value4) {
            auto* singleton = exe::GameTuning_GetSingleton(0);
            pilotBot->botApproachTorpedo_0->field_1C->field_40 = singleton->field_66C;
            const double interpolateClamped2 = exe::Math_InterpolateClamped(1.0f, s32(floatBits(0.3f)), s32(floatBits(2.2f)), 1.5f, value4);
            pilotBot->botApproachTorpedo_0->field_18->field_2C8 = float(interpolateClamped2);
            pilotBot->botApproachTorpedo_0->field_A4 = 3;
            pilotBot->botApproachTorpedo_0->field_1C->field_40 = float(0.0);
            vector2f.field_0 = vector2f.field_C;
            vector2f.field_4 = vector2f.field_14;
            const double result3 = callVirtualFloat(carrier, 20);
            math.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&vector2f), result3);
            const double value5 = !(math.field_0 > 0.0) ? -0.0 - math.field_0 : math.field_0;
            math.field_0 = float(value5);
            double value6{};
            s32 value7{};
            s32 value8{};
            s32 value9{};
            if (1.600000023841858 > value4) {
                value6 = 0.30000001192092896;
                value9 = 0x3fb2b8c3;
                value8 = floatBits(1.6f);
                value7 = floatBits(0.5235988f);
            }
            else {
                value6 = 1.600000023841858;
                value9 = floatBits(0.5235988f);
                value8 = floatBits(3.0f);
                value7 = 0x3e32b8c3;
            }
            vector2f.field_0 = exe::Math_InterpolateClamped(value6, value9, value8, value7, value4);
            s32 value10{};
            s32 value11{};
            s32 value12{};
            double value13{};
            if (value4 > 1.5) {
                value13 = 2.0;
                value12 = floatBits(2.5f);
                value11 = floatBits(3.5f);
                value10 = 0x3f800000;
            }
            else {
                value13 = 0.30000001192092896;
                value12 = 0x3f800000;
                value11 = 0x3fc00000;
                value10 = floatBits(2.5f);
            }
            const double interpolateClamped3 = exe::Math_InterpolateClamped(value13, value12, value11, value10, value4);
            const double value14 = double(math.field_0) / vector2f.field_0;
            math.field_0 = float(0.0);
            vector2f.field_0 = float((1.2000000476837158 - value14) * 5.0);
            vector2f.field_0 = exe::Math_MaxFloatByRef(&math, &vector2f);
            math.field_0 = float(1.0);
            self->field_8C = float(1.0 + (interpolateClamped3 - 1.0) * exe::Math_MinFloatByRef(&math, &vector2f));
        }
        else {
            self->field_8C = float(1.0);
        }
    }
}

// 9D2D00
BotStateTorpedoDone* function_9D2D00(BotStateTorpedoDone* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9D3050
BotTaskTorpedo* BotTaskTorpedo_Construct(BotTaskTorpedo* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 14);
    auto* botTaskTorpedo = advance(self, 1016);
    exe::BotTaskTorpedo_ConstructStates(botTaskTorpedo, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->field_0 = kTable_BotTaskTorpedo;
    botTaskTorpedo->field_0 = kTable_BotTaskTorpedo_;
    self->field_530 = kTable_BotTaskTorpedo__;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* object = &self->field_544;
    if (!isSquadronFlightLeader) object = &self->field_580;
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botTaskTorpedo, self);
    return self;
}

// 9D3150
bool BotStateTorpedoGoAway_IsComplete(BotStateTorpedoGoAway* self) {
    auto* child_4 = self->field_4.get();
    float x_24 = self->field_24;
    if (child_4->bot_C->field_369 != 0 && g_E17BF2 != 0) {
        if (child_4->field_132 == 0) return false;
        x_24 *= 0.4f;
    }
    if (!(child_4->field_90 > x_24)) return false;
    return true;
}

// ---- functions whose arguments come in registers
void enter_9D1360(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachTorpedo_UpdateRunTime(incoming<BotApproachTorpedo*>(c.ecx), incoming<PlaneSquadron*>(c.eax)); }); }
void enter_9D2390(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskTorpedo_DestructApproachBlock(incoming<BotTaskTorpedo*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9D2D00(Cpu& c) { enterPrivate(c, 1, [&] { return function_9D2D00(incoming<BotStateTorpedoDone*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotStateTorpedoGoAway_UpdateGeometry), "auto_ai", "BotStateTorpedoGoAway_UpdateGeometry", GAME_MEMBER(BotStateTorpedoGoAway_UpdateGeometry)},
    {EXE_ROW(fn::ai::BotStateTorpedoGoAway_Enter), "auto_ai", "BotStateTorpedoGoAway_Enter", GAME_MEMBER(BotStateTorpedoGoAway_Enter)},
    {EXE_ROW(fn::ai::BotStateTorpedoAim_Exit), "auto_ai", "BotStateTorpedoAim_Exit", GAME_MEMBER(BotStateTorpedoAim_Exit)},
    {s32(game::exe::fn::weapons::BSP_BotApproachTorpedo_UpdateRunTime), "auto_ai", "BotApproachTorpedo_UpdateRunTime", enter_9D1360},
    {EXE_ROW(fn::weapons::BSP_BotApproachTorpedo_TimeToTarget), "auto_ai", "BotApproachTorpedo_TimeToTarget", GAME_MEMBER(BotApproachTorpedo_TimeToTarget)},
    {EXE_ROW(fn::ai::BotStateTorpedoAim_Enter), "auto_ai", "BotStateTorpedoAim_Enter", GAME_MEMBER(BotStateTorpedoAim_Enter)},
    {s32(game::exe::fn::weapons::BSP_BotTaskTorpedo_DestructApproachBlock), "auto_ai", "BotTaskTorpedo_DestructApproachBlock", enter_9D2390},
    {EXE_ROW(fn::ai::BotStateTorpedoDonePrepare_Enter), "auto_ai", "BotStateTorpedoDonePrepare_Enter", GAME_MEMBER(BotStateTorpedoDonePrepare_Enter)},
    {EXE_ROW(fn::ai::BotStateTorpedoDonePrepare_Tick), "auto_ai", "BotStateTorpedoDonePrepare_Tick", GAME_MEMBER(BotStateTorpedoDonePrepare_Tick)},
    {s32(game::exe::fn::AI::fn_9D2D00), "auto_ai", "function_9D2D00", enter_9D2D00},
    {EXE_ROW(fn::weapons::BSP_BotTaskTorpedo_Construct), "auto_ai", "BotTaskTorpedo_Construct", GAME_MEMBER(BotTaskTorpedo_Construct)},
    {EXE_ROW(fn::ai::BotStateTorpedoGoAway_IsComplete), "auto_ai", "BotStateTorpedoGoAway_IsComplete", GAME_MEMBER(BotStateTorpedoGoAway_IsComplete)},
};
extern "C" const x32::Fn k3a_009D0C10 = GAME_MEMBER(BotStateTorpedoGoAway_UpdateGeometry); extern "C" void k3_009D0C10(x32::Cpu& c) { k3a_009D0C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D3050 = GAME_MEMBER(BotTaskTorpedo_Construct); extern "C" void k3_009D3050(x32::Cpu& c) { k3a_009D3050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D1500 = GAME_MEMBER(BotApproachTorpedo_TimeToTarget); extern "C" void k3_009D1500(x32::Cpu& c) { k3a_009D1500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009D1360 = &::game::xai9d0c10e::enter_9D1360; extern "C" void k3_009D1360(x32::Cpu& c) { k3a_009D1360(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009D2390 = &::game::xai9d0c10e::enter_9D2390; extern "C" void k3_009D2390(x32::Cpu& c) { k3a_009D2390(c); }   // K3 direct target (batch 6: adapter of this module)
