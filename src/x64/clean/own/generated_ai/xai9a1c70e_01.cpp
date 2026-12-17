// xai9a1c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a1c70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9a1c70e {
namespace {
// 9A1C70
BotApproachCloseToShip* function_9A1C70(BotApproachCloseToShip* self, u32 arg1) {
    self->field_0 = kTable_BotApproachCloseToShip;
    exe::ObservedOwnerBase_Destroy(&self->field_2C);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9A1CA0
PointObserverElement* PointObserverElement_Construct(PointObserverElement* self, Observer* observer) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_ObservedOwnerBase;
    self->observer_14.address = addressOf(observer);
    self->field_10 = 1;
    if (observer) exe::Observer_RegisterPair(observer, self);
    return self;
}

// 9A1D60
BotApproachCloseToShip* BotApproachCloseToShip_Construct(BotApproachCloseToShip* self, s32 arg1, Observer* observer) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, arg1, singleton->field_42C);
    auto* observedOwnerBase = &self->field_2C;
    self->field_0 = kTable_BotApproachCloseToShip;
    exe::PointObserverElement_Construct(observedOwnerBase, observer);
    observedOwnerBase->field_0 = kTable_LandStateObserverVector;
    self->field_44 = 0;
    self->field_4C = self->field_24 * 1.5e+03f;
    self->field_48 = self->field_C->field_398;
    return self;
}

// 9A1F00
BotStateCloseToShipStayClose* BotStateCloseToShipStayClose_Construct(BotStateCloseToShipStayClose* self, BotTaskCloseToShip* botTaskCloseToShip) {
    self->field_4.botTaskCloseToShip_0.address = addressOf(botTaskCloseToShip);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateCloseToShipStayClose;
    self->field_1C = 0;
    self->field_18 = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
    return self;
}

// 9A1FC0
u8 BotStateCloseToShipStayClose_TryDropOrdnance(s32 value, float x1, float x2) {
    auto* botTaskCloseToShip_0 = pointer<BotStateCloseToShipStayClose>(value)->field_4.botTaskCloseToShip_0.get();
    if (botTaskCloseToShip_0->field_44 == 0) return 0;
    auto* entityPose_4 = botTaskCloseToShip_0->entityPose_4.get();
    auto* entityPose_40 = botTaskCloseToShip_0->entityPose_40.get();
    BotTaskCloseToShip* refreshWorld = pointer<BotTaskCloseToShip>((addressOf(botTaskCloseToShip_0) & 0xFFFFFF00u) | pointer<BotStateCloseToShipStayClose>(value)->field_1C);
    Geometry geometry{};
    s32 value2{};
    if (u8(addressOf(refreshWorld)) == 0) {
        if (0.0f >= pointer<BotStateCloseToShipStayClose>(value)->field_18) {
            if (!(4.5e+02f > x1)) {
                if (entityPose_40->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_40, refreshWorld);
                const float x_FC = entityPose_40->field_FC;
                const float x_104 = entityPose_40->field_104;
                if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, refreshWorld);
                const float x_1042 = entityPose_4->field_104;
                geometry.field_0 = x_FC - entityPose_4->field_FC;
                geometry.field_4 = x_104 - x_1042;
                const float result = callVirtualFloat(entityPose_4, 20);
                float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&geometry), result);
                if (!(subtractWrappedAngle > 0.0f)) subtractWrappedAngle = -0.0f - subtractWrappedAngle;
                if (!(1.0471976f > subtractWrappedAngle)) {
                    value2 = 0;
                    return u8(value2);
                }
            }
            exe::Unit_RequestOrdnanceRelease(entityPose_4);
            pointer<BotStateCloseToShipStayClose>(value)->field_1C = 1;
            pointer<BotStateCloseToShipStayClose>(value)->field_18 = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
            return 1;
        }
    }
    else if (exe::Unit_CanDropOrdnance(entityPose_4, 0)) return 1;
    if (pointer<BotStateCloseToShipStayClose>(value)->field_1C == 0) {
        pointer<BotStateCloseToShipStayClose>(value)->field_18 -= x2;
        value2 = 1;
        return u8(value2);
    }
    auto* botTaskCloseToShip_02 = pointer<BotStateCloseToShipStayClose>(value)->field_4.botTaskCloseToShip_0.get();
    botTaskCloseToShip_02->field_44 = 0;
    exe::Plane_ReloadBombPlatforms(botTaskCloseToShip_02->entityPose_4);
    pointer<BotStateCloseToShipStayClose>(value)->field_1C = 0;
    return 0;
}

