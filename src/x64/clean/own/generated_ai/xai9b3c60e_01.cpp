// xai9b3c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b3c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b3c60e {
namespace {
// 9B3C60
void BotTaskLand_UpdateCruiseProfile(BotTaskLand* self) {
    exe::BotTask_UpdateCruiseProfileBase();
    auto* unit_3FC = self->unit_3FC.get();
    if (exe::Unit_IsSquadronFlightLeader(unit_3FC)) {
        auto* singleton = exe::GameTuning_GetSingleton(unit_3FC);
        auto* gameTuning = as<GameTuning>(advance(self->field_404.get(), 892));
        if (gameTuning->field_11 == 0) {
            if (0.0f > gameTuning->closeToCameraDist && gameTuning->field_2D == 0) {
                const float x_514 = singleton->field_514;
                gameTuning->field_31 = 1;
                gameTuning->deathModeChancesSpinning = x_514;
            }
            gameTuning->field_2D = 0;
        }
        auto* singleton2 = exe::GameTuning_GetSingleton(gameTuning);
        auto* object = as<Object_8>(advance(self->field_404.get(), 892));
        if (object->field_10 == 0) {
            if (0.0f > object->field_0 && object->field_2E == 0) {
                const float x_5142 = singleton2->field_514;
                object->field_31 = 1;
                object->field_1C = x_5142;
            }
            object->field_2E = 0;
        }
    }
}

// 9B3CF0
void BotTaskLand_StateRule(BotTaskLand* self, u32) {
    exe::BotTaskLand_StateRuleParkEdge(self);
    auto* unit_3FC = self->unit_3FC.get();
    const s32 value_900 = unit_3FC->field_900;
    const bool yes = self->field_404->unit_3D0.get() == unit_3FC;
    if (value_900 == 4 || value_900 == 5) {
        auto* botStateLandBegin_310 = self->botStateLandBegin_310.get();
        auto* botStateLandBegin = &self->field_620;
        if (botStateLandBegin_310 != botStateLandBegin && botStateLandBegin_310 != &self->field_64C) {
            exe::BotTaskLand_SwitchState(self, botStateLandBegin);
            return;
        }
    }
    auto* botStateLandBegin_3102 = self->botStateLandBegin_310.get();
    auto* botStateLandBegin2 = &self->field_5D8;
    if (botStateLandBegin_3102 == botStateLandBegin2) {
        if (self->field_448 == 4) {
            if (exe::BotStateLandBegin_FinalRule(botStateLandBegin2)) exe::BotTaskLand_SwitchState(self, &self->field_5F8);
            return;
        }
        auto* botStateLandBegin3 = &self->field_64C;
        if (botStateLandBegin3 != botStateLandBegin_3102) {
            if (botStateLandBegin_3102) callVirtual(botStateLandBegin_3102, 2);
            self->botStateLandBegin_310.address = addressOf(botStateLandBegin3);
            callVirtual(botStateLandBegin3, 1);
        }
        return;
    }
    auto* botStateLandBegin4 = &self->field_5F8;
    if (botStateLandBegin_3102 == botStateLandBegin4) {
        if (self->field_448 != 4) {
            exe::BotTaskLand_SwitchState(self, &self->field_64C);
            return;
        }
        if (exe::BotStateLandFinal_ParkRule(botStateLandBegin4)) exe::BotTaskLand_SwitchState(self, &self->field_620);
        return;
    }
    auto* botStateLandBegin5 = &self->field_620;
    if (botStateLandBegin_3102 != botStateLandBegin5) {
        if (botStateLandBegin_3102 == &self->field_64C) {
            if (self->field_66C == 0) {
                if (self->field_66D != 0) exe::BotTaskLand_SwitchState(self, botStateLandBegin5);
                return;
            }
        }
        else {
            if (self->field_448 == 1) exe::BotTaskLand_SwitchState(self, exe::BotTaskLand_PickCruiseState(self));
            const s32 value_448 = self->field_448;
            if (value_448 == 2) {
                if (!yes) {
                    exe::BotTaskLand_SwitchState(self, &self->field_598);
                    return;
                }
                exe::BotTaskLand_SwitchState(self, &self->field_5B8);
                return;
            }
            if (value_448 != 3) {
                if (value_448 == 4) exe::BotTaskLand_SwitchState(self, botStateLandBegin2);
                return;
            }
        }
        exe::BotTaskLand_SwitchState(self, &self->field_5B8);
    }
}

// 9B3FF0
// to polish: 2 places without a name
s32 BotTaskLand_Describe(BotTaskLand* self, s32 arg1) {
    Object_9 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4B0, self->botStateLandBegin_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    auto* unit_3FC = self->unit_3FC.get();
    local.field_18 = 15u;
    local.field_14 = 0;
    part<u8>(local.field_4, 0) = 0;
    const float result = callVirtualFloat(unit_3FC, 14);
    struct { Object_10 part; u8 rest[255]; } local2_{};
    Object_10& local2 = local2_.part;
    exe::FormatString256(&local2, kText_spd_f, lowWord(result), highWord(result));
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

// 9B4120
BotTaskLand* BotTaskLand_ConstructFromStream(BotTaskLand* self, Object_11* object, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, object, arg2, 3);
    auto* botTaskLand = advance(self, 1016);
    exe::BotTaskLand_ConstructApproachBlockFromStream(botTaskLand, object->field_50, arg2);
    auto* botStateRegistry = &self->field_4B0;
    self->field_0 = kTable_BotTaskLand;
    botTaskLand->field_0 = kTable_BotTaskLand_;
    botStateRegistry->profileWord00 = kTable_BotTaskLand__;
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    exe::BotApproach_BindToTask(botTaskLand, self);
    return self;
}

// 9B41C0
s32 BotTask_MakeLand(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskLand>(allocate(1648u));
    if (!allocate2) return 0;
    return exe::BotTaskLand_Construct(allocate2, self, extra);
}

// 9B4230
BotTaskLand* BotTaskLandFactory_Create(Object_11* object, s32 arg2) {
    auto* allocate2 = as<BotTaskLand>(allocate(1648u));
    if (!allocate2) return nullptr;
    return exe::BotTaskLand_ConstructFromStream(allocate2, object, arg2);
}

// 9B42D0
void BotTaskLevelBomb_RegisterStateNames(BotTaskLevelBomb* self) {
    auto* botStateRegistry = &self->field_DC;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_LevelBomb, &self->field_F0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_LevelBomb, &self->field_13C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_LevelBomb_attackrun, &self->field_1D4);
    exe::BotStateRegistry_Add(botStateRegistry, kText_LevelBomb_goaway, &self->field_2E0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_LevelBomb_aim, &self->field_1FC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_LevelBomb_prepare, &self->field_218);
    exe::BotStateRegistry_Add(botStateRegistry, kText_LevelBomb_release, &self->field_2BC);
}

