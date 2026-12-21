// xai418170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
#include "own/auto/checked_iterators.h"
#include "xai418170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai418170e {
namespace {
// 418170
s32 function_418170(Object_12* self, s32 index) {
    checked::checkIndexShift<3>(self, index);
    return s32(u32(self->field_4) + (u32(index) << 3));
}

// 42A830
void CameraMover_DestructBase(CameraMover* self) {
    auto* unitTickElement = &self->field_170;
    self->field_0 = kTable_CameraMover;
    self->field_10 = kTable_CameraMover_;
    self->field_24 = kTable_CameraMover__;
    unitTickElement->field_0 = kTable_CameraMover___;
    exe::UnitTickElement_Destruct(unitTickElement);
    exe::Entity_DestructBase(self);
    ::camera_input::endMover(self);
}

// 42A920
void CameraMover_SetCameraNode(CameraMover* self, s32 arg1) {
    self->camera = arg1;
}

// 42A940
void Camera_SetShakeMax(Camera* self, float limit) {
    auto& pose = ::camera_input::mover(self);
    pose.maximum = limit;
    if (pose.shake > limit) pose.shake = limit;
    ::camera_input::publish(self);
}

void Camera_SetShakeBase(Camera* self, float floor) {
    auto& pose = ::camera_input::mover(self);
    pose.minimum = floor;
    if (floor > pose.shake) pose.shake = floor;
    ::camera_input::publish(self);
}

// A33020
void Unknown_VtD232C4_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    if (g_F8AB60 != 0) g_F8AB60 = 0;
    if (g_F8AB0C != 0) g_F8AB0C = 0;
    if (g_F8AB18 != 0) g_F8AB18 = 0;
    if (g_F8AB24 != 0) g_F8AB24 = 0;
    if (g_F8AB30 != 0) g_F8AB30 = 0;
    if (g_F8AB3C != 0) g_F8AB3C = 0;
    if (g_F8AB48 != 0) g_F8AB48 = 0;
    if (g_F8AB54 != 0) g_F8AB54 = 0;
    exe::destroyArray(&self->field_FA8, 16, 3, kFunction_A32FF0);
    g_F8AAFC = 0;
    self->vtable = kText_A;
}

// A330F0
void function_A330F0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// A331D0
void function_A331D0(Object_4* self, u32, s32 arg2, u32 arg3, Object_5* object) {
    const s32 value_4 = object->field_4;
    const s32 value_8 = object->field_8;
    Object_6 local{};
    local.field_0 = object->field_0;
    const s32 value_42 = self->field_4;
    local.field_4 = value_4;
    local.field_8 = value_8;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_42) / 12;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_42 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_42) / 12;
        value3 = value4;
    }
    if (u32(s32(maxItems(12)) - value3) < arg3) exe::function_A330F0();
    s32 value5{};
    if (value_42 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_42) / 12;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value7 = (value_82 - arg2) / 12;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 12;
            const s32 value9 = value_82 - value8;
            self->field_8 = exe::function_A32FC0(self, value9, value_82, value_82);
            exe::function_A32CF0(arg2, value9, value_82);
            exe::function_A32900(arg2, value8 + arg2, &local);
            return;
        }
        const s32 value10 = arg3 * 12;
        exe::function_A32FC0(self, arg2, value_82, value10 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value11 = (value_83 - arg2) / 12;
        exe::function_A32D70(self, value_83, s32(arg3) - value11, &local);
        self->field_8 += value10;
        exe::function_A32900(arg2, self->field_8 - value10, &local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(12)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_42 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_42) / 12;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_9FE800(self) + s32(arg3));
    }
    const s32 result = exe::function_A319D0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_A32D70(self, exe::function_A32310(self->field_4, arg2, result, self, result, value15), arg3, &local);
    exe::function_A32310(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value16{};
    if (value_43 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_43) / 12;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 12;
    self->field_8 = result + value18 * 12;
    self->field_4 = result;
}

