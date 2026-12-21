// xai9a5710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a5710e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a5710e {
namespace {
// 9A5710
Unit* BotTaskDepthCharge_Flush(BotTaskDepthCharge* self) {
    auto* dropBalance2c = self->field_3F8.dropBalance2c.get();
    if (dropBalance2c) {
        dropBalance2c = callVirtual<Unit*>(&dropBalance2c->field_72C, 14);
        if (u8(addressOf(dropBalance2c)) != 0 && self->field_3F8.elapsed54 > 0) {
            do {
                dropBalance2c = exe::Unit_RequestOrdnanceRelease(self->field_3F8.dropBalance2c);
                --self->field_3F8.elapsed54;
            } while (self->field_3F8.elapsed54 > 0);
        }
    }
    auto* botStateDepthChargeTurnTo_310 = self->botStateDepthChargeTurnTo_310.get();
    self->field_3F8.elapsed54 = 0;
    if (!botStateDepthChargeTurnTo_310) return dropBalance2c;
    return callVirtual<Unit*>(botStateDepthChargeTurnTo_310, 2);
}

// 9A5780
s32 BotTaskDepthCharge_ShouldDropTarget_Provisional(BotTaskDepthCharge* self) {
    auto* child_94 = self->field_3F8.field_94.get();
    if (child_94 && child_94->field_5C != 0 && child_94->field_5D == 0 && child_94->field_60 == 0 && child_94->field_5E == 0 && self->field_3F8.field_74 != 0 && !(self->field_3F8.field_60 >= self->field_3F8.aimAltBase3c->field_CC)) {
        return 0;
    }
    return 1;
}

// 9A57D0
void BotTaskDepthCharge_EnterAttackState(BotTaskDepthCharge* self) {
    if (self->field_3F8.aimAltSpread34->field_370 == 0) {
        auto* botStateDepthChargeTurnTo_310 = self->botStateDepthChargeTurnTo_310.get();
        auto* botStateDepthChargeTurnTo = &self->field_6E4;
        if (botStateDepthChargeTurnTo != botStateDepthChargeTurnTo_310) {
            if (botStateDepthChargeTurnTo_310) callVirtual(botStateDepthChargeTurnTo_310, 2);
            self->botStateDepthChargeTurnTo_310.address = addressOf(botStateDepthChargeTurnTo);
            callVirtual(botStateDepthChargeTurnTo, 1);
        }
    }
    else if (self->field_3F8.field_74 == 0) {
        auto* botStateDepthChargeTurnTo_3102 = self->botStateDepthChargeTurnTo_310.get();
        auto* botStateDepthChargeTurnTo2 = &self->field_5DC;
        if (botStateDepthChargeTurnTo2 != botStateDepthChargeTurnTo_3102) {
            if (botStateDepthChargeTurnTo_3102) callVirtual(botStateDepthChargeTurnTo_3102, 2);
            self->botStateDepthChargeTurnTo_310.address = addressOf(botStateDepthChargeTurnTo2);
            callVirtual(botStateDepthChargeTurnTo2, 1);
        }
    }
    else if (self->field_3F8.field_75 == 0) {
        exe::BotTask_SetState(self, &self->field_67C);
    }
    else {
        exe::BotTask_SetState(self, &self->field_7A0);
    }
}

// 9A5870
void BotTaskDepthCharge_UpdateState(BotTaskDepthCharge* self, u32) {
    auto* botStateDepthChargeTurnTo_310 = self->botStateDepthChargeTurnTo_310.get();
    if (!exe::BotTaskDepthCharge_IsAttackState(self, botStateDepthChargeTurnTo_310)) {
        if (self->field_3F8.field_75 == 0 && (self->field_3F8.aimAltSpread34->field_370 != 2 || !self->field_3F8.field_94)) {
            const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->field_3F8.dropBalance2c);
            auto* botStateDepthChargeTurnTo = as<BotStateDepthChargeTurnTo>(&self->field_3F8.field_110);
            if (!isSquadronFlightLeader) botStateDepthChargeTurnTo = &self->field_544;
            auto* botStateDepthChargeTurnTo_3102 = self->botStateDepthChargeTurnTo_310.get();
            if (botStateDepthChargeTurnTo != botStateDepthChargeTurnTo_3102) {
                if (botStateDepthChargeTurnTo_3102) callVirtual(botStateDepthChargeTurnTo_3102, 2);
                self->botStateDepthChargeTurnTo_310.address = addressOf(botStateDepthChargeTurnTo);
                callVirtual(botStateDepthChargeTurnTo, 1);
            }
        }
        else {
            exe::BotTaskDepthCharge_EnterAttackState(self);
        }
    }
    else if (self->field_3F8.field_75 == 0 && (self->field_3F8.aimAltSpread34->field_370 != 2 || !self->field_3F8.field_94)) {
        const bool isSquadronFlightLeader2 = exe::Unit_IsSquadronFlightLeader(self->field_3F8.dropBalance2c);
        auto* botStateDepthChargeTurnTo2 = as<BotStateDepthChargeTurnTo>(&self->field_3F8.field_110);
        if (!isSquadronFlightLeader2) botStateDepthChargeTurnTo2 = &self->field_544;
        auto* botStateDepthChargeTurnTo_3103 = self->botStateDepthChargeTurnTo_310.get();
        if (botStateDepthChargeTurnTo2 != botStateDepthChargeTurnTo_3103) {
            if (botStateDepthChargeTurnTo_3103) callVirtual(botStateDepthChargeTurnTo_3103, 2);
            self->botStateDepthChargeTurnTo_310.address = addressOf(botStateDepthChargeTurnTo2);
            callVirtual(botStateDepthChargeTurnTo2, 1);
        }
    }
    else if (self->field_3F8.aimAltSpread34->field_370 == 0) {
        exe::BotTask_SetState(self, &self->field_6E4);
    }
    else {
        auto* botStateDepthChargeTurnTo3 = &self->field_5DC;
        if (botStateDepthChargeTurnTo_310 != botStateDepthChargeTurnTo3) {
            if (!callVirtual<bool>(self, 7 /* ShouldBreakOff */)) {
                auto* botStateDepthChargeTurnTo_3104 = self->botStateDepthChargeTurnTo_310.get();
                if (botStateDepthChargeTurnTo_3104 == &self->field_6E4) {
                    exe::BotTaskDepthCharge_EnterAttackState(self);
                }
                else if (botStateDepthChargeTurnTo_3104 == &self->field_67C) {
                    if (self->field_3F8.field_75 != 0) exe::BotTask_SetState(self, &self->field_7A0);
                }
                else {
                    auto* botStateDepthChargeTurnTo4 = &self->field_6C4;
                    if (botStateDepthChargeTurnTo_3104 == botStateDepthChargeTurnTo4) {
                        if (self->field_6C8->field_74 == 0) {
                            exe::BotTask_SetState(self, &self->field_784);
                        }
                        else if (self->field_6DC != 0) exe::BotTask_SetState(self, &self->field_6A0);
                    }
                    else if (botStateDepthChargeTurnTo_3104 == &self->field_784) {
                        if (0.0f > self->field_79C) exe::BotTask_SetState(self, &self->field_6A0);
                    }
                    else {
                        auto* botStateDepthChargeTurnTo5 = &self->field_7A0;
                        if (botStateDepthChargeTurnTo_3104 == botStateDepthChargeTurnTo5) {
                            if (!exe::BotStateDepthChargeTurnTo_IsAimReady(botStateDepthChargeTurnTo5)) {
                                if (exe::BotStateDepthChargeTurnTo_ShouldGiveUp(botStateDepthChargeTurnTo5)) exe::BotTask_SetState(self, &self->field_6A0);
                            }
                            else {
                                exe::BotTask_SetState(self, botStateDepthChargeTurnTo4);
                            }
                        }
                        else {
                            auto* botStateDepthChargeTurnTo6 = &self->field_6A0;
                            if (botStateDepthChargeTurnTo_3104 == botStateDepthChargeTurnTo6 && exe::BotStateDepthChargeGoAway_IsFinished(botStateDepthChargeTurnTo6)) {
                                if (self->field_3F8.field_74 == 0) {
                                    exe::BotTask_SetState(self, botStateDepthChargeTurnTo3);
                                }
                                else {
                                    exe::BotTask_SetState(self, botStateDepthChargeTurnTo5);
                                }
                            }
                        }
                    }
                }
            }
            else {
                exe::BotTask_SetState(self, botStateDepthChargeTurnTo3);
            }
        }
    }
}

