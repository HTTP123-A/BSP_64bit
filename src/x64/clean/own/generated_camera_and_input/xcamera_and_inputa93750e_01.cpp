// xcamera_and_inputa93750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa93750e_calls.h"
#include "../auto/plain_support.h"
#include "own/input/binding_bridge.h"
#include <cstring>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa93750e {
namespace {
// A93750
void InputManager_InstallActionBinding(InputManager* self, s32 actionIndex, s32 index, s32 kind,
                                       s32 number, u32 device, u32 control, u32 flags, float sensitivity) {
    auto* action = pointer<::input::Action>(self->field_4 + u32(actionIndex) * 48u);
    ::input::BindingEdit edit(&action->bindings);
    if (edit.value.count <= index)
        exe::InputBindingVector_Resize(&action->bindings, s32(u32(index) + 1u));
    auto* item = edit.at(index);
    item->deviceClass = kind;
    item->deviceNumber = number;
    item->device.address = device;
    item->control = control;
    item->isCurved = kind == 2;
    std::memcpy(item->scaleFlags.data(), &flags, sizeof flags);
    item->sensitivity = sensitivity;
    exe::InputAction_RebindDeviceReferences(action);
}

// A93830
void InputManager_AppendDescriptorBinding(InputManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, float x5) {
    exe::InputAction_AppendDescriptorBinding(arg1 * 48 + self->field_4, arg2, arg3, arg4, x5);
}

// A93880
void InputAction_ClearRegistration(InputAction* self) {
    exe::NativeDwordVector_Resize(&self->holdTime24, 0);
    exe::InputBindingVector_Resize(&self->currentDown, 0);
    if (self->field_2C) {
        auto* child_2C = self->field_2C.get();
        if (child_2C) {
            letGo(child_2C);
            self->field_2C.address = 0;
        }
        self->field_2C.address = 0;
    }
    self->previousDown20 = 0;
}

// A93920
void InputManager_UnregisterAction(InputManager* self, s32 extra, s32 arg1) {
    exe::InputAction_ClearRegistration(arg1 * 48 + self->field_4, extra);
}

// A93940
::input::Action* NativeInputActionRecord_Construct(::input::Action* action) {
    action->unknown00 = 0;
    action->isActive = false;
    action->contexts = {};
    action->bindings = {};
    action->listener.address = 0;
    action->valueBefore = action->value = 0.0f;
    action->downBefore = action->down = false;
    return action;
}

// A939C0
void NativeInputActionRecord_Destroy(::input::Action* action) {
    if (auto* listener = action->listener.get()) {
        letGo(listener);
        action->listener.address = 0;
    }
    {
        ::input::BindingEdit edit(&action->bindings);
        exe::InputBindingVector_Resize(&action->bindings, 0);
        exe::free(edit.value.items);
    }
    exe::NativeDwordVector_Resize(&action->contexts, 0);
    exe::free(action->contexts.items);
}

// A93A80
Object_12* NativeInputActionRecord_CopyConstruct(Object_12* self, Object_13* object) {
    self->field_0 = object->field_0;
    self->field_1 = object->field_1;
    auto* object2 = &self->field_4;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    exe::NativeInputContextWords_Assign(object2, 0, &object->field_4);
    auto* inputBindingVector = &self->field_10;
    inputBindingVector->field_0.address = 0;
    inputBindingVector->field_4 = 0;
    inputBindingVector->field_8 = 0;
    exe::NativeInputBindingVector_Assign(inputBindingVector, &object->field_10);
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C.address = 0;
    auto* child_2C = object->field_2C.get();
    if (child_2C) {
        self->field_2C.address = addressOf(child_2C);
        hold(child_2C);
    }
    return self;
}

// A93B30
void NativeInputActionVector_Reserve(Object_3* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 48);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 48;
        Object_12* object = pointer<Object_12>(value + new_);
        if (object) exe::NativeInputActionRecord_CopyConstruct(object, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::NativeInputActionRecord_Destroy(self->field_0 + j * 48, j * 48);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// A93C10
void NativeInputActionVector_Resize(Object_3* self, s32 count) {
    if (count > self->field_8) exe::NativeInputActionVector_Reserve(self, count);
    const s32 value_4 = self->field_4;
    if (value_4 < count) {
        s32 value = value_4 * 48;
        s32 value2 = count - value_4;
        for (;;) {
            Object_8* object = pointer<Object_8>(self->field_0 + value);
            if (object) exe::NativeInputActionRecord_Construct(object);
            value += 48;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (count < self->field_4) {
        --self->field_4;
        exe::NativeInputActionRecord_Destroy(self->field_4 * 48 + self->field_0, count);
    }
    self->field_4 = count;
}

// A93C80
void InputAction_Configure(InputAction* self, s32 extra, u32 arg1, Object_14* object, s32 arg3) {
    if (arg1 >= u32(self->holdTime24.field_4)) exe::NativeInputActionVector_Resize(&self->holdTime24, arg1 + 1);
    InputAction* inputAction = pointer<InputAction>(s32(arg1 * 48) + self->holdTime24.field_0);
    inputAction->previousDown20 = 1;
    if (u8(arg3) != 0) exe::InputAction_ReplaceListener(inputAction);
    exe::NativeInputContextWords_Assign(&inputAction->holdTime24, extra, object);
    auto* child_0 = object->field_0.get();
    if (child_0 != advance(child_0, object->field_4 * 4)) {
        do {
            const s32 value_0 = child_0->field_0;
            if (value_0 != -1) {
                s32 i = self->currentDown.field_4;
                if (value_0 >= i) {
                    const s32 value = value_0 + 1;
                    auto* inputBindingVector = &self->currentDown;
                    exe::NativeDwordVector_Resize_86A430(inputBindingVector, value);
                    for (; i < value; ++i) inputBindingVector->field_0.get()[i] = 0;
                }
            }
            child_0 = advance(child_0, 4);
        } while (child_0 != advance(object->field_0.get(), object->field_4 * 4));
    }
    exe::InputAction_ActivateContext(inputAction, &self->currentDown, self->field_1C, self->field_20);
}

// ---- functions whose arguments come in registers
void enter_A93920(Cpu& c) { enterPrivate(c, 1, [&] { return InputManager_UnregisterAction(incoming<InputManager*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_A93C80(Cpu& c) { enterPrivate(c, 3, [&] { return InputAction_Configure(incoming<InputAction*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0), incomingArgument<Object_14*>(c, 1), incomingArgument<s32>(c, 2)); }); }

extern "C" const x32::Fn k3a_00A93940 = GAME_MEMBER(NativeInputActionRecord_Construct); extern "C" void k3_00A93940(x32::Cpu& c) { k3a_00A93940(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_InputManager_InstallActionBinding), "auto_camera_and_input", "InputManager_InstallActionBinding", GAME_MEMBER(InputManager_InstallActionBinding)},
    {EXE_ROW(fn::camera_and_input::InputManager_AppendDescriptorBinding), "auto_camera_and_input", "InputManager_AppendDescriptorBinding", GAME_MEMBER(InputManager_AppendDescriptorBinding)},
    {EXE_ROW(fn::camera::BSP_InputAction_ClearRegistration), "auto_camera_and_input", "InputAction_ClearRegistration", GAME_MEMBER(InputAction_ClearRegistration)},
    {s32(game::exe::fn::camera::BSP_InputManager_UnregisterAction), "auto_camera_and_input", "InputManager_UnregisterAction", enter_A93920},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_Construct), "auto_camera_and_input", "NativeInputActionRecord_Construct", k3a_00A93940},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_Destroy), "auto_camera_and_input", "NativeInputActionRecord_Destroy", GAME_MEMBER(NativeInputActionRecord_Destroy)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionRecord_CopyConstruct), "auto_camera_and_input", "NativeInputActionRecord_CopyConstruct", GAME_MEMBER(NativeInputActionRecord_CopyConstruct)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionVector_Reserve), "auto_camera_and_input", "NativeInputActionVector_Reserve", GAME_MEMBER(NativeInputActionVector_Reserve)},
    {EXE_ROW(fn::camera::BSP_NativeInputActionVector_Resize), "auto_camera_and_input", "NativeInputActionVector_Resize", GAME_MEMBER(NativeInputActionVector_Resize)},
    {s32(game::exe::fn::camera::BSP_InputAction_Configure), "auto_camera_and_input", "InputAction_Configure", enter_A93C80},
};
extern "C" const x32::Fn k3a_00A93A80 = GAME_MEMBER(NativeInputActionRecord_CopyConstruct); extern "C" void k3_00A93A80(x32::Cpu& c) { k3a_00A93A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93B30 = GAME_MEMBER(NativeInputActionVector_Reserve); extern "C" void k3_00A93B30(x32::Cpu& c) { k3a_00A93B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93C10 = GAME_MEMBER(NativeInputActionVector_Resize); extern "C" void k3_00A93C10(x32::Cpu& c) { k3a_00A93C10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
