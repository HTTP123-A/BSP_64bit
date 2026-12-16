// xcamera_and_inputa9a290e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa9a290e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa9a290e {
namespace {
// A9A290
MouseInputDevice* MouseInputDevice_Construct(MouseInputDevice* self, Object_2* object) {
    self->assignedSlot = kTable_LogicalTextureBase;
    self->currentDown = 1;
    std::memset(&self->field_C, 0, 256u);
    std::memset(&self->field_10C, 0, 256u);
    auto* p = &self->sample;
    self->assignedSlot = kTable_MouseInputDevice;
    self->field_210 = 0;
    self->doubleClickSeconds = 0;
    self->field_22C = 0;
    self->field_228 = 0;
    callInterface(object, 3, {s32(game::exe::var::rdata::rdata_D78EEC), p, 0});
    callInterface((*p).get(), 11, {s32(game::exe::var::rdata::rdata_D795FC)});
    self->globals = 0;
    self->field_235 = call<s32>(imported(kImport_GetSystemMetrics), 0, {23}) != 0;
    const s32 result = call<s32>(imported(kImport_GetDoubleClickTime), 0);
    float x = float(result);
    if (result < 0) x += 4.2949673e+09f;
    self->field_238 = x / 1e+03f;
    return self;
}

// A9A380
float MouseInput_GetDoubleClickSeconds(MouseInputDevice* self) {
    return self->field_238;
}

// A9A3E0
KeyboardInputDevice* KeyboardInputDevice_Construct(KeyboardInputDevice* self, Object_5* object) {
    exe::KeyboardInputDevice_InitializeState_Provisional(self);
    auto* p = &self->field_30C;
    self->assignedSlot = kTable_KeyboardInputDevice;
    callInterface(object, 3, {s32(game::exe::var::rdata::rdata_D78EFC), p, 0});
    callInterface((*p).get(), 11, {s32(game::exe::var::rdata::rdata_D79804)});
    Object_7* table = pointer<Object_7>((*p)->table);
    const s32 provisional = exe::Platform_GetWindow_Provisional(g_109CF04);
    auto* p2 = (*p).get();
    call(u32(table->field_34), p2, {p2, provisional, 6});
    return self;
}

// A9A470
KeyboardInputDevice* CG_scalar_deleting_dtor_A9A470(KeyboardInputDevice* self, u32 arg1) {
    self->assignedSlot = kTable_KeyboardInputDevice;
    exe::CG_adjustor_thunk(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A9A5A0
XInputDevice* XInputDevice_Construct(XInputDevice* self, s32 arg1) {
    exe::GamepadInputDevice_Initialize_Provisional(self);
    self->userIndex = arg1;
    self->connected = 0;
    self->table = kTable_XInputDevice;
    self->state = 0;
    self->field_22C = 0;
    self->field_230 = 0;
    self->field_234 = 0;
    self->vibration = 0;
    return self;
}

// A9A610
s32 XInputDevice_QueryDown(XInputDevice* self, u32 arg1) {
    bool yes{};
    if (arg1 >= 16u) {
        yes = !(std::fabs(callVirtualFloat(self, 9 /* Value */, {arg1})) >= 0.5f);
    }
    else {
        yes = !(std::fabs(callVirtualFloat(self, 9 /* Value */, {arg1})) >= 0.1f);
    }
    if (yes) return 0;
    return 1;
}

// A9A660
// to polish: 3 places without a name
float XInputDevice_Value(XInputDevice* self, u32 arg1) {
    if (arg1 == 12u) return float(part<u8>(self->field_22C, 2)) / 255.0f;
    if (arg1 == 13u) return float(part<u8>(self->field_22C, 3)) / 255.0f;
    if (arg1 < 16u) {
        const s32 entry_E12F40 = table_E12F40[s32(arg1)];
        if (u16(entry_E12F40) != -1) {
            if (!(part<u16>(self->field_22C, 0) & u16(entry_E12F40))) return 0.0f;
            return 1.0f;
        }
    }
    if (arg1 == 60u) return float(s16(part<u16>(self->field_230, 0))) * 3.0517578e-05f;
    if (arg1 == 61u) return -float(s16(part<u16>(self->field_230, 2))) * 3.0517578e-05f;
    if (arg1 == 62u) return float(s16(part<u16>(self->field_234, 0))) * 3.0517578e-05f;
    if (arg1 != 63u) return 0.0f;
    return -float(s16(part<u16>(self->field_234, 2))) * 3.0517578e-05f;
}

// A9A7C0
XInputDevice* CG_scalar_deleting_dtor_A9A7C0(XInputDevice* self, u32 arg1) {
    self->table = kTable_XInputDevice;
    exe::GamepadForce_DestroyState(self);
    if (arg1 & 1) exe::free(self);
    return self;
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

// A9AAB0
u8 native_mouse_has_activity(MouseDevice* self) {
    s32 value = 0;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 8, {value});
        if (u8(result) != 0) return 1;
        ++value;
        if (value >= 17) return u8(result);
    }
}

// A9AAE0
u8 native_mouse_buttons_active(MouseDevice* self) {
    s32 value = 0;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 8, {value});
        if (u8(result) != 0) return 1;
        ++value;
        if (value >= 8) return u8(result);
    }
}