// 9A5AF0
void BotTaskDepthCharge_DebugDraw(BotTaskDepthCharge* self) {
    exe::function_99B6E0();
    const u32 global_F8A354 = g_F8A354;
    if (!(global_F8A354 & 1)) {
        const u32 value = global_F8A354 | 1;
        g_F8A354 = value;
        g_F8A344 = 1.0f;
        g_F8A348 = 0.0f;
        g_F8A34C = 0.0f;
        g_F8A350 = 1.0f;
        if (!(value & 1)) {
            g_F8A354 = value | 1;
            g_F8A344 = 1.0f;
            g_F8A348 = 0.0f;
            g_F8A34C = 0.0f;
            g_F8A350 = 1.0f;
        }
    }
    exe::DebugDraw_WireSphereMarker(advance(&self->field_3F8, 240), game::exe::var::data::data_F8A344, 1e+01f, game::exe::var::data::data_F8A344, 0);
    const u32 global_F8A340 = g_F8A340;
    if (!(global_F8A340 & 1)) {
        const u32 value2 = global_F8A340 | 1;
        g_F8A340 = value2;
        g_F8A330 = 1.0f;
        g_F8A334 = 1.0f;
        g_F8A338 = 1.0f;
        g_F8A33C = 1.0f;
        if (!(value2 & 1)) {
            g_F8A340 = value2 | 1;
            g_F8A330 = 1.0f;
            g_F8A334 = 1.0f;
            g_F8A338 = 1.0f;
            g_F8A33C = 1.0f;
        }
    }
    auto* botApproachDepthCharge = &self->field_3F8;
    u32 local[3]{};
    const s32 wireSphereMarker = exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(*self->field_3F8.speedRatio24.get()), botApproachDepthCharge, {local}), game::exe::var::data::data_F8A330, 1e+01f, game::exe::var::data::data_F8A330, 0);
    auto* dropBalance2c = self->field_3F8.dropBalance2c.get();
    if (dropBalance2c->poseIsFresh == 0) exe::EntityPose_RefreshWorld(dropBalance2c, wireSphereMarker);
    const float x = botApproachDepthCharge->fallLead64 + botApproachDepthCharge->releaseBias5c;
    const u32 global_F8A368 = g_F8A368;
    DebugDraw debugDraw{};
    debugDraw.field_0 = dropBalance2c->worldPosition;
    debugDraw.field_4 = dropBalance2c->field_100;
    const float x_104 = dropBalance2c->field_104;
    debugDraw.field_4 = x;
    debugDraw.field_8 = x_104;
    if (!(global_F8A368 & 1)) {
        const u32 value3 = global_F8A368 | 1;
        g_F8A368 = value3;
        g_F8A358 = 0.0f;
        g_F8A35C = 1.0f;
        g_F8A360 = 0.0f;
        g_F8A364 = 1.0f;
        if (!(value3 & 1)) {
            g_F8A368 = value3 | 1;
            g_F8A358 = 0.0f;
            g_F8A35C = 1.0f;
            g_F8A360 = 0.0f;
            g_F8A364 = 1.0f;
        }
    }
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A358, 1e+01f, game::exe::var::data::data_F8A358, 0);
}

