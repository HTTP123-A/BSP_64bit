// xai9c8200e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c8200e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9c8200e {
namespace {
// 9C8200
bool BotTask_AccumulateManualReleaseRequest(BotTaskDiveBomb* self) {
    if (self->field_4C9 != 0) {
        const s32 value_3FC = self->field_3FC;
        if (value_3FC != 0 && callVirtual<bool>(pointer<void>(value_3FC + 1836), 14)) {
            ++self->field_424;
            if (self->botStateFollow_310.get() == &self->field_5C4) self->field_65C = 5.0f;
        }
    }
    return true;
}

// 9C8260
float BotTaskDiveBomb_MemberPlacementValue(BotTaskDiveBomb* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    auto* botStateFollow = &self->field_52C;
    if (botStateFollow_310 == botStateFollow) return exe::BotStateFollow_WaitValue(botStateFollow);
    auto* botStateFollow2 = &self->field_5C4;
    if (botStateFollow_310 != botStateFollow2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow2);
}

// 9C8310
void BotTaskDiveBomb_ChooseEntryState(BotTaskDiveBomb* self) {
    auto* child_404 = self->field_404.get();
    if (child_404->field_370 == 0) {
        auto* botStateFollow_310 = self->botStateFollow_310.get();
        auto* botStateFollow = &self->field_5C4;
        if (botStateFollow != botStateFollow_310) {
            if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow);
            callVirtual(botStateFollow, 1 /* Provisional */);
        }
    }
    else if (self->field_4C9 == 0 && (child_404->field_369 == 0 || g_E17BF2 == 0)) {
        exe::BotTaskDiveBomb_SetState(self, &self->field_664);
    }
    else {
        auto* botStateFollow_3102 = self->botStateFollow_310.get();
        if (self->field_4C8 == 0) {
            auto* botStateFollow2 = &self->field_7BC;
            if (botStateFollow2 != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow2);
                callVirtual(botStateFollow2, 1 /* Provisional */);
            }
        }
        else {
            auto* botStateFollow3 = &self->field_778;
            if (botStateFollow3 != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow3);
                callVirtual(botStateFollow3, 1 /* Provisional */);
            }
        }
    }
}

// 9C8B60
void BotTaskDiveBomb_DestructBody(BotTaskDiveBomb* self) {
    auto* botTaskDiveBomb = !self ? nullptr : advance(self, 1016);
    exe::BotTaskDiveBomb_DestructApproachBlock(botTaskDiveBomb);
    exe::BotTask_DestructBase(self);
}

