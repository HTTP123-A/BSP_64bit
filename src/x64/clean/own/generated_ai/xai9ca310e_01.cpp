// xai9ca310e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ca310e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ca310e {
namespace {
// 9CA310
bool BotApproachStrafe_TargetNotBomberKind(BotApproachStrafe* self) {
    auto* entityPose_4 = self->entityPose_4.get();
    if (!callVirtual<bool>(entityPose_4, 23, {16}) && !callVirtual<bool>(entityPose_4, 23, {22})) return true;
    return false;
}

// 9CA3B0
void BotApproachStrafe_SeedGlide(BotApproachStrafe* self) {
    const float x = float(std::atan2(double(self->field_C->field_398), double(self->field_34)));
    float x_E0 = self->field_14->field_E0;
    if (x_E0 > x) x_E0 = x;
    const float x2 = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.2f))) * x_E0;
    self->field_2C = x2;
    self->field_30 = exe::Math_TangentX87Float(x2);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -1e+01f, 4e+01f);
    self->field_40 = uniformFloatRange + self->field_30 * self->field_34;
}

// 9CA680
Vec3* BotApproachStrafe_GetTargetPoint(BotTaskStrafe* self, Vec3* to) {
    to->x = self->field_74;
    to->y = self->field_78;
    to->z = self->field_7C;
    return to;
}

// 9CA780
void BotApproachStrafe_RearmTargetPoint(BotApproachStrafe* self) {
    const float x_E4 = self->field_14->field_E4;
    auto* botApproachTargetRef = &self->field_58;
    botApproachTargetRef->field_50 = x_E4;
    botApproachTargetRef->field_4C = x_E4;
    botApproachTargetRef->field_48 = x_E4;
    botApproachTargetRef->field_41 = 1;
    auto* child_14 = self->field_14.get();
    const float x_EC = child_14->field_EC;
    const float x_F0 = child_14->field_F0;
    const float x_F4 = child_14->field_F4;
    botApproachTargetRef->field_64 = child_14->field_E8;
    botApproachTargetRef->field_68 = x_EC;
    botApproachTargetRef->field_6C = x_F0;
    botApproachTargetRef->field_70 = x_F4;
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
    const s32 value_30 = self->field_58.field_30;
    const s32 value_18 = self->field_58.field_18;
    exe::PilotBot_OpportunisticRocketSetTarget(self->pilotBot_20, value_18, self->field_58.field_28, self->field_58.field_2C, value_30);
}

// 9CA820
s32 BotStateStrafeGoTowards_Enter(BotTaskStrafe* self) {
    self->field_20 = 0;
    exe::BotApproachStrafe_SeedGlide(self->field_4.botTask_0);
    auto* botTask_0 = as<BotApproachStrafe>(self->field_4.botTask_0.get());
    auto* child_8 = botTask_0->field_8.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.1f)));
    botTask_0->field_48 = uniformFloatRange * child_8->field_18C;
    return exe::BotApproachStrafe_RearmTargetPoint(self->field_4.botTask_0);
}

// 9CAC80
BotStateStrafeAttackRun* BotStateStrafeAttackRun_Construct(BotStateStrafeAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateStrafeAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9CAD00
float BotApproachStrafe_HorizontalDistanceToAim(BotApproachStrafe* self, BotTask* botTask) {
    auto* entityPose_4 = self->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, botTask);
    u32 local[3]{};
    auto* result = callVirtual<Vec3*>(self, 0 /* GetTargetPoint */, {local});
    const float x = result->x - entityPose_4->field_FC;
    const float x2 = result->z - entityPose_4->field_104;
    const float x3 = x * x + 0.0f * 0.0f + x2 * x2;
    if (!(x3 > 1e-10)) return 0.0f;
    return std::sqrt(x3);
}

// 9CB0F0
void BotStateStrafeAim_Enter(BotTaskStrafe* self) {
    self->field_1D = 0;
    self->field_1C = 0;
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.2f)), s32(floatBits(0.8f)));
}