// 9A5D00
bool BotTaskDepthCharge_OnDropRequest(BotTaskDepthCharge* self) {
    if (self->field_3F8.field_74 != 0) {
        auto* dropBalance2c = self->field_3F8.dropBalance2c.get();
        if (dropBalance2c && callVirtual<bool>(&dropBalance2c->field_72C, 14)) {
            ++self->field_3F8.elapsed54;
            auto* botStateDepthChargeTurnTo = &self->field_6E4;
            if (self->botStateDepthChargeTurnTo_310.get() == botStateDepthChargeTurnTo) {
                exe::BotStateDepthChargePrepare_Arm(botStateDepthChargeTurnTo);
            }
        }
    }
    return true;
}

// 9A5D50
float BotTaskDepthCharge_WaitValue(BotTaskDepthCharge* self) {
    auto* botStateDepthChargeTurnTo_310 = self->botStateDepthChargeTurnTo_310.get();
    auto* botStateDepthChargeTurnTo = &self->field_544;
    if (botStateDepthChargeTurnTo_310 == botStateDepthChargeTurnTo) return exe::BotStateFollow_WaitValue(botStateDepthChargeTurnTo);
    auto* botStateDepthChargeTurnTo2 = &self->field_6E4;
    if (botStateDepthChargeTurnTo_310 != botStateDepthChargeTurnTo2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateDepthChargeTurnTo2);
}

// 9A5D80
s32 BotTaskDepthCharge_StepResult(BotTaskDepthCharge* self) {
    if (!exe::BotTaskDepthCharge_IsAttackState(self, self->botStateDepthChargeTurnTo_310)) return 1;
    return self->field_3F8.field_76 != 0 ? 2 : 0;
}

// 9A5DB0
s32 BotTaskDepthCharge_IsCommandStillValid(BotTaskDepthCharge* self) {
    auto* aimAltSpread34 = self->field_3F8.aimAltSpread34.get();
    if (!aimAltSpread34) return 2;
    auto* result = callVirtual<WeaponDirector*>(aimAltSpread34, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::captureAttack || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        auto* resolveObject = as<Object_8>(::weapons::director::activeTarget(result).resolve());
        auto* child_94 = self->field_3F8.field_94.get();
        if (!child_94 || resolveObject == child_94) return 1;
    }
    return 0;
}

// 9A5E60
void BotApproachDepthCharge_Save(BotApproachDepthCharge* self, ArchiveWriterRef* archiveWriterRef) {
    Object_17 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_Save(&self->field_7C, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_state_moveTo);
    exe::BotApproach_SaveAltitudeLeg(&self->field_110, local.field_0, local.field_4, local.field_8);
}

