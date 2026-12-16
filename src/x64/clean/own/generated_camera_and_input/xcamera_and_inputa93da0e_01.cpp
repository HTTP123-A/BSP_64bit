// xcamera_and_inputa93da0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa93da0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa93da0e {
namespace {
// A93DA0
InputActionOwner* InputActionOwner_Construct(InputActionOwner* self) {
    self->field_0 = kTable_InputActionOwner;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 1;
    self->field_20 = 1;
    return self;
}

// A93DD0
void InputActionOwner_Destroy(InputActionOwner* self) {
    self->field_0 = kTable_InputActionOwner;
    auto* p = &self->field_10;
    exe::NativeDwordVector_Resize(p, 0);
    exe::free(*p);
    auto* p2 = &self->field_4;
    exe::NativeInputActionVector_Resize(p2, 0);
    exe::free(*p2);
    g_F8BBF8 = 0;
    self->field_0 = kText_A;
}

// A93E70
void CG_adjustor_thunk(CG* self) {
    self->vtable = kTable_CG;
    exe::RefCounted_DestroyBase(self);
}

// A93EF0
CG* function_A93EF0(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// A93F30
u8 GamepadInputDevice_HasActivity(GamepadForce* self) {
    u32 value = 0u;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 8, {value});
        if (u8(result) != 0) return 1;
        ++value;
        if (value >= 90u) return u8(result);
    }
}

// A93F60
u8 native_gamepad_buttons_active(GamepadForce* self) {
    u32 value = 0u;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 8, {value});
        if (u8(result) != 0) return 1;
        ++value;
        if (value >= 60u) return u8(result);
    }
}

// A93F90
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void GamepadForce_ConstantRequestUpdate(GamepadForce* self, float x1) {
    const float x_10 = self->field_10;
    if (x_10 != 3.4028235e+38f) self->field_10 = x_10 - x1;
}

// A94440
s32 select_native_gamepad_control(GamepadForce* self) {
    s32 value = 0;
    float x = 0.0f;
    s32 value2 = -1;
    for (;;) {
        if (callVirtual<bool>(self, 8, {value})) {
            const float result = callVirtualFloat(self, 9, {value});
            const float x2 = !(result > 0.0f) ? -0.0f - result : result;
            const float x3 = !(x > 0.0f) ? -0.0f - x : x;
            if (x2 > x3) {
                value2 = value;
                x = result;
            }
        }
        ++value;
        if (u32(value) >= 90u) return value2;
    }
}

// A94BC0
bool GamepadForce_SetRequestPayload(GamepadForce* self, GamepadForce* gamepadForce, float x2) {
    Object_6& local2 = argumentObject<Object_6>(1);
    auto* object = &self->field_20C;
    Object_5 local{};
    exe::function_A94AB0(object, &local, &local2);
    auto* child_4 = object->field_4.get();
    auto* child_42 = local.field_4.get();
    if (child_42 == child_4) return false;
    auto* child_10 = child_42->field_10.get();
    child_10->field_C = local2.field_4;
    exe::GamepadForce_RefreshChannel(self, callVirtual<s32>(child_10, 1));
    return true;
}

// A94C50
void GamepadForce_SetEnabled(GamepadForce* self) {
    g_E12F2C = addressOf(self);
    auto* object_9 = g_F8BBF4.get();
    auto* child_B8 = object_9->field_B8.get();
    const s32 value = child_B8 ? object_9->field_BC - s32(addressOf(child_B8)) >> 2 : 0;
    for (s32 i = 0; i < value; ++i) {
        auto* child_B82 = object_9->field_B8.get();
        if (child_B82 && u32(i) < u32(object_9->field_BC - s32(addressOf(child_B82)) >> 2)) {
            auto* child_B83 = object_9->field_B8.get();
            auto* p = &object_9->field_B8;
            if (!child_B83 || u32(i) >= u32(object_9->field_BC - s32(addressOf(child_B83)) >> 2)) object_9 = g_F8BBF4.get();
            auto* gamepadForce = (*p).get()[i].get();
            if (gamepadForce) {
                auto* object = as<Object_10>(advance(gamepadForce, 536));
                s32 value2 = 0;
                do {
                    if (g_E12F2C == 0) {
                        callVirtual(gamepadForce, 14, {value2, 0});
                        object->field_0 = 0.0f;
                    }
                    else {
                        exe::GamepadForce_RefreshChannel(gamepadForce, value2);
                    }
                    ++value2;
                    object = advance(object, 4);
                } while (value2 < 2);
                object_9 = g_F8BBF4.get();
            }
        }
    }
}

