// xai9bc960e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bc960e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bc960e {
namespace {
// 9BC960
BotStateMoveOnPathCircle* BotStateMoveOnPathCircle_Construct(BotStateMoveOnPathCircle* self, BotApproachMoveOnPath* botApproachMoveOnPath) {
    self->field_4.botApproachMoveOnPath_0.address = addressOf(botApproachMoveOnPath);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateMoveOnPathCircle;
    s32 value{};
    if (exe::Random_UniformFloatRange(1, 0, 1.0f) >= 0.5f) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_18 = u8(value);
    return self;
}

// 9BC9F0
void BotStateMoveOnPathCircle_DebugDraw(BotStateMoveOnPathCircle* self) {
    auto* botApproachMoveOnPath_0 = self->field_4.botApproachMoveOnPath_0.get();
    DebugDraw debugDraw{};
    debugDraw.field_C = 1.0f;
    debugDraw.field_10 = 1.0f;
    debugDraw.field_14 = 1.0f;
    debugDraw.field_18 = 1.0f;
    auto* child_8 = botApproachMoveOnPath_0->field_8.get();
    callVirtual(botApproachMoveOnPath_0, 0, {&debugDraw});
    exe::DebugDraw_Circle64(&debugDraw, &debugDraw.field_C, child_8->field_268);
}

// 9BCA50
void BotStateMoveOnPathCircle_Tick(BotStateMoveOnPathCircle* self, u32) {
    auto* pilotBot = &self->field_4;
    Object_9 local3{};
    callVirtual(self->field_4.botApproachMoveOnPath_0.get(), 0, {&local3});
    auto* botApproachMoveOnPath_0 = pilotBot->botApproachMoveOnPath_0.get();
    auto* pilotCommand_18 = botApproachMoveOnPath_0->pilotCommand_18.get();
    pilotCommand_18->field_2B4 = botApproachMoveOnPath_0->field_8->field_18C;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2D8 = 1;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, local3.field_4, 1.0f);
    auto* child_8 = pilotBot->botApproachMoveOnPath_0->field_8.get();
    const s32 value_18 = self->field_18;
    Object_8 local{};
    local.field_0 = local3.field_0;
    local.field_4 = local3.field_8;
    u32 local2[2]{};
    exe::BotApproach_CircleSteer(pilotBot, &local, child_8->field_268, value_18, local2);
    if (callVirtual<s32>(pilotBot->botApproachMoveOnPath_0->field_C.get(), 69) != 0) {
        exe::WeaponDirector_EndCommand(callVirtual<WeaponDirector*>(pilotBot->botApproachMoveOnPath_0->field_C.get(), 69), game::exe::var::ai::followPath, 1);
    }
    auto* singleton = exe::GameTuning_GetSingleton(0);
    pilotBot->botApproachMoveOnPath_0->bot_1C->field_40 = singleton->field_670;
    auto* botApproachMoveOnPath_02 = pilotBot->botApproachMoveOnPath_0.get();
    auto* pilotCommand_182 = botApproachMoveOnPath_02->pilotCommand_18.get();
    auto* bot_1C = botApproachMoveOnPath_02->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_182);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_182), pitchTargetOrLive);
}

// 9BCC60
BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStates(BotApproachMoveOnPath* self, Object_14* object) {
    exe::BotApproachMoveOnPath_Construct(self, object->field_50);
    auto* botStateRegistry = &self->field_40;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_54;
    self->table = kTable_BotApproachMoveOnPath;
    botStateRegistry->profileWord00 = kTable_BotApproachMoveOnPath_;
    botStateFollow->botApproachMoveOnPath_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotApproachMoveOnPath__;
    auto* botStateFollow2 = &self->field_6C;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveOnPathCircle_Construct(as<BotStateMoveOnPathCircle>(self->items_104), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_path_path, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_path, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_path, as<BotStateMoveOnPathCircle>(self->items_104));
    return self;
}

