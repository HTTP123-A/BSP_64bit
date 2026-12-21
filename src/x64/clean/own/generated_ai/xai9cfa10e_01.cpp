// xai9cfa10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9cfa10e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9cfa10e {
namespace {
// 9CFA10
// to be polished: plain form, because: plain form asked for
void enter_9CFA10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::AI::fn_99B6E0, game::exe::fn::render::BSP_BotTaskTakeoff_DebugDraw + 0x8);
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0xBF4);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = word4;
    if (zero) goto at9CFA2E;
    { leaveTo(c, entry, game::exe::fn::render::BSP_AirOpsHolder_DebugDrawRunwayDistances); return; }  // AirOpsHolder_DebugDrawRunwayDistances
at9CFA2E:
    c.esp = entry + 4; return;
}

// 9CFA40
float BotTaskTakeoff_WaitValue(TakeoffTask* self) {
    auto* child_404 = self->field_404.get();
    if (child_404 && child_404->field_3D0.get() != self->field_3FC.get()) return 0.0f;
    return -1.0f;
}

// 9CFA60
BotTaskTakeoff* function_9CFA60(TakeoffTask* self, u32 arg1) {
    auto* botTaskTakeoff = as<BotTaskTakeoff>(advance(self, -1016));
    exe::BotTaskTakeoff_DestructBody(botTaskTakeoff);
    if (arg1 & 1) exe::free(botTaskTakeoff);
    return botTaskTakeoff;
}

// 9CFA80
// The height the climb may not go below: above the ground here, and never under a height of its own. A first order "move" to the place the squadron starts from is done already
void TakeoffTask_UpdateAltitudeFloor(TakeoffApproach* self, float) {
    auto* unit = self->unit_4.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    const float x_30 = self->field_30;
    const float ground = exe::AvoidZoneLayer_SampleBilinear(self->squadron_C->field_350, unit->field_FC.x, unit->field_FC.z) + x_30;
    const float least = x_30 + self->field_34;
    self->field_2C = least > ground ? least : ground;
    auto* director = callVirtual<WeaponDirector*>(self->squadron_C.get(), 69);
    if (!director) return;
    const auto& first = ::weapons::director::ordersOf(director).slots[0];
    if (first.order.address != game::exe::var::ai::moveOrder) return;
    const u32 target = first.target.found().address;
    if (target != 0 && target == self->squadron_C->field_404) exe::WeaponDirector_EndCommand(director, game::exe::var::ai::moveOrder, 0);
}

// 9CFDD0
// to polish: 2 places without a name
s32 BotTaskTakeoff_Describe(TakeoffTask* self, s32 arg1) {
    Object_6 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_434, self->field_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    auto* child_3FC = self->field_3FC.get();
    local.field_18 = 15u;
    local.field_14 = 0;
    part<u8>(local.field_4, 0) = 0;
    const float result = callVirtualFloat(child_3FC, 14);
    struct { Object_7 part; u8 rest[255]; } local2_{};
    Object_7& local2 = local2_.part;
    exe::FormatString256(&local2, kText_spd_f, lowWord(result), highWord(result));
    auto* object = &local2;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (object->field_0 == 0) {
            exe::STL_String_AppendPtrCount(arg1, &local2, s32(addressOf(object2) - addressOf(advance(&local2, 1))));
            return arg1;
        }
        object = object2;
    }
}

// 9CFEE0
void BotTaskTakeoff_DestructBody(BotTaskTakeoff* self) {
    auto* botTaskTakeoff = !self ? nullptr : advance(self, 1016);
    exe::BotTaskTakeoff_DestructApproachBlock(botTaskTakeoff);
    exe::BotTask_DestructBase(self);
}

// 9D0160
void BotApproachTorpedo_SeedRunTime(BotApproachTorpedo* self) {
    float dropFallTime = exe::Weapon_DropFallTime(self->weapon_4, self->field_78 + self->field_74);
    const float x_70 = self->field_70;
    const float torpedoRunValue = exe::WeaponController_TorpedoRunValue(self->weapon_4);
    const float x_702 = self->field_70;
    const float x = (x_702 - torpedoRunValue) / 8e+01f;
    const float x2 = (x_702 + torpedoRunValue) * 0.5f * x;
    const float x3 = self->field_7C - (x_70 * dropFallTime + x2);
    if (x3 >= 0.0f) {
        if (x2 > x3) {
            dropFallTime += x * x3 / x2;
        }
        else {
            dropFallTime = dropFallTime + x + (x3 - x2) / torpedoRunValue;
        }
    }
    const float x4 = self->field_9C + dropFallTime;
    if (!(0.0f > x4)) {
        self->field_98 = x4;
        return;
    }
    self->field_98 = 0.0f;
}