// 9B4400
void BotApproachLevelBomb_RedrawAimError(BotApproachLevelBomb* self) {
    auto* maxSpeedAc = self->maxSpeedAc.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - maxSpeedAc->field_AC, maxSpeedAc->field_AC);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - maxSpeedAc->field_B0, maxSpeedAc->field_B0);
    Vec3 place{};
    place.x = uniformFloatRange;
    auto* botApproachTargetRef = &self->stepC8;
    place.z = uniformFloatRange2;
    place.y = 0.0f;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    const float x_B8 = self->maxSpeedAc->field_B8;
    botApproachTargetRef->field_50 = x_B8;
    botApproachTargetRef->field_4C = x_B8;
    botApproachTargetRef->field_48 = x_B8;
    botApproachTargetRef->field_41 = 1;
    auto* maxSpeedAc2 = self->maxSpeedAc.get();
    self->field_C4 = exe::Random_UniformFloatRange(1, -0.0f - maxSpeedAc2->field_B4, maxSpeedAc2->field_B4);
}

// 9B44F0
BotApproachLevelBomb* BotApproachLevelBomb_ConstructBase(BotApproachLevelBomb* self, Unit* unit2, s32 arg2) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, unit2, singleton->field_458);
    self->speedRatio24 = kTable_BotApproachLevelBomb;
    self->timeErrorC4 = 0;
    exe::BotApproachTargetRef_Construct(&self->stepC8, arg2);
    self->field_A4 = 16.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.3f)), s32(floatBits(0.65f)));
    const float longestRackStickTime = exe::Unit_LongestRackStickTime(unit2);
    auto* projtime74 = self->projtime74.get();
    self->field_A8 = longestRackStickTime * uniformFloatRange;
    self->field_AC = projtime74->field_188;
    self->field_B0 = 1.2e+03f;
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, s32(floatBits(1.6f)), s32(floatBits(1.8f)));
    const float x = uniformFloatRange2 * projtime74->field_268;
    self->field_C0 = 0.0f;
    self->field_C8 = 255;
    self->field_CC = 0;
    const float x2 = x;
    self->field_CD = 0;
    self->field_B4 = x2;
    self->field_CE = 1;
    const float x3 = x2 * 1.4f;
    self->field_B8 = x3;
    self->field_BC = x3;
    if (unit2->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit2, 0);
    self->field_D0 = unit2->worldPosition;
    self->field_D4 = unit2->field_100;
    self->field_D8 = unit2->field_104;
    exe::BotApproachLevelBomb_RedrawAimError(self);
    return self;
}

