// xai9ad5e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ad5e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ad5e0e {
namespace {
// 9AD5E0
Unit* BotStateDropKamikazeRelease_Tick(BotApproachDropKamikaze* self, float x1) {
    self->roundsPending2c->field_BC = 1;
    if (self->field_18 == 0) {
        self->field_18 = 1;
        exe::Unit_RequestOrdnanceRelease(self->roundsPending2c->parent);
        auto* roundsPending2c = self->roundsPending2c.get();
        --roundsPending2c->field_2C;
    }
    auto* paletteRetains = self->roundsPending2c->paletteRetains.get();
    paletteRetains->lastHit = 0.0f;
    paletteRetains->field_2CC = 1;
    auto* paletteRetains2 = self->roundsPending2c->paletteRetains.get();
    paletteRetains2->field_2BC = 0.08726647f;
    paletteRetains2->field_2D0 = 1;
    auto* paletteRetains3 = self->roundsPending2c->paletteRetains.get();
    paletteRetains3->field_2B4 = self->field_20;
    paletteRetains3->field_2B0 = 0;
    paletteRetains3->field_2D8 = 1;
    if (self->field_18 != 0) {
        paletteRetains3 = self->roundsPending2c->parent.get();
        if (paletteRetains3->field_C25 == 0) {
            self->field_1C -= x1;
            return paletteRetains3;
        }
    }
    self->field_1C = 3.0f;
    return paletteRetains3;
}

// 9AD6A0
void BotStateDropKamikazeRelease_Enter(BotApproachDropKamikaze* self) {
    auto* roundsPending2c = self->roundsPending2c.get();
    self->field_18 = roundsPending2c->parent->field_C25;
    self->field_1C = 3.0f;
    const float result = callVirtualFloat(roundsPending2c->parent.get(), 14);
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->roundsPending2c->right);
    if (!(levelFlightSpeed > result)) {
        self->field_20 = result;
        return;
    }
    self->field_20 = levelFlightSpeed;
}

