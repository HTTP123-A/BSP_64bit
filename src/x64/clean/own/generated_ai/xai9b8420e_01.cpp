// xai9b8420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b8420e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b8420e {
namespace {
// 9B8420
float BotTaskLevelBomb_FollowWaitValue(BotTaskLevelBomb* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    auto* botStateFollow = &self->field_534;
    if (botStateFollow_310 == botStateFollow) return exe::BotStateFollow_WaitValue(botStateFollow);
    auto* botStateFollow2 = &self->field_610;
    if (botStateFollow_310 != botStateFollow2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow2);
}

// 9B8450
s32 BotTaskLevelBomb_StepResult(BotTaskLevelBomb* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    if (botStateFollow_310 != &self->field_5CC && botStateFollow_310 != &self->field_5F4 && botStateFollow_310 != &self->field_610 && botStateFollow_310 != &self->field_6B4 && botStateFollow_310 != &self->field_6D8) {
        return 1;
    }
    return self->field_3F8.field_CC != 0 ? 2 : 0;
}

// 9B87B0
void BotTaskLevelBomb_Save(BotTaskLevelBomb* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    auto* botApproachLevelBomb = &self->field_3F8;
    exe::BotApproachLevelBomb_Save(botApproachLevelBomb, archiveWriterRef);
    Object_6 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_state_moveTo);
    exe::BotApproach_SaveAltitudeLeg(&botApproachLevelBomb->field_F0, local.field_0, local.field_4, local.field_8);
    exe::BotStateRegistry_WriteCurrent(advance(&self->field_3F8, 220), &self->field_30C, archiveWriterRef);
}

// 9B8820
void BotTaskLevelBomb_EnterAttackState(BotTaskLevelBomb* self) {
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->field_3F8.rounds2c);
    if (self->field_3F8.rounds2c->field_C25 == 0) {
        if (!isSquadronFlightLeader && self->field_3F8.fallTimeA4->field_370 == 0) {
            exe::BotTaskLevelBomb_SetState(self, &self->field_610);
        }
        else if (self->field_3F8.field_CE == 0) {
            auto* botStateFollow_310 = self->botStateFollow_310.get();
            auto* botStateFollow = &self->field_6D8;
            if (botStateFollow != botStateFollow_310) {
                if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow);
                callVirtual(botStateFollow, 1 /* Provisional */);
            }
        }
        else if (self->field_3F8.field_CD == 0) {
            exe::BotTaskLevelBomb_SetState(self, &self->field_5CC);
        }
        else {
            exe::BotTaskLevelBomb_SetState(self, &self->field_5F4);
        }
    }
    else {
        auto* botStateFollow_3102 = self->botStateFollow_310.get();
        auto* botStateFollow2 = &self->field_6B4;
        if (botStateFollow2 != botStateFollow_3102) {
            if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow2);
            callVirtual(botStateFollow2, 1 /* Provisional */);
        }
    }
}

// 9B88F0
// to polish: block left with break
void BotTaskLevelBomb_UpdateState(BotTaskLevelBomb* self, u32) {
    do {
        const s32 value = exe::Unit_IsSquadronFlightLeader(self->field_3F8.rounds2c);
        auto* botStateFollow_310 = self->botStateFollow_310.get();
        auto* botStateFollow = &self->field_5CC;
        if (botStateFollow_310 == botStateFollow || botStateFollow_310 == &self->field_5F4 || botStateFollow_310 == &self->field_610 || botStateFollow_310 == &self->field_6B4 || botStateFollow_310 == &self->field_6D8) {
            if (self->field_3F8.field_CD == 0) {
                if (self->field_3F8.fallTimeA4->field_370 != 2) break;
                auto* child_48 = self->field_3F8.field_48.get();
                if (!child_48 || child_48->field_5D != 0) break;
            }
            if (self->field_3F8.fallTimeA4->field_370 == 0 && u8(value) == 0) {
                exe::BotTaskLevelBomb_SetState(self, &self->field_610);
                return;
            }
            if (!callVirtual<bool>(self, 7)) {
                auto* botStateFollow_3102 = self->botStateFollow_310.get();
                auto* botStateFollow2 = &self->field_610;
                if (botStateFollow_3102 == botStateFollow2) {
                    if (self->field_6B0 != 0) {
                        exe::BotTaskLevelBomb_SetState(self, &self->field_6B4);
                        return;
                    }
                    if (u8(value) != 0 || !exe::BotStateLevelBombPrepare_IsWaiting(botStateFollow2)) exe::BotTaskLevelBomb_EnterAttackState(self);
                    return;
                }
                if (botStateFollow_3102 == botStateFollow) {
                    if (self->field_3F8.field_CD != 0) exe::BotTaskLevelBomb_SetState(self, &self->field_5F4);
                    return;
                }
                auto* botStateFollow3 = &self->field_5F4;
                if (botStateFollow_3102 == botStateFollow3) {
                    if (exe::BotStateLevelBombAim_ShouldRelease(botStateFollow3)) {
                        exe::BotTaskLevelBomb_SetState(self, &self->field_6B4);
                        return;
                    }
                    const bool shouldAbort = exe::BotStateLevelBombAim_ShouldAbort(botStateFollow3);
                    if (shouldAbort || self->field_3F8.field_CE == shouldAbort) exe::BotTaskLevelBomb_SetState(self, &self->field_6D8);
                    return;
                }
                if (botStateFollow_3102 != &self->field_6B4) {
                    auto* botStateFollow4 = &self->field_6D8;
                    if (botStateFollow_3102 == botStateFollow4 && exe::BotStateLevelBombGoAway_IsClear(botStateFollow4) && self->field_3F8.field_CE != 0) {
                        exe::BotTaskLevelBomb_SetState(self, botStateFollow3);
                    }
                    return;
                }
                if (!(0.0f > self->field_6D0)) return;
            }
            exe::BotTaskLevelBomb_SetState(self, &self->field_6D8);
            return;
        }
        if (self->field_3F8.field_CD != 0) {
            exe::BotTaskLevelBomb_EnterAttackState(self);
            return;
        }
        if (self->field_3F8.fallTimeA4->field_370 == 2) {
            auto* child_482 = self->field_3F8.field_48.get();
            if (child_482 && child_482->field_5D == 0) {
                exe::BotTaskLevelBomb_EnterAttackState(self);
                return;
            }
        }
    } while (false);
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->field_3F8.rounds2c);
    auto* botStateFollow5 = as<BotStateFollow>(&self->field_3F8.field_F0);
    if (!isSquadronFlightLeader) botStateFollow5 = &self->field_534;
    auto* botStateFollow_3103 = self->botStateFollow_310.get();
    if (botStateFollow5 != botStateFollow_3103) {
        if (botStateFollow_3103) callVirtual(botStateFollow_3103, 2 /* Exit */);
        self->botStateFollow_310.address = addressOf(botStateFollow5);
        callVirtual(botStateFollow5, 1 /* Provisional */);
    }
}

