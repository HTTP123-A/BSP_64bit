// xcamera_and_inputa95890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_inputa95890e_calls.h"
#include "own/input/input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa95890e {
namespace {
void GamepadForce_ClearRequests(GamepadForce* pad) {
    auto& requests = ::input::padState(pad).requests;
    for (auto [key, request] : requests)
        if (request) callVirtual(request, 0, {1});
    requests.clear();
    ::input::pumpRequests(pad, 0.0f);
}

void GamepadForce_DestroyState(GamepadForce* pad) {
    pad->field_0 = kTable_GamepadForce;
    GamepadForce_ClearRequests(pad);
    pad->field_0 = kTable_CG;
    ::input::endPad(pad);
    ::input::endHistory(pad);
    exe::RefCounted_DestroyBase(pad);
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
        checked::checkIndex<4>(object2, addressOf(self));
        auto* gamepadForce = advance(object2->field_4, s32(addressOf(self) << 2))->get();
        if (gamepadForce) {
            const s32 global_E12F30 = g_E12F30;
            const s32 value = global_E12F30 + 1;
            g_E12F30 = value;
            if (value == 0) g_E12F30 = 1;
            ::input::padState(gamepadForce).requests.emplace(global_E12F30, as<::input::ShakeRequest>(object));
            ::input::refreshChannel(gamepadForce, callVirtual<u32>(object, 1));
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
                checked::checkIndex<4>(advance(object_9, 180), value2);
                gamepadForce = advance(object_9->field_B8, s32(u32(value2) << 2))->get();
            }
            else {
                gamepadForce = nullptr;
            }
            GamepadForce_ClearRequests(gamepadForce);
            ++value2;
            if (value2 >= value) break;
            object_9 = g_F8BBF4.get();
        }
    }
}

u32 native_keyboard_has_activity(::input::Device* device) {
    return ::input::activity(device, 256);
}

::input::Keyboard* initializeKeyboard(::input::Keyboard* keys) {
    keys->table = kTable_LogicalTextureBase;
    keys->references = 1;
    ::input::beginHistory(keys);
    keys->table = kTable_KeyboardInputDevice;
    ::input::beginKeyboard(keys);
    return keys;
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

s32 InputDeviceManager_OnDeviceEnumerated(InputDeviceTable* devices, Object_18* instance) {
    const u8 kind = static_cast<u8>(instance->field_24);
    if (kind == 19 || kind == 18) {
        const bool keyboard = kind == 19;
        if (keyboard ? devices->field_4 : devices->field_24) return 1;
        void* storage = allocate(keyboard ? sizeof(::input::Keyboard) : sizeof(::input::Mouse));
        s32 device = 0;
        if (storage) {
            const auto manager = devices->items_44[39];
            device = keyboard ? exe::KeyboardInputDevice_Construct(storage, manager)
                              : exe::MouseInputDevice_Construct(storage, manager);
        }
        exe::InputDeviceTable_AttachDevice(devices, 0, device);
        return 1;
    }
    if (kind != 21 && kind != 20) return 1;

    OnGameStack<String, sizeof(String)> name;
    exe::NativeString_Assign(name.get(), &instance->field_12C);
    char* text = name.get()->characters.get();
    const auto contains = [text](u32 word) {
        if (!text) return false;
        const u32 match = exe::strstr(text, word);
        return match && match - addressOf(text) != UINT32_MAX;
    };
    const bool xbox = contains(kText_Xbox) || contains(kText_XBOX) || contains(kText_XBox);
    const bool is360 = contains(kText__360) && xbox;
    if (is360) devices->field_F4 = 1;

    auto* ids = &devices->field_E4;
    const auto count = [ids]() -> u32 {
        if (!ids->field_4) return 0;
        const u32 bytes = static_cast<u32>(ids->field_8) - static_cast<u32>(ids->field_4);
        return static_cast<u32>(static_cast<s32>(bytes) >> 4);
    };
    u32 index = 0;
    while (index < count()) {
        checked::checkIndexShift<4>(ids, index);
        if (exe::InputInstanceGuid_Equals(static_cast<u32>(ids->field_4) + index * 16, &instance->field_4)) break;
        ++index;
    }
    if (index == count()) {
        exe::InputGuidVector_Append_Provisional(ids, &instance->field_4);
        if (!is360 && !*advance(devices->items_44, static_cast<s32>(index * 4))) {
            void* storage = allocate(2888u);
            const s32 stick = storage ? exe::JoystickInputDevice_Construct(storage, devices->items_44[39], instance) : 0;
            exe::InputDeviceTable_AttachDevice(devices, index, stick);
        }
    }
    if (text) {
        const u32 bytes = static_cast<u32>(name.get()->length) + 1;
        auto* pool = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(pool, pool, text, bytes, 1);
    }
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
    {EXE_ROW(fn::camera_and_input::native_keyboard_has_activity), "auto_camera_and_input", "native_keyboard_has_activity", GAME_MEMBER(native_keyboard_has_activity)},
    {EXE_ROW(fn::camera::BSP_KeyboardInputDevice_InitializeState_Provisio), "auto_camera_and_input", "KeyboardInputDevice_InitializeState_Provisional", GAME_MEMBER(initializeKeyboard)},
    {EXE_ROW(fn::camera_and_input::NativeInputBackend_GetByteF4), "auto_camera_and_input", "NativeInputBackend_GetByteF4", GAME_MEMBER(NativeInputBackend_GetByteF4)},
    {EXE_ROW(fn::camera_and_input::NativeInputBackend_ScalarDelete), "auto_camera_and_input", "NativeInputBackend_ScalarDelete", GAME_MEMBER(NativeInputBackend_ScalarDelete)},
    {EXE_ROW(fn::camera::BSP_InputDeviceManager_OnDeviceEnumerated), "auto_camera_and_input", "InputDeviceManager_OnDeviceEnumerated", GAME_STDCALL(InputDeviceManager_OnDeviceEnumerated)},
    {s32(game::exe::fn::camera::BSP_InputDeviceManager_EnumDevicesCallbackA), "auto_camera_and_input", "InputDeviceManager_EnumDevicesCallbackA", enter_A982B0},
};
extern "C" const x32::Fn k3a_00A95A80 = GAME_MEMBER(GamepadForce_DestroyState); extern "C" void k3_00A95A80(x32::Cpu& c) { k3a_00A95A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95890 = GAME_MEMBER(GamepadForce_ClearRequests); extern "C" void k3_00A95890(x32::Cpu& c) { k3a_00A95890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95CB0 = GAME_STDCALL(GamepadForce_ClearAllChannels); extern "C" void k3_00A95CB0(x32::Cpu& c) { k3a_00A95CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A962F0 = GAME_MEMBER(initializeKeyboard); extern "C" void k3_00A962F0(x32::Cpu& c) { k3a_00A962F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