// 9CB1B0
void BotStateStrafeAim_Tick(BotTaskStrafe* self, u32) {
    auto* botTask_0 = as<BotApproachStrafe>(self->field_4.botTask_0.get());
    auto* child_18 = botTask_0->field_18.get();
    child_18->field_2B4 = botTask_0->field_48;
    auto* pilotBot = &self->field_4;
    child_18->field_2B0 = 0;
    child_18->field_2D8 = 1;
    Object_12 local{};
    callVirtual(pilotBot->botTask_0.get(), 0, {&local.field_C});
    auto* commandHeadingToPoint = exe::PilotBot_CommandHeadingToPoint(pilotBot, &local.field_C);
    auto* ownerBot = pilotBot->botTask_0->ownerBot.get();
    if (ownerBot->worldValid == 0) exe::EntityPose_RefreshWorld(ownerBot, commandHeadingToPoint);
    callVirtual(pilotBot->botTask_0.get(), 0, {&local});
    local.field_C.field_0 = local.field_0 - ownerBot->field_FC;
    local.field_10 = local.field_4 - ownerBot->field_100;
    local.field_14 = local.field_8 - ownerBot->field_104;
    const float x_0 = local.field_C.field_0;
    const float x_14 = local.field_14;
    const float x = x_0 * x_0 + 0.0f * 0.0f + x_14 * x_14;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    auto* botTask = pilotBot->botTask_0->attackDistance.get();
    const float x3 = float(std::atan2(double(local.field_10), double(x2)));
    botTask->field_2D0 = 1;
    botTask->field_2BC = x3;
    auto* ownerBot2 = pilotBot->botTask_0->ownerBot.get();
    if (ownerBot2->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(ownerBot2, botTask);
        ownerBot2->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&ownerBot2->field_110, &ownerBot2->world);
    }
    callVirtual(pilotBot->botTask_0.get(), 0, {&local.field_C});
    exe::Vector3f_TransformAffinePoint(&local.field_C, &local, &ownerBot2->field_110);
    const float x_4 = local.field_4;
    const float x_02 = local.field_0;
    const float x_8 = local.field_8;
    local.field_C.field_0 = local.field_0;
    local.field_10 = local.field_4;
    float x_82 = local.field_8;
    local.field_14 = x_82;
    const float x4 = x_4 * x_4 + x_02 * x_02 + x_8 * x_8;
    float x5{};
    if (x4 > 1e-10) {
        x_82 = local.field_8;
        x5 = std::sqrt(x4);
    }
    else {
        x5 = 0.0f;
    }
    float x6 = x5 * 0.75f;
    if (!(x6 > local.field_8)) x6 = x_82;
    auto* botTask_02 = pilotBot->botTask_0.get();
    const bool yes = botTask_02->field_3C > x6;
    self->field_1C = yes;
    const bool yes2 = 0.0f > x_82 || botTask_02->field_3C * 0.85f > x6;
    self->field_1D = yes2;
    if (!yes2) {
        float x7 = x6 / botTask_02->field_4C;
        if (0.0f > x7) {
            x7 = 0.0f;
        }
        else if (x7 > 3e+01f) x7 = 3e+01f;
        botTask_02->field_9C = x7;
        if (pilotBot->botTask_0->unit->field_26C > x6) {
            local.field_14 = 0.0f;
            local.field_C.field_0 = local.field_0 / x6;
            local.field_10 = local.field_4 / x6;
            if (exe::Vector3_LengthFloatThreshold(&local.field_C) > 0.75f) {
                self->field_1D = 1;
            }
            else {
                self->field_1D = 0;
            }
        }
    }
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->botTask_0->attackFlag->field_40 = singleton->field_678;
    auto* botTask_03 = pilotBot->botTask_0.get();
    auto* bot = botTask_03->attackFlag.get();
    auto* result = callVirtual<Vec3*>(botTask_03, 0, {&local.field_C});
    bot->field_5C = result->x;
    bot->field_60 = result->y;
    bot->field_64 = result->z;
    bot->field_28 = 0.6f;
    auto* botTask_04 = pilotBot->botTask_0.get();
    auto* bot2 = botTask_04->attackFlag.get();
    exe::Bot_SetDirectionFromHeadingPitch(bot2, exe::BotTask_CommandedHeading(botTask_04->attackDistance), x3);
}

// 9CB500
BotStateStrafeGoAway* BotStateStrafeGoAway_Construct(BotStateStrafeGoAway* self, BotTask* botTask) {
    self->field_4.botTask_0.address = addressOf(botTask);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateStrafeGoAway;
    self->field_24 = 0;
    self->field_28 = 2.0f;
    self->field_2C = 5.0f;
    self->field_30 = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_34 = 2.0f;
    self->field_38 = 5.0f;
    self->field_3C = exe::Random_UniformFloatRange(1, 0, 5.0f);
    self->field_40 = 1.0f;
    self->field_44 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.3f)), s32(floatBits(0.9f)));
    return self;
}

