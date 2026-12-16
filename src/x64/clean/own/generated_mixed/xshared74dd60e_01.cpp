// xshared74dd60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared74dd60e_calls.h"

namespace game::xshared74dd60e {
namespace {
// 74DD60
LandVehicle* function_74DD60(LandVehicle* self, s32 extra, u32 arg1) {
    auto* landVehicle = advance(self, -16);
    exe::LandVehicle_DestructBody(landVehicle, extra);
    if (arg1 & 1) exe::free(landVehicle);
    return landVehicle;
}

// 74DD70
LandVehicle* function_74DD70(LandVehicle* self, s32 extra, u32 arg1) {
    auto* landVehicle = advance(self, -36);
    exe::LandVehicle_DestructBody(landVehicle, extra);
    if (arg1 & 1) exe::free(landVehicle);
    return landVehicle;
}

// 74DD80
LandVehicle* function_74DD80(LandVehicle* self, s32 extra, u32 arg1) {
    auto* landVehicle = advance(self, -784);
    exe::LandVehicle_DestructBody(landVehicle, extra);
    if (arg1 & 1) exe::free(landVehicle);
    return landVehicle;
}

// 74DDD0
bool LandVehicle_VSlotB4(LandVehicle* self) {
    auto* object_3 = g_E188A8.get();
    return exe::function_8DDF00(object_3->items_21A4[object_3->field_18EC], self);
}

// 74DEB0
void LandVehicle_DestructBody(LandVehicle* self) {
    auto* liveEffectReferences = &self->field_72C;
    exe::LiveEffectReferences_Resize(liveEffectReferences, 0);
    exe::free(liveEffectReferences->field_0);
    exe::UnitGameObject_Destruct(self);
}

// 74EC00
UnitLeakManager* function_74EC00(UnitLeakManager* self, u32 arg1) {
    const s32 value_1C = self->field_1C;
    self->field_0 = kTable_UnitLeakManager;
    if (value_1C != 0) exe::free(value_1C);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    const s32 value_20 = self->field_20;
    if (value_20 != 0) exe::free(value_20);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7501B0
s32 function_7501B0(LineOfSightTrigger* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -48), arg1);
}

// 7512A0
void TRIV_body(TRIV* self) {
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
}

// 7518E0
s32 metric_int_data_write(Metric* self, s32 extra, s32 arg1) {
    return exe::function_A4D670(extra, arg1, self->field_4);
}

// 751930
s32 metric_bool_data_write(Metric* self, s32 extra, s32 arg1) {
    return exe::function_A4D670(extra, arg1, part<u8>(self->field_4, 0));
}

// 751960
MetricStringData* MetricStringData_ScalarDelete(MetricStringData* self, u32 arg1) {
    self->field_0 = kTable_MetricStringData;
    exe::function_A53210(&self->field_4);
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 7590A0
void* function_7590A0(SessionMessage* self) {
    return &self->field_12C;
}

// ---- functions whose arguments come in registers
void enter_74DD60(Cpu& c) { enterPrivate(c, 1, [&] { return function_74DD60(incoming<LandVehicle*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_74DD70(Cpu& c) { enterPrivate(c, 1, [&] { return function_74DD70(incoming<LandVehicle*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_74DD80(Cpu& c) { enterPrivate(c, 1, [&] { return function_74DD80(incoming<LandVehicle*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_7518E0(Cpu& c) { enterPrivate(c, 1, [&] { return metric_int_data_write(incoming<Metric*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_751930(Cpu& c) { enterPrivate(c, 1, [&] { return metric_bool_data_write(incoming<Metric*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_74DD60), "auto_mixed", "function_74DD60", enter_74DD60},
    {s32(game::exe::fn::shared::fn_74DD70), "auto_mixed", "function_74DD70", enter_74DD70},
    {s32(game::exe::fn::shared::fn_74DD80), "auto_mixed", "function_74DD80", enter_74DD80},
    {EXE_ROW(fn::mixed::LandVehicle_VSlotB4), "auto_mixed", "LandVehicle_VSlotB4", GAME_MEMBER(LandVehicle_VSlotB4)},
    {EXE_ROW(fn::other::BSP_LandVehicle_DestructBody), "auto_mixed", "LandVehicle_DestructBody", GAME_MEMBER(LandVehicle_DestructBody)},
    {EXE_ROW(fn::mixed::function_74EC00), "auto_mixed", "function_74EC00", GAME_MEMBER(function_74EC00)},
    {EXE_ROW(fn::mixed::function_7501B0), "auto_mixed", "function_7501B0", GAME_MEMBER(function_7501B0)},
    {EXE_ROW(fn::mixed::TRIV_body), "auto_mixed", "TRIV_body", GAME_MEMBER(TRIV_body)},
    {s32(game::exe::fn::other::metric_int_data_write_007518e0), "auto_mixed", "metric_int_data_write", enter_7518E0},
    {s32(game::exe::fn::other::metric_bool_data_write_00751930), "auto_mixed", "metric_bool_data_write", enter_751930},
    {EXE_ROW(fn::mixed::MetricStringData_ScalarDelete), "auto_mixed", "MetricStringData_ScalarDelete", GAME_MEMBER(MetricStringData_ScalarDelete)},
    {EXE_ROW(fn::mixed::function_7590A0), "auto_mixed", "function_7590A0", GAME_MEMBER(function_7590A0)},
};
const bool installed = install(rows);
}  // namespace
}
