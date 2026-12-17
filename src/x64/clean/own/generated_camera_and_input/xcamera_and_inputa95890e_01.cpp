// xcamera_and_inputa95890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa95890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa95890e {
namespace {
// A95890
void GamepadForce_ClearRequests(GamepadForce* self) {
    auto* child_0 = self->field_20C.field_4->field_0.get();
    auto* object = &self->field_20C;
    Object_3 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) break;
        auto* child_10 = child_0->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        exe::function_A94230(&local);
        child_0 = local.field_4.get();
    }
    auto* child_42 = object->field_4->field_4.get();
    if (child_42->field_15 == 0) {
        for (;;) {
            exe::function_A94730(object, child_42->field_8);
            auto* child_02 = child_42->field_0.get();
            exe::free(child_42);
            if (child_02->field_15 != 0) break;
            child_42 = child_02;
        }
    }
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
    exe::GamepadForce_PumpRequests(self, 0);
}

// A95A80
void GamepadForce_DestroyState(GamepadForce* self) {
    self->field_0 = kTable_GamepadForce;
    auto* child_0 = self->field_20C.field_4->field_0.get();
    auto* object = &self->field_20C;
    Object_3 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    Object_6 local2{};
    for (;;) {
        local2.field_4.address = object->field_4.address;
        if (child_0 == local2.field_4.get()) break;
        auto* child_10 = child_0->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        exe::function_A94230(&local);
        child_0 = local.field_4.get();
    }
    auto* child_4 = object->field_4->field_4.get();
    if (child_4->field_15 == 0) {
        for (;;) {
            exe::function_A94730(object, child_4->field_8);
            auto* child_02 = child_4->field_0.get();
            exe::free(child_4);
            if (child_02->field_15 != 0) break;
            child_4 = child_02;
        }
    }
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    object->field_8 = 0;
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    child_44->field_8.address = addressOf(child_44);
    exe::GamepadForce_PumpRequests(self, 0);
    auto* child_45 = object->field_4.get();
    exe::function_A95330(object, &local2, object, child_45->field_0, object, child_45);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->field_0 = kTable_CG;
    exe::RefCounted_DestroyBase(self);
}

// A95BE0
s32 native_gamepad_device_name() {
    return kText_GameController;
}

// A95BF0
s32 GamepadForce_SubmitRequest(GamepadForce* self, Object_7* object) {
    auto* object2 = as<Object_10>(advance(g_F8BBF4.get(), 180));
    auto* child_4 = object2->field_4.get();
    if (child_4 && addressOf(self) < u32(object2->field_8 - s32(addressOf(child_4)) >> 2)) {
        auto* gamepadForce = object2->field_4.get()[s32(addressOf(self))].get();
        if (gamepadForce) {
            const s32 global_E12F30 = g_E12F30;
            const s32 value = global_E12F30 + 1;
            g_E12F30 = value;
            if (value == 0) g_E12F30 = 1;
            Object_8 local{};
            local.field_0 = global_E12F30;
            local.field_4.address = addressOf(object);
            u32 local2[3]{};
            exe::function_A95680(&gamepadForce->field_20C, local2, &local);
            exe::GamepadForce_RefreshChannel(gamepadForce, callVirtual<s32>(object, 1));
            return global_E12F30;
        }
    }
    if (object) callVirtual(object, 0, {1});
    return 0;
}

// A95CB0
void GamepadForce_ClearAllChannels() {
    auto* object_9 = g_F8BBF4.get();
    auto* child_B8 = object_9->field_B8.get();
    const s32 value = child_B8 ? object_9->field_BC - s32(addressOf(child_B8)) >> 2 : 0;
    if (value > 0) {
        s32 value2 = 0;
        for (;;) {
            auto* child_B82 = object_9->field_B8.get();
            GamepadForce* gamepadForce{};
            if (child_B82 && u32(value2) < u32(object_9->field_BC - s32(addressOf(child_B82)) >> 2)) {
                auto* p = &object_9->field_B8;
                gamepadForce = (*p).get()[value2].get();
            }
            else {
                gamepadForce = nullptr;
            }
            exe::GamepadForce_ClearRequests(gamepadForce);
            ++value2;
            if (value2 >= value) break;
            object_9 = g_F8BBF4.get();
        }
    }
}

// A95D70
GamepadInputDevice* GamepadInputDevice_Initialize_Provisional(GamepadInputDevice* self) {
    self->assignedSlot = kTable_LogicalTextureBase;
    self->currentDown = 1;
    std::memset(&self->field_C, 0, 256u);
    std::memset(&self->field_10C, 0, 256u);
    auto* object = &self->field_20C;
    self->assignedSlot = kTable_GamepadForce;
    auto* result = exe::function_A948C0();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_218 = 0.0f;
    self->field_21C = 0.0f;
    exe::GamepadForce_PumpRequests(self, 0);
    return self;
}