// 9CB650
void BotStateStrafeGoAway_ReplanPitch(BotStateStrafeGoAway* self) {
    auto* botTask_0 = self->field_4.botTask_0.get();
    auto* pilotBot = &self->field_4;
    if (botTask_0->entityPose_54 || botTask_0->entityPose_70) {
        auto* ownerBot = botTask_0->ownerBot.get();
        if (ownerBot->worldValid == 0) exe::EntityPose_RefreshWorld(ownerBot, botTask_0);
        if (!(3e+01f > ownerBot->field_100)) {
            auto* botTask_02 = pilotBot->botTask_0.get();
            auto* entityPose_54 = botTask_02->entityPose_54.get();
            if (!entityPose_54) entityPose_54 = botTask_02->entityPose_70.get();
            if (entityPose_54->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_54, botTask_02);
            const float pitchForAltitude = exe::PilotBot_PitchForAltitude(pilotBot, entityPose_54->field_100 + pilotBot->botTask_0->field_40);
            const float x = !(pitchForAltitude > 0.0f) ? pitchForAltitude : 0.0f;
            const float x2 = pitchForAltitude + 0.17453294f;
            float x_1EC = pilotBot->botTask_0->unit->field_1EC;
            if (x_1EC > x2) x_1EC = x2;
            self->field_20 = exe::Random_UniformFloatRange(1, x, x_1EC);
            return;
        }
    }
    self->field_20 = pilotBot->botTask_0->unit->field_1EC;
}

