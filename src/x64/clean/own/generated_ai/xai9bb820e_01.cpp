// xai9bb820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bb820e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bb820e {
namespace {
// 9BB820
s32 function_9BB820() {
    return 0xf8a488;
}

// 9BB830
s32 BotTaskBarrelRoll_GetName() {
    return kText_barrelroll;
}

// 9BB850
BotTaskBarrelRoll* BotTaskBarrelRoll_ConstructFromStream(BotTaskBarrelRoll* self, s32 arg1, Object_2* object) {
    exe::BotTaskPullUp_ConstructFromStream(self, arg1, object);
    self->field_0 = kTable_BotTaskBarrelRoll;
    callVirtual(object, 4, {0, kText_barrelRollSpeed, 2, &self->field_408});
    callVirtual(object, 4, {0, kText_started, 3, &self->field_404});
    return self;
}

// 9BB910
BotTaskFlikFlak* BotTaskFlikFlak_Construct(BotTaskFlikFlak* self, BotTask* botTask, s32 arg2) {
    exe::BotTask_ConstructBase(self, botTask, 15);
    self->field_3F8 = arg2;
    self->field_0 = kTable_BotTaskFlikFlak;
    s32 value{};
    if (exe::Random_UniformFloatRange(1, 0, 1.0f) > 0.5f) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_400 = u8(value);
    self->field_3FC = 0.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_3FC = uniformFloatRange + 2.0f + self->field_3FC;
    return self;
}

// 9BB9D0
s32 BotTaskFlikFlak_Slot5C() {
    return 0xf8a4c8;
}

// 9BBA10
BotTaskFlikFlak* BotTaskFlikFlak_ConstructFromStream(BotTaskFlikFlak* self, s32 arg1, Object_5* object) {
    exe::BotTaskConditioned_ConstructFromStream(self, arg1, object);
    self->field_0 = kTable_BotTaskFlikFlak;
    callVirtual(object, 4, {0, kText_left, 3, &self->field_400});
    callVirtual(object, 4, {0, kText_timer, 2, &self->field_3FC});
    return self;
}

// 9BBBB0
s32 BotTaskSplitS_GetRobotsRow() {
    return 0xf8a498;
}

// 9BBBE0
s32 BotTaskSplitS_GetName() {
    return kText_split_s;
}

// 9BBC00
BotTaskSplitS* BotTaskSplitS_ConstructFromStream(BotTaskSplitS* self, s32 arg1, Object_7* object) {
    Ref<Object_7> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    exe::BotTask_ConstructBaseFromStream(self, arg1, local2, 15);
    self->field_0 = kTable_BotTaskSplitS;
    callVirtual(local2, 4, {0, kText_stage, 1, &local});
    self->field_3F8.address = local.address;
    callVirtual(local2, 4, {0, kText_sign, 2, &self->field_3FC});
    callVirtual(local2, 4, {0, kText_spd, 2, &self->field_400});
    return self;
}

// 9BBCF0
s32 function_9BBCF0(BotTaskRocket* self, Object_9* object) {
    exe::BotTask_SaveBase(self, object);
    callVirtual(object, 3, {0, kText_stage, 1, self->field_3F8});
    callVirtual(object, 3, {0, kText_sign, 2, self->field_3FC});
    return callVirtual<s32>(object, 3, {0, kText_spd, 2, self->field_400});
}

// 9BC030
BotTaskPullUp* BotTask_MakeTightTurn(BotTask* self, s32 extra, s32 arg1) {
    auto* allocate2 = as<BotTaskPullUp>(allocate(1036u));
    if (!allocate2) return nullptr;
    exe::BotTaskPullUp_Construct(allocate2, self, extra);
    allocate2->field_408 = u8(arg1);
    allocate2->field_0 = kTable_BotTaskTightTurn;
    allocate2->field_404 = 1;
    return allocate2;
}

// 9BC0A0
BotTaskFlikFlak* BotTask_MakeFlikFlak(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskFlikFlak>(allocate(1028u));
    if (!allocate2) return nullptr;
    return exe::BotTaskFlikFlak_Construct(allocate2, self, extra);
}

x32::Rep rows[] = {
    {0x9BB820, "auto_ai", "function_9BB820", GAME_STDCALL(function_9BB820)},
    {0x9BB830, "auto_ai", "BotTaskBarrelRoll_GetName", GAME_STDCALL(BotTaskBarrelRoll_GetName)},
    {0x9BB850, "auto_ai", "BotTaskBarrelRoll_ConstructFromStream", GAME_MEMBER(BotTaskBarrelRoll_ConstructFromStream)},
    {0x9BB910, "auto_ai", "BotTaskFlikFlak_Construct", GAME_MEMBER(BotTaskFlikFlak_Construct)},
    {0x9BB9D0, "auto_ai", "BotTaskFlikFlak_Slot5C", GAME_STDCALL(BotTaskFlikFlak_Slot5C)},
    {0x9BBA10, "auto_ai", "BotTaskFlikFlak_ConstructFromStream", GAME_MEMBER(BotTaskFlikFlak_ConstructFromStream)},
    {0x9BBBB0, "auto_ai", "BotTaskSplitS_GetRobotsRow", GAME_STDCALL(BotTaskSplitS_GetRobotsRow)},
    {0x9BBBE0, "auto_ai", "BotTaskSplitS_GetName", GAME_STDCALL(BotTaskSplitS_GetName)},
    {0x9BBC00, "auto_ai", "BotTaskSplitS_ConstructFromStream", GAME_MEMBER(BotTaskSplitS_ConstructFromStream)},
    {0x9BBCF0, "auto_ai", "function_9BBCF0", GAME_MEMBER(function_9BBCF0)},
    {0x9BC030, "auto_ai", "BotTask_MakeTightTurn", GAME_REGISTERS(BotTask_MakeTightTurn)},
    {0x9BC0A0, "auto_ai", "BotTask_MakeFlikFlak", GAME_REGISTERS(BotTask_MakeFlikFlak)},
};
extern "C" const x32::Fn k3a_009BB850 = GAME_MEMBER(BotTaskBarrelRoll_ConstructFromStream); extern "C" void k3_009BB850(x32::Cpu& c) { k3a_009BB850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BB910 = GAME_MEMBER(BotTaskFlikFlak_Construct); extern "C" void k3_009BB910(x32::Cpu& c) { k3a_009BB910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BBA10 = GAME_MEMBER(BotTaskFlikFlak_ConstructFromStream); extern "C" void k3_009BBA10(x32::Cpu& c) { k3a_009BBA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BBC00 = GAME_MEMBER(BotTaskSplitS_ConstructFromStream); extern "C" void k3_009BBC00(x32::Cpu& c) { k3a_009BBC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BC030 = GAME_REGISTERS(BotTask_MakeTightTurn); extern "C" void k3_009BC030(x32::Cpu& c) { k3a_009BC030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BC0A0 = GAME_REGISTERS(BotTask_MakeFlikFlak); extern "C" void k3_009BC0A0(x32::Cpu& c) { k3a_009BC0A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
