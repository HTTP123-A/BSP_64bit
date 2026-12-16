// xcamera_and_inputa917e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa917e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa917e0e {
namespace {
// A917E0
void InputBackend_ConfigureClass(InputBackend* self, s32 arg1, s32 arg2, s32 arg3) {
    Object_4& local2 = argumentObject<Object_4>(2);
    auto* object = as<Object_2>(self + arg1);
    auto* object2 = as<Object_5>(advance(self, (arg1 * 9 + 27) * 4));
    object->field_68 = local2.field_0;
    const s32 value_8 = object2->field_8;
    const s32 value_4 = object2->field_4;
    u32 local[2]{};
    exe::function_A90D00(object2, local, object2, value_4, object2, value_8);
    auto* object3 = &object->field_7C;
    const s32 value_82 = object3->field_8;
    const s32 value_42 = object3->field_4;
    exe::STL_CheckedDwordVector_EraseRange(object3, local, object3, value_42, object3, value_82);
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) {
        exe::function_4F60E0(object3, value_43);
        return;
    }
    s32 value_0 = local2.field_0;
    if (value_0 != 0) {
        local2.field_0 = -1;
        for (;;) {
            exe::function_442190(object3, &local2);
            const s32 value = value_0 - 1;
            if (value_0 == 1) break;
            value_0 = value;
        }
    }
}

// A919F0
void InputAction_ForceHeld(InputAction* self, float amount) {
    self->field_20 = 1;
    self->field_28 = 1;
    self->field_1C = amount;
    self->value = amount;
}

// A91E20
void InputAction_Reset(InputAction* self) {
    auto* child_2C = self->field_2C.get();
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->value = 0.0f;
    self->field_28 = 0;
    if (!child_2C) return;
    child_2C->field_8 = 0;
    child_2C->field_A = 0;
    child_2C->field_B = 0;
    child_2C->field_D = 0;
    child_2C->field_E = 0;
    child_2C->field_F = 0;
    child_2C->field_10 = 0;
    child_2C->field_9 = 0;
    child_2C->field_C = 0;
    child_2C->field_11 = 0;
    child_2C->field_12 = 0;
    child_2C->field_13 = 0;
    child_2C->field_14 = 0.0f;
    child_2C->field_18 = 0.0f;
    child_2C->field_1C = 0.0f;
    child_2C->field_20 = 0.0f;
}

// A92050
// to polish: 2 places without a name
bool InputAction_AnyBindingForcesUnitScale(InputAction* self) {
    auto* currentDown = self->currentDown.get();
    if (currentDown != advance(currentDown, self->listener * 52)) {
        auto* object = advance(currentDown, self->listener * 52);
        do {
            if (currentDown->field_14 != 0) return true;
            currentDown = advance(currentDown, 52);
        } while (currentDown != object);
    }
    return false;
}