// 9D02A0
void BotApproachTorpedo_RedrawAimError(BotApproachTorpedo* self) {
    auto* child_14 = self->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_1C, child_14->field_1C);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_20, child_14->field_20);
    Vec3 place{};
    place.x = uniformFloatRange;
    auto* botApproachTargetRef = &self->field_B4;
    place.z = uniformFloatRange2;
    place.y = 0.0f;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    const float x_24 = self->field_14->field_24;
    botApproachTargetRef->field_50 = x_24;
    botApproachTargetRef->field_4C = x_24;
    botApproachTargetRef->field_48 = x_24;
    botApproachTargetRef->field_41 = 1;
    auto* child_142 = self->field_14.get();
    self->field_9C = exe::Random_UniformFloatRange(1, -0.0f - child_142->field_18, child_142->field_18);
}

// 9D0380
BotApproachTorpedo* BotApproachTorpedo_Reset(BotApproachTorpedo* self, s32 arg1, s32 arg2) {
    Object_11 local{};
    local.botApproachTorpedo_8.address = addressOf(self);
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, arg1, singleton->field_440);
    self->field_0 = kTable_BotApproachTorpedo;
    self->field_2C = 0;
    self->field_58 = 36;
    self->field_5C = float(0.0);
    const double minTorpedoBulletDC = exe::WeaponController_MinTorpedoBulletDC(self->weapon_4);
    auto* child_8 = self->field_8.get();
    local.field_0 = float(minTorpedoBulletDC * 0.75);
    double value_18C = child_8->field_18C;
    if (!(local.field_0 > value_18C)) value_18C = local.field_0;
    const double uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.9f)), s32(floatBits(1.1f)));
    auto* child_14 = self->field_14.get();
    self->field_70 = float(uniformFloatRange * value_18C);
    self->field_74 = float(67.0);
    const double uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, 0.25f);
    auto* child_142 = self->field_14.get();
    auto* child_82 = self->field_8.get();
    self->field_78 = float(uniformFloatRange2 * child_14->field_0);
    const double value_24 = self->field_24;
    self->field_7C = float(child_142->field_4 * value_24);
    self->field_80 = float(value_24 * child_142->field_8);
    self->field_84 = child_142->field_C;
    const double uniformFloatRange3 = exe::Random_UniformFloatRange(1, 1.25f, 1.5f);
    const double value = uniformFloatRange3 * child_82->field_268;
    self->field_94 = float(0.0);
    self->field_9C = float(0.0);
    self->field_A0 = float(10.0);
    const double value2 = float(value + self->field_80);
    self->field_A4 = 255;
    self->field_88 = float(value2);
    self->field_A8 = 0;
    self->field_A9 = 0;
    self->field_AA = 1;
    const double value3 = float(value2 * 1.2999999523162842);
    self->field_8C = float(value3);
    self->field_90 = float(value3);
    self->field_AC = float(999999.0);
    self->field_B0 = float(999999.0);
    exe::BotApproachTargetRef_Construct(&self->field_B4, arg2);
    self->field_128 = float(1.0);
    self->field_12C = float(-exe::Random_UniformFloatRange(1, 0, 1.0f));
    const double value_7C = self->field_7C;
    self->field_130 = 0;
    self->field_131 = 0;
    self->field_134 = float(3600.0);
    const double uniformFloatRange4 = exe::Random_UniformFloatRange(1, -0x42333333, 0.5f);
    self->field_7C = float(value_7C + (self->field_80 - value_7C) * uniformFloatRange4);
    at<double>(&local, 0) = self->field_80;
    const double uniformFloatRange5 = exe::Random_UniformFloatRange(1, -0x42333333, 0.5f);
    const double value4 = at<double>(&local, 0);
    self->field_80 = float(value4 - (value4 - self->field_7C) * uniformFloatRange5);
    exe::BotApproachTorpedo_RedrawAimError(self);
    exe::BotApproachTorpedo_SeedRunTime(self);
    self->field_30 = game::exe::var::data::data_1010101;
    self->field_34 = game::exe::var::data::data_1010101;
    self->field_38 = game::exe::var::data::data_1010101;
    self->field_3C = game::exe::var::data::data_1010101;
    self->field_40 = game::exe::var::data::data_1010101;
    self->field_44 = game::exe::var::data::data_1010101;
    self->field_48 = game::exe::var::data::data_1010101;
    self->field_4C = game::exe::var::data::data_1010101;
    self->field_50 = game::exe::var::data::data_1010101;
    self->field_54 = 1;
    return self;
}

