// xshared959c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared959c00e_calls.h"

namespace game::xshared959c00e {
namespace {
// 959C00
s32 function_959C00(UnitGameObject* self, s32 arg1) {
    return exe::UnitGameObject_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 959C10
s32 function_959C10(UnitGameObject* self, s32 arg1) {
    return exe::UnitGameObject_ScalarDeletingDtor(advance(self, -784), arg1);
}

// 95B920
Object_2* function_95B920(Object_2* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    return self;
}

// 960020
s32 function_960020() {
    return kText_MLandVehicle;
}

// 9600E0
void vehicle_class_destruct_9600E0(VehicleClass* self) {
    auto* child_14C = self->field_14C.get();
    if (child_14C) {
        letGo(child_14C);
        self->field_14C.address = 0;
    }
    auto* pointsArray = &self->field_140;
    if (self->field_148 < 0) exe::PointsArray_ReserveCapacity(pointsArray, 0);
    while (pointsArray->field_4 > 0) --pointsArray->field_4;
    pointsArray->field_4 = 0;
    exe::free(pointsArray->field_0);
    auto* child_138 = self->field_138.get();
    if (child_138) {
        letGo(child_138);
        self->field_138.address = 0;
    }
    exe::VehicleClass_DestructBase(self);
}

// 9601C0
void vehicle_class_destruct_9601C0(VehicleClass* self) {
    auto* child_0 = self->field_140.field_0.get();
    if (child_0) {
        letGo(child_0);
        self->field_140.field_0.address = 0;
    }
    exe::VehicleClass_DestructBase(self);
}

// 963D70
s32 function_963D70() {
    return kText_MBattleship;
}

// 963F00
s32 function_963F00() {
    return kText_MMothership;
}

// 968440
s32 EventRangeFilter_Matches(LeakSubscription* self, Object_10* parameter) {
    const float x_4 = parameter->field_4;
    if (x_4 >= self->max && self->field_8 >= x_4) return 1;
    return 0;
}

// 96CD90
void NativeString_ReleaseStorage(KillSubscription* self) {
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
}

// 96EBB0
s32 function_96EBB0(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(32u));
    if (allocate2 != 0) exe::function_96D9F0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_959C00), "auto_mixed", "function_959C00", GAME_MEMBER(function_959C00)},
    {EXE_ROW(fn::mixed::function_959C10), "auto_mixed", "function_959C10", GAME_MEMBER(function_959C10)},
    {EXE_ROW(fn::shared::fn_95B920), "auto_mixed", "function_95B920", GAME_MEMBER(function_95B920)},
    {EXE_ROW(fn::mixed::function_960020), "auto_mixed", "function_960020", GAME_STDCALL(function_960020)},
    {EXE_ROW(fn::mixed::vehicle_class_destruct_9600E0), "auto_mixed", "vehicle_class_destruct_9600E0", GAME_MEMBER(vehicle_class_destruct_9600E0)},
    {EXE_ROW(fn::mixed::vehicle_class_destruct_9601C0), "auto_mixed", "vehicle_class_destruct_9601C0", GAME_MEMBER(vehicle_class_destruct_9601C0)},
    {EXE_ROW(fn::mixed::function_963D70), "auto_mixed", "function_963D70", GAME_STDCALL(function_963D70)},
    {EXE_ROW(fn::mixed::function_963F00), "auto_mixed", "function_963F00", GAME_STDCALL(function_963F00)},
    {EXE_ROW(fn::mixed::EventRangeFilter_Matches), "auto_mixed", "EventRangeFilter_Matches", GAME_MEMBER(EventRangeFilter_Matches)},
    {EXE_ROW(fn::mixed::NativeString_ReleaseStorage), "auto_mixed", "NativeString_ReleaseStorage", GAME_MEMBER(NativeString_ReleaseStorage)},
    {EXE_ROW(fn::mixed::function_96EBB0), "auto_mixed", "function_96EBB0", GAME_STDCALL(function_96EBB0)},
};
const bool installed = install(rows);
}  // namespace
}
