// xai9c26d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c26d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9c26d0e {
namespace {
// 9C26D0
void BotStateMoveToCircle_Tick(BotStateMoveToCircle* self, u32) {
    auto* botApproachMoveTo_0 = self->field_4.botApproachMoveTo_0.get();
    auto* botApproach = &self->field_4;
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(botApproachMoveTo_0->planeClass_8);
    Vec3 place{};
    place.z = exe::BotState_BlendDesiredSpeed(self, exe::BotApproachMoveTo_TargetSpeed(botApproachMoveTo_0), levelFlightSpeed, 0);
    place.x = botApproach->botApproachMoveTo_0->planeClass_8->cruiseSpeed;
    const float x = place.x > place.z ? place.z : place.x;
    auto* pilotCommand_18 = botApproach->botApproachMoveTo_0->pilotCommand_18.get();
    pilotCommand_18->field_2B4 = x;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2D8 = 1;
    auto* botApproachMoveTo_02 = botApproach->botApproachMoveTo_0.get();
    if (botApproachMoveTo_02->field_4->field_C25 != 0) {
        auto* pilotCommand_182 = botApproachMoveTo_02->pilotCommand_18.get();
        pilotCommand_182->field_2BC = 0.0f;
        pilotCommand_182->field_2D0 = 2;
        auto* pilotCommand_183 = botApproach->botApproachMoveTo_0->pilotCommand_18.get();
        pilotCommand_183->field_2C4 = 0.0f;
        pilotCommand_183->field_2CC = 1;
        return;
    }
    Object_3 local2{};
    callVirtual(botApproachMoveTo_02, 0 /* GetTargetPoint */, {&local2});
    auto* botApproachMoveTo_03 = botApproach->botApproachMoveTo_0.get();
    auto* planeClass_8 = botApproachMoveTo_03->planeClass_8.get();
    place.x = botApproachMoveTo_03->field_6C;
    place.z = planeClass_8->field_268;
    const float x2 = !(place.z > place.x) ? place.x : place.z;
    const s32 value_18 = self->field_18;
    place.z = x2;
    place.x = local2.field_0;
    place.y = local2.field_8;
    u32 local[2]{};
    exe::BotApproach_CircleSteer(botApproach, &place, place.z, value_18, local);
    exe::PilotBot_CommandPitchFromAltitude(botApproach, local2.field_4, 1.0f);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    botApproach->botApproachMoveTo_0->bot_1C->field_40 = singleton->field_670;
    auto* botApproachMoveTo_04 = botApproach->botApproachMoveTo_0.get();
    auto* pilotCommand_184 = botApproachMoveTo_04->pilotCommand_18.get();
    auto* bot_1C = botApproachMoveTo_04->bot_1C.get();
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_184);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_184), pitchTargetOrLive);
}

// 9C2980
BotStateFollow* BotStateFollow_Construct(BotStateFollow* self, BotTaskMoveTo* botTaskMoveTo, u32) {
    self->botTaskMoveTo_4.address = addressOf(botTaskMoveTo);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateFollow;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_2C = 0;
    self->field_28 = 1;
    self->field_18.field_0 = kTable_MotherShipSite;
    self->field_6C.address = addressOf(&exe::GameTuning_GetSingleton(self)->field_380);
    self->field_70 = 0.6f;
    self->field_74 = -exe::Random_UniformFloatRange(1, 0, s32(floatBits(0.6f)));
    self->field_88 = 1e+02f;
    self->field_84 = 0;
    self->field_85 = 0;
    self->field_8C = 1.0f;
    return self;
}

// 9C2A60
BotStateFollow* LandFollowState_ScalarDelete(BotStateFollow* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9C2AC0
BotStateMoveTo* BotStateMoveTo_Construct(BotStateMoveTo* self, s32 arg1, Observer* observer, float x3, float x4, float x5) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    auto* object = as<Object_15>(self->items_18);
    object->field_0 = kTable_EntityWarning;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    self->field_30 = x3;
    self->field_34 = x4;
    self->widgets = kTable_BotStateMoveTo;
    object->field_0 = kTable_BotStateMoveTo_;
    self->observer_2C.address = 0;
    self->field_38 = x5;
    if (observer) {
        self->observer_2C.address = addressOf(observer);
        exe::Observer_RegisterPair(observer, object);
    }
    return self;
}