// 9B49B0
BotStateLevelBombAttackRun* BotStateLevelBombAttackRun_Construct(BotStateLevelBombAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateLevelBombAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9B4BD0
void BotStateLevelBombAttackRun_Enter(BotStateLevelBombAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = exe::Random_UniformFloatRange(0, s32(floatBits(0.4f)), s32(floatBits(0.7f)));
    self->field_24 = 0.0f;
}

// 9B55D0
void BotStateFollow_DestructBody3(BotStateFollow* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// ---- functions whose arguments come in registers
void enter_9B55D0(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateFollow_DestructBody3(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskLand_UpdateCruiseProfile), "auto_ai", "BotTaskLand_UpdateCruiseProfile", GAME_MEMBER(BotTaskLand_UpdateCruiseProfile)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_StateRule), "auto_ai", "BotTaskLand_StateRule", GAME_MEMBER(BotTaskLand_StateRule)},
    {EXE_ROW(fn::ai::BotTaskLand_Describe), "auto_ai", "BotTaskLand_Describe", GAME_MEMBER(BotTaskLand_Describe)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_ConstructFromStream), "auto_ai", "BotTaskLand_ConstructFromStream", GAME_MEMBER(BotTaskLand_ConstructFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeLand), "auto_ai", "BotTask_MakeLand", GAME_REGISTERS(BotTask_MakeLand)},
    {EXE_ROW(fn::ai::BotTaskLandFactory_Create), "auto_ai", "BotTaskLandFactory_Create", GAME_STDCALL(BotTaskLandFactory_Create)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_RegisterStateNames), "auto_ai", "BotTaskLevelBomb_RegisterStateNames", GAME_MEMBER(BotTaskLevelBomb_RegisterStateNames)},
    {EXE_ROW(fn::render::BSP_BotApproachLevelBomb_RedrawAimError), "auto_ai", "BotApproachLevelBomb_RedrawAimError", GAME_MEMBER(BotApproachLevelBomb_RedrawAimError)},
    {EXE_ROW(fn::weapons::BSP_BotApproachLevelBomb_ConstructBase), "auto_ai", "BotApproachLevelBomb_ConstructBase", GAME_MEMBER(BotApproachLevelBomb_ConstructBase)},
    {EXE_ROW(fn::weapons::BSP_BotStateLevelBombAttackRun_Construct), "auto_ai", "BotStateLevelBombAttackRun_Construct", GAME_MEMBER(BotStateLevelBombAttackRun_Construct)},
    {EXE_ROW(fn::ai::BotStateLevelBombAttackRun_Enter), "auto_ai", "BotStateLevelBombAttackRun_Enter", GAME_MEMBER(BotStateLevelBombAttackRun_Enter)},
    {s32(game::exe::fn::other::BSP_BotStateFollow_DestructBody3), "auto_ai", "BotStateFollow_DestructBody3", enter_9B55D0},
};
extern "C" const x32::Fn k3a_009B3CF0 = GAME_MEMBER(BotTaskLand_StateRule); extern "C" void k3_009B3CF0(x32::Cpu& c) { k3a_009B3CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B4120 = GAME_MEMBER(BotTaskLand_ConstructFromStream); extern "C" void k3_009B4120(x32::Cpu& c) { k3a_009B4120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B41C0 = GAME_REGISTERS(BotTask_MakeLand); extern "C" void k3_009B41C0(x32::Cpu& c) { k3a_009B41C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B42D0 = GAME_MEMBER(BotTaskLevelBomb_RegisterStateNames); extern "C" void k3_009B42D0(x32::Cpu& c) { k3a_009B42D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B4400 = GAME_MEMBER(BotApproachLevelBomb_RedrawAimError); extern "C" void k3_009B4400(x32::Cpu& c) { k3a_009B4400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B44F0 = GAME_MEMBER(BotApproachLevelBomb_ConstructBase); extern "C" void k3_009B44F0(x32::Cpu& c) { k3a_009B44F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B49B0 = GAME_MEMBER(BotStateLevelBombAttackRun_Construct); extern "C" void k3_009B49B0(x32::Cpu& c) { k3a_009B49B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