// A95ED0
u8 native_keyboard_has_activity(KeyboardInputDevice* self) {
    u32 value = 0u;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 8 /* QueryDown */, {value});
        if (u8(result) != 0) return 1;
        ++value;
        if (value >= 256u) return u8(result);
    }
}

// A962F0
KeyboardInputDevice* KeyboardInputDevice_InitializeState_Provisional(KeyboardInputDevice* self) {
    self->table = kTable_LogicalTextureBase;
    self->currentDown = 1;
    std::memset(&self->field_C, 0, 256u);
    std::memset(&self->field_10C, 0, 256u);
    self->table = kTable_KeyboardInputDevice;
    std::memset(&self->field_20C, 0, 256u);
    return self;
}

// A97B80
u8 NativeInputBackend_GetByteF4(InputDeviceManager* self) {
    return self->field_F4;
}

// A97C00
InputDeviceManager* NativeInputBackend_ScalarDelete(InputDeviceManager* self, u32 arg1) {
    self->field_0 = kTable_InputDeviceManager;
    const s32 value_E8 = self->field_E8;
    if (value_E8 != 0) exe::free(value_E8);
    self->field_E8 = 0;
    self->field_EC = 0;
    self->field_F0 = 0;
    exe::NativeInputBackendGroups_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A98030
// to polish: block left with break
s32 InputDeviceManager_OnDeviceEnumerated(InputDeviceTable* inputDeviceTable, Object_18* object) {
    const s32 value = u8(object->field_24);
    String string{};
    s32 construct{};
    if (value == 19) {
        if (inputDeviceTable->field_4 != 0) return 1;
        auto* allocate2 = as<KeyboardInputDevice>(allocate(784u));
        if (allocate2) {
            construct = exe::KeyboardInputDevice_Construct(allocate2, inputDeviceTable->items_44[39]);
            exe::InputDeviceTable_AttachDevice(inputDeviceTable, 0, construct);
            return 1;
        }
    }
    else {
        if (value != 18) {
            if (value != 21 && value != 20) return 1;
            char* characters{};
            u32 value2{};
            do {
                exe::NativeString_Assign(&string, &object->field_12C);
                characters = string.characters.get();
                if (!characters) {
                    value2 = 0u;
                }
                else {
                    const s32 strstr = exe::strstr(characters, kText_Xbox);
                    if (strstr == 0 || strstr - s32(addressOf(characters)) == -1) {
                        const s32 strstr2 = exe::strstr(characters, kText_XBOX);
                        if (strstr2 == 0 || strstr2 - s32(addressOf(characters)) == -1) {
                            const s32 strstr3 = exe::strstr(characters, kText_XBox);
                            if (strstr3 == 0 || strstr3 - s32(addressOf(characters)) == -1) {
                                value2 = 0u;
                                break;
                            }
                        }
                    }
                    value2 = 0x1000000u;
                }
            } while (false);
            s32 value3{};
            do {
                if (characters) {
                    const s32 strstr4 = exe::strstr(characters, kText__360);
                    if (strstr4 != 0) {
                        value3 = strstr4 - s32(addressOf(characters));
                        break;
                    }
                }
                value3 = -1;
            } while (false);
            const s32 value4 = (value2 >> 24) & (value3 != -1);
            const u32 value5 = (value2 & 0xFFFFFFu) | u8(value4) * 0x1000000;
            if (value4 != 0) inputDeviceTable->field_F4 = 1;
            auto* inputGuidVector = &inputDeviceTable->field_E4;
            u32 value6 = 0u;
            s32 value7 = 0;
            for (;;) {
                const s32 value_4 = inputGuidVector->field_4;
                if (value_4 == 0 || value6 >= u32(inputGuidVector->field_8 - value_4 >> 4) || exe::InputInstanceGuid_Equals(inputGuidVector->field_4 + value7, &object->field_4) != 0) {
                    break;
                }
                ++value6;
                value7 += 16;
            }
            const s32 value_42 = inputGuidVector->field_4;
            const u32 value8 = value_42 != 0 ? u32(inputGuidVector->field_8 - value_42 >> 4) : 0u;
            if (value6 == value8) {
                exe::InputGuidVector_Append_Provisional(inputGuidVector, &object->field_4);
                if (value5 >> 24 == 0u && inputDeviceTable->items_44[s32(value6)] == 0) {
                    auto* allocate3 = as<JoystickInputDevice>(allocate(2888u));
                    s32 construct2{};
                    if (!allocate3) {
                        construct2 = 0;
                    }
                    else {
                        construct2 = exe::JoystickInputDevice_Construct(allocate3, inputDeviceTable->items_44[39], object);
                    }
                    exe::InputDeviceTable_AttachDevice(inputDeviceTable, value6, construct2);
                }
            }
            if (characters) {
                const s32 value9 = string.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value9, 1);
            }
            return 1;
        }
        if (inputDeviceTable->field_24 != 0) return 1;
        auto* allocate4 = as<MouseInputDevice>(allocate(572u));
        if (allocate4) {
            construct = exe::MouseInputDevice_Construct(allocate4, inputDeviceTable->items_44[39]);
            exe::InputDeviceTable_AttachDevice(inputDeviceTable, 0, construct);
            return 1;
        }
    }
    construct = 0;
    exe::InputDeviceTable_AttachDevice(inputDeviceTable, 0, construct);
    return 1;
}