// 9D0670
Vec3* BotApproachTorpedo_GetAimPoint(BotTaskTorpedo* self, Vec3* to) {
    to->x = self->field_D0;
    to->y = self->field_D4;
    to->z = self->field_D8;
    return to;
}

// 9D06D0
BotStateTorpedoAttackRun* BotStateTorpedoAttackRun_Construct(BotStateTorpedoAttackRun* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateTorpedoAttackRun;
    self->field_18 = 1.0f;
    self->field_1C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_20 = 0.0f;
    return self;
}

// 9D0B20
void BotStateFollow_DestructBody4(BotStateFollow* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// ---- functions whose arguments come in registers
void enter_9D0B20(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateFollow_DestructBody4(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_BotTaskTakeoff_DebugDraw), "auto_ai", "BotTaskTakeoff_DebugDraw", enter_9CFA10},
    {EXE_ROW(fn::ai::BotTaskTakeoff_WaitValue), "auto_ai", "BotTaskTakeoff_WaitValue", GAME_MEMBER(BotTaskTakeoff_WaitValue)},
    {EXE_ROW(fn::ai::function_9CFA60), "auto_ai", "function_9CFA60", GAME_MEMBER(function_9CFA60)},
    {EXE_ROW(fn::planes::BSP_TakeoffTask_UpdateAltitudeFloor), "auto_ai", "TakeoffTask_UpdateAltitudeFloor", GAME_MEMBER(TakeoffTask_UpdateAltitudeFloor)},
    {EXE_ROW(fn::ai::BotTaskTakeoff_Describe), "auto_ai", "BotTaskTakeoff_Describe", GAME_MEMBER(BotTaskTakeoff_Describe)},
    {EXE_ROW(fn::planes::BSP_BotTaskTakeoff_DestructBody), "auto_ai", "BotTaskTakeoff_DestructBody", GAME_MEMBER(BotTaskTakeoff_DestructBody)},
    {EXE_ROW(fn::weapons::BSP_BotApproachTorpedo_SeedRunTime), "auto_ai", "BotApproachTorpedo_SeedRunTime", GAME_MEMBER(BotApproachTorpedo_SeedRunTime)},
    {EXE_ROW(fn::render::BSP_BotApproachTorpedo_RedrawAimError), "auto_ai", "BotApproachTorpedo_RedrawAimError", GAME_MEMBER(BotApproachTorpedo_RedrawAimError)},
    {EXE_ROW(fn::weapons::BSP_BotApproachTorpedo_Reset), "auto_ai", "BotApproachTorpedo_Reset", GAME_MEMBER(BotApproachTorpedo_Reset)},
    {EXE_ROW(fn::ai::BotApproachTorpedo_GetAimPoint), "auto_ai", "BotApproachTorpedo_GetAimPoint", GAME_MEMBER(BotApproachTorpedo_GetAimPoint)},
    {EXE_ROW(fn::weapons::BSP_BotStateTorpedoAttackRun_Construct), "auto_ai", "BotStateTorpedoAttackRun_Construct", GAME_MEMBER(BotStateTorpedoAttackRun_Construct)},
    {s32(game::exe::fn::other::BSP_BotStateFollow_DestructBody4), "auto_ai", "BotStateFollow_DestructBody4", enter_9D0B20},
};
extern "C" const x32::Fn k3a_009CFEE0 = GAME_MEMBER(BotTaskTakeoff_DestructBody); extern "C" void k3_009CFEE0(x32::Cpu& c) { k3a_009CFEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D0160 = GAME_MEMBER(BotApproachTorpedo_SeedRunTime); extern "C" void k3_009D0160(x32::Cpu& c) { k3a_009D0160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D02A0 = GAME_MEMBER(BotApproachTorpedo_RedrawAimError); extern "C" void k3_009D02A0(x32::Cpu& c) { k3a_009D02A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D0380 = GAME_MEMBER(BotApproachTorpedo_Reset); extern "C" void k3_009D0380(x32::Cpu& c) { k3a_009D0380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D06D0 = GAME_MEMBER(BotStateTorpedoAttackRun_Construct); extern "C" void k3_009D06D0(x32::Cpu& c) { k3a_009D06D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