// A37130
Unknown* Unknown_VtD232C4_Construct(Unknown* self) {
    self->vtable = kTable_Unknown;
    exe::function_BF7CD1(&self->field_FA8, 16, 3, kFunction_A33470, kFunction_A32FF0);
    exe::Ai_LoadHighLevelGlobals(self);
    return self;
}

// A371A0
s32 Ai_ActiveModeTuning() {
    const s32 effectiveGameModeIndex = exe::Ai_EffectiveGameModeIndex();
    return addressOf(advance(exe::GameSingleton_00f8aafc_GetOrCreate(0), effectiveGameModeIndex * 572 + 4));
}

// A371C0
void AiGlobals_Reload(AiGlobals* self) {
    exe::Ai_LoadHighLevelGlobals(exe::GameSingleton_00f8aafc_GetOrCreate(self));
}

// BD2F90
float RandomThreads_NormalSample(RandomThreads* self, float x1, float x2) {
    return exe::RandomState_NormalFloat(exe::RandomThreads_GetState(self), x1, x2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_418170), "auto_ai", "function_418170", GAME_MEMBER(function_418170)},
    {EXE_ROW(fn::camera::BSP_CameraMover_DestructBase), "auto_ai", "CameraMover_DestructBase", GAME_MEMBER(CameraMover_DestructBase)},
    {EXE_ROW(fn::camera::BSP_CameraMover_SetCameraNode), "auto_ai", "CameraMover_SetCameraNode", GAME_MEMBER(CameraMover_SetCameraNode)},
    {EXE_ROW(fn::camera::setShakeMax), "auto_ai", "Camera_SetShakeMax", GAME_MEMBER(Camera_SetShakeMax)},
    {EXE_ROW(fn::camera::setShakeBase), "auto_ai", "Camera_SetShakeBase", GAME_MEMBER(Camera_SetShakeBase)},
    {EXE_ROW(fn::ai::Unknown_VtD232C4_Destruct), "auto_ai", "Unknown_VtD232C4_Destruct", GAME_MEMBER(Unknown_VtD232C4_Destruct)},
    {EXE_ROW(fn::AI::fn_A330F0), "auto_ai", "function_A330F0", GAME_STDCALL(function_A330F0)},
    {EXE_ROW(fn::ai::function_A331D0), "auto_ai", "function_A331D0", GAME_MEMBER(function_A331D0)},
    {EXE_ROW(fn::ai::Unknown_VtD232C4_Construct), "auto_ai", "Unknown_VtD232C4_Construct", GAME_MEMBER(Unknown_VtD232C4_Construct)},
    {EXE_ROW(fn::ai::activeModeTuning), "auto_ai", "Ai_ActiveModeTuning", GAME_STDCALL(Ai_ActiveModeTuning)},
    {EXE_ROW(fn::other::BSP_AiGlobals_Reload), "auto_ai", "AiGlobals_Reload", GAME_MEMBER(AiGlobals_Reload)},
    {EXE_ROW(fn::random::bell), "auto_ai", "RandomThreads_NormalSample", GAME_MEMBER(RandomThreads_NormalSample)},
};
extern "C" const x32::Fn k3a_0042A830 = GAME_MEMBER(CameraMover_DestructBase); extern "C" void k3_0042A830(x32::Cpu& c) { k3a_0042A830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00418170 = GAME_MEMBER(function_418170); extern "C" void k3_00418170(x32::Cpu& c) { k3a_00418170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A330F0 = GAME_STDCALL(function_A330F0); extern "C" void k3_00A330F0(x32::Cpu& c) { k3a_00A330F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A371A0 = GAME_STDCALL(Ai_ActiveModeTuning); extern "C" void k3_00A371A0(x32::Cpu& c) { k3a_00A371A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A371C0 = GAME_MEMBER(AiGlobals_Reload); extern "C" void k3_00A371C0(x32::Cpu& c) { k3a_00A371C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD2F90 = GAME_MEMBER(RandomThreads_NormalSample); extern "C" void k3_00BD2F90(x32::Cpu& c) { k3a_00BD2F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A920 = GAME_MEMBER(CameraMover_SetCameraNode); extern "C" void k3_0042A920(x32::Cpu& c) { k3a_0042A920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