// 9A5ED0
void BotTaskDepthCharge_Save(BotTaskDepthCharge* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    exe::BotApproachDepthCharge_Save(&self->field_3F8, archiveWriterRef);
    exe::BotStateRegistry_WriteCurrent(advance(&self->field_3F8, 252), &self->field_30C, archiveWriterRef);
}

// 9A6500
void BotTaskDepthCharge_UpdateCruiseProfile(BotTaskDepthCharge* self) {
    exe::BotTask_UpdateCruiseProfileBase();
    auto* dropBalance2c = self->field_3F8.dropBalance2c.get();
    if (exe::Unit_IsSquadronFlightLeader(dropBalance2c)) {
        auto* singleton = exe::GameTuning_GetSingleton(dropBalance2c);
        auto* gameTuning = as<GameTuning>(self->field_3F8.aimAltSpread34->items_37C);
        if (gameTuning->field_11 == 0) {
            if (0.0f > gameTuning->closeToCameraDist && gameTuning->field_2D == 0) {
                const float x_4A4 = singleton->field_4A4;
                gameTuning->field_31 = 1;
                gameTuning->deathModeChancesSpinning = x_4A4;
            }
            gameTuning->field_2D = 0;
        }
        auto* singleton2 = exe::GameTuning_GetSingleton(gameTuning);
        dropBalance2c = as<Unit>(as<GameTuning>(self->field_3F8.aimAltSpread34->items_37C));
        if (dropBalance2c->icon == 0) {
            if (0.0f > dropBalance2c->vtable && dropBalance2c->field_2E == 0) {
                const float x_498 = singleton2->field_498;
                dropBalance2c->field_31 = 1;
                dropBalance2c->paletteModelsRemaining = x_498;
            }
            dropBalance2c->field_2E = 0;
        }
    }
    auto* singleton3 = exe::GameTuning_GetSingleton(dropBalance2c);
    float x = singleton3->field_4AC * self->field_3F8.bearing4c;
    const float projError6c = self->field_3F8.projError6c;
    if (projError6c > x) x = projError6c;
    self->field_3F8.projError6c = x;
    exe::BotApproachDepthCharge_Update(&self->field_3F8, 0);
    exe::BotTask_AbandonIfStale(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskDepthCharge_Flush), "auto_ai", "BotTaskDepthCharge_Flush", GAME_MEMBER(BotTaskDepthCharge_Flush)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_ShouldDropTarget_Provisional), "auto_ai", "BotTaskDepthCharge_ShouldDropTarget_Provisional", GAME_MEMBER(BotTaskDepthCharge_ShouldDropTarget_Provisional)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_EnterAttackState), "auto_ai", "BotTaskDepthCharge_EnterAttackState", GAME_MEMBER(BotTaskDepthCharge_EnterAttackState)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_UpdateState), "auto_ai", "BotTaskDepthCharge_UpdateState", GAME_MEMBER(BotTaskDepthCharge_UpdateState)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_DebugDraw), "auto_ai", "BotTaskDepthCharge_DebugDraw", GAME_MEMBER(BotTaskDepthCharge_DebugDraw)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_OnDropRequest), "auto_ai", "BotTaskDepthCharge_OnDropRequest", GAME_MEMBER(BotTaskDepthCharge_OnDropRequest)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_WaitValue), "auto_ai", "BotTaskDepthCharge_WaitValue", GAME_MEMBER(BotTaskDepthCharge_WaitValue)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_StepResult), "auto_ai", "BotTaskDepthCharge_StepResult", GAME_MEMBER(BotTaskDepthCharge_StepResult)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_IsCommandStillValid), "auto_ai", "BotTaskDepthCharge_IsCommandStillValid", GAME_MEMBER(BotTaskDepthCharge_IsCommandStillValid)},
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_Save), "auto_ai", "BotApproachDepthCharge_Save", GAME_MEMBER(BotApproachDepthCharge_Save)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_Save), "auto_ai", "BotTaskDepthCharge_Save", GAME_MEMBER(BotTaskDepthCharge_Save)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_UpdateCruiseProfile), "auto_ai", "BotTaskDepthCharge_UpdateCruiseProfile", GAME_MEMBER(BotTaskDepthCharge_UpdateCruiseProfile)},
};
extern "C" const x32::Fn k3a_009A57D0 = GAME_MEMBER(BotTaskDepthCharge_EnterAttackState); extern "C" void k3_009A57D0(x32::Cpu& c) { k3a_009A57D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5870 = GAME_MEMBER(BotTaskDepthCharge_UpdateState); extern "C" void k3_009A5870(x32::Cpu& c) { k3a_009A5870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5E60 = GAME_MEMBER(BotApproachDepthCharge_Save); extern "C" void k3_009A5E60(x32::Cpu& c) { k3a_009A5E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
