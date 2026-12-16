// xai9a2920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a2920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a2920e {
namespace {
// 9A2920
s32 BotTaskCloseToShip_IsCommandStillValid(BotTaskCloseToShip* self) {
    auto* child_C = self->field_3F8.field_C.get();
    if (!child_C || callVirtual<s32>(child_C, 93) == 0) return 2;
    if (callVirtual<s32>(self->field_3F8.field_C.get(), 93) == game::exe::var::script::setTurnsValue3) {
        auto* entityPose_40 = self->field_3F8.entityPose_40.get();
        u32 local[6]{};
        if (exe::CommandTarget_ResolveObject(callVirtual<CommandTarget*>(self->field_3F8.field_C.get(), 94, {local})) == entityPose_40) {
            return 1;
        }
    }
    return 0;
}

// 9A29F0
void BotTaskCloseToShip_SelectState(BotTaskCloseToShip* self, u32) {
    if (!self->field_3F8.entityPose_40) {
        const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->field_3F8.unit_4);
        auto* botStateMoveTo = &self->field_45C;
        if (!isSquadronFlightLeader) botStateMoveTo = &self->field_498;
        auto* botStateMoveTo_310 = self->botStateMoveTo_310.get();
        if (botStateMoveTo != botStateMoveTo_310) {
            if (botStateMoveTo_310) callVirtual(botStateMoveTo_310, 2 /* Exit */);
            self->botStateMoveTo_310.address = addressOf(botStateMoveTo);
            callVirtual(botStateMoveTo, 1 /* body */);
        }
    }
    else {
        auto* botStateMoveTo_3102 = self->botStateMoveTo_310.get();
        Vector2f vector2f{};
        if (botStateMoveTo_3102 == &self->field_45C || botStateMoveTo_3102 == &self->field_498) {
            auto* unit_4 = self->field_3F8.unit_4.get();
            if (unit_4->poseIsFresh == 0) botStateMoveTo_3102 = exe::EntityPose_RefreshWorld(unit_4, botStateMoveTo_3102);
            auto* entityPose_40 = self->field_3F8.entityPose_40.get();
            if (entityPose_40->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_40, botStateMoveTo_3102);
            vector2f.field_8 = entityPose_40->field_FC - unit_4->worldPosition;
            vector2f.field_10 = entityPose_40->field_104 - unit_4->field_104;
            vector2f.field_0 = vector2f.field_8;
            vector2f.field_4 = vector2f.field_10;
            if (1.5e+03f > exe::Vector2f_LengthWithCutoff(&vector2f)) exe::BotTaskCloseToShip_SetState(self, &self->field_530);
        }
    }
}

// 9A2B00
void BotTaskCloseToShip_Tick(BotTaskCloseToShip* self, float x1) {
    if (!self->field_3F8.field_C) return;
    self->field_3F8.field_48 = part<float>(self->field_3F8.field_C->items_37C, 28);
    const float x_48 = self->field_3F8.field_48;
    exe::BotStateMoveTo_SetRanges(&self->field_45C, x_48, x_48, self->field_3F8.field_4C);
    exe::BotTaskCloseToShip_AttackModeCountdown(self, x1);
    exe::BotTaskCloseToShip_SelectState(self, x1);
    callVirtual(self->botStateMoveTo_310.get(), 3 /* Tick */, {x1});
}

// 9A2BD0
s32 BotTaskCloseToShip_StepResult(BotTaskCloseToShip* self) {
    auto* botStateMoveTo_310 = self->botStateMoveTo_310.get();
    if (botStateMoveTo_310 != &self->field_45C && botStateMoveTo_310 != &self->field_498 && self->field_3F8.field_44 != 0) return 2;
    return 0;
}

// 9A2C00
float BotTaskCloseToShip_GetWaitValue(BotTaskCloseToShip* self) {
    auto* botStateMoveTo = &self->field_498;
    if (self->botStateMoveTo_310.get() != botStateMoveTo) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateMoveTo);
}

// 9A2C50
void BotApproachCloseToShip_Save(BotApproachCloseToShip* self, Object_11* object) {
    callVirtual(object, 3, {0, kText_shipName, 4, self->entityPose_40});
    callVirtual(object, 3, {0, kText_dropOrdnance, 3, self->field_44});
    callVirtual(object, 3, {0, kText_beginDist, 2, self->field_4C});
}

// 9A2CF0
s32 BotTaskCloseToShip_Save(BotTaskCloseToShip* self, Object_11* object) {
    exe::BotTask_SaveBase(self, object);
    exe::BotApproachCloseToShip_Save(&self->field_3F8, object);
    exe::BotStateRegistry_WriteCurrent(&self->field_448, &self->field_30C, object);
    return callVirtual<s32>(object, 3, {0, kText_dropStarted, 2, self->field_550});
}

// 9A2D60
void BotTaskCloseToShip_UpdateCruiseProfile(BotTaskCloseToShip* self) {
    exe::BotTask_UpdateCruiseProfileBase();
    auto* unit_4 = self->field_3F8.unit_4.get();
    if (exe::Unit_IsSquadronFlightLeader(unit_4)) {
        auto* singleton = exe::GameTuning_GetSingleton(unit_4);
        auto* gameTuning = as<GameTuning>(self->field_3F8.field_C->items_37C);
        if (gameTuning->field_11 == 0) {
            if (0.0f > gameTuning->closeToCameraDist && gameTuning->field_2D == 0) {
                const float x_424 = singleton->field_424;
                gameTuning->field_31 = 1;
                gameTuning->deathModeChancesSpinning = x_424;
            }
            gameTuning->field_2D = 0;
        }
        auto* singleton2 = exe::GameTuning_GetSingleton(gameTuning);
        auto* gameTuning2 = as<GameTuning>(self->field_3F8.field_C->items_37C);
        if (gameTuning2->deathModeChancesExplosion == 0) {
            if (0.0f > gameTuning2->vtable && gameTuning2->field_2E == 0) {
                const float x_428 = singleton2->field_428;
                gameTuning2->field_31 = 1;
                gameTuning2->deathModeChancesPowerloss = x_428;
            }
            gameTuning2->field_2E = 0;
        }
    }
}