// A9AB10
s32 select_native_mouse_control(MouseDevice* self) {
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
        if (u32(value) >= 17u) return value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_MouseInputDevice_Construct), "auto_camera_and_input", "MouseInputDevice_Construct", GAME_MEMBER(MouseInputDevice_Construct)},
    {EXE_ROW(fn::camera_and_input::MouseInput_GetDoubleClickSeconds), "auto_camera_and_input", "MouseInput_GetDoubleClickSeconds", GAME_MEMBER(MouseInput_GetDoubleClickSeconds)},
    {EXE_ROW(fn::camera::BSP_KeyboardInputDevice_Construct), "auto_camera_and_input", "KeyboardInputDevice_Construct", GAME_MEMBER(KeyboardInputDevice_Construct)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_A9A470), "auto_camera_and_input", "CG_scalar_deleting_dtor_A9A470", GAME_MEMBER(CG_scalar_deleting_dtor_A9A470)},
    {EXE_ROW(fn::camera::BSP_XInputDevice_Construct), "auto_camera_and_input", "XInputDevice_Construct", GAME_MEMBER(XInputDevice_Construct)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_QueryDown), "auto_camera_and_input", "XInputDevice_QueryDown", GAME_MEMBER(XInputDevice_QueryDown)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_Value), "auto_camera_and_input", "XInputDevice_Value", GAME_MEMBER(XInputDevice_Value)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_A9A7C0), "auto_camera_and_input", "CG_scalar_deleting_dtor_A9A7C0", GAME_MEMBER(CG_scalar_deleting_dtor_A9A7C0)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_ConstructControlName), "auto_camera_and_input", "XInputDevice_ConstructControlName", GAME_STDCALL(XInputDevice_ConstructControlName)},
    {EXE_ROW(fn::camera_and_input::native_mouse_has_activity), "auto_camera_and_input", "native_mouse_has_activity", GAME_MEMBER(native_mouse_has_activity)},
    {EXE_ROW(fn::camera_and_input::native_mouse_buttons_active), "auto_camera_and_input", "native_mouse_buttons_active", GAME_MEMBER(native_mouse_buttons_active)},
    {EXE_ROW(fn::camera_and_input::select_native_mouse_control), "auto_camera_and_input", "select_native_mouse_control", GAME_MEMBER(select_native_mouse_control)},
};
extern "C" const x32::Fn k3a_00A9A290 = GAME_MEMBER(MouseInputDevice_Construct); extern "C" void k3_00A9A290(x32::Cpu& c) { k3a_00A9A290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9A3E0 = GAME_MEMBER(KeyboardInputDevice_Construct); extern "C" void k3_00A9A3E0(x32::Cpu& c) { k3a_00A9A3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9A5A0 = GAME_MEMBER(XInputDevice_Construct); extern "C" void k3_00A9A5A0(x32::Cpu& c) { k3a_00A9A5A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
