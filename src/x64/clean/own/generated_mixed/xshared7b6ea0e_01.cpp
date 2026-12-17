// xshared7b6ea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7b6ea0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared7b6ea0e {
namespace {
// 7B6EA0
BotTaskRocket* function_7B6EA0(BotTaskRocket* self, u32 arg1) {
    auto* botTaskRocket = advance(self, -1232);
    exe::BotTaskRocket_Destruct(botTaskRocket);
    if (arg1 & 1) exe::free(botTaskRocket);
    return botTaskRocket;
}

// 7B8A80
s32 VehicleClass_GetOrCreateThunk(VehicleClass* self, s32 extra) {
    return exe::VehicleClass_GetOrCreate(self, 1, extra);
}

// 7B9010
void function_7B9010(Object_3* self) {
    self->field_C01 = 1;
}

// 7B9070
s32 projectile_set_air_mode_thunk(ReconPlaneUnitInstance* self, s32 arg1) {
    return exe::ProjectileShot_SetAirMode(self, arg1);
}

// 7C33E0
FiringGunRegistry* function_7C33E0(FiringGunRegistry* self, u32 arg1) {
    self->field_0 = kTable_FiringGunRegistry;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F87294 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7C3FC0
void PodArray64_Destruct(PodArray64* self) {
    if (self->field_8 < 0) exe::PodArray64_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free_BF6989(self->field_0);
}

// 7C4330
void LIBCOMP_reference_counted_vector_copy_a(LIBCOMP* self, Object_9* object) {
    if (!self) return;
    self->field_0.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->field_0.address = addressOf(child_0);
        hold(child_0);
    }
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
}

// 7C4390
void LIBCOMP_reference_counted_vector_copy_b(LIBCOMP* self, Object_11* object) {
    if (!self) return;
    self->field_0.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->field_0.address = addressOf(child_0);
        hold(child_0);
    }
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
}

// 7C6F20
s32 Record_DestructString3C(Record* self) {
    if (self->strcpy >= 16u) exe::free(self->field_3C);
    self->strcpy = 15u;
    self->field_4C = 0;
    part<u8>(self->field_3C, 0) = 0;
    return 0;
}

// 7CDE80
void function_7CDE80(s32 value, s32 arg1, s32 arg2) {
    exe::STL_DestroyRange(arg1, arg2, value, arg2);
}

// 7D79F0
PlaneFlightController* Vt00D06844_ScalarDeletingDestruct(PlaneFlightController* self, u32 arg1) {
    self->field_0 = kTable_PlaneFlightController;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7DDFB0
void SingletonF87440_DestructUnwind(SingletonF87440* self) {
    g_F87440 = 0;
    self->field_0 = kText_A;
}

// ---- functions whose arguments come in registers
void enter_7B8A80(Cpu& c) { enterPrivate(c, 0, [&] { return VehicleClass_GetOrCreateThunk(incoming<VehicleClass*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_7B6EA0), "auto_mixed", "function_7B6EA0", GAME_MEMBER(function_7B6EA0)},
    {s32(game::exe::fn::plane::classOf), "auto_mixed", "VehicleClass_GetOrCreateThunk", enter_7B8A80},
    {EXE_ROW(fn::shared::fn_7B9010), "auto_mixed", "function_7B9010", GAME_MEMBER(function_7B9010)},
    {EXE_ROW(fn::mixed::projectile_set_air_mode_thunk), "auto_mixed", "projectile_set_air_mode_thunk", GAME_MEMBER(projectile_set_air_mode_thunk)},
    {EXE_ROW(fn::mixed::function_7C33E0), "auto_mixed", "function_7C33E0", GAME_MEMBER(function_7C33E0)},
    {EXE_ROW(fn::mixed::PodArray64_Destruct), "auto_mixed", "PodArray64_Destruct", GAME_MEMBER(PodArray64_Destruct)},
    {EXE_ROW(fn::mixed::LIBCOMP_reference_counted_vector_copy_a), "auto_mixed", "LIBCOMP_reference_counted_vector_copy_a", GAME_REGISTERS(LIBCOMP_reference_counted_vector_copy_a)},
    {EXE_ROW(fn::mixed::LIBCOMP_reference_counted_vector_copy_b), "auto_mixed", "LIBCOMP_reference_counted_vector_copy_b", GAME_REGISTERS(LIBCOMP_reference_counted_vector_copy_b)},
    {EXE_ROW(fn::mixed::Record_DestructString3C), "auto_mixed", "Record_DestructString3C", GAME_MEMBER(Record_DestructString3C)},
    {EXE_ROW(fn::mixed::function_7CDE80), "auto_mixed", "function_7CDE80", GAME_MEMBER(function_7CDE80)},
    {EXE_ROW(fn::mixed::Vt00D06844_ScalarDeletingDestruct), "auto_mixed", "Vt00D06844_ScalarDeletingDestruct", GAME_MEMBER(Vt00D06844_ScalarDeletingDestruct)},
    {EXE_ROW(fn::mixed::SingletonF87440_DestructUnwind), "auto_mixed", "SingletonF87440_DestructUnwind", GAME_MEMBER(SingletonF87440_DestructUnwind)},
};
extern "C" const x32::Fn k3a_007B9010 = GAME_MEMBER(function_7B9010); extern "C" void k3_007B9010(x32::Cpu& c) { k3a_007B9010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007B8A80 = &::game::xshared7b6ea0e::enter_7B8A80; extern "C" void k3_007B8A80(x32::Cpu& c) { k3a_007B8A80(c); }   // K3 direct target (batch 6: adapter of this module)
