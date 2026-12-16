// xai9ba9e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ba9e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ba9e0e {
namespace {
// 9BA9E0
s32 BotTaskImmelmann_Save(BotTaskImmelmann* self, Object_2* object) {
    exe::BotTask_SaveBase(self, object);
    return callVirtual<s32>(object, 3, {0, kText_stage, 1, self->field_3F8});
}

// 9BAA70
s32 BotTaskGainAltitude_FactoryRecord() {
    return s32(game::exe::var::data::data_F8A4D8);
}

// 9BAA90
s32 Gainaltitude_GetTypeName() {
    return kText_gainaltitude;
}

// 9BAAB0
BotTaskGainAltitude* BotTaskGainAltitude_ConstructFromStream(BotTaskGainAltitude* self, s32 arg1, Object_4* object) {
    Ref<Object_4> local2{};
    local2.address = addressOf(object);
    auto* local22 = local2.get();
    exe::BotTask_ConstructBaseFromStream(self, arg1, local22, 15);
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local2.address = addressOf(&local);
    self->field_0 = kTable_BotTaskGainAltitude;
    callVirtual(local22, 4, {0, kText_target, 4, &local2});
    self->field_3F8.address = local2.address;
    callVirtual(local22, 4, {0, kText_alt, 2, &self->field_3FC});
    return self;
}

// 9BAB70
s32 BotTaskGainAltitude_Save(BotTaskGainAltitude* self, Object_2* object) {
    exe::BotTask_SaveBase(self, object);
    callVirtual(object, 3, {0, kText_target, 4, self->field_3F8});
    return callVirtual<s32>(object, 3, {0, kText_alt, 2, self->field_3FC});
}

// 9BAC20
s32 BotTaskStop_FactoryRecord() {
    return s32(game::exe::var::data::data_F8A4F8);
}

// 9BAC30
void function_9BAC30(BotTaskRocket* self, Object_2* object) {
    exe::BotTask_SaveBase(self, object);
}

// 9BADB0
BotTask* BotTask_MakeStop(BotTask* self) {
    auto* allocate2 = as<BotTask>(allocate(1016u));
    if (!allocate2) return nullptr;
    exe::BotTask_ConstructBase(allocate2, self, 15);
    allocate2->kind = kTable_BotTask;
    return allocate2;
}

// 9BAE10
BotTaskGainAltitude* BotTaskGainAltitudeFactory_Create(s32 arg1, Object_4* object) {
    auto* allocate2 = as<BotTaskGainAltitude>(allocate(1024u));
    if (!allocate2) return nullptr;
    return exe::BotTaskGainAltitude_ConstructFromStream(allocate2, arg1, object);
}

// 9BAE80
s32 BotTaskImmelmannFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskImmelmann>(allocate(1020u));
    if (!allocate2) return 0;
    return exe::BotTaskImmelmann_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BAEF0
BotTask* BotTaskStopFactory_Create(s32 arg1, Object_4* object) {
    auto* allocate2 = as<BotTask>(allocate(1016u));
    if (!allocate2) return nullptr;
    exe::BotTask_ConstructBaseFromStream(allocate2, arg1, object, 15);
    allocate2->kind = kTable_BotTask;
    return allocate2;
}

// 9BAF60
void BotTaskConditioned_DestructBody(BotTaskConditioned* self) {
    self->field_0 = kTable_BotTaskConditioned;
    auto* child_3F8 = self->field_3F8.get();
    if (child_3F8) callVirtual(child_3F8, 1, {1});
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskImmelmann_Save), "auto_ai", "BotTaskImmelmann_Save", GAME_MEMBER(BotTaskImmelmann_Save)},
    {EXE_ROW(fn::ai::BotTaskGainAltitude_FactoryRecord), "auto_ai", "BotTaskGainAltitude_FactoryRecord", GAME_STDCALL(BotTaskGainAltitude_FactoryRecord)},
    {EXE_ROW(fn::ai::Gainaltitude_GetTypeName), "auto_ai", "Gainaltitude_GetTypeName", GAME_STDCALL(Gainaltitude_GetTypeName)},
    {EXE_ROW(fn::ai::BSP_BotTaskGainAltitude_ConstructFromStream), "auto_ai", "BotTaskGainAltitude_ConstructFromStream", GAME_MEMBER(BotTaskGainAltitude_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskGainAltitude_Save), "auto_ai", "BotTaskGainAltitude_Save", GAME_MEMBER(BotTaskGainAltitude_Save)},
    {EXE_ROW(fn::ai::BotTaskStop_FactoryRecord), "auto_ai", "BotTaskStop_FactoryRecord", GAME_STDCALL(BotTaskStop_FactoryRecord)},
    {EXE_ROW(fn::ai::function_9BAC30), "auto_ai", "function_9BAC30", GAME_MEMBER(function_9BAC30)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeStop), "auto_ai", "BotTask_MakeStop", GAME_MEMBER(BotTask_MakeStop)},
    {EXE_ROW(fn::ai::BotTaskGainAltitudeFactory_Create), "auto_ai", "BotTaskGainAltitudeFactory_Create", GAME_STDCALL(BotTaskGainAltitudeFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskImmelmannFactory_Create), "auto_ai", "BotTaskImmelmannFactory_Create", GAME_STDCALL(BotTaskImmelmannFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskStopFactory_Create), "auto_ai", "BotTaskStopFactory_Create", GAME_STDCALL(BotTaskStopFactory_Create)},
    {EXE_ROW(fn::ai::BSP_BotTaskConditioned_DestructBody), "auto_ai", "BotTaskConditioned_DestructBody", GAME_MEMBER(BotTaskConditioned_DestructBody)},
};
extern "C" const x32::Fn k3a_009BAAB0 = GAME_MEMBER(BotTaskGainAltitude_ConstructFromStream); extern "C" void k3_009BAAB0(x32::Cpu& c) { k3a_009BAAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BADB0 = GAME_MEMBER(BotTask_MakeStop); extern "C" void k3_009BADB0(x32::Cpu& c) { k3a_009BADB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BAF60 = GAME_MEMBER(BotTaskConditioned_DestructBody); extern "C" void k3_009BAF60(x32::Cpu& c) { k3a_009BAF60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
