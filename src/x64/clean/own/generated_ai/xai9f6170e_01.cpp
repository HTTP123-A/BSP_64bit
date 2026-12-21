// xai9f6170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/weapons/director/state/target_search.h"
#include "xai9f6170e_calls.h"
#include "own/ai/bot_aim.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9f6170e {
namespace {
// 9F6170
WeaponDirectorAutoTarget* function_9F6170(WeaponDirectorAutoTarget* self, u32 arg1) {
    ::weapons::director::endTargetSearch(self);
    self->vtable00 = kTable_WeaponDirectorAutoTarget;
    const s32 search = self->search;
    if (search != 0) exe::free(search);
    self->search = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->vtable00 = kTable_AutoTargetBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F65B0
void AutoTarget_PushPriorityEntry(AutoTarget* self, s32 arg1, s32 arg2) {
    Object_3 local{};
    local.field_0 = u8(arg1);
    local.field_4 = arg2;
    exe::function_9F6520(self, &local);
}

// 9F6B10
float AutoTargetFilter_DefaultScore(u32) {
    return 0.0f;
}

// 9F6B80
CG* function_9F6B80(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F9770
s32 Ai_AttackClassWeightSlot(SquadronAutoTarget* self, Object_6* object, s32 arg2) {
    if (!object) return 0;
    if (callVirtual<s32>(object, 80) != 0) {
        auto* result = callVirtual<Object_7*>(object, 80);
        if (result->field_1D4 != 0) return 0;
    }
    const s32 chooseAttackCommand = exe::Unit_ChooseAttackCommand(self->field_4->unit_8, object, arg2, 1);
    if (chooseAttackCommand == game::exe::var::ai::cmdBombDive) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 36, object);
    if (chooseAttackCommand == game::exe::var::ai::cmdBomb) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 20, object);
    if (chooseAttackCommand == game::exe::var::ai::withValue) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 52, object);
    if (chooseAttackCommand == game::exe::var::ai::captureAttack) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 4, object);
    if (chooseAttackCommand == game::exe::var::ai::withValue2) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 100, object);
    if (chooseAttackCommand == game::exe::var::ai::cmdBombKamikaze) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 100, object);
    if (chooseAttackCommand == game::exe::var::ai::withValue3) return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 116, object);
    if (chooseAttackCommand != game::exe::var::ai::land && chooseAttackCommand != game::exe::var::script::setTurnsValue) return 0;
    if (!callVirtual<bool>(self->field_4->unit_8->planes.get(), 23, {19}) && !exe::Unit_IsClass17WithFlag824(self->field_4->unit_8->planes)) {
        return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 84, object);
    }
    return exe::function_9F7B00(exe::GameSingleton_00f8a71c_GetOrCreate(0) + 68, object);
}

// 9F9980
void BotApproach_BindToTask(BotApproach* self, s32 arg1) {
    const s32 value = arg1 == 0 ? 0 : arg1 + 4;
    self->field_18 = value;
    self->field_1C = arg1 + 788;
    self->field_20 = arg1 + 908;
}

// 9F9A70
void BotPathLegLock_ResetSingleton(BotPathLegLock* self) {
    g_F8A724 = 0;
    self->vtable00 = kText_A;
}

// 9F9CE0
BotApproach* BotApproach_ConstructSpeedReference(BotApproach* self, Object_12* object, float x2) {
    self->field_0 = kTable_BotApproach;
    self->field_4.address = addressOf(object);
    self->field_8.address = object->field_538.address;
    self->field_C = object->field_9D4;
    self->field_10.address = object->field_DF4.address;
    const s32 value = object->field_DF4->field_34 * 584 + g_F8A30C + 12;
    self->field_14 = value;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    float x = object->field_538->field_188 / x2;
    if (!(x > 1.0f)) x = 1.0f;
    self->field_24 = x;
    self->field_28 = -1.0f;
    return self;
}

// 9F9D80
s32 function_9F9D80(s32 arg1) {
    return arg1;
}