// A95410
bool GamepadForce_RemoveRequest(GamepadForce* self, GamepadForce* gamepadForce) {
    Object_6 local2{};
    local2.gamepadForce_0.address = addressOf(gamepadForce);
    auto* object = &self->field_20C;
    Object_5 local{};
    exe::function_A94AB0(object, &local, &local2);
    const s32 value_0 = local.field_0;
    auto* child_4 = object->field_4.get();
    auto* child_42 = local.field_4.get();
    if (child_42 == child_4) return false;
    const s32 result = callVirtual<s32>(child_42->field_10.get(), 1);
    auto* child_10 = child_42->field_10.get();
    if (child_10) callVirtual(child_10, 0, {1});
    exe::STL_tree_erase(object, &local, value_0, child_42);
    exe::GamepadForce_RefreshChannel(self, result);
    return true;
}

// A957F0
void GamepadForce_RemoveCurrentRequest(GamepadForce* self) {
    auto* object_9 = g_F8BBF4.get();
    auto* child_B8 = object_9->field_B8.get();
    const s32 value = child_B8 ? object_9->field_BC - s32(addressOf(child_B8)) >> 2 : 0;
    s32 value2 = 0;
    s32 value3 = 0;
    while (value2 < value) {
        auto* child_B82 = object_9->field_B8.get();
        if (child_B82 && u32(value2) < u32(object_9->field_BC - s32(addressOf(child_B82)) >> 2)) {
            auto* child_B83 = object_9->field_B8.get();
            auto* p = &object_9->field_B8;
            if (!child_B83 || u32(value2) >= u32(object_9->field_BC - s32(addressOf(child_B83)) >> 2)) object_9 = g_F8BBF4.get();
            auto* gamepadForce = (*p).get()[value2].get();
            if (gamepadForce) {
                const bool removeRequest = exe::GamepadForce_RemoveRequest(gamepadForce, self);
                object_9 = g_F8BBF4.get();
                value3 = removeRequest;
            }
        }
        ++value2;
        if (u8(value3) != 0) break;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputActionOwner_Construct), "auto_camera_and_input", "InputActionOwner_Construct", GAME_MEMBER(InputActionOwner_Construct)},
    {EXE_ROW(fn::camera_and_input::InputActionOwner_Destroy), "auto_camera_and_input", "InputActionOwner_Destroy", GAME_MEMBER(InputActionOwner_Destroy)},
    {EXE_ROW(fn::camera_and_input::CG_adjustor_thunk), "auto_camera_and_input", "CG_adjustor_thunk", GAME_MEMBER(CG_adjustor_thunk)},
    {EXE_ROW(fn::camera_and_input::function_A93EF0), "auto_camera_and_input", "function_A93EF0", GAME_MEMBER(function_A93EF0)},
    {EXE_ROW(fn::camera_and_input::GamepadInputDevice_HasActivity), "auto_camera_and_input", "GamepadInputDevice_HasActivity", GAME_MEMBER(GamepadInputDevice_HasActivity)},
    {EXE_ROW(fn::camera_and_input::native_gamepad_buttons_active), "auto_camera_and_input", "native_gamepad_buttons_active", GAME_MEMBER(native_gamepad_buttons_active)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_ConstantRequestUpdate), "auto_camera_and_input", "GamepadForce_ConstantRequestUpdate", GAME_MEMBER(GamepadForce_ConstantRequestUpdate)},
    {EXE_ROW(fn::camera_and_input::select_native_gamepad_control), "auto_camera_and_input", "select_native_gamepad_control", GAME_MEMBER(select_native_gamepad_control)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_SetRequestPayload), "auto_camera_and_input", "GamepadForce_SetRequestPayload", GAME_MEMBER(GamepadForce_SetRequestPayload)},
    {EXE_ROW(fn::input::setPadShaking), "auto_camera_and_input", "GamepadForce_SetEnabled", GAME_MEMBER(GamepadForce_SetEnabled)},
    {EXE_ROW(fn::camera::BSP_GamepadForce_RemoveRequest), "auto_camera_and_input", "GamepadForce_RemoveRequest", GAME_MEMBER(GamepadForce_RemoveRequest)},
    {EXE_ROW(fn::camera::BSP_GamepadForce_RemoveCurrentRequest), "auto_camera_and_input", "GamepadForce_RemoveCurrentRequest", GAME_MEMBER(GamepadForce_RemoveCurrentRequest)},
};
extern "C" const x32::Fn k3a_00A94C50 = GAME_MEMBER(GamepadForce_SetEnabled); extern "C" void k3_00A94C50(x32::Cpu& c) { k3a_00A94C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95410 = GAME_MEMBER(GamepadForce_RemoveRequest); extern "C" void k3_00A95410(x32::Cpu& c) { k3a_00A95410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A957F0 = GAME_MEMBER(GamepadForce_RemoveCurrentRequest); extern "C" void k3_00A957F0(x32::Cpu& c) { k3a_00A957F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
