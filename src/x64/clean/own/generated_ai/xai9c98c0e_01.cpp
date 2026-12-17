// xai9c98c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c98c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9c98c0e {
namespace {
// 9C98C0
void BotStateRetreatEnterZone_Tick(BotApproachRetreat* self, u32) {
    auto* pilotBot = &self->field_4;
    auto* child_0 = pilotBot->field_0.get();
    auto* pilotCommand_18 = child_0->pilotCommand_18.get();
    pilotCommand_18->field_2B4 = child_0->field_8->field_190;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2D8 = 1;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->field_0->field_2C, 1.0f);
    exe::BotApproach_SteerToPoint(pilotBot, &pilotBot->field_0->field_50);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* child_02 = pilotBot->field_0.get();
    auto* bot_1C = child_02->bot_1C.get();
    auto* pilotCommand_182 = child_02->pilotCommand_18.get();
    bot_1C->field_40 = singleton->field_66C;
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_182);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_182), pitchTargetOrLive);
}

// 9C9A80
void BotTaskRetreat_DestructApproachBlock(BotTaskRetreat* self, s32 extra) {
    auto* landSharedState = &self->field_CC;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    exe::LandSharedState_Destroy(&self->field_9C.field_18, extra);
    exe::LandSharedState_Destroy(&self->field_9C, extra);
    exe::LandSharedState_Destroy(&self->field_80, extra);
    auto* botStateRegistry = !self ? nullptr : &self->field_6C;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    self->field_0 = kTable_Vt00D20E84;
}

// 9C9BB0
BotApproachRetreat* BotApproachRetreat_Construct(BotApproachRetreat* self, BotTask* botTask) {
    exe::BotApproachZone_Construct(self, botTask->field_50);
    auto* botStateRegistry = &self->field_6C;
    exe::BotStateRegistry_Construct(botStateRegistry);
    botStateRegistry->profileWord00 = kTable_BotApproachRetreat;
    auto* botStateFollow = &self->field_80;
    at<s32>(self, 0) = kTable_BotApproachRetreat_;
    botStateFollow->botApproachRetreat_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->table = kTable_BotApproachRetreat__;
    auto* botStateFollow2 = &self->field_9C;
    botStateFollow2->botApproachRetreat_4.address = addressOf(self);
    botStateFollow2->field_C = 0;
    botStateFollow2->field_10 = 0;
    botStateFollow2->field_14 = 0;
    botStateFollow2->field_8 = 0;
    botStateFollow2->table = kTable_BotApproachRetreat___;
    auto* botStateFollow3 = &self->field_B4;
    botStateFollow3->botApproachRetreat_4.address = addressOf(self);
    botStateFollow3->field_C = 0;
    botStateFollow3->field_10 = 0;
    botStateFollow3->field_14 = 0;
    botStateFollow3->field_8 = 0;
    botStateFollow3->table = kTable_BotApproachRetreat____;
    exe::BotStateFollow_Construct(&self->field_CC, self, 1e+02f);
    auto* botStateRegistry2 = &self->field_6C;
    exe::BotStateRegistry_Add(botStateRegistry2, kText_moveto_retreat, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_enterzone_retreat, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_leave_retreat, botStateFollow3);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_follow_retreat, &self->field_CC);
    return self;
}

// 9C9CD0
BotTaskRetreat* function_9C9CD0(BotApproachRetreat* self, u32 arg1) {
    auto* botTaskRetreat = as<BotTaskRetreat>(advance(self, -108));
    exe::BotTaskRetreat_DestructApproachBlock(botTaskRetreat);
    if (arg1 & 1) exe::free(botTaskRetreat);
    return botTaskRetreat;
}

// 9C9D00
// to polish: 2 places without a name
BotTaskRetreat* BotTaskRetreat_Construct(BotTaskRetreat* self, BotTask* bot) {
    exe::BotTask_ConstructBase(self, bot, 9);
    auto* botApproachRetreat = as<BotApproachRetreat>(advance(self, 1016));
    exe::BotApproachRetreat_Construct(botApproachRetreat, bot);
    self->field_0 = game::exe::var::rdata::rdata_D20F60;
    at<s32>(botApproachRetreat, 0) = kTable_BotTaskRetreat;
    self->field_464.profileWord00 = kTable_BotTaskRetreat_;
    self->field_55C = 1.0f;
    self->field_560 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->unit_3FC);
    auto* botStateFollow = &self->field_478;
    if (!isSquadronFlightLeader) botStateFollow = &self->field_4C4;
    self->botStateFollow_310.address = addressOf(botStateFollow);
    callVirtual(botStateFollow, 1 /* Provisional */);
    exe::BotApproach_BindToTask(botApproachRetreat, self);
    return self;
}

// 9C9E20
s32 BotTaskRetreat_CommandClass() {
    return s32(game::exe::var::ai::returnToMap);
}