// 9CB8B0
// to polish: block left with break
void BotStateStrafeGoAway_Enter(BotStateStrafeGoAway* self) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    self->field_4.botTask_0->attackFlag->field_40 = singleton->field_674;
    exe::BotStateStrafeGoAway_ReplanBank(self);
    exe::BotStateStrafeGoAway_ReplanPitch(self);
    self->field_24 = 0;
    auto* ownerBot = self->field_4.botTask_0->ownerBot.get();
    if (!callVirtual<bool>(ownerBot, 23, {16}) && !callVirtual<bool>(ownerBot, 23, {22})) {
        struct { Object_19 part; u8 rest[4]; } local_{};
        Object_19& local = local_.part;
        at<double>(&local, 0) = self->field_4.botTask_0->field_44;
        const double uniformFloatRange = exe::Random_UniformFloatRange(1, 1e+01f, 16.0f);
        if (uniformFloatRange > at<double>(&local, 0)) {
            struct { Object_20 part; u8 rest[8]; } local2_{};
            Object_20& local2 = local2_.part;
            s32 flikFlak{};
            do {
                local.field_0 = exe::Random_UniformFloatRange(1, 0, 1.0f);
                auto* botTask_0 = self->field_4.botTask_0.get();
                const u32 value_34 = botTask_0->field_34;
                if (self->field_18 > local.field_0) {
                    auto* ownerBot2 = botTask_0->ownerBot.get();
                    if (ownerBot2->worldValid == 0) exe::EntityPose_RefreshWorld(ownerBot2, 0);
                    local.field_0 = self->field_4.botTask_0->field_40;
                    const double value_100 = ownerBot2->field_100;
                    local.field_0 = float(local.field_0 - 50.0);
                    if (local.field_0 > value_100) {
                        const double value = float(double(exe::Random_UniformFloatRange(1, 0.5f, s32(floatBits(0.7f)))) * floatOf(value_34));
                        const s32 allocate2 = addressOf(allocate(44u));
                        local.field_0 = floatOf(allocate2);
                        s32 construct{};
                        if (allocate2 == 0) {
                            construct = 0;
                        }
                        else {
                            callVirtual(self->field_4.botTask_0.get(), 0, {&local2.field_C});
                            construct = exe::BotCondition_PointDistance_Construct(allocate2, self->field_4.botTask_0->ownerBot, &local2.field_C, value);
                        }
                        flikFlak = exe::BotTask_MakeFlikFlak(self->field_4.botTask_0->currentState, construct);
                        break;
                    }
                }
                const double uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, 1.0f);
                u32 value2 = (value_34 & 0xFFFFFF00u) | 1;
                if (!(0.5 > uniformFloatRange2)) value2 &= 0xFFFFFF00u;
                s32 allocate3 = addressOf(allocate(40u));
                local.field_0 = floatOf(allocate3);
                if (allocate3 == 0) {
                    allocate3 = 0;
                }
                else {
                    callVirtual(self->field_4.botTask_0.get(), 0, {&local2});
                    exe::BotCondition_ConstructBase(allocate3, self->field_4.botTask_0->ownerBot);
                    const double value_0 = local2.field_0;
                    pointer<BotCondition>(allocate3)->field_0 = kTable_BotCondition;
                    pointer<BotCondition>(allocate3)->field_1C = float(value_0);
                    pointer<BotCondition>(allocate3)->field_20 = local2.field_4;
                    pointer<BotCondition>(allocate3)->field_24 = local2.field_8;
                }
                flikFlak = exe::BotTask_MakeTightTurn(self->field_4.botTask_0->currentState, allocate3, value2);
            } while (false);
            if (flikFlak != 0) exe::PilotBot_PrependActiveTask(self->field_4.botTask_0->currentState, flikFlak);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_9CAD00(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachStrafe_HorizontalDistanceToAim(incoming<BotApproachStrafe*>(c.ecx), incoming<BotTask*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotApproachStrafe_TargetNotBomberKind), "auto_ai", "BotApproachStrafe_TargetNotBomberKind", GAME_MEMBER(BotApproachStrafe_TargetNotBomberKind)},
    {EXE_ROW(fn::other::BSP_BotApproachStrafe_SeedGlide), "auto_ai", "BotApproachStrafe_SeedGlide", GAME_MEMBER(BotApproachStrafe_SeedGlide)},
    {EXE_ROW(fn::ai::BotApproachStrafe_GetTargetPoint), "auto_ai", "BotApproachStrafe_GetTargetPoint", GAME_MEMBER(BotApproachStrafe_GetTargetPoint)},
    {EXE_ROW(fn::ai::BSP_BotApproachStrafe_RearmTargetPoint), "auto_ai", "BotApproachStrafe_RearmTargetPoint", GAME_MEMBER(BotApproachStrafe_RearmTargetPoint)},
    {EXE_ROW(fn::ai::BotStateStrafeGoTowards_Enter), "auto_ai", "BotStateStrafeGoTowards_Enter", GAME_MEMBER(BotStateStrafeGoTowards_Enter)},
    {EXE_ROW(fn::ai::BSP_BotStateStrafeAttackRun_Construct), "auto_ai", "BotStateStrafeAttackRun_Construct", GAME_MEMBER(BotStateStrafeAttackRun_Construct)},
    {s32(game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim), "auto_ai", "BotApproachStrafe_HorizontalDistanceToAim", enter_9CAD00},
    {EXE_ROW(fn::ai::BotStateStrafeAim_Enter), "auto_ai", "BotStateStrafeAim_Enter", GAME_MEMBER(BotStateStrafeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateStrafeAim_Tick), "auto_ai", "BotStateStrafeAim_Tick", GAME_MEMBER(BotStateStrafeAim_Tick)},
    {EXE_ROW(fn::other::BSP_BotStateStrafeGoAway_Construct), "auto_ai", "BotStateStrafeGoAway_Construct", GAME_MEMBER(BotStateStrafeGoAway_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateStrafeGoAway_ReplanPitch), "auto_ai", "BotStateStrafeGoAway_ReplanPitch", GAME_MEMBER(BotStateStrafeGoAway_ReplanPitch)},
    {EXE_ROW(fn::ai::BotStateStrafeGoAway_Enter), "auto_ai", "BotStateStrafeGoAway_Enter", GAME_MEMBER(BotStateStrafeGoAway_Enter)},
};
extern "C" const x32::Fn k3a_009CA3B0 = GAME_MEMBER(BotApproachStrafe_SeedGlide); extern "C" void k3_009CA3B0(x32::Cpu& c) { k3a_009CA3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CA780 = GAME_MEMBER(BotApproachStrafe_RearmTargetPoint); extern "C" void k3_009CA780(x32::Cpu& c) { k3a_009CA780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CAC80 = GAME_MEMBER(BotStateStrafeAttackRun_Construct); extern "C" void k3_009CAC80(x32::Cpu& c) { k3a_009CAC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CB500 = GAME_MEMBER(BotStateStrafeGoAway_Construct); extern "C" void k3_009CB500(x32::Cpu& c) { k3a_009CB500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CB650 = GAME_MEMBER(BotStateStrafeGoAway_ReplanPitch); extern "C" void k3_009CB650(x32::Cpu& c) { k3a_009CB650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009CAD00 = &::game::xai9ca310e::enter_9CAD00; extern "C" void k3_009CAD00(x32::Cpu& c) { k3a_009CAD00(c); }   // K3 direct target (batch 6: adapter of this module)
