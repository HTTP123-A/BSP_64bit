// xcamera_and_inputa9a290e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa9a290e_calls.h"
#include "own/input/input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa9a290e {
namespace {
::input::Mouse* MouseInputDevice_Construct(::input::Mouse* mouse, void* manager) {
    mouse->table = kTable_LogicalTextureBase;
    mouse->references = 1;
    ::input::beginHistory(mouse);
    mouse->table = kTable_MouseInputDevice;
    mouse->isRead = false;
    ::input::beginTravel(mouse);
    callInterface(manager, 3, {game::exe::var::rdata::rdata_D78EEC, &mouse->directInput, 0});
    callInterface(mouse->directInput.get(), 11, {game::exe::var::rdata::rdata_D795FC});
    mouse->cooperates = false;
    mouse->swapsButtons = call(imported(kImport_GetSystemMetrics), 0, {23}) != 0;
    const u32 milliseconds = call(imported(kImport_GetDoubleClickTime), 0);
    mouse->doubleClickSeconds = static_cast<float>(static_cast<double>(milliseconds) / 1000.0);
    return mouse;
}

::input::Keyboard* KeyboardInputDevice_Construct(::input::Keyboard* keys, void* manager) {
    exe::KeyboardInputDevice_InitializeState_Provisional(keys);
    keys->table = kTable_KeyboardInputDevice;
    callInterface(manager, 3, {game::exe::var::rdata::rdata_D78EFC, &keys->directInput, 0});
    callInterface(keys->directInput.get(), 11, {game::exe::var::rdata::rdata_D79804});
    const auto* table = pointer<Ref<Object_7>>(keys->directInput.address)->get();
    const auto window = exe::Platform_GetWindow_Provisional(g_109CF04);
    const auto device = keys->directInput;
    call(u32(table->field_34), device, {device, window, 6});
    return keys;
}

::input::Keyboard* deleteKeyboard(::input::Keyboard* keys, u32 flags) {
    keys->table = kTable_KeyboardInputDevice;
    exe::CG_adjustor_thunk(keys);
    if (flags & 1) exe::free(keys);
    return keys;
}

::input::Pad* XInputDevice_Construct(::input::Pad* pad, u32 index) {
    exe::GamepadInputDevice_Initialize_Provisional(pad);
    pad->index = index;
    pad->isConnected = false;
    pad->table = kTable_XInputDevice;
    pad->state = {};
    pad->vibration[0] = pad->vibration[1] = 0;
    return pad;
}

s32 XInputDevice_QueryDown(::input::Pad* pad, u32 code) {
    const float magnitude = std::fabs(callVirtualFloat(pad, 9, {code}));
    return magnitude >= (code < 16 ? 0.1f : 0.5f);
}

float XInputDevice_Value(::input::Pad* pad, u32 code) {
    const auto& state = pad->state;
    if (code == 12) return static_cast<float>(state.leftTrigger / 255.0);
    if (code == 13) return static_cast<float>(state.rightTrigger / 255.0);
    if (code < 16) return (state.buttons & table_E12F40[code]) ? 1.0f : 0.0f;
    const u32 axis = code - 60;
    if (axis >= 4) return 0.0f;
    const float value = state.sticks[axis] / 32768.0f;
    return axis & 1 ? -value : value;
}

void destroyPad(::input::Pad* pad) {
    pad->table = kTable_XInputDevice;
    exe::GamepadForce_DestroyState(pad);
}
::input::Pad* deletePad(::input::Pad* pad, u32 flags) {
    destroyPad(pad);
    if (flags & 1) exe::free(pad);
    return pad;
}

// A9AA40
String* XInputDevice_ConstructControlName(String* string, u32 arg2) {
    if (arg2 < 16u) {
        exe::NativeString_Assign(string, table_E12F60[s32(arg2)]);
        return string;
    }
    if (arg2 - 60 > 3u) {
        exe::NativeString_Assign(string, kText_Unknown);
        return string;
    }
    exe::NativeString_Assign(string, table_E12EB0[s32(arg2)]);
    return string;
}

u32 native_mouse_has_activity(::input::Device* device) {
    return ::input::activity(device, 17);
}

u32 native_mouse_buttons_active(::input::Device* device) {
    return ::input::activity(device, 8);
}

s32 select_native_mouse_control(::input::Device* mouse) {
    return ::input::strongestControl(mouse, 17);
}

extern "C" const x32::Fn k3a_00A9A5A0 = GAME_MEMBER(XInputDevice_Construct); extern "C" void k3_00A9A5A0(x32::Cpu& c) { k3a_00A9A5A0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::input_devices::destroyPad), "input_devices", "destroyPad", GAME_MEMBER(destroyPad)},
    {EXE_ROW(fn::camera::BSP_MouseInputDevice_Construct), "auto_camera_and_input", "MouseInputDevice_Construct", GAME_MEMBER(MouseInputDevice_Construct)},
    {EXE_ROW(fn::camera::BSP_KeyboardInputDevice_Construct), "auto_camera_and_input", "KeyboardInputDevice_Construct", GAME_MEMBER(KeyboardInputDevice_Construct)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_A9A470), "auto_camera_and_input", "CG_scalar_deleting_dtor_A9A470", GAME_MEMBER(deleteKeyboard)},
    {EXE_ROW(fn::camera::BSP_XInputDevice_Construct), "auto_camera_and_input", "XInputDevice_Construct", k3a_00A9A5A0},
    {EXE_ROW(fn::camera_and_input::XInputDevice_QueryDown), "auto_camera_and_input", "XInputDevice_QueryDown", GAME_MEMBER(XInputDevice_QueryDown)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_Value), "auto_camera_and_input", "XInputDevice_Value", GAME_MEMBER(XInputDevice_Value)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_A9A7C0), "auto_camera_and_input", "CG_scalar_deleting_dtor_A9A7C0", GAME_MEMBER(deletePad)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_ConstructControlName), "auto_camera_and_input", "XInputDevice_ConstructControlName", GAME_STDCALL(XInputDevice_ConstructControlName)},
    {EXE_ROW(fn::camera_and_input::native_mouse_has_activity), "auto_camera_and_input", "native_mouse_has_activity", GAME_MEMBER(native_mouse_has_activity)},
    {EXE_ROW(fn::camera_and_input::native_mouse_buttons_active), "auto_camera_and_input", "native_mouse_buttons_active", GAME_MEMBER(native_mouse_buttons_active)},
    {EXE_ROW(fn::camera_and_input::select_native_mouse_control), "auto_camera_and_input", "select_native_mouse_control", GAME_MEMBER(select_native_mouse_control)},
};
extern "C" const x32::Fn k3a_00A9A290 = GAME_MEMBER(MouseInputDevice_Construct); extern "C" void k3_00A9A290(x32::Cpu& c) { k3a_00A9A290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9A3E0 = GAME_MEMBER(KeyboardInputDevice_Construct); extern "C" void k3_00A9A3E0(x32::Cpu& c) { k3a_00A9A3E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