// 9A2170
void BotStateCloseToShipStayClose_Tick(s32 value, float x1) {
    auto* botTaskCloseToShip_0 = pointer<BotStateCloseToShipStayClose>(value)->field_4.botTaskCloseToShip_0.get();
    auto* entityPose_40 = botTaskCloseToShip_0->entityPose_40.get();
    auto* entityPose_4 = botTaskCloseToShip_0->entityPose_4.get();
    PilotBot* pilotBot = pointer<PilotBot>(value + 4);
    Vector2f vector2f{};
    vector2f.field_0 = floatOf(value);
    if (!entityPose_4 || botTaskCloseToShip_0->field_C == 0) return;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, botTaskCloseToShip_0);
    auto* botTaskCloseToShip_02 = pilotBot->botTaskCloseToShip_0.get();
    float x = entityPose_4->field_100 - botTaskCloseToShip_02->field_48;
    if (!(x > 0.0f)) x = -0.0f - x;
    const float interpolateClamped = exe::Math_InterpolateClamped(2e+01f, s32(floatBits(0.2f)), 1.2e+02f, 1.0f, x);
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, botTaskCloseToShip_02->field_48, interpolateClamped);
    auto* botTaskCloseToShip_03 = pilotBot->botTaskCloseToShip_0.get();
    auto* child_18 = botTaskCloseToShip_03->field_18.get();
    child_18->field_2B4 = exe::PlaneClass_LevelFlightSpeed(botTaskCloseToShip_03->planeClass_8) * 1.2f;
    child_18->field_2B0 = 0;
    child_18->field_2D8 = 1;
    if (entityPose_40) {
        BotTaskCloseToShip* refreshWorld{};
        if (entityPose_40->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_40, 0);
        const s32 worldValid = entityPose_4->worldValid;
        Vector2f vector2f2{};
        vector2f2.field_8 = entityPose_40->field_FC;
        vector2f2.field_C = entityPose_40->field_104;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, refreshWorld);
        const float x_104 = entityPose_4->field_104;
        vector2f2.field_0 = vector2f2.field_8 - entityPose_4->field_FC;
        vector2f2.field_4 = vector2f2.field_C - x_104;
        const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f2);
        const float headingAngle = exe::Geometry_HeadingAngle(&vector2f2);
        s32 value2{};
        if (0.87266463f > std::fabs(exe::Math_SubtractWrappedAngle(callVirtualFloat(entityPose_4, 20), headingAngle))) {
            value2 = 1;
        }
        else {
            value2 = 0;
        }
        if (!exe::BotStateCloseToShipStayClose_TryDropOrdnance(vector2f.field_0, lengthWithCutoff, x1)) {
            const float x2 = u8(value2) == 0 ? 5e+02f : 3.5e+02f;
            if (!(x2 > lengthWithCutoff)) {
                const float x_4 = vector2f2.field_4;
                vector2f2.field_0 += x_4;
                const float x_0 = vector2f2.field_0;
                vector2f2.field_4 = x_0 - x_4;
                vector2f2.field_0 = x_0 - vector2f2.field_4;
                auto* normalize = exe::Vector2f_Normalize(&vector2f, &vector2f2);
                vector2f2.field_0 = normalize->field_0;
                vector2f2.field_4 = normalize->field_4;
                vector2f.field_0 = vector2f2.field_0 * 5e+01f;
                vector2f.field_4 = 5e+01f * vector2f2.field_4;
                vector2f2.field_0 = vector2f.field_0 + vector2f2.field_8;
                vector2f2.field_4 = vector2f.field_4 + vector2f2.field_C;
                exe::BotApproach_SteerToPoint(pilotBot, &vector2f2);
                return;
            }
        }
    }
    auto* child_182 = pilotBot->botTaskCloseToShip_0->field_18.get();
    child_182->field_2CC = 1;
    child_182->field_2C4 = 0.0f;
}