// 9FA260
void BotApproachTargetRef_PickBodyFrameAimOffset(BotApproachTargetRef* self) {
    auto* child_18 = self->field_18.get();
    if (child_18) {
        const s32 value_68 = self->field_68;
        const s32 value_64 = self->field_64;
        void* p = &self->field_48;
        u32 local[3]{};
        auto* result = callVirtual<Vec3*>(child_18, 64, {local, p, &self->field_54, value_64, value_68, self->field_6C, self->field_70});
        auto& aim = ai::aimOf(self);
        aim.offsetX = aim.errorX + result->x;
        aim.offsetY = aim.errorY + result->y;
        aim.offsetZ = aim.errorZ + result->z;
        aim.write(self);
    }
    self->field_41 = 0;
}

// 9FA2E0
Vec3* BotApproachTargetRef_GetTargetVelocity(BotApproachTargetRef* self, Vec3* self2) {
    auto* child_18 = self->field_18.get();
    if (!child_18) {
        self2->x = g_F87574;
        self2->y = g_F87578;
        self2->z = g_F8757C;
        return self2;
    }
    if (!self->field_14) {
        callVirtual(child_18, 13, {self2});
        return self2;
    }
    callVirtual(self->field_14.get(), 13, {self2});
    return self2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9F6170), "auto_ai", "function_9F6170", GAME_MEMBER(function_9F6170)},
    {EXE_ROW(fn::ai::AutoTarget_PushPriorityEntry), "auto_ai", "AutoTarget_PushPriorityEntry", GAME_MEMBER(AutoTarget_PushPriorityEntry)},
    {EXE_ROW(fn::ai::AutoTargetFilter_DefaultScore), "auto_ai", "AutoTargetFilter_DefaultScore", GAME_STDCALL(AutoTargetFilter_DefaultScore)},
    {EXE_ROW(fn::ai::function_9F6B80), "auto_ai", "function_9F6B80", GAME_MEMBER(function_9F6B80)},
    {EXE_ROW(fn::ai::Ai_AttackClassWeightSlot), "auto_ai", "Ai_AttackClassWeightSlot", GAME_MEMBER(Ai_AttackClassWeightSlot)},
    {EXE_ROW(fn::ai::BSP_BotApproach_BindToTask), "auto_ai", "BotApproach_BindToTask", GAME_MEMBER(BotApproach_BindToTask)},
    {EXE_ROW(fn::ai::BotPathLegLock_ResetSingleton), "auto_ai", "BotPathLegLock_ResetSingleton", GAME_MEMBER(BotPathLegLock_ResetSingleton)},
    {EXE_ROW(fn::other::BSP_BotApproach_ConstructSpeedReference), "auto_ai", "BotApproach_ConstructSpeedReference", GAME_MEMBER(BotApproach_ConstructSpeedReference)},
    {EXE_ROW(fn::ai::function_9F9D80), "auto_ai", "function_9F9D80", GAME_STDCALL(function_9F9D80)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset), "auto_ai", "BotApproachTargetRef_PickBodyFrameAimOffset", GAME_MEMBER(BotApproachTargetRef_PickBodyFrameAimOffset)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_GetTargetVelocity), "auto_ai", "BotApproachTargetRef_GetTargetVelocity", GAME_MEMBER(BotApproachTargetRef_GetTargetVelocity)},
};
extern "C" const x32::Fn k3a_009F9CE0 = GAME_MEMBER(BotApproach_ConstructSpeedReference); extern "C" void k3_009F9CE0(x32::Cpu& c) { k3a_009F9CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FA260 = GAME_MEMBER(BotApproachTargetRef_PickBodyFrameAimOffset); extern "C" void k3_009FA260(x32::Cpu& c) { k3a_009FA260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F9980 = GAME_MEMBER(BotApproach_BindToTask); extern "C" void k3_009F9980(x32::Cpu& c) { k3a_009F9980(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