// 9AD720
BotApproachDropKamikaze* BotApproachDropKamikaze_Construct(BotApproachDropKamikaze* self, Object_6* object, s32 arg2) {
    exe::BotApproachDropKamikaze_ConstructBase(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_C4;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_A8 = self->field_A8;
    const s32 value_AC = self->field_AC;
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    botStateRegistry->profileWord00 = kTable_BotApproachDropKamikaze_;
    exe::BotStateMoveTo_Construct(&self->field_D8, self, arg2, x_A8 - 1e+02f, x_A8, value_AC);
    exe::BotStateFollow_Construct(&self->field_114, self, 1e+02f);
    self->field_114.botApproachDropKamikaze_9C.address = addressOf(self);
    self->field_1B8 = 0;
    self->field_1BC = 0;
    self->field_1C0 = 0;
    at<s32>(&self->field_114, 160) = 0;
    self->field_114.field_98 = 1.9283991e-38f;
    self->field_1C4 = 0.0f;
    auto* botStateFollow = &self->field_1C8;
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotApproachDropKamikaze__;
    botStateFollow->field_A0 = 0;
    botStateFollow->field_98 = -1.0f;
    auto* botStateFollow2 = &self->field_26C;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    botStateFollow2->field_0 = kTable_BotApproachDropKamikaze__;
    botStateFollow2->field_A0 = 0;
    botStateFollow2->field_98 = -1.0f;
    self->botApproachDropKamikaze_314.address = addressOf(self);
    self->field_31C = 0;
    self->field_320 = 0;
    self->field_324 = 0;
    self->field_318 = 0;
    self->field_310 = kTable_BotApproachDropKamikaze___;
    self->botApproachDropKamikaze_338.address = addressOf(self);
    self->field_340 = 0;
    self->field_344 = 0;
    self->field_348 = 0;
    self->field_33C = 0;
    self->field_334 = kTable_BotApproachDropKamikaze____;
    self->field_34C = 0;
    exe::BotTaskDropKamikaze_RegisterStateNames(self);
    return self;
}

// 9AD920
BotApproachDropKamikaze* BotApproachDropKamikaze_ConstructFromBag(BotApproachDropKamikaze* self, Object_7* object, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachDropKamikaze_ConstructBaseFromBag(self, object->field_50, archiveReaderRef);
    auto* botStateRegistry = &self->field_C4;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    botStateRegistry->profileWord00 = kTable_BotApproachDropKamikaze_;
    Object_9 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotState_ConstructBase(&self->field_D8, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_114, self, local.field_8);
    self->field_114.botApproachDropKamikaze_9C.address = addressOf(self);
    self->field_1B8 = 0;
    self->field_1BC = 0;
    self->field_1C0 = 0;
    at<s32>(&self->field_114, 160) = 0;
    self->field_114.field_98 = 1.9283991e-38f;
    self->field_1C4 = 0.0f;
    local.field_8 = bitsOf(1e+02f);
    auto* botStateFollow = &self->field_1C8;
    exe::BotStateFollow_Construct(botStateFollow, self, local.field_8);
    botStateFollow->field_0 = kTable_BotApproachDropKamikaze__;
    botStateFollow->field_A0 = 0;
    botStateFollow->field_98 = -1.0f;
    local.field_8 = bitsOf(1e+02f);
    auto* botStateFollow2 = &self->field_26C;
    exe::BotStateFollow_Construct(botStateFollow2, self, local.field_8);
    botStateFollow2->field_0 = kTable_BotApproachDropKamikaze__;
    botStateFollow2->field_A0 = 0;
    botStateFollow2->field_98 = -1.0f;
    self->botApproachDropKamikaze_314.address = addressOf(self);
    self->field_31C = 0;
    self->field_320 = 0;
    self->field_324 = 0;
    self->field_318 = 0;
    self->field_310 = kTable_BotApproachDropKamikaze___;
    self->botApproachDropKamikaze_338.address = addressOf(self);
    self->field_340 = 0;
    self->field_344 = 0;
    self->field_348 = 0;
    self->field_33C = 0;
    self->field_334 = kTable_BotApproachDropKamikaze____;
    self->field_34C = 0;
    exe::BotTaskDropKamikaze_RegisterStateNames(self);
    return self;
}

// 9ADAE0
void BotTaskDropKamikaze_DestructApproachBlock(BotTaskDropKamikaze* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_334, extra);
    exe::LandSharedState_Destroy(&self->field_310, extra);
    auto* landSharedState = &self->field_26C;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    auto* landSharedState2 = &self->field_1C8;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    exe::LandSharedState_Destroy(&self->field_1AC, extra);
    auto* landSharedState3 = &self->field_114;
    exe::FollowObserverMember_Destroy(&landSharedState3->field_18);
    exe::LandSharedState_Destroy(landSharedState3, extra);
    exe::LandMoveToState_Destroy(&self->field_D8);
    auto* botStateRegistry = !self ? nullptr : &self->field_C4;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_30);
}

// 9ADBF0
// to polish: 2 places without a name
BotTaskDropKamikaze* BotTaskDropKamikaze_Construct(BotTaskDropKamikaze* self, Object_6* object, s32 arg2) {
    exe::BotTask_ConstructBase(self, object, 5);
    auto* botApproachDropKamikaze = as<BotApproachDropKamikaze>(self->items_3F8);
    exe::BotApproachDropKamikaze_Construct(botApproachDropKamikaze, object, arg2);
    Unit* unit2 = pointer<Unit>(part<s32>(self->items_3F8, 4));
    self->field_0 = game::exe::var::rdata::rdata_D1FC70;
    botApproachDropKamikaze->speedRatio24 = kTable_BotTaskDropKamikaze;
    part<s32>(self->items_3F8, 196) = kTable_BotTaskDropKamikaze_;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit2);
    auto* object2 = as<Object_15>(advance(self, 1232));
    if (!isSquadronFlightLeader) object2 = as<Object_15>(advance(self, 1292));
    self->field_310.field_0.address = addressOf(object2);
    callVirtual(object2, 1);
    exe::BotApproach_BindToTask(botApproachDropKamikaze, self);
    return self;
}

// 9ADCC0
bool BotStateDropKamikazeFollow_ReleasePending(BotStateDropKamikazeFollow* self) {
    if (self->field_A0 == 0 && self->field_98 > -0.5f) return true;
    return false;
}

// 9ADD20
s32 Static00F8A424_Get() {
    return s32(game::exe::var::data::data_F8A424);
}

// 9ADD30
void thunk_TRIV_body_0099b6e0() {

}