// 9C8BC0
s32 BotTaskDiveBomb_Describe(BotTaskDiveBomb* self, s32 arg1) {
    Object_5 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4DC, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9C8CE0
void Vt00D20E84_Destruct(Vt00D20E84* self) {
    self->field_0 = kTable_Vt00D20E84;
}

// 9C8D00
Vt00D20E84* function_9C8D00(Vt00D20E84* self, u32 arg1) {
    self->field_0 = kTable_Vt00D20E84;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9C8D40
void BotApproachZone_RefreshZone(BotApproachZone* self, World* world) {
    auto* entityPose_4 = self->entityPose_4.get();
    const s32 value_54 = entityPose_4->field_54;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, world);
    auto* closestBorderZone = exe::World_FindClosestBorderZone(g_E188A8, &entityPose_4->field_FC, value_54, 0, 0);
    self->field_3C.address = addressOf(closestBorderZone);
    const float x_24 = closestBorderZone->field_24;
    self->field_40 = closestBorderZone->field_1C;
    self->field_44 = x_24;
    const float x_30 = closestBorderZone->field_30;
    self->field_48 = closestBorderZone->field_28;
    self->field_4C = x_30;
    const float x = (closestBorderZone->field_34 + closestBorderZone->field_28 + closestBorderZone->field_1C + closestBorderZone->field_10 + 0.0f) * 0.25f;
    const float x2 = 0.25f * (closestBorderZone->field_3C + closestBorderZone->field_30 + closestBorderZone->field_24 + 0.0f + closestBorderZone->field_18);
    Vector2f vector2f{};
    vector2f.field_0 = self->field_40 + self->field_48;
    vector2f.field_4 = self->field_4C + self->field_44;
    const float x3 = vector2f.field_0 * 0.5f;
    const float x4 = 0.5f * vector2f.field_4;
    vector2f.field_0 = x - x3;
    vector2f.field_4 = x2 - x4;
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    const float x5 = reciprocalLength * vector2f.field_4;
    self->field_58 = vector2f.field_0 * reciprocalLength;
    self->field_5C = x5;
    const float x_268 = self->field_8->field_268;
    vector2f.field_0 = self->field_58 * x_268;
    vector2f.field_4 = x_268 * self->field_5C;
    vector2f.field_0 = vector2f.field_0 * 3.0f + x3;
    vector2f.field_4 = 3.0f * vector2f.field_4 + x4;
    self->field_50 = vector2f.field_0;
    self->field_54 = vector2f.field_4;
}

// 9C8F40
// to polish: block left with break
void BotApproachZone_RefreshTarget(BotApproachZone* self, World* world) {
    auto* entityPose_4 = self->entityPose_4.get();
    const float x_30 = self->field_30;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, world);
    bool yes{};
    float x_FC{};
    float x_104{};
    do {
        x_FC = entityPose_4->field_FC;
        x_104 = entityPose_4->field_104;
        const float x_40 = self->field_40;
        float x_4C{};
        float x{};
        if (x_40 == self->field_48) {
            const float x_44 = self->field_44;
            float x_4C2 = self->field_4C;
            if (x_4C2 > x_44) x_4C2 = x_44;
            const float x_442 = self->field_44;
            x_4C = self->field_4C;
            if (x_442 > x_4C) x_4C = x_442;
            self->field_64 = x_40;
            if (x_4C2 > x_104) {
                self->field_68 = x_4C2;
            }
            else if (x_104 > x_4C) {
                self->field_68 = x_4C;
            }
            else {
                self->field_68 = x_104;
            }
            if (!(x_104 > x_4C2 - x_30)) {
                yes = false;
                break;
            }
            x = x_104;
        }
        else {
            const float x_402 = self->field_40;
            float x_48 = self->field_48;
            if (x_48 > x_402) x_48 = x_402;
            const float x2 = x_30 + x_30;
            const float x3 = x_48 + x2;
            const float x_403 = self->field_40;
            float x_482 = self->field_48;
            if (x_403 > x_482) x_482 = x_403;
            self->field_68 = self->field_44;
            x_4C = x_482 - x2;
            if (x3 > x_FC) {
                self->field_64 = x3;
            }
            else if (x_FC > x_4C) {
                self->field_64 = x_4C;
            }
            else {
                self->field_64 = x_FC;
            }
            if (!(x_FC > x3 - x_30)) {
                yes = false;
                break;
            }
            x = x_FC;
        }
        yes = x_30 + x_4C > x;
    } while (false);
    self->field_61 = yes;
    self->field_60 = 0;
    auto* world2 = g_E188A8.get();
    Vec3 place{};
    place.x = x_FC;
    place.y = 0.0f;
    place.z = x_104;
    if (exe::Game_PointOutsideMapBounds(world2, &place)) {
        place.x = x_FC;
        place.y = 0.0f;
        place.z = x_104;
        auto* result = exe::function_489C40(world2, &place);
        if (result == self->field_3C.get()) self->field_60 = 1;
    }
}