// 9C2B80
BotState* BotState_ConstructBase(BotState* self, Observer* observer, s32 arg2, s32 arg3, Object_18* object) {
    Object_19& local = argumentObject<Object_19>(1);
    self->observer_4.address = local.observer_0.address;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    auto* object2 = as<Object_15>(self->items_18);
    object2->field_0 = kTable_EntityWarning;
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    object2->field_10 = 0;
    struct { Observer part; u8 rest[4]; } observer2_{};
    Observer& observer2 = observer2_.part;
    local.observer_0.address = addressOf(&observer2);
    self->field_0 = kTable_BotStateMoveTo;
    object2->field_0 = kTable_BotStateMoveTo_;
    callVirtual(&local.field_4, 4 /* ForwardSlot10 */, {0, kText_target, 4, &local});
    auto* child_C = local.field_C.get();
    self->observer_2C.address = local.observer_0.address;
    callVirtual(child_C, 4, {0, kText_minAlt, 2, &self->field_30});
    callVirtual(local.field_C.get(), 4, {0, kText_diffAlt, 2, &self->field_34});
    callVirtual(local.field_C.get(), 4, {0, kText_refDist, 2, &self->field_38});
    auto* observer_2C = self->observer_2C.get();
    if (observer_2C) exe::Observer_RegisterPair(observer_2C, object2);
    exe::ArchiveReaderRef_Destroy(&local.field_4);
    return self;
}

// 9C2CA0
BotStateDogfightMoveTo* BotStateDogfightMoveTo_Construct(BotStateDogfightMoveTo* self, s32 arg1, Observer* observer, float x3, float x4, float x5) {
    exe::BotStateMoveTo_Construct(self, arg1, observer, x3, x4, x5);
    self->field_0 = kTable_BotStateDogfightMoveTo;
    self->field_18 = kTable_BotStateDogfightMoveTo_;
    return self;
}