// 9A2DF0
void BotTaskCloseToShip_DestructBody(BotTaskCloseToShip* self) {
    auto* botApproachCloseToShip = !self ? nullptr : &self->field_3F8;
    exe::BotApproachCloseToShip_DestructBody(botApproachCloseToShip);
    exe::BotTask_DestructBase(self);
}

// 9A2E50
BotTaskCloseToShip* BotTaskCloseToShip_ConstructFromStream(BotTaskCloseToShip* self, Object_13* object, Object_14* object2) {
    exe::BotTask_ConstructBaseFromStream(self, object, object2, 0);
    auto* botApproachCloseToShip = &self->field_3F8;
    exe::BotTaskCloseToShip_ConstructApproachBlockFromStream(botApproachCloseToShip, object->field_50, object2);
    auto* botStateRegistry = &self->field_448;
    self->field_0 = game::exe::var::rdata::rdata_D1F4E8;
    botApproachCloseToShip->field_0 = kTable_BotTaskCloseToShip;
    botStateRegistry->profileWord00 = kTable_BotTaskCloseToShip_;
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, object2);
    callVirtual(object2, 4, {0, kText_dropStarted, 2, &self->field_550});
    exe::BotApproach_BindToTask(botApproachCloseToShip, self);
    return self;
}

// 9A2F40
s32 BotTask_MakeCloseToShip(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskCloseToShip>(allocate(1364u));
    if (!allocate2) return 0;
    return exe::BotTaskCloseToShip_Construct(allocate2, self, extra);
}

// 9A3090
void BotTaskDepthCharge_RegisterStateNames(BotTaskDepthCharge* self) {
    auto* botStateRegistry = &self->tt;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_DepthCharge, &self->field_110);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_DepthCharge, &self->field_14C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_done, &self->field_1E4);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_attackrun, &self->field_284);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_goaway, &self->field_2A8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_aim, &self->field_2CC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_prepare, &self->field_2EC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_leave, &self->field_38C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DepthCharge_turnto, &self->field_3A8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskCloseToShip_IsCommandStillValid), "auto_ai", "BotTaskCloseToShip_IsCommandStillValid", GAME_MEMBER(BotTaskCloseToShip_IsCommandStillValid)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_SelectState), "auto_ai", "BotTaskCloseToShip_SelectState", GAME_MEMBER(BotTaskCloseToShip_SelectState)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_Tick), "auto_ai", "BotTaskCloseToShip_Tick", GAME_MEMBER(BotTaskCloseToShip_Tick)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_StepResult), "auto_ai", "BotTaskCloseToShip_StepResult", GAME_MEMBER(BotTaskCloseToShip_StepResult)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_GetWaitValue), "auto_ai", "BotTaskCloseToShip_GetWaitValue", GAME_MEMBER(BotTaskCloseToShip_GetWaitValue)},
    {EXE_ROW(fn::ships::BSP_BotApproachCloseToShip_Save), "auto_ai", "BotApproachCloseToShip_Save", GAME_MEMBER(BotApproachCloseToShip_Save)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_Save), "auto_ai", "BotTaskCloseToShip_Save", GAME_MEMBER(BotTaskCloseToShip_Save)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_UpdateCruiseProfile), "auto_ai", "BotTaskCloseToShip_UpdateCruiseProfile", GAME_MEMBER(BotTaskCloseToShip_UpdateCruiseProfile)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_DestructBody), "auto_ai", "BotTaskCloseToShip_DestructBody", GAME_MEMBER(BotTaskCloseToShip_DestructBody)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_ConstructFromStream), "auto_ai", "BotTaskCloseToShip_ConstructFromStream", GAME_MEMBER(BotTaskCloseToShip_ConstructFromStream)},
    {EXE_ROW(fn::ships::BSP_BotTask_MakeCloseToShip), "auto_ai", "BotTask_MakeCloseToShip", GAME_REGISTERS(BotTask_MakeCloseToShip)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_RegisterStateNames), "auto_ai", "BotTaskDepthCharge_RegisterStateNames", GAME_MEMBER(BotTaskDepthCharge_RegisterStateNames)},
};
extern "C" const x32::Fn k3a_009A29F0 = GAME_MEMBER(BotTaskCloseToShip_SelectState); extern "C" void k3_009A29F0(x32::Cpu& c) { k3a_009A29F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2C50 = GAME_MEMBER(BotApproachCloseToShip_Save); extern "C" void k3_009A2C50(x32::Cpu& c) { k3a_009A2C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2E50 = GAME_MEMBER(BotTaskCloseToShip_ConstructFromStream); extern "C" void k3_009A2E50(x32::Cpu& c) { k3a_009A2E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2F40 = GAME_REGISTERS(BotTask_MakeCloseToShip); extern "C" void k3_009A2F40(x32::Cpu& c) { k3a_009A2F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A3090 = GAME_MEMBER(BotTaskDepthCharge_RegisterStateNames); extern "C" void k3_009A3090(x32::Cpu& c) { k3a_009A3090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
