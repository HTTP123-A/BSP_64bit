// xcamera_and_input872330e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input872330e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input872330e {
namespace {
// 872330
s32 GamepadForce_ConstantRequestExpired(GamepadForce* self) {
    if (!(0.0f >= self->field_10)) return 0;
    return 1;
}

// 8723B0
float GamepadForce_FadingRequestValue(GamepadForce* self) {
    const float x_10 = self->field_10;
    const float x = (x_10 - self->field_14) / x_10 * self->field_C;
    return x;
}

// 872470
float GamepadForce_AlternatingRequestValue(GamepadForce* self) {
    const float x_24 = self->field_24;
    if (part<u8>(self->field_C, 0) == 0) {
        if (self->field_18 > x_24) return self->field_10;
    }
    else if (!(self->field_1C > x_24)) return self->field_10;
    return self->field_14;
}

// 8724A0
s32 GamepadForce_AlternatingRequestExpired(GamepadForce* self) {
    if (!(self->field_24 >= self->field_20)) return 0;
    return 1;
}

// 8724C0
GamepadForce* delete_native_force_request_base(GamepadForce* self, u32 arg1) {
    self->field_0 = kTable_GamepadForce;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 88B410
Object_2* named_pair_assign(Object_2* self, HackInputPress* hackInputPress) {
    self->field_0 = hackInputPress->duration00;
    auto* string = &hackInputPress->field_8;
    auto* string2 = &self->field_8;
    self->field_4 = hackInputPress->field_4;
    string2->assign(*string);
    self->field_10 = hackInputPress->field_10;
    return self;
}

// 8C89D0
HackInputPress* HackInputPress_Construct(HackInputPress* self, float x1, String* string, float x3) {
    self->duration00 = x1;
    auto* string2 = &self->field_8;
    self->field_4 = g_F876A4 + x3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_10 = 0;
    return self;
}

// 8CFC10
Object_2* function_8CFC10(Object_5* self, Object_6* object) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_25 == 0) {
        const s32 value_0 = object->field_0;
        do {
            if (child_42->field_C >= value_0) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_25 == 0);
    }
    u32 local[2]{};
    struct { Object_7 part; u8 rest[4]; } local2_{};
    Object_7& local2 = local2_.part;
    if (child_4 == self->field_4.get() || object->field_0 < child_4->field_C) {
        local2.field_0 = 0.0f;
        local2.field_4 = 0.0f;
        local2.field_8.length = 0;
        local2.field_8.characters.address = 0;
        local2.field_10 = 0;
        local2.field_14 = object->field_0;
        exe::named_pair_copy(&local2.field_18, &local2);
        auto* result = exe::function_8CCCF0(self, local, self, child_4, &local2.field_14);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        local2.field_20.destroy();
        local2.field_8.destroy();
    }
    return as<Object_2>(child_4->items_10);
}

// 8D0060
void HackInput_QueuePress(HackInput* self, s32 arg1, s32 arg2, String* string, s32 arg4) {
    Object_6& local = argumentObject<Object_6>(1);
    HackInputPress hackInputPress{};
    auto* construct = exe::HackInputPress_Construct(&hackInputPress, local.field_4, local.field_8, local.field_C);
    exe::named_pair_assign(exe::function_8CFC10(&self->field_5BC, &local), construct);
    hackInputPress.field_8.destroy();
}

// 8D4950
void GameSettings_ReleaseInputSettings() {
    if (g_E198E8) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_E198E8) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_E198E8);
            auto* object_13 = g_E198E8.get();
            if (object_13) callVirtual(object_13, 0, {1});
            g_E198E8.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 96EA70
void InputSubscription_Save(InputSubscription* self, ArchiveWriter* archiveWriter) {
    Object_16 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = game::exe::var::data::data_F8A0C8;
    local.field_4 = value_8;
    callVirtual(archiveWriter, 3, {0, kText_callback, local.field_0, local.field_4});
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->inputId, 0, kText_inputID);
}

// 972750
void InputSubscription_Load(InputSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->inputId, 0, kText_inputID);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::GamepadForce_ConstantRequestExpired), "auto_camera_and_input", "GamepadForce_ConstantRequestExpired", GAME_MEMBER(GamepadForce_ConstantRequestExpired)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_FadingRequestValue), "auto_camera_and_input", "GamepadForce_FadingRequestValue", GAME_MEMBER(GamepadForce_FadingRequestValue)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_AlternatingRequestValue), "auto_camera_and_input", "GamepadForce_AlternatingRequestValue", GAME_MEMBER(GamepadForce_AlternatingRequestValue)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_AlternatingRequestExpired), "auto_camera_and_input", "GamepadForce_AlternatingRequestExpired", GAME_MEMBER(GamepadForce_AlternatingRequestExpired)},
    {EXE_ROW(fn::camera_and_input::delete_native_force_request_base), "auto_camera_and_input", "delete_native_force_request_base", GAME_MEMBER(delete_native_force_request_base)},
    {EXE_ROW(fn::other::named_pair_assign_0088b410), "auto_camera_and_input", "named_pair_assign", GAME_MEMBER(named_pair_assign)},
    {EXE_ROW(fn::camera::BSP_HackInputPress_Construct), "auto_camera_and_input", "HackInputPress_Construct", GAME_MEMBER(HackInputPress_Construct)},
    {EXE_ROW(fn::camera_and_input::fn_8CFC10), "auto_camera_and_input", "function_8CFC10", GAME_MEMBER(function_8CFC10)},
    {EXE_ROW(fn::hackInput::queuePress), "auto_camera_and_input", "HackInput_QueuePress", GAME_MEMBER(HackInput_QueuePress)},
    {EXE_ROW(fn::camera_and_input::GameSettings_ReleaseInputSettings), "auto_camera_and_input", "GameSettings_ReleaseInputSettings", GAME_STDCALL(GameSettings_ReleaseInputSettings)},
    {EXE_ROW(fn::camera_and_input::InputSubscription_Save), "auto_camera_and_input", "InputSubscription_Save", GAME_MEMBER(InputSubscription_Save)},
    {EXE_ROW(fn::camera_and_input::InputSubscription_Load), "auto_camera_and_input", "InputSubscription_Load", GAME_MEMBER(InputSubscription_Load)},
};
extern "C" const x32::Fn k3a_0088B410 = GAME_MEMBER(named_pair_assign); extern "C" void k3_0088B410(x32::Cpu& c) { k3a_0088B410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008C89D0 = GAME_MEMBER(HackInputPress_Construct); extern "C" void k3_008C89D0(x32::Cpu& c) { k3a_008C89D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008CFC10 = GAME_MEMBER(function_8CFC10); extern "C" void k3_008CFC10(x32::Cpu& c) { k3a_008CFC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