// 9C2DF0
BotTaskMoveTo* BotTaskMoveTo_ConstructApproachBlock(BotTaskMoveTo* self, Object_22* object, s32 arg2) {
    exe::BotApproachMoveTo_Construct(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_70;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_84;
    self->field_0 = kTable_BotTaskMoveTo;
    botStateRegistry->profileWord00 = kTable_BotTaskMoveTo_;
    botStateFollow->botTaskMoveTo_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotTaskMoveTo__;
    auto* botStateFollow2 = as<BotStateFollow>(&self->field_84.field_18);
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveToCircle_Construct(as<BotStateMoveToCircle>(self->items_134), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_moveto, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_moveto, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_moveto, as<BotStateMoveToCircle>(self->items_134));
    return self;
}

// 9C2EE0
BotTaskMoveTo* function_9C2EE0(BotTaskMoveTo* self, u32 arg1) {
    auto* botTaskMoveTo = advance(self, -112);
    exe::BotTaskMoveTo_DestructApproachBlock(botTaskMoveTo);
    if (arg1 & 1) exe::free(botTaskMoveTo);
    return botTaskMoveTo;
}

// 9C2EF0
BotTaskMoveTo* BotTaskMoveTo_ConstructApproachBlockFromStream(BotTaskMoveTo* self, Object_23* object, s32 arg2) {
    exe::BotApproachMoveTo_ConstructFromStream(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_70;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_84;
    self->field_0 = kTable_BotTaskMoveTo;
    botStateRegistry->profileWord00 = kTable_BotTaskMoveTo_;
    botStateFollow->botTaskMoveTo_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotTaskMoveTo__;
    auto* botStateFollow2 = as<BotStateFollow>(&self->field_84.field_18);
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveToCircle_Construct(as<BotStateMoveToCircle>(self->items_134), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_moveto, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_moveto, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_moveto, as<BotStateMoveToCircle>(self->items_134));
    return self;
}

// 9C3140
s32 BotTaskMoveTo_FactoryRecord() {
    return s32(game::exe::var::data::data_F8A584);
}

// 9C3150
s32 BotTaskMoveTo_CommandClass() {
    return s32(game::exe::var::ai::moveOrder);
}

// 9C31A0
BotTaskMoveTo* function_9C31A0(BotTaskMoveTo* self, u32 arg1) {
    auto* botTaskMoveTo = advance(self, -1128);
    exe::BotTaskMoveTo_DestructBody(botTaskMoveTo);
    if (arg1 & 1) exe::free(botTaskMoveTo);
    return botTaskMoveTo;
}

// ---- functions whose arguments come in registers
void enter_9C2A60(Cpu& c) { enterPrivate(c, 1, [&] { return LandFollowState_ScalarDelete(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateMoveToCircle_Tick), "auto_ai", "BotStateMoveToCircle_Tick", GAME_MEMBER(BotStateMoveToCircle_Tick)},
    {EXE_ROW(fn::other::BSP_BotStateFollow_Construct), "auto_ai", "BotStateFollow_Construct", GAME_MEMBER(BotStateFollow_Construct)},
    {s32(game::exe::fn::other::BSP_LandFollowState_ScalarDelete), "auto_ai", "LandFollowState_ScalarDelete", enter_9C2A60},
    {EXE_ROW(fn::other::BSP_BotStateMoveTo_Construct), "auto_ai", "BotStateMoveTo_Construct", GAME_MEMBER(BotStateMoveTo_Construct)},
    {EXE_ROW(fn::other::BSP_BotState_ConstructBase), "auto_ai", "BotState_ConstructBase", GAME_MEMBER(BotState_ConstructBase)},
    {EXE_ROW(fn::other::BSP_BotStateDogfightMoveTo_Construct), "auto_ai", "BotStateDogfightMoveTo_Construct", GAME_MEMBER(BotStateDogfightMoveTo_Construct)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_ConstructApproachBlock), "auto_ai", "BotTaskMoveTo_ConstructApproachBlock", GAME_MEMBER(BotTaskMoveTo_ConstructApproachBlock)},
    {EXE_ROW(fn::ai::function_9C2EE0), "auto_ai", "function_9C2EE0", GAME_MEMBER(function_9C2EE0)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveTo_ConstructApproachBlockFromStre), "auto_ai", "BotTaskMoveTo_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskMoveTo_ConstructApproachBlockFromStream)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_FactoryRecord), "auto_ai", "BotTaskMoveTo_FactoryRecord", GAME_STDCALL(BotTaskMoveTo_FactoryRecord)},
    {EXE_ROW(fn::ai::BotTaskMoveTo_CommandClass), "auto_ai", "BotTaskMoveTo_CommandClass", GAME_STDCALL(BotTaskMoveTo_CommandClass)},
    {EXE_ROW(fn::ai::function_9C31A0), "auto_ai", "function_9C31A0", GAME_MEMBER(function_9C31A0)},
};
extern "C" const x32::Fn k3a_009C2980 = GAME_MEMBER(BotStateFollow_Construct); extern "C" void k3_009C2980(x32::Cpu& c) { k3a_009C2980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C2AC0 = GAME_MEMBER(BotStateMoveTo_Construct); extern "C" void k3_009C2AC0(x32::Cpu& c) { k3a_009C2AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C2B80 = GAME_MEMBER(BotState_ConstructBase); extern "C" void k3_009C2B80(x32::Cpu& c) { k3a_009C2B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C2CA0 = GAME_MEMBER(BotStateDogfightMoveTo_Construct); extern "C" void k3_009C2CA0(x32::Cpu& c) { k3a_009C2CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C2EF0 = GAME_MEMBER(BotTaskMoveTo_ConstructApproachBlockFromStream); extern "C" void k3_009C2EF0(x32::Cpu& c) { k3a_009C2EF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
