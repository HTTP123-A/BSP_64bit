// xcamera_and_inputa93da0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_inputa93da0e_calls.h"
#include "own/input/input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace input {
s32 strongestControl(const void* device, u32 controls) {
    float best = 0.0f;
    s32 selected = -1;
    for (u32 code = 0; code < controls; ++code) {
        if (!callVirtual<bool>(device, kIsDown, {code})) continue;
        const float magnitude = std::fabs(callVirtualFloat(device, kValueOf, {code}));
        if (magnitude > best) {
            selected = static_cast<s32>(code);
            best = magnitude;
        }
    }
    return selected;
}
}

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

u32 native_gamepad_buttons_active(::input::Device* device) {
    return ::input::activity(device, 60);
}

// A93F90
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void GamepadForce_ConstantRequestUpdate(GamepadForce* self, float x1) {
    const float x_10 = self->field_10;
    if (x_10 != 3.4028235e+38f) self->field_10 = x_10 - x1;
}

s32 select_native_gamepad_control(::input::Device* pad) {
    return ::input::strongestControl(pad, 90);
}

// A94BC0
bool GamepadForce_SetRequestPayload(GamepadForce* self, GamepadForce* gamepadForce, float x2) {
    Object_6& local2 = argumentObject<Object_6>(1);
    auto& requests = ::input::padState(self).requests;
    auto found = requests.find(local2.gamepadForce_0.address);
    if (found == requests.end()) return false;
    auto* child_10 = as<Object_8>(found->second);
    child_10->field_C = local2.field_4;
    exe::GamepadForce_RefreshChannel(self, callVirtual<s32>(child_10, 1));
    return true;
}

void GamepadForce_SetEnabled(GamepadForce* enabled) {
    g_E12F2C = addressOf(enabled);
    auto* devices = g_F8BBF4.get();
    auto count = [&]() -> s32 {
        const u32 first = devices->field_B8.address;
        return first ? static_cast<s32>(static_cast<u32>(devices->field_BC) - first) >> 2 : 0;
    };
    const s32 initial = count();
    for (s32 i = 0; i < initial; ++i) {
        if (!devices->field_B8 || static_cast<u32>(i) >= static_cast<u32>(count())) continue;
        checked::checkIndex<4>(advance(devices, 180), i);
        auto* pad = devices->field_B8.get()[i].get();
        if (!pad) continue;
        for (u32 motor = 0; motor < 2; ++motor) {
            if (g_E12F2C) exe::GamepadForce_RefreshChannel(pad, motor);
            else {
                callVirtual(pad, 14, {motor, 0});
                ::input::padState(pad).motors[motor] = 0.0f;
            }
        }
        devices = g_F8BBF4.get();
    }
}

// A95410
bool GamepadForce_RemoveRequest(GamepadForce* self, GamepadForce* gamepadForce) {
    auto& requests = ::input::padState(self).requests;
    auto found = requests.find(addressOf(gamepadForce));
    if (found == requests.end()) return false;
    auto* request = found->second;
    const s32 result = callVirtual<s32>(request, 1);
    if (request) callVirtual(request, 0, {1});
    requests.erase(found);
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
            checked::checkIndex<4>(advance(object_9, 180), value2);
            auto* gamepadForce = advance(object_9->field_B8, s32(u32(value2) << 2))->get();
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