// 9B8C90
void BotTaskLevelBomb_UpdateCruiseProfile(BotTaskLevelBomb* self) {
    exe::BotTask_UpdateCruiseProfileBase();
    auto* rounds2c = self->field_3F8.rounds2c.get();
    if (exe::Unit_IsSquadronFlightLeader(rounds2c)) {
        auto* singleton = exe::GameTuning_GetSingleton(rounds2c);
        auto* gameTuning = as<GameTuning>(self->field_3F8.fallTimeA4->items_37C);
        if (gameTuning->field_11 == 0) {
            if (0.0f > gameTuning->closeToCameraDist && gameTuning->field_2D == 0) {
                const float x_444 = singleton->field_444;
                gameTuning->field_31 = 1;
                gameTuning->deathModeChancesSpinning = x_444;
            }
            gameTuning->field_2D = 0;
        }
        auto* singleton2 = exe::GameTuning_GetSingleton(gameTuning);
        rounds2c = as<Unit>(as<GameTuning>(self->field_3F8.fallTimeA4->items_37C));
        if (rounds2c->icon == 0) {
            if (0.0f > rounds2c->vtable && rounds2c->field_2E == 0) {
                const float x_448 = singleton2->field_448;
                rounds2c->field_31 = 1;
                rounds2c->paletteModelsRemaining = x_448;
            }
            rounds2c->field_2E = 0;
        }
    }
    auto* singleton3 = exe::GameTuning_GetSingleton(rounds2c);
    float x = singleton3->field_44C * self->field_3F8.planarBc;
    const float x_B8 = self->field_3F8.field_B8;
    if (x_B8 > x) x = x_B8;
    self->field_3F8.field_B8 = x;
    exe::BotApproachLevelBomb_Update(&self->field_3F8, 0);
    exe::BotTask_AbandonIfStale(self);
}

// 9B8D80
bool BotTaskLevelBomb_ShouldBreakOff(BotTaskLevelBomb* self) {
    if (!exe::BotTask_BreakOffAllowedForUnit(self)) return false;
    auto* child_48 = self->field_3F8.field_48.get();
    if (child_48 && child_48->field_5D == 0) {
        if ((self->field_3F8.fallTimeA4->field_369 != 0 && g_E17BF2 != 0) || (exe::BotTaskLevelBomb_IsAttackState(self, self->botStateFollow_310) && self->field_3F8.field_CE != 0)) {
            return false;
        }
        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->field_3F8.rounds2c);
        u32 local[3]{};
        auto* result = call<Vec3*>(u32(*self->field_3F8.speedRatio24.get()), &self->field_3F8, {local});
        const double value = double(result->x) - worldPositionRefreshed->x;
        Math math{};
        math.field_0 = float(2500.0);
        Vector3 vector3{};
        part<float>(vector3.field_0, 0) = float(value);
        part<float>(vector3.field_0, 4) = float(double(result->y) - worldPositionRefreshed->y);
        vector3.field_8 = float(double(result->z) - worldPositionRefreshed->z);
        auto* singleton = exe::GameTuning_GetSingleton(0);
        vector3.field_0 = exe::Vector3_LengthFloatThreshold(&vector3);
        const double minFloatByRef = exe::Math_MinFloatByRef(&math, &singleton->field_450);
        math.field_0 = float(minFloatByRef * self->field_3F8.planarBc);
        if (math.field_0 > vector3.field_0) return false;
    }
    return true;
}