// 9ADD40
// to polish: 5 places without a name
bool BotTaskDropKamikaze_IsAttackState(BotTaskDropKamikaze* self, void* to) {
    if (addressOf(to) != addressOf(advance(self, 1636)) && addressOf(to) != addressOf(advance(self, 1836)) && addressOf(to) != addressOf(advance(self, 1444)) && addressOf(to) != addressOf(advance(self, 1472)) && addressOf(to) != addressOf(advance(self, 1800))) {
        return false;
    }
    return true;
}

// 9ADDC0
s32 BotTaskDropKamikaze_CommandClass() {
    return s32(game::exe::var::ai::cmdBombKamikaze);
}

// 9ADDE0
s32 BotTaskDropKamikaze_GetName() {
    return kText_DropKamikaze;
}

// ---- functions whose arguments come in registers
void enter_9ADAE0(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskDropKamikaze_DestructApproachBlock(incoming<BotTaskDropKamikaze*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDropKamikazeRelease_Tick), "auto_ai", "BotStateDropKamikazeRelease_Tick", GAME_MEMBER(BotStateDropKamikazeRelease_Tick)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeRelease_Enter), "auto_ai", "BotStateDropKamikazeRelease_Enter", GAME_MEMBER(BotStateDropKamikazeRelease_Enter)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_Construct), "auto_ai", "BotApproachDropKamikaze_Construct", GAME_MEMBER(BotApproachDropKamikaze_Construct)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_ConstructFromBag), "auto_ai", "BotApproachDropKamikaze_ConstructFromBag", GAME_MEMBER(BotApproachDropKamikaze_ConstructFromBag)},
    {s32(game::exe::fn::ai::BSP_BotTaskDropKamikaze_DestructApproachBlock), "auto_ai", "BotTaskDropKamikaze_DestructApproachBlock", enter_9ADAE0},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_Construct), "auto_ai", "BotTaskDropKamikaze_Construct", GAME_MEMBER(BotTaskDropKamikaze_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateDropKamikazeFollow_ReleasePending), "auto_ai", "BotStateDropKamikazeFollow_ReleasePending", GAME_MEMBER(BotStateDropKamikazeFollow_ReleasePending)},
    {EXE_ROW(fn::ai::Static00F8A424_Get), "auto_ai", "Static00F8A424_Get", GAME_STDCALL(Static00F8A424_Get)},
    {EXE_ROW(fn::ai::thunk_TRIV_body_0099b6e0), "auto_ai", "thunk_TRIV_body_0099b6e0", GAME_STDCALL(thunk_TRIV_body_0099b6e0)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_IsAttackState), "auto_ai", "BotTaskDropKamikaze_IsAttackState", GAME_MEMBER(BotTaskDropKamikaze_IsAttackState)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_CommandClass), "auto_ai", "BotTaskDropKamikaze_CommandClass", GAME_STDCALL(BotTaskDropKamikaze_CommandClass)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_GetName), "auto_ai", "BotTaskDropKamikaze_GetName", GAME_STDCALL(BotTaskDropKamikaze_GetName)},
};
extern "C" const x32::Fn k3a_009AD720 = GAME_MEMBER(BotApproachDropKamikaze_Construct); extern "C" void k3_009AD720(x32::Cpu& c) { k3a_009AD720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AD920 = GAME_MEMBER(BotApproachDropKamikaze_ConstructFromBag); extern "C" void k3_009AD920(x32::Cpu& c) { k3a_009AD920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ADBF0 = GAME_MEMBER(BotTaskDropKamikaze_Construct); extern "C" void k3_009ADBF0(x32::Cpu& c) { k3a_009ADBF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ADCC0 = GAME_MEMBER(BotStateDropKamikazeFollow_ReleasePending); extern "C" void k3_009ADCC0(x32::Cpu& c) { k3a_009ADCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ADD40 = GAME_MEMBER(BotTaskDropKamikaze_IsAttackState); extern "C" void k3_009ADD40(x32::Cpu& c) { k3a_009ADD40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009ADAE0 = &::game::xai9ad5e0e::enter_9ADAE0; extern "C" void k3_009ADAE0(x32::Cpu& c) { k3a_009ADAE0(c); }   // K3 direct target (batch 6: adapter of this module)