// A982B0
s32 InputDeviceManager_EnumDevicesCallbackA(s32 extra, Object_18* object, InputDeviceTable* inputDeviceTable) {
    return exe::InputDeviceManager_OnDeviceEnumerated(extra, inputDeviceTable, object);
}

// ---- functions whose arguments come in registers
void enter_A982B0(Cpu& c) { enterPrivate(c, 2, [&] { return InputDeviceManager_EnumDevicesCallbackA(incoming<s32>(c.ebx), incomingArgument<Object_18*>(c, 0), incomingArgument<InputDeviceTable*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_GamepadForce_ClearRequests), "auto_camera_and_input", "GamepadForce_ClearRequests", GAME_MEMBER(GamepadForce_ClearRequests)},
    {EXE_ROW(fn::camera::BSP_GamepadForce_DestroyState), "auto_camera_and_input", "GamepadForce_DestroyState", GAME_MEMBER(GamepadForce_DestroyState)},
    {EXE_ROW(fn::camera_and_input::native_gamepad_device_name), "auto_camera_and_input", "native_gamepad_device_name", GAME_STDCALL(native_gamepad_device_name)},
    {EXE_ROW(fn::effects::startForce), "auto_camera_and_input", "GamepadForce_SubmitRequest", GAME_REGISTERS(GamepadForce_SubmitRequest)},
    {EXE_ROW(fn::camera::BSP_GamepadForce_ClearAllChannels), "auto_camera_and_input", "GamepadForce_ClearAllChannels", GAME_STDCALL(GamepadForce_ClearAllChannels)},
    {EXE_ROW(fn::camera::BSP_GamepadInputDevice_Initialize_Provisional), "auto_camera_and_input", "GamepadInputDevice_Initialize_Provisional", GAME_MEMBER(GamepadInputDevice_Initialize_Provisional)},
    {EXE_ROW(fn::camera_and_input::native_keyboard_has_activity), "auto_camera_and_input", "native_keyboard_has_activity", GAME_MEMBER(native_keyboard_has_activity)},
    {EXE_ROW(fn::camera::BSP_KeyboardInputDevice_InitializeState_Provisio), "auto_camera_and_input", "KeyboardInputDevice_InitializeState_Provisional", GAME_MEMBER(KeyboardInputDevice_InitializeState_Provisional)},
    {EXE_ROW(fn::camera_and_input::NativeInputBackend_GetByteF4), "auto_camera_and_input", "NativeInputBackend_GetByteF4", GAME_MEMBER(NativeInputBackend_GetByteF4)},
    {EXE_ROW(fn::camera_and_input::NativeInputBackend_ScalarDelete), "auto_camera_and_input", "NativeInputBackend_ScalarDelete", GAME_MEMBER(NativeInputBackend_ScalarDelete)},
    {EXE_ROW(fn::camera::BSP_InputDeviceManager_OnDeviceEnumerated), "auto_camera_and_input", "InputDeviceManager_OnDeviceEnumerated", GAME_STDCALL(InputDeviceManager_OnDeviceEnumerated)},
    {s32(game::exe::fn::camera::BSP_InputDeviceManager_EnumDevicesCallbackA), "auto_camera_and_input", "InputDeviceManager_EnumDevicesCallbackA", enter_A982B0},
};
extern "C" const x32::Fn k3a_00A95A80 = GAME_MEMBER(GamepadForce_DestroyState); extern "C" void k3_00A95A80(x32::Cpu& c) { k3a_00A95A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95890 = GAME_MEMBER(GamepadForce_ClearRequests); extern "C" void k3_00A95890(x32::Cpu& c) { k3a_00A95890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95CB0 = GAME_STDCALL(GamepadForce_ClearAllChannels); extern "C" void k3_00A95CB0(x32::Cpu& c) { k3a_00A95CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95D70 = GAME_MEMBER(GamepadInputDevice_Initialize_Provisional); extern "C" void k3_00A95D70(x32::Cpu& c) { k3a_00A95D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A962F0 = GAME_MEMBER(KeyboardInputDevice_InitializeState_Provisional); extern "C" void k3_00A962F0(x32::Cpu& c) { k3a_00A962F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