// 9C91B0
BotApproachZone* BotApproachZone_Construct(BotApproachZone* self, s32 arg1) {
    exe::BotApproach_ConstructSpeedReference(self, arg1, s32(floatBits(9999.0f)));
    self->field_0 = kTable_Vt00D20E84;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -5e+01f, 1e+02f);
    self->field_2C = uniformFloatRange + singleton->field_53C;
    self->field_30 = exe::Random_UniformFloatRange(1, 5e+02f, 8e+02f);
    self->field_34 = 1.0f;
    self->field_38 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_60 = 0;
    self->field_61 = 0;
    exe::BotApproachZone_RefreshZone(self);
    exe::BotApproachZone_RefreshTarget(self);
    return self;
}

// 9C92F0
Object_18* BotStateRetreatMoveTo_Enter(BotApproachRetreat* self) {
    auto* moveDetailLodError = as<Object_18>(self->field_4.gameTuning_0->moveDetailLodError.get());
    self->field_18 = moveDetailLodError->field_268 / moveDetailLodError->field_18C;
    return moveDetailLodError;
}

// 9C9310
void BotStateRetreatMoveTo_Tick(BotApproachRetreat* self, float x1) {
    auto* gameTuning_0 = as<World>(self->field_4.gameTuning_0.get());
    auto* pilotBot = &self->field_4;
    auto* gravity = gameTuning_0->gravity.get();
    if (gravity->worldValid == 0) exe::EntityPose_RefreshWorld(gravity, gameTuning_0);
    auto* world = g_E188A8.get();
    auto* gameTuning_02 = pilotBot->gameTuning_0.get();
    Vector2f vector2f2{};
    vector2f2.field_4 = gravity->field_104;
    const float x_FC = gravity->field_FC;
    vector2f2.field_C = world->field_7124;
    const float soundWindPitchMaxSpdRatio = gameTuning_02->soundWindPitchMaxSpdRatio;
    vector2f2.field_0 = x_FC;
    vector2f2.field_8 = world->field_711C;
    Vector2f vector2f{};
    vector2f.field_0 = world->field_7128;
    const float x_C = vector2f2.field_C;
    vector2f.field_4 = world->field_7130;
    vector2f2.field_10 = exe::Math_InterpolateClamped(x_C, 1.0f, x_C - soundWindPitchMaxSpdRatio, 0, vector2f2.field_4);
    const float x_4 = vector2f.field_4;
    vector2f2.field_14 = exe::Math_InterpolateClamped(x_4, 1.0f, x_4 + soundWindPitchMaxSpdRatio, 0, vector2f2.field_4);
    const float x_0 = vector2f.field_0;
    vector2f2.field_18 = exe::Math_InterpolateClamped(x_0, 1.0f, x_0 - soundWindPitchMaxSpdRatio, 0, vector2f2.field_0);
    const float x_8 = vector2f2.field_8;
    vector2f2.field_1C = exe::Math_InterpolateClamped(x_8, 1.0f, x_8 + soundWindPitchMaxSpdRatio, 0, vector2f2.field_0);
    if (!(g_F8A5DC & 1)) {
        global<u32>(game::exe::var::data::data_F8A5DC) |= 1;
        g_F8A5BC = 0.0f;
        g_F8A5C0 = -1.0f;
        g_F8A5C4 = 0.0f;
        g_F8A5C8 = 1.0f;
        g_F8A5CC = -1.0f;
        g_F8A5D0 = 0.0f;
        g_F8A5D4 = 1.0f;
        g_F8A5D8 = 0.0f;
    }
    const float x_10 = vector2f2.field_10;
    vector2f.field_0 = g_F8A5BC * x_10 + 0.0f;
    vector2f.field_4 = g_F8A5C0 * x_10 + 0.0f;
    const float x_14 = vector2f2.field_14;
    vector2f.field_0 = g_F8A5C4 * x_14 + vector2f.field_0;
    vector2f.field_4 = g_F8A5C8 * x_14 + vector2f.field_4;
    const float x_18 = vector2f2.field_18;
    vector2f.field_0 = g_F8A5CC * x_18 + vector2f.field_0;
    vector2f.field_4 = g_F8A5D0 * x_18 + vector2f.field_4;
    const float x_1C = vector2f2.field_1C;
    vector2f.field_0 = g_F8A5D4 * x_1C + vector2f.field_0;
    vector2f.field_4 = g_F8A5D8 * x_1C + vector2f.field_4;
    float x = x_1C + x_18 + x_14 + 0.0f + x_10;
    if (x > 0.0f) {
        const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
        vector2f2.field_8 = reciprocalLength * vector2f.field_0;
        vector2f2.field_C = reciprocalLength * vector2f.field_4;
        vector2f.field_0 = vector2f2.field_8;
        vector2f.field_4 = vector2f2.field_C;
        if (!(1.0f > x)) x = 1.0f;
    }
    auto* gameTuning_03 = pilotBot->gameTuning_0.get();
    auto* closeToCameraDist = gameTuning_03->closeToCameraDist.get();
    if (closeToCameraDist->field_C8 == 0) {
        auto* entityPose_3C = closeToCameraDist->entityPose_3C.get();
        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, world);
        auto* entityPose_3C2 = closeToCameraDist->entityPose_3C.get();
        u32 local[16]{};
        Matrix* multiply4x4{};
        if (!entityPose_3C2) {
            multiply4x4 = &closeToCameraDist->field_74;
        }
        else {
            multiply4x4 = exe::Matrix_Multiply4x4(&closeToCameraDist->field_74, local, &entityPose_3C2->world);
        }
        exe::Matrix_Copy4x4X87(&closeToCameraDist->field_CC, multiply4x4);
        closeToCameraDist->field_C8 = 1;
        closeToCameraDist->field_10C = 0;
    }
    vector2f2.field_8 = closeToCameraDist->field_FC;
    vector2f2.field_C = closeToCameraDist->field_104;
    vector2f2.field_0 = gameTuning_03->planeCameraYDistMul - vector2f2.field_8;
    vector2f2.field_4 = gameTuning_03->planeCameraYDistSmoothRate - vector2f2.field_C;
    const float x_42 = vector2f2.field_4;
    const float x_02 = vector2f2.field_0;
    const float x2 = x_42 * x_42 + x_02 * x_02;
    const float x3 = !(x2 > 1e-10) ? 0.0f : std::sqrt(x2);
    auto* gameTuning_04 = pilotBot->gameTuning_0.get();
    if (gameTuning_04->moveDetailLodError->field_268 > x3) self->field_18 -= x1;
    const float reciprocalLength2 = exe::Vector2f_ReciprocalLength(&vector2f2);
    vector2f2.field_8 = reciprocalLength2 * vector2f2.field_0;
    vector2f2.field_C = reciprocalLength2 * vector2f2.field_4;
    const float x4 = 1.0f - x;
    vector2f2.field_0 = vector2f2.field_8 * x4;
    vector2f2.field_4 = x4 * vector2f2.field_C;
    vector2f2.field_8 = vector2f.field_0 * x;
    vector2f2.field_C = x * vector2f.field_4;
    float x5 = 1.5707964f - float(std::atan2(double(vector2f2.field_C + vector2f2.field_4), double(vector2f2.field_8 + vector2f2.field_0)));
    if (0.0f > x5) x5 += 6.2831855f;
    auto* deathModeChancesSpinning = gameTuning_04->deathModeChancesSpinning.get();
    const s32 value_3A0 = gameTuning_04->moveDetailRadius->field_3A0;
    deathModeChancesSpinning->field_2B4 = exe::Math_InterpolateClamped(0, value_3A0, 1.0f, gameTuning_04->moveDetailLodError->field_188, x);
    deathModeChancesSpinning->field_2B0 = 0;
    deathModeChancesSpinning->field_2D8 = 1;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->gameTuning_0->soundWindPitchMinSpdRatio, 1.0f);
    auto* gameTuning_05 = pilotBot->gameTuning_0.get();
    auto* deathModeChancesSpinning2 = gameTuning_05->deathModeChancesSpinning.get();
    deathModeChancesSpinning2->field_2C0 = x5;
    deathModeChancesSpinning2->field_2CC = 2;
    auto* singleton = exe::GameTuning_GetSingleton(gameTuning_05);
    pilotBot->gameTuning_0->deathModeChancesPowerloss->field_40 = singleton->field_670;
    auto* gameTuning_06 = pilotBot->gameTuning_0.get();
    auto* deathModeChancesPowerloss = gameTuning_06->deathModeChancesPowerloss.get();
    exe::Bot_SetDirectionFromHeadingPitch(deathModeChancesPowerloss, x5, exe::PilotCommand_GetPitchTargetOrLive(gameTuning_06->deathModeChancesSpinning));
}