// 9BCD50
BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStatesFromStream(BotApproachMoveOnPath* self, Object_15* object, s32 arg2) {
    exe::BotApproachMoveOnPath_ConstructFromStream(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_40;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_54;
    self->table = kTable_BotApproachMoveOnPath;
    botStateRegistry->profileWord00 = kTable_BotApproachMoveOnPath_;
    botStateFollow->botApproachMoveOnPath_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotApproachMoveOnPath__;
    auto* botStateFollow2 = &self->field_6C;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveOnPathCircle_Construct(as<BotStateMoveOnPathCircle>(self->items_104), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_path_path, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_path, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_path, as<BotStateMoveOnPathCircle>(self->items_104));
    return self;
}

// 9BCE50
// to polish: 2 places without a name
BotTaskMoveOnPath* BotTaskMoveOnPath_Construct(BotTaskMoveOnPath* self, Object_14* bot) {
    exe::BotTask_ConstructBase(self, bot, 6);
    auto* botApproachMoveOnPath = as<BotApproachMoveOnPath>(self->items_3F8);
    exe::BotApproachMoveOnPath_ConstructWithStates(botApproachMoveOnPath, bot);
    self->legWeight28 = game::exe::var::rdata::rdata_D20910;
    botApproachMoveOnPath->table = kTable_BotTaskMoveOnPath;
    part<s32>(self->items_3F8, 64) = kTable_BotTaskMoveOnPath_;
    self->field_518 = 1.0f;
    self->field_51C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(part<s32>(self->items_3F8, 4));
    auto* object = as<Object_17>(advance(self, 1100));
    if (!isSquadronFlightLeader) object = as<Object_17>(advance(self, 1124));
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botApproachMoveOnPath, self);
    return self;
}

// 9BCFB0
s32 BotTaskMoveOnPath_Slot5C() {
    return s32(game::exe::var::data::data_F8A534);
}

// 9BCFC0
s32 BotTaskMoveOnPath_GetCommandClass() {
    return s32(game::exe::var::ai::followPath);
}

// 9BD0B0
s32 BotApproachMoveOnPath_PathEntity(BotApproachMoveOnPath* self) {
    auto* child_C = self->field_C.get();
    if (child_C) {
        auto* result = callVirtual<Object_19*>(child_C, 69);
        if (result->field_54 == game::exe::var::ai::followPath) {
            auto* commandPathCursor = exe::WeaponDirector_CommandPathCursor(callVirtual<WeaponDirector*>(self->field_C.get(), 69), 0);
            if (commandPathCursor) {
                auto* child_4 = commandPathCursor->field_4.get();
                if (child_4 && callVirtual<s32>(child_4, 10) != 0) {
                    return exe::PathObject_GetEntity(callVirtual<PathObject*>(commandPathCursor->field_4.get(), 10));
                }
            }
        }
    }
    return 0;
}

// 9BD120
s32 BotTaskMoveOnPath_Stop(BotTaskMoveOnPath* self) {
    const s32 refreshPathLeg = exe::BotApproach_RefreshPathLeg(as<BotApproachMoveOnPath>(self->items_3F8), -1.0f, game::exe::var::nowhere);
    auto* child_310 = self->field_310.get();
    if (!child_310) return refreshPathLeg;
    return callVirtual<s32>(child_310, 2);
}