// 9A2500
BotTaskCloseToShip* BotTaskCloseToShip_ConstructApproachBlock(BotTaskCloseToShip* self, s32 arg1, Observer* observer) {
    exe::BotApproachCloseToShip_Construct(self, arg1, observer);
    auto* botStateRegistry = &self->field_50;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateMoveTo = &self->field_64;
    const s32 value_4C = self->field_4C;
    const float x_48 = self->field_48;
    self->field_0 = kTable_BotTaskCloseToShip;
    botStateRegistry->profileWord00 = kTable_BotTaskCloseToShip_;
    exe::BotStateMoveTo_Construct(botStateMoveTo, self, observer, x_48, x_48, value_4C);
    auto* botStateFollow = &self->field_A0;
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    exe::BotStateCloseToShipStayClose_Construct(as<BotStateCloseToShipStayClose>(self->items_138), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_CloseToShip, botStateMoveTo);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_CloseToShip, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_stayclose_CloseToShip, as<BotStateCloseToShipStayClose>(self->items_138));
    return self;
}

// 9A2610
BotTaskCloseToShip* BotTaskCloseToShip_ConstructApproachBlockFromStream(BotTaskCloseToShip* self, s32 arg1, s32 arg2) {
    exe::BotApproachCloseToShip_ConstructFromStream(self, arg1, arg2);
    auto* botStateRegistry = &self->field_50;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* entityPose_40 = self->entityPose_40.get();
    const s32 value_4C = self->field_4C;
    auto* botStateMoveTo = &self->field_64;
    const float x_48 = self->field_48;
    self->field_0 = kTable_BotTaskCloseToShip;
    botStateRegistry->profileWord00 = kTable_BotTaskCloseToShip_;
    exe::BotStateMoveTo_Construct(botStateMoveTo, self, entityPose_40, x_48, x_48, value_4C);
    auto* botStateFollow = &self->field_A0;
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    exe::BotStateCloseToShipStayClose_Construct(as<BotStateCloseToShipStayClose>(self->items_138), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_CloseToShip, botStateMoveTo);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_CloseToShip, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_stayclose_CloseToShip, as<BotStateCloseToShipStayClose>(self->items_138));
    return self;
}

// 9A2730
BotTaskCloseToShip* BotTaskCloseToShip_Construct(BotTaskCloseToShip* self, Object_19* object, Observer* observer) {
    exe::BotTask_ConstructBase(self, object, 0);
    auto* botTaskCloseToShip = advance(self, 1016);
    exe::BotTaskCloseToShip_ConstructApproachBlock(botTaskCloseToShip, object->field_50, observer);
    auto* unit_3FC = self->unit_3FC.get();
    self->field_0 = game::exe::var::rdata::rdata_D1F4E8;
    botTaskCloseToShip->field_0 = kTable_BotTaskCloseToShip__;
    self->field_448 = kTable_BotTaskCloseToShip___;
    self->field_550 = -1.0f;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* object2 = &self->field_45C;
    if (!isSquadronFlightLeader) object2 = &self->field_498;
    self->field_310.address = addressOf(object2);
    callVirtual(object2, 1);
    exe::BotApproach_BindToTask(botTaskCloseToShip, self);
    return self;
}

// 9A2800
s32 BotTaskCloseToShip_GetRobotsRow() {
    return s32(game::exe::var::data::data_F8A320);
}

// 9A2810
void BotTaskCloseToShip_AttackModeCountdown(BotTaskCloseToShip* self, float dt) {
    const float x_550 = self->field_550;
    if (x_550 > 0.0f) {
        if (self->field_43C == 0) {
            const float x = x_550 - dt;
            self->field_550 = x;
            if (0.0f >= x) exe::PilotControl_SetAttackMode(self->pilotControl_404, 0);
        }
    }
    else if (self->pilotControl_404->field_370 == 2) {
        self->field_43C = 1;
        self->field_550 = 2.0f;
    }
}