// 9B8E80
void BotTaskLevelBomb_DestructBody(BotTaskLevelBomb* self) {
    auto* botApproachLevelBomb = !self ? nullptr : &self->field_3F8;
    exe::BotTaskLevelBomb_DestructApproachBlock(botApproachLevelBomb);
    exe::BotTask_DestructBase(self);
}

// 9B8EE0
BotTaskLevelBomb* BotTaskLevelBomb_ConstructFromStream(BotTaskLevelBomb* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 4);
    auto* botApproachLevelBomb = &self->field_3F8;
    exe::BotTaskLevelBomb_ConstructApproachBlockFromStream(botApproachLevelBomb, arg1, arg2);
    auto* botStateRegistry = as<BotStateRegistry>(advance(&self->field_3F8, 220));
    self->table = game::exe::var::rdata::rdata_D20210;
    botApproachLevelBomb->speedRatio24.address = addressOf(pointer<s32>(kTable_BotTaskLevelBomb));
    botStateRegistry->profileWord00 = kTable_BotTaskLevelBomb_;
    exe::BotApproach_BindToTask(botApproachLevelBomb, self);
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    return self;
}

// 9B9030
s32 BotTask_MakeLevelBomb(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskLevelBomb>(allocate(1784u));
    if (!allocate2) return 0;
    return exe::BotTaskLevelBomb_Construct(allocate2, self, extra);
}

// 9B90A0
BotTaskLevelBomb* BotTaskLevelBombFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskLevelBomb>(allocate(1784u));
    if (!allocate2) return nullptr;
    return exe::BotTaskLevelBomb_ConstructFromStream(allocate2, arg1, arg2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskLevelBomb_FollowWaitValue), "auto_ai", "BotTaskLevelBomb_FollowWaitValue", GAME_MEMBER(BotTaskLevelBomb_FollowWaitValue)},
    {EXE_ROW(fn::ai::BotTaskLevelBomb_StepResult), "auto_ai", "BotTaskLevelBomb_StepResult", GAME_MEMBER(BotTaskLevelBomb_StepResult)},
    {EXE_ROW(fn::ai::BotTaskLevelBomb_Save), "auto_ai", "BotTaskLevelBomb_Save", GAME_MEMBER(BotTaskLevelBomb_Save)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_EnterAttackState), "auto_ai", "BotTaskLevelBomb_EnterAttackState", GAME_MEMBER(BotTaskLevelBomb_EnterAttackState)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_UpdateState), "auto_ai", "BotTaskLevelBomb_UpdateState", GAME_MEMBER(BotTaskLevelBomb_UpdateState)},
    {EXE_ROW(fn::ai::BotTaskLevelBomb_UpdateCruiseProfile), "auto_ai", "BotTaskLevelBomb_UpdateCruiseProfile", GAME_MEMBER(BotTaskLevelBomb_UpdateCruiseProfile)},
    {EXE_ROW(fn::ai::BotTaskLevelBomb_ShouldBreakOff), "auto_ai", "BotTaskLevelBomb_ShouldBreakOff", GAME_MEMBER(BotTaskLevelBomb_ShouldBreakOff)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_DestructBody), "auto_ai", "BotTaskLevelBomb_DestructBody", GAME_MEMBER(BotTaskLevelBomb_DestructBody)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_ConstructFromStream), "auto_ai", "BotTaskLevelBomb_ConstructFromStream", GAME_MEMBER(BotTaskLevelBomb_ConstructFromStream)},
    {EXE_ROW(fn::weapons::BSP_BotTask_MakeLevelBomb), "auto_ai", "BotTask_MakeLevelBomb", GAME_REGISTERS(BotTask_MakeLevelBomb)},
    {EXE_ROW(fn::ai::BotTaskLevelBombFactory_Create), "auto_ai", "BotTaskLevelBombFactory_Create", GAME_STDCALL(BotTaskLevelBombFactory_Create)},
};
extern "C" const x32::Fn k3a_009B8820 = GAME_MEMBER(BotTaskLevelBomb_EnterAttackState); extern "C" void k3_009B8820(x32::Cpu& c) { k3a_009B8820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B88F0 = GAME_MEMBER(BotTaskLevelBomb_UpdateState); extern "C" void k3_009B88F0(x32::Cpu& c) { k3a_009B88F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B8EE0 = GAME_MEMBER(BotTaskLevelBomb_ConstructFromStream); extern "C" void k3_009B8EE0(x32::Cpu& c) { k3a_009B8EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B9030 = GAME_REGISTERS(BotTask_MakeLevelBomb); extern "C" void k3_009B9030(x32::Cpu& c) { k3a_009B9030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