// A92150
InputActionListener* InputActionListener_ScalarDelete(InputActionListener* self, u32 arg1) {
    self->pressed = kTable_InputActionListener;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A92180
void InputManagerBase_Destruct(InputManagerBase* self) {
    g_F8BBF8 = 0;
    self->field_0 = kText_A;
}

// A92260
bool InputManager_IsActionRegistered(InputManager* self, u32 action) {
    if (action < self->field_8 && at<u8>(self->inputAction_4, s32(action) * 48) != 0) return true;
    return false;
}

// A922A0
// to polish: 2 places without a name
void InputManager_RebindAllActions(InputManager* self) {
    auto* inputAction_4 = self->inputAction_4.get();
    if (inputAction_4 != advance(inputAction_4, s32(self->field_8) * 48)) {
        do {
            exe::InputAction_RebindDeviceReferences(inputAction_4);
            inputAction_4 = advance(inputAction_4, 48);
        } while (inputAction_4 != advance(self->inputAction_4.get(), s32(self->field_8) * 48));
    }
}

// A926F0
void InputAction_ApplyModifierName(InputAction* self, String* listener) {
    auto* characters = listener->characters.get();
    if (characters && exe::stricmp(characters, kText_fastRelease) == 0) {
        self->field_B = 1;
        return;
    }
    if (exe::NativeString_EqualsCStringInsensitive(listener, kText_holdPress)) part<u8>(self->currentDown, 0) = 1;
}

// A92790
void InputManager_ReadBindingDescriptor(InputManager* self, s32 arg1, s32 arg2, Object_13* object, float* to) {
    auto* object2 = as<Object_14>(advance(self->inputAction_4.get(), arg1 * 48 + 16));
    if (object2->field_4 <= arg2) {
        object->field_0 = -1;
        object->field_4 = 0;
        object->field_8 = 0;
        object->field_C = -1;
        object->field_10 = 0;
        *to = 0.0f;
        return;
    }
    Object_15* object3 = pointer<Object_15>(arg2 * 52 + object2->field_0);
    object->field_0 = object3->field_4;
    object->field_4 = object3->field_8;
    object->field_8 = object3->field_C;
    object->field_C = object3->field_10;
    object->field_10 = object3->field_14;
    *to = object3->field_30;
}

// A92820
s32 InputManager_CountBindings(InputManager* self, s32 action) {
    return at<s32>(self->inputAction_4, action * 48 + 20);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_InputBackend_ConfigureClass), "auto_camera_and_input", "InputBackend_ConfigureClass", GAME_MEMBER(InputBackend_ConfigureClass)},
    {EXE_ROW(fn::camera_and_input::InputAction_ForceHeld), "auto_camera_and_input", "InputAction_ForceHeld", GAME_MEMBER(InputAction_ForceHeld)},
    {EXE_ROW(fn::camera::BSP_InputAction_Reset), "auto_camera_and_input", "InputAction_Reset", GAME_MEMBER(InputAction_Reset)},
    {EXE_ROW(fn::camera::BSP_InputAction_AnyBindingForcesUnitScale), "auto_camera_and_input", "InputAction_AnyBindingForcesUnitScale", GAME_MEMBER(InputAction_AnyBindingForcesUnitScale)},
    {EXE_ROW(fn::camera_and_input::InputActionListener_ScalarDelete), "auto_camera_and_input", "InputActionListener_ScalarDelete", GAME_MEMBER(InputActionListener_ScalarDelete)},
    {EXE_ROW(fn::camera_and_input::InputManagerBase_Destruct), "auto_camera_and_input", "InputManagerBase_Destruct", GAME_MEMBER(InputManagerBase_Destruct)},
    {EXE_ROW(fn::camera::BSP_InputManager_IsActionRegistered), "auto_camera_and_input", "InputManager_IsActionRegistered", GAME_MEMBER(InputManager_IsActionRegistered)},
    {EXE_ROW(fn::input::bindAgain), "auto_camera_and_input", "InputManager_RebindAllActions", GAME_MEMBER(InputManager_RebindAllActions)},
    {EXE_ROW(fn::camera::BSP_InputAction_ApplyModifierName), "auto_camera_and_input", "InputAction_ApplyModifierName", GAME_MEMBER(InputAction_ApplyModifierName)},
    {EXE_ROW(fn::camera_and_input::InputManager_ReadBindingDescriptor), "auto_camera_and_input", "InputManager_ReadBindingDescriptor", GAME_MEMBER(InputManager_ReadBindingDescriptor)},
    {EXE_ROW(fn::camera_and_input::InputManager_CountBindings), "auto_camera_and_input", "InputManager_CountBindings", GAME_MEMBER(InputManager_CountBindings)},
};
extern "C" const x32::Fn k3a_00A917E0 = GAME_MEMBER(InputBackend_ConfigureClass); extern "C" void k3_00A917E0(x32::Cpu& c) { k3a_00A917E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A926F0 = GAME_MEMBER(InputAction_ApplyModifierName); extern "C" void k3_00A926F0(x32::Cpu& c) { k3a_00A926F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91E20 = GAME_MEMBER(InputAction_Reset); extern "C" void k3_00A91E20(x32::Cpu& c) { k3a_00A91E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