// 9C9E30
s32 BotTaskRetreat_StillValid(BotTaskRetreat* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    return exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(child_404, 69)) == game::exe::var::ai::returnToMap;
}

// 9C9EA0
bool BotTaskRetreat_InsideEnterZone(BotTaskRetreat* self, s32 extra) {
    auto* child_4 = self->field_4.get();
    auto* entityPose_4 = child_4->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, extra);
    const float x = entityPose_4->field_104 - child_4->field_54;
    const float x2 = entityPose_4->field_FC - child_4->field_50;
    const float x3 = x * x + x2 * x2;
    const float x4 = !(x3 > 1e-10) ? 0.0f : std::sqrt(x3);
    if (!(self->field_4->field_8->field_268 > x4)) return false;
    return true;
}

// 9CA0A0
float BotTaskRetreat_Slot4C(BotTaskRetreat* self) {
    auto* botStateFollow = &self->field_4C4;
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9CA1A0
void BotTaskRetreat_DestructBody(BotTaskRetreat* self) {
    auto* botApproachRetreat = !self ? nullptr : as<BotApproachRetreat>(advance(self, 1016));
    exe::BotTaskRetreat_DestructApproachBlock(botApproachRetreat);
    exe::BotTask_DestructBase(self);
}

// 9CA200
s32 BotTaskRetreat_Describe(BotTaskRetreat* self, s32 arg1) {
    Object_19 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_464, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9CA2B0
BotTaskRetreat* BotTask_MakeRetreat(BotTask* self) {
    auto* allocate2 = as<BotTaskRetreat>(allocate(1380u));
    if (!allocate2) return nullptr;
    return exe::BotTaskRetreat_Construct(allocate2, self);
}

// ---- functions whose arguments come in registers
void enter_9C9A80(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskRetreat_DestructApproachBlock(incoming<BotTaskRetreat*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9C9EA0(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskRetreat_InsideEnterZone(incoming<BotTaskRetreat*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateRetreatEnterZone_Tick), "auto_ai", "BotStateRetreatEnterZone_Tick", GAME_MEMBER(BotStateRetreatEnterZone_Tick)},
    {s32(game::exe::fn::ai::BSP_BotTaskRetreat_DestructApproachBlock), "auto_ai", "BotTaskRetreat_DestructApproachBlock", enter_9C9A80},
    {EXE_ROW(fn::other::BSP_BotApproachRetreat_Construct), "auto_ai", "BotApproachRetreat_Construct", GAME_MEMBER(BotApproachRetreat_Construct)},
    {EXE_ROW(fn::ai::function_9C9CD0), "auto_ai", "function_9C9CD0", GAME_MEMBER(function_9C9CD0)},
    {EXE_ROW(fn::ai::BSP_BotTaskRetreat_Construct), "auto_ai", "BotTaskRetreat_Construct", GAME_MEMBER(BotTaskRetreat_Construct)},
    {EXE_ROW(fn::ai::BotTaskRetreat_CommandClass), "auto_ai", "BotTaskRetreat_CommandClass", GAME_STDCALL(BotTaskRetreat_CommandClass)},
    {EXE_ROW(fn::ai::BotTaskRetreat_StillValid), "auto_ai", "BotTaskRetreat_StillValid", GAME_MEMBER(BotTaskRetreat_StillValid)},
    {s32(game::exe::fn::ai::BSP_BotTaskRetreat_InsideEnterZone), "auto_ai", "BotTaskRetreat_InsideEnterZone", enter_9C9EA0},
    {EXE_ROW(fn::ai::BotTaskRetreat_Slot4C), "auto_ai", "BotTaskRetreat_Slot4C", GAME_MEMBER(BotTaskRetreat_Slot4C)},
    {EXE_ROW(fn::ai::BSP_BotTaskRetreat_DestructBody), "auto_ai", "BotTaskRetreat_DestructBody", GAME_MEMBER(BotTaskRetreat_DestructBody)},
    {EXE_ROW(fn::ai::BotTaskRetreat_Describe), "auto_ai", "BotTaskRetreat_Describe", GAME_MEMBER(BotTaskRetreat_Describe)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeRetreat), "auto_ai", "BotTask_MakeRetreat", GAME_MEMBER(BotTask_MakeRetreat)},
};
extern "C" const x32::Fn k3a_009C9BB0 = GAME_MEMBER(BotApproachRetreat_Construct); extern "C" void k3_009C9BB0(x32::Cpu& c) { k3a_009C9BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C9D00 = GAME_MEMBER(BotTaskRetreat_Construct); extern "C" void k3_009C9D00(x32::Cpu& c) { k3a_009C9D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CA2B0 = GAME_MEMBER(BotTask_MakeRetreat); extern "C" void k3_009CA2B0(x32::Cpu& c) { k3a_009CA2B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009C9A80 = &::game::xai9c98c0e::enter_9C9A80; extern "C" void k3_009C9A80(x32::Cpu& c) { k3a_009C9A80(c); }   // K3 direct target (batch 6: adapter of this module)