// ---- functions whose arguments come in registers
void enter_9C8D40(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachZone_RefreshZone(incoming<BotApproachZone*>(c.ecx), incoming<World*>(c.eax)); }); }
void enter_9C8F40(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachZone_RefreshTarget(incoming<BotApproachZone*>(c.ecx), incoming<World*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTask_AccumulateManualReleaseRequest), "auto_ai", "BotTask_AccumulateManualReleaseRequest", GAME_MEMBER(BotTask_AccumulateManualReleaseRequest)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_MemberPlacementValue), "auto_ai", "BotTaskDiveBomb_MemberPlacementValue", GAME_MEMBER(BotTaskDiveBomb_MemberPlacementValue)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_ChooseEntryState), "auto_ai", "BotTaskDiveBomb_ChooseEntryState", GAME_MEMBER(BotTaskDiveBomb_ChooseEntryState)},
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_DestructBody), "auto_ai", "BotTaskDiveBomb_DestructBody", GAME_MEMBER(BotTaskDiveBomb_DestructBody)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_Describe), "auto_ai", "BotTaskDiveBomb_Describe", GAME_MEMBER(BotTaskDiveBomb_Describe)},
    {EXE_ROW(fn::ai::Vt00D20E84_Destruct), "auto_ai", "Vt00D20E84_Destruct", GAME_MEMBER(Vt00D20E84_Destruct)},
    {EXE_ROW(fn::ai::function_9C8D00), "auto_ai", "function_9C8D00", GAME_MEMBER(function_9C8D00)},
    {s32(game::exe::fn::other::BSP_BotApproachZone_RefreshZone), "auto_ai", "BotApproachZone_RefreshZone", enter_9C8D40},
    {s32(game::exe::fn::ai::BSP_BotApproachZone_RefreshTarget), "auto_ai", "BotApproachZone_RefreshTarget", enter_9C8F40},
    {EXE_ROW(fn::other::BSP_BotApproachZone_Construct), "auto_ai", "BotApproachZone_Construct", GAME_MEMBER(BotApproachZone_Construct)},
    {EXE_ROW(fn::ai::BotStateRetreatMoveTo_Enter), "auto_ai", "BotStateRetreatMoveTo_Enter", GAME_MEMBER(BotStateRetreatMoveTo_Enter)},
    {EXE_ROW(fn::ai::BotStateRetreatMoveTo_Tick), "auto_ai", "BotStateRetreatMoveTo_Tick", GAME_MEMBER(BotStateRetreatMoveTo_Tick)},
};
extern "C" const x32::Fn k3a_009C8B60 = GAME_MEMBER(BotTaskDiveBomb_DestructBody); extern "C" void k3_009C8B60(x32::Cpu& c) { k3a_009C8B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C91B0 = GAME_MEMBER(BotApproachZone_Construct); extern "C" void k3_009C91B0(x32::Cpu& c) { k3a_009C91B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009C8D40 = &::game::xai9c8200e::enter_9C8D40; extern "C" void k3_009C8D40(x32::Cpu& c) { k3a_009C8D40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009C8F40 = &::game::xai9c8200e::enter_9C8F40; extern "C" void k3_009C8F40(x32::Cpu& c) { k3a_009C8F40(c); }   // K3 direct target (batch 6: adapter of this module)