// 9A28B0
s32 BotTaskCloseToShip_CommandClass() {
    return s32(game::exe::var::script::setTurnsValue3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9A1C70), "auto_ai", "function_9A1C70", GAME_MEMBER(function_9A1C70)},
    {EXE_ROW(fn::other::BSP_PointObserverElement_Construct), "auto_ai", "PointObserverElement_Construct", GAME_MEMBER(PointObserverElement_Construct)},
    {EXE_ROW(fn::ships::BSP_BotApproachCloseToShip_Construct), "auto_ai", "BotApproachCloseToShip_Construct", GAME_MEMBER(BotApproachCloseToShip_Construct)},
    {EXE_ROW(fn::ships::BSP_BotStateCloseToShipStayClose_Construct), "auto_ai", "BotStateCloseToShipStayClose_Construct", GAME_MEMBER(BotStateCloseToShipStayClose_Construct)},
    {EXE_ROW(fn::ships::BSP_BotStateCloseToShipStayClose_TryDropOrdnance), "auto_ai", "BotStateCloseToShipStayClose_TryDropOrdnance", GAME_MEMBER(BotStateCloseToShipStayClose_TryDropOrdnance)},
    {EXE_ROW(fn::ai::BotStateCloseToShipStayClose_Tick), "auto_ai", "BotStateCloseToShipStayClose_Tick", GAME_MEMBER(BotStateCloseToShipStayClose_Tick)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_ConstructApproachBlock), "auto_ai", "BotTaskCloseToShip_ConstructApproachBlock", GAME_MEMBER(BotTaskCloseToShip_ConstructApproachBlock)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_ConstructApproachBlockFro), "auto_ai", "BotTaskCloseToShip_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskCloseToShip_ConstructApproachBlockFromStream)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_Construct), "auto_ai", "BotTaskCloseToShip_Construct", GAME_MEMBER(BotTaskCloseToShip_Construct)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_GetRobotsRow), "auto_ai", "BotTaskCloseToShip_GetRobotsRow", GAME_STDCALL(BotTaskCloseToShip_GetRobotsRow)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_AttackModeCountdown), "auto_ai", "BotTaskCloseToShip_AttackModeCountdown", GAME_MEMBER(BotTaskCloseToShip_AttackModeCountdown)},
    {EXE_ROW(fn::ai::BotTaskCloseToShip_CommandClass), "auto_ai", "BotTaskCloseToShip_CommandClass", GAME_STDCALL(BotTaskCloseToShip_CommandClass)},
};
extern "C" const x32::Fn k3a_009A1FC0 = GAME_MEMBER(BotStateCloseToShipStayClose_TryDropOrdnance); extern "C" void k3_009A1FC0(x32::Cpu& c) { k3a_009A1FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A1CA0 = GAME_MEMBER(PointObserverElement_Construct); extern "C" void k3_009A1CA0(x32::Cpu& c) { k3a_009A1CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A1D60 = GAME_MEMBER(BotApproachCloseToShip_Construct); extern "C" void k3_009A1D60(x32::Cpu& c) { k3a_009A1D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A1F00 = GAME_MEMBER(BotStateCloseToShipStayClose_Construct); extern "C" void k3_009A1F00(x32::Cpu& c) { k3a_009A1F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2500 = GAME_MEMBER(BotTaskCloseToShip_ConstructApproachBlock); extern "C" void k3_009A2500(x32::Cpu& c) { k3a_009A2500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2610 = GAME_MEMBER(BotTaskCloseToShip_ConstructApproachBlockFromStream); extern "C" void k3_009A2610(x32::Cpu& c) { k3a_009A2610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2730 = GAME_MEMBER(BotTaskCloseToShip_Construct); extern "C" void k3_009A2730(x32::Cpu& c) { k3a_009A2730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A2810 = GAME_MEMBER(BotTaskCloseToShip_AttackModeCountdown); extern "C" void k3_009A2810(x32::Cpu& c) { k3a_009A2810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
