// xai9a5240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a5240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a5240e {
namespace {
// 9A5240
BotTaskDepthCharge* BotTaskDepthCharge_Construct(BotTaskDepthCharge* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 1);
    auto* botApproachDepthCharge = &self->field_3F8;
    exe::BotApproachDepthCharge_ConstructWithStates(botApproachDepthCharge, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->state = kTable_BotTaskDepthCharge;
    botApproachDepthCharge->speedRatio24 = kTable_BotTaskDepthCharge_;
    self->field_4F4 = kTable_BotTaskDepthCharge__;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* object = &self->field_508;
    if (!isSquadronFlightLeader) object = &self->field_544;
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botApproachDepthCharge, self);
    return self;
}

// 9A5330
void BotStateDepthChargePrepare_Arm(BotStateDepthChargePrepare* self) {
    ++self->field_9C;
    if (0.0f >= self->field_98) self->field_98 = exe::Random_UniformFloatRange(1, 1.5f, 3.0f);
}

// 9A5390
bool BotStateDepthChargeTurnTo_ShouldGiveUp(BotStateDepthChargeTurnTo* self) {
    auto* child_4 = self->field_4.get();
    if (!(child_4->field_40 * 0.5f > child_4->field_48)) return false;
    return true;
}

// 9A53B0
bool BotStateDepthChargeGoAway_IsFinished(BotStateDepthChargeGoAway* self) {
    auto* child_4 = self->field_4.get();
    float x_1C = self->field_1C;
    if (child_4->field_C->field_369 != 0 && g_E17BF2 != 0) {
        if (child_4->field_74 == 0) return false;
        x_1C -= 2e+02f;
    }
    if (!(child_4->field_48 > x_1C)) return false;
    return true;
}

// 9A5420
bool BotTaskDepthCharge_IsAttackState(BotTaskDepthCharge* self, void* to) {
    if (to != &self->field_6C4 && to != &self->field_5DC && to != &self->field_6A0 && to != &self->field_784 && to != &self->field_67C && to != &self->field_6E4 && to != &self->field_7A0) {
        return false;
    }
    return true;
}

// 9A54B0
s32 BotTaskDepthCharge_GetTarget(BotTaskDepthCharge* self) {
    return self->field_48C;
}

// 9A54C0
bool BotTaskDepthCharge_OnHit(BotTaskDepthCharge* self, u32) {
    self->field_44C = 0.0f;
    return true;
}

// 9A54D0
s32 BotTaskDepthCharge_GetCommandClass() {
    return s32(game::exe::var::ai::captureAttack);
}

// 9A54E0
s32 BotTaskDepthCharge_Slot5C() {
    return s32(game::exe::var::data::data_F8A370);
}

// 9A5500
s32 BotTaskDepthCharge_GetName() {
    return kText_DepthCharge;
}

// 9A5600
BotTaskDepthCharge* function_9A5600(BotTaskDepthCharge* self, u32 arg1) {
    auto* botTaskDepthCharge = advance(self, -1268);
    exe::BotTaskDepthCharge_DestructBody(botTaskDepthCharge);
    if (arg1 & 1) exe::free(botTaskDepthCharge);
    return botTaskDepthCharge;
}

// 9A5610
bool BotStateDepthChargeTurnTo_IsAimReady(BotStateDepthChargeTurnTo* self) {
    auto* child_4 = self->field_4.get();
    float x_50 = child_4->field_50;
    float result = exe::PilotCommand_HeadingDiffFromLivePlane(child_4->pilotCommand_18);
    if (!(result > 0.0f)) result = -0.0f - result;
    if (!(x_50 > 0.0f)) x_50 = -0.0f - x_50;
    if (0.5f > result) result = 0.5f;
    if (!(result > x_50)) return false;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_Construct), "auto_ai", "BotTaskDepthCharge_Construct", GAME_MEMBER(BotTaskDepthCharge_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargePrepare_Arm), "auto_ai", "BotStateDepthChargePrepare_Arm", GAME_MEMBER(BotStateDepthChargePrepare_Arm)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargeTurnTo_ShouldGiveUp), "auto_ai", "BotStateDepthChargeTurnTo_ShouldGiveUp", GAME_MEMBER(BotStateDepthChargeTurnTo_ShouldGiveUp)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargeGoAway_IsFinished), "auto_ai", "BotStateDepthChargeGoAway_IsFinished", GAME_MEMBER(BotStateDepthChargeGoAway_IsFinished)},
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_IsAttackState), "auto_ai", "BotTaskDepthCharge_IsAttackState", GAME_MEMBER(BotTaskDepthCharge_IsAttackState)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_GetTarget), "auto_ai", "BotTaskDepthCharge_GetTarget", GAME_MEMBER(BotTaskDepthCharge_GetTarget)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_OnHit), "auto_ai", "BotTaskDepthCharge_OnHit", GAME_MEMBER(BotTaskDepthCharge_OnHit)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_GetCommandClass), "auto_ai", "BotTaskDepthCharge_GetCommandClass", GAME_STDCALL(BotTaskDepthCharge_GetCommandClass)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_Slot5C), "auto_ai", "BotTaskDepthCharge_Slot5C", GAME_STDCALL(BotTaskDepthCharge_Slot5C)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_GetName), "auto_ai", "BotTaskDepthCharge_GetName", GAME_STDCALL(BotTaskDepthCharge_GetName)},
    {EXE_ROW(fn::ai::function_9A5600), "auto_ai", "function_9A5600", GAME_MEMBER(function_9A5600)},
    {EXE_ROW(fn::other::BSP_BotStateDepthChargeTurnTo_IsAimReady), "auto_ai", "BotStateDepthChargeTurnTo_IsAimReady", GAME_MEMBER(BotStateDepthChargeTurnTo_IsAimReady)},
};
extern "C" const x32::Fn k3a_009A5240 = GAME_MEMBER(BotTaskDepthCharge_Construct); extern "C" void k3_009A5240(x32::Cpu& c) { k3a_009A5240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5330 = GAME_MEMBER(BotStateDepthChargePrepare_Arm); extern "C" void k3_009A5330(x32::Cpu& c) { k3a_009A5330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5610 = GAME_MEMBER(BotStateDepthChargeTurnTo_IsAimReady); extern "C" void k3_009A5610(x32::Cpu& c) { k3a_009A5610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5390 = GAME_MEMBER(BotStateDepthChargeTurnTo_ShouldGiveUp); extern "C" void k3_009A5390(x32::Cpu& c) { k3a_009A5390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A53B0 = GAME_MEMBER(BotStateDepthChargeGoAway_IsFinished); extern "C" void k3_009A53B0(x32::Cpu& c) { k3a_009A53B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A5420 = GAME_MEMBER(BotTaskDepthCharge_IsAttackState); extern "C" void k3_009A5420(x32::Cpu& c) { k3a_009A5420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
