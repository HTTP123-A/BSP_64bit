// xai9aec50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9aec50e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9aec50e {
namespace {
// 9AEC50
s32 BotTask_MakeDropKamikazeFromBag(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskDropKamikaze>(allocate(1868u));
    if (!allocate2) return 0;
    return exe::BotTaskDropKamikaze_ConstructFromBag(allocate2, arg1, arg2);
}

// 9AED20
BotApproachKamikaze* BotApproachKamikaze_Construct(BotApproachKamikaze* self, Object_6* object, s32 arg2) {
    exe::BotApproachKamikaze_ConstructBase(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_DC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_4C = self->field_4C;
    const s32 value_48 = self->field_48;
    self->speedRatio24 = kTable_BotApproachKamikaze;
    botStateRegistry->profileWord00 = kTable_BotApproachKamikaze_;
    exe::BotStateMoveTo_Construct(&self->field_F0, self, arg2, x_4C, x_4C, value_48);
    exe::BotStateFollow_Construct(&self->field_12C, self, 1e+02f);
    exe::BotStateFollow_Construct(&self->field_1C4, self, 1e+02f);
    auto* botStateFollow = &self->field_25C;
    botStateFollow->botApproachKamikaze_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_18 = 2e+03f;
    botStateFollow->field_8 = 0;
    botStateFollow->table = kTable_BotApproachKamikaze__;
    botStateFollow->field_1C = 0;
    botStateFollow->field_1D = 0;
    botStateFollow->field_20 = 0.0f;
    auto* botStateFollow2 = &self->field_280;
    botStateFollow2->botApproachKamikaze_4.address = addressOf(self);
    botStateFollow2->field_C = 0;
    botStateFollow2->field_10 = 0;
    botStateFollow2->field_14 = 0;
    botStateFollow2->field_8 = 0;
    botStateFollow2->table = kTable_BotApproachKamikaze___;
    part<u8>(botStateFollow2->field_18, 0) = 0;
    part<u8>(botStateFollow2->field_18, 1) = 0;
    exe::BotStateRegistry_Add(botStateRegistry, kText_Kamikaze_gotowards, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Kamikaze_aim, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Kamikaze_follow, &self->field_12C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Kamikaze_prepare, &self->field_1C4);
    exe::BotStateRegistry_Add(botStateRegistry, kText_Kamikaze_moveto, &self->field_F0);
    return self;
}

// 9AEEF0
BotTaskKamikaze* BotTaskKamikaze_Construct(BotTaskKamikaze* self, Object_6* object, s32 arg2) {
    exe::BotTask_ConstructBase(self, object, 12);
    auto* botApproachKamikaze = &self->field_3F8;
    exe::BotApproachKamikaze_Construct(botApproachKamikaze, object, arg2);
    auto* profile = self->field_3F8.profile.get();
    self->field_0 = game::exe::var::rdata::rdata_D1FD40;
    botApproachKamikaze->speedRatio24 = kTable_BotTaskKamikaze;
    self->field_3F8.field_DC.profileWord00 = kTable_BotTaskKamikaze_;
    BotStateFollow* botStateFollow{};
    if (!exe::Unit_IsSquadronFlightLeader(profile)) {
        botStateFollow = &self->field_3F8.field_12C;
    }
    else {
        botStateFollow = self->field_3F8.field_5D == 0 ? as<BotStateFollow>(&self->field_3F8.field_F0) : &self->field_3F8.field_25C;
    }
    self->botStateFollow_310.address = addressOf(botStateFollow);
    callVirtual(botStateFollow, 1 /* Provisional */);
    exe::BotApproach_BindToTask(botApproachKamikaze, self);
    return self;
}

// 9AEFC0
bool BotStateKamikazeGoTowards_ReadyForAim(BotStateKamikazeGoTowards* self) {
    if (self->field_1C == 0) return false;
    auto* child_4 = self->field_4.get();
    const float x_18 = self->field_18;
    if (!(child_4->field_48 + 2e+03f > x_18)) return false;
    if (!(child_4->field_3C > x_18)) {
        auto* child_42 = child_4->field_4.get();
        if (!callVirtual<bool>(child_42, 23, {23}) || child_42->field_C24 != 0 || !(self->field_20 > -self->field_4->field_40)) {
            return false;
        }
    }
    return true;
}

// 9AF060
s32 BotTaskKamikaze_CommandClass() {
    return s32(game::exe::var::ai::withValue2);
}

// 9AF080
s32 BotTaskKamikaze_Name() {
    return kText_Kamikaze;
}

// 9AF2F0
float BotTaskKamikaze_WaitValue(BotTaskKamikaze* self) {
    auto* botStateFollow = &self->field_3F8.field_12C;
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9AF310
void BotTaskKamikaze_UpdateState(BotTaskKamikaze* self, u32) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    auto* botStateFollow = &self->field_3F8.field_280;
    if (botStateFollow_310 != botStateFollow) {
        auto* botStateFollow2 = &self->field_3F8.field_25C;
        if (botStateFollow_310 != botStateFollow2 && botStateFollow_310 != &self->field_3F8.field_1C4) {
            if (self->field_3F8.field_5D == 0) {
                auto* child_80 = self->field_3F8.field_80.get();
                if (!child_80 || child_80->field_5D != 0 || (self->field_3F8.field_5C == 0 && self->field_3F8.precisionMul24->field_370 != 2)) {
                    if (!exe::Unit_IsSquadronFlightLeader(self->field_3F8.profile)) {
                        botStateFollow2 = &self->field_3F8.field_12C;
                    }
                    else if (self->field_3F8.field_5D == 0) botStateFollow2 = as<BotStateFollow>(&self->field_3F8.field_F0);
                }
            }
            auto* botStateFollow_3102 = self->botStateFollow_310.get();
            if (botStateFollow2 != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow2);
                callVirtual(botStateFollow2, 1 /* Provisional */);
            }
            return;
        }
    }
    if (self->field_3F8.field_5D == 0) {
        auto* child_802 = self->field_3F8.field_80.get();
        if (!child_802 || child_802->field_5D != 0 || (self->field_3F8.field_5C == 0 && self->field_3F8.precisionMul24->field_370 != 2)) {
            BotStateFollow* botStateFollow3{};
            if (!exe::Unit_IsSquadronFlightLeader(self->field_3F8.profile)) {
                botStateFollow3 = &self->field_3F8.field_12C;
            }
            else {
                botStateFollow3 = self->field_3F8.field_5D == 0 ? as<BotStateFollow>(&self->field_3F8.field_F0) : &self->field_3F8.field_25C;
            }
            auto* botStateFollow_3103 = self->botStateFollow_310.get();
            if (botStateFollow3 != botStateFollow_3103) {
                if (botStateFollow_3103) callVirtual(botStateFollow_3103, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow3);
                callVirtual(botStateFollow3, 1 /* Provisional */);
            }
            return;
        }
    }
    auto* botStateFollow4 = &self->field_3F8.field_25C;
    if (botStateFollow_310 == botStateFollow4 && exe::BotStateKamikazeGoTowards_ReadyForAim(botStateFollow4)) {
        exe::BotTaskKamikaze_SetState(self, botStateFollow);
    }
}

// 9AF480
void BotTaskKamikaze_UpdateCruiseProfile(BotTaskKamikaze* self) {
    exe::BotTask_UpdateCruiseProfileBase();
    auto* object = as<Object_14>(self->field_3F8.precisionMul24->items_37C);
    if (object->field_11 == 0) {
        if (0.0f > object->field_4 && object->field_2D == 0) {
            const float planarDist54 = self->field_3F8.planarDist54;
            object->field_31 = 1;
            object->field_18 = planarDist54;
        }
        object->field_2D = 0;
    }
    auto* object2 = as<Object_14>(self->field_3F8.precisionMul24->items_37C);
    if (object2->field_10 == 0) {
        if (0.0f > object2->field_0 && object2->field_2E == 0) {
            const float eta60 = self->field_3F8.eta60;
            object2->field_31 = 1;
            object2->field_1C = eta60;
        }
        object2->field_2E = 0;
    }
    auto* botApproachKamikaze = &self->field_3F8;
    exe::BotApproachKamikaze_RedrawAltitudes(botApproachKamikaze);
    exe::BotApproachKamikaze_Update(botApproachKamikaze, 0);
    exe::BotTask_AbandonIfStale(self);
}

// 9AF510
s32 BotTaskKamikaze_Arm(BotTaskKamikaze* self, float x1) {
    exe::BotApproachKamikaze_Update(&self->field_3F8, x1);
    exe::BotTaskKamikaze_UpdateState(self, x1);
    callVirtual(self->botStateFollow_310.get(), 3 /* Tick */, {x1});
    const s32 value_58 = self->field_3F8.field_58;
    self->field_2E4 = value_58;
    return value_58;
}

// 9AF560
s32 BotTaskKamikaze_CommandStillValid(BotTaskKamikaze* self) {
    auto* precisionMul24 = self->field_3F8.precisionMul24.get();
    if (!precisionMul24) return 2;
    auto* result = callVirtual<WeaponDirector*>(precisionMul24, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::withValue2 || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        auto* resolveObject = as<Object_12>(::weapons::director::activeTarget(result).resolve());
        auto* child_80 = self->field_3F8.field_80.get();
        if (!child_80 || resolveObject == child_80) return 1;
    }
    return 0;
}

// 9AF670
s32 BotTaskKamikaze_Describe(BotTaskKamikaze* self, s32 arg1) {
    Object_17 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_3F8.field_DC, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTask_MakeDropKamikazeFromBag), "auto_ai", "BotTask_MakeDropKamikazeFromBag", GAME_STDCALL(BotTask_MakeDropKamikazeFromBag)},
    {EXE_ROW(fn::other::BSP_BotApproachKamikaze_Construct), "auto_ai", "BotApproachKamikaze_Construct", GAME_MEMBER(BotApproachKamikaze_Construct)},
    {EXE_ROW(fn::ai::BSP_BotTaskKamikaze_Construct), "auto_ai", "BotTaskKamikaze_Construct", GAME_MEMBER(BotTaskKamikaze_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateKamikazeGoTowards_ReadyForAim), "auto_ai", "BotStateKamikazeGoTowards_ReadyForAim", GAME_MEMBER(BotStateKamikazeGoTowards_ReadyForAim)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_CommandClass), "auto_ai", "BotTaskKamikaze_CommandClass", GAME_STDCALL(BotTaskKamikaze_CommandClass)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_Name), "auto_ai", "BotTaskKamikaze_Name", GAME_STDCALL(BotTaskKamikaze_Name)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_WaitValue), "auto_ai", "BotTaskKamikaze_WaitValue", GAME_MEMBER(BotTaskKamikaze_WaitValue)},
    {EXE_ROW(fn::ai::BSP_BotTaskKamikaze_UpdateState), "auto_ai", "BotTaskKamikaze_UpdateState", GAME_MEMBER(BotTaskKamikaze_UpdateState)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_UpdateCruiseProfile), "auto_ai", "BotTaskKamikaze_UpdateCruiseProfile", GAME_MEMBER(BotTaskKamikaze_UpdateCruiseProfile)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_Arm), "auto_ai", "BotTaskKamikaze_Arm", GAME_MEMBER(BotTaskKamikaze_Arm)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_CommandStillValid), "auto_ai", "BotTaskKamikaze_CommandStillValid", GAME_MEMBER(BotTaskKamikaze_CommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_Describe), "auto_ai", "BotTaskKamikaze_Describe", GAME_MEMBER(BotTaskKamikaze_Describe)},
};
extern "C" const x32::Fn k3a_009AED20 = GAME_MEMBER(BotApproachKamikaze_Construct); extern "C" void k3_009AED20(x32::Cpu& c) { k3a_009AED20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AEFC0 = GAME_MEMBER(BotStateKamikazeGoTowards_ReadyForAim); extern "C" void k3_009AEFC0(x32::Cpu& c) { k3a_009AEFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AEEF0 = GAME_MEMBER(BotTaskKamikaze_Construct); extern "C" void k3_009AEEF0(x32::Cpu& c) { k3a_009AEEF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AF310 = GAME_MEMBER(BotTaskKamikaze_UpdateState); extern "C" void k3_009AF310(x32::Cpu& c) { k3a_009AF310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