// 9BD150
// to polish: 2 places without a name
void BotTaskMoveOnPath_StateRule(BotTaskMoveOnPath* self, float dt) {
    const float x_51C = self->field_51C;
    if (!(dt >= x_51C)) {
        self->field_51C = x_51C - dt;
        return;
    }
    self->field_51C = x_51C + self->field_518 - dt;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(part<s32>(self->items_3F8, 4));
    auto* object = as<Object_17>(advance(self, 1100));
    if (!isSquadronFlightLeader) object = as<Object_17>(advance(self, 1124));
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9BD1D0
void BotTaskMoveOnPath_DebugDraw(BotTaskMoveOnPath* self) {
    exe::function_99B6E0();
    if (!(g_F8A518 & 1)) {
        global<u32>(game::exe::var::data::data_F8A518) |= 1;
        g_F8A508 = 0.0f;
        g_F8A50C = 0.0f;
        g_F8A510 = 1.0f;
        g_F8A514 = 1.0f;
    }
    if (!(g_F8A52C & 1)) {
        global<u32>(game::exe::var::data::data_F8A52C) |= 1;
        g_F8A51C = 1.0f;
        g_F8A520 = 1.0f;
        g_F8A524 = 0.0f;
        g_F8A528 = 1.0f;
    }
    u32 local[3]{};
    exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(at<s32>(pointer<u8>(part<s32>(self->items_3F8, 0)), 0)), as<BotApproachMoveOnPath>(self->items_3F8), {local}), game::exe::var::data::data_F8A51C, 3e+01f, game::exe::var::data::data_F8A508, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateMoveOnPathCircle_Construct), "auto_ai", "BotStateMoveOnPathCircle_Construct", GAME_MEMBER(BotStateMoveOnPathCircle_Construct)},
    {EXE_ROW(fn::ai::BotStateMoveOnPathCircle_DebugDraw), "auto_ai", "BotStateMoveOnPathCircle_DebugDraw", GAME_MEMBER(BotStateMoveOnPathCircle_DebugDraw)},
    {EXE_ROW(fn::ai::BotStateMoveOnPathCircle_Tick), "auto_ai", "BotStateMoveOnPathCircle_Tick", GAME_MEMBER(BotStateMoveOnPathCircle_Tick)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_ConstructWithStates), "auto_ai", "BotApproachMoveOnPath_ConstructWithStates", GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStates)},
    {EXE_ROW(fn::files::BSP_BotApproachMoveOnPath_ConstructWithStatesFro), "auto_ai", "BotApproachMoveOnPath_ConstructWithStatesFromStream", GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStatesFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_Construct), "auto_ai", "BotTaskMoveOnPath_Construct", GAME_MEMBER(BotTaskMoveOnPath_Construct)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Slot5C), "auto_ai", "BotTaskMoveOnPath_Slot5C", GAME_STDCALL(BotTaskMoveOnPath_Slot5C)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_GetCommandClass), "auto_ai", "BotTaskMoveOnPath_GetCommandClass", GAME_STDCALL(BotTaskMoveOnPath_GetCommandClass)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_PathEntity), "auto_ai", "BotApproachMoveOnPath_PathEntity", GAME_MEMBER(BotApproachMoveOnPath_PathEntity)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Stop), "auto_ai", "BotTaskMoveOnPath_Stop", GAME_MEMBER(BotTaskMoveOnPath_Stop)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_StateRule), "auto_ai", "BotTaskMoveOnPath_StateRule", GAME_MEMBER(BotTaskMoveOnPath_StateRule)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_DebugDraw), "auto_ai", "BotTaskMoveOnPath_DebugDraw", GAME_MEMBER(BotTaskMoveOnPath_DebugDraw)},
};
extern "C" const x32::Fn k3a_009BC960 = GAME_MEMBER(BotStateMoveOnPathCircle_Construct); extern "C" void k3_009BC960(x32::Cpu& c) { k3a_009BC960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCC60 = GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStates); extern "C" void k3_009BCC60(x32::Cpu& c) { k3a_009BCC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCD50 = GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStatesFromStream); extern "C" void k3_009BCD50(x32::Cpu& c) { k3a_009BCD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCE50 = GAME_MEMBER(BotTaskMoveOnPath_Construct); extern "C" void k3_009BCE50(x32::Cpu& c) { k3a_009BCE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BD0B0 = GAME_MEMBER(BotApproachMoveOnPath_PathEntity); extern "C" void k3_009BD0B0(x32::Cpu& c) { k3a_009BD0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BD150 = GAME_MEMBER(BotTaskMoveOnPath_StateRule); extern "C" void k3_009BD150(x32::Cpu& c) { k3a_009BD150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
