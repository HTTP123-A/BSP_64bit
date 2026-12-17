// xcamera_and_inputa92840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa92840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa92840e {
namespace {
// A92840
void InputActions_RetargetMouseBindings_Provisional(InputActions* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    if (child_4 != advance(child_4, self->field_8 * 48)) {
        Object_3* object{};
        Object_4* object2{};
        s32 i{};
        s32 j{};
        s32 value{};
        Object_5* object3{};
        s32 k{};
        s32 value2{};
        do {
            const s32 value3 = 0;
            for (k = 0; k < child_4->field_14; ++k) {
                object2 = pointer<Object_4>(child_4->field_10 + k * 52);
                if (object2->field_4 == 1) object2->field_C = arg1;
                value2 = 0;
                for (j = 0; j < object2->field_1C; ++j) {
                    object = pointer<Object_3>(object2->field_18 + j * 20);
                    if (object->field_0 == 1) object->field_8 = arg1;
                }
                value = 0;
                for (i = 0; i < object2->field_28; ++i) {
                    object3 = pointer<Object_5>(object2->field_24 + i * 20);
                    if (object3->field_0 == 1) object3->field_8 = arg1;
                }
            }
            child_4 = advance(child_4, 48);
        } while (child_4 != advance(self->field_4.get(), self->field_8 * 48));
    }
}

// A92910
// to polish: 4 places without a name
bool InputManager_ActionsShareBinding(InputManager* self, s32 a, s32 b) {
    const s32 value_4 = self->field_4;
    Object_7* object = pointer<Object_7>(a * 48 + value_4 + 16);
    const s32 value_42 = object->field_4;
    Object_8* object2 = pointer<Object_8>(b * 48 + value_4 + 16);
    if (value_42 > 0) {
        Object_9* object3 = pointer<Object_9>(object->field_0 + 16);
        s32 value = 0;
        do {
            if (object3->field_0 != -1 && at<s32>(object3, -12) != -1) {
                const s32 value_43 = object2->field_4;
                if (value_43 > 0) {
                    Object_10* object4 = pointer<Object_10>(object2->field_0 + 16);
                    s32 value2 = 0;
                    do {
                        if (object4->field_0 != -1 && at<s32>(object4, -12) != -1 && at<s32>(object3, -12) == at<s32>(object4, -12) && object3->field_0 == object4->field_0) {
                            return true;
                        }
                        ++value2;
                        object4 = advance(object4, 52);
                    } while (value2 < value_43);
                }
            }
            ++value;
            object3 = advance(object3, 52);
        } while (value < value_42);
    }
    return false;
}

// A92AA0
void InputAction_ForcePressed(InputAction* self, float x1, s32* to) {
    self->field_1C = 0.0f;
    part<u8>(self->field_20, 0) = 0;
    self->field_28 = 1;
    self->value = x1;
    if (*to != 0) exe::InputAction_ApplyModifierName(self->inputAction_2C, to);
}

// A92B70
void InputAction_ReplaceListener(InputAction* self) {
    auto* allocate2 = as<InputAction>(allocate(36u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->table = kTable_LogicalTextureBase;
        allocate2->holdTime24 = 1;
        allocate2->table = kTable_InputActionListener;
        allocate2->down28 = 0;
        allocate2->field_A = 0;
        allocate2->field_B = 0;
        allocate2->field_D = 0;
        allocate2->field_E = 0;
        allocate2->field_F = 0;
        part<u8>(allocate2->currentDown.field_0, 0) = 0;
        allocate2->field_9 = 0;
        allocate2->currentHold = 0;
        part<u8>(allocate2->currentDown.field_0, 1) = 0;
        part<u8>(allocate2->currentDown.field_0, 2) = 0;
        part<u8>(allocate2->currentDown.field_0, 3) = 0;
        allocate2->listener = bitsOf(0.0f);
        allocate2->hasListener = 0.0f;
        allocate2->field_1C = 0.0f;
        allocate2->field_20 = 0.0f;
    }
    auto* inputAction_2C = self->inputAction_2C.get();
    if (inputAction_2C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&inputAction_2C->holdTime24}) == 0) {
        callVirtual(inputAction_2C, 0);
    }
    self->inputAction_2C.address = addressOf(allocate2);
}

// A92EE0
Object_13* NativeInputModifierVector_Assign(Object_13* self, Object_13* src) {
    exe::NativeInputModifierVector_Resize(self, 0);
    exe::NativeInputModifierVector_Reserve(self, src->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < src->field_4; ++i) {
        const s32 value_8 = self->field_8;
        Object_14* object = pointer<Object_14>(src->field_0 + i * 20);
        if (self->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::NativeInputModifierVector_Reserve(self, value2);
        }
        Object_15* object2 = pointer<Object_15>(self->field_0 + self->field_4 * 20);
        if (object2) {
            object2->field_0 = object->field_0;
            object2->field_4 = object->field_4;
            object2->field_8 = object->field_8;
            object2->field_C = object->field_C;
            object2->field_10 = object->field_10;
        }
        ++self->field_4;
    }
    return self;
}

// A93070
void InputBinding_Destruct(InputBinding* self) {
    auto* object = &self->field_24;
    exe::NativeInputModifierVector_Resize(object, 0);
    exe::free(object->field_0);
    auto* object2 = &self->field_18;
    exe::NativeInputModifierVector_Resize(object2, 0);
    exe::free(object2->field_0);
}

// A93100
InputBinding* InputBinding_CopyConstruct(InputBinding* self, Object_17* object) {
    self->field_0 = object->field_0;
    self->field_1 = object->field_1;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    auto* object2 = &self->field_18;
    self->field_14 = object->field_14;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    exe::NativeInputModifierVector_Assign(object2, &object->field_18);
    auto* object3 = &self->field_24;
    object3->field_0 = 0;
    object3->field_4 = 0;
    object3->field_8 = 0;
    exe::NativeInputModifierVector_Assign(object3, &object->field_24);
    self->field_30 = object->field_30;
    return self;
}

// A93220
void InputBindingVector_Reserve(InputBindingVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 52);
    if (self->field_4 > 0) {
        s32 value = 0;
        do {
            const s32 value2 = value * 52;
            InputBinding* inputBinding = pointer<InputBinding>(value2 + new_);
            if (inputBinding) exe::InputBinding_CopyConstruct(inputBinding, self->field_0 + value2);
            ++value;
        } while (value < self->field_4);
        const s32 value3 = 0;
        for (s32 i = 0; i < self->field_4; ++i) {
            const s32 value4 = self->field_0 + i * 52;
            Object_13* object = pointer<Object_13>(value4 + 36);
            exe::NativeInputModifierVector_Resize(object, 0);
            exe::free(object->field_0);
            Object_13* object2 = pointer<Object_13>(value4 + 24);
            exe::NativeInputModifierVector_Resize(object2, 0);
            exe::free(object2->field_0);
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// A93350
InputBinding* InputBinding_ConstructFromDescriptor(InputBinding* self, Object_19* descriptor, Object_13* required, Object_13* forbidden, float scale) {
    self->field_0 = 0;
    self->field_4 = descriptor->field_0;
    self->field_8 = descriptor->field_4;
    self->field_C = descriptor->field_8;
    self->field_10 = descriptor->field_C;
    self->field_14 = descriptor->field_10;
    auto* object = &self->field_18;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    exe::NativeInputModifierVector_Assign(object, required);
    auto* object2 = &self->field_24;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    exe::NativeInputModifierVector_Assign(object2, forbidden);
    self->field_30 = scale;
    self->field_1 = descriptor->field_0 == 2;
    return self;
}

// A93500
void InputBindingVector_Resize(InputBindingVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::InputBindingVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 52;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_20* object = pointer<Object_20>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_1 = 0;
                object->field_4 = -1;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
                object->field_20 = 0;
                object->field_24 = 0;
                object->field_28 = 0;
                object->field_2C = 0;
                object->field_30 = 1.0f;
            }
            value += 52;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value4 = self->field_4 * 52 + self->field_0;
        Object_13* object2 = pointer<Object_13>(value4 + 36);
        exe::NativeInputModifierVector_Resize(object2, 0);
        exe::free(object2->field_0);
        Object_13* object3 = pointer<Object_13>(value4 + 24);
        exe::NativeInputModifierVector_Resize(object3, 0);
        exe::free(object3->field_0);
    }
    self->field_4 = arg1;
}

// A93620
void InputAction_AppendDescriptorBinding(InputAction* self, Object_19* descriptor, Object_13* required, Object_13* forbidden, float scale) {
    InputBinding inputBinding{};
    exe::NativeInputBindingVector_AppendCopy(&self->currentDown, exe::InputBinding_ConstructFromDescriptor(&inputBinding, descriptor, required, forbidden, scale));
    exe::InputBinding_Destruct(&inputBinding);
}

// A93690
// to polish: 4 places without a name
void InputAction_RemoveMatchingBinding(InputAction* self, Object_21* object) {
    auto* child_0 = self->currentDown.field_0.get();
    if (child_0 != advance(child_0, self->listener * 52)) {
        const s32 value_0 = object->field_0;
        auto* object2 = advance(child_0, self->listener * 52);
        while (value_0 != child_0->field_4 || object->field_4 != child_0->field_8 || object->field_C != child_0->field_10) {
            child_0 = advance(child_0, 52);
            if (child_0 == object2) break;
        }
    }
    const s32 listener = self->listener;
    auto* child_02 = self->currentDown.field_0.get();
    if (child_0 != advance(child_02, (listener - 1) * 52)) {
        auto* inputBinding = as<InputBinding>(advance(child_02, listener * 52 + -52));
        child_0->field_0 = inputBinding->field_0;
        child_0->field_1 = inputBinding->field_1;
        child_0->field_4 = inputBinding->field_4;
        child_0->field_8 = inputBinding->field_8;
        child_0->field_C = inputBinding->field_C;
        child_0->field_10 = inputBinding->field_10;
        child_0->field_14 = inputBinding->field_14;
        exe::NativeInputModifierVector_Assign(&child_0->field_18, &inputBinding->field_18);
        exe::NativeInputModifierVector_Assign(&child_0->field_24, &inputBinding->field_24);
        child_0->field_30 = inputBinding->field_30;
    }
    auto* inputBinding2 = as<InputBinding>(advance(self->currentDown.field_0.get(), self->listener * 52 + -52));
    exe::InputBinding_Destruct(inputBinding2);
    --self->listener;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_InputActions_RetargetMouseBindings_Provision), "auto_camera_and_input", "InputActions_RetargetMouseBindings_Provisional", GAME_MEMBER(InputActions_RetargetMouseBindings_Provisional)},
    {EXE_ROW(fn::camera::BSP_InputManager_ActionsShareBinding), "auto_camera_and_input", "InputManager_ActionsShareBinding", GAME_MEMBER(InputManager_ActionsShareBinding)},
    {EXE_ROW(fn::camera_and_input::InputAction_ForcePressed), "auto_camera_and_input", "InputAction_ForcePressed", GAME_MEMBER(InputAction_ForcePressed)},
    {EXE_ROW(fn::camera::BSP_InputAction_ReplaceListener), "auto_camera_and_input", "InputAction_ReplaceListener", GAME_MEMBER(InputAction_ReplaceListener)},
    {EXE_ROW(fn::camera::BSP_NativeInputModifierVector_Assign), "auto_camera_and_input", "NativeInputModifierVector_Assign", GAME_MEMBER(NativeInputModifierVector_Assign)},
    {EXE_ROW(fn::binding::end), "auto_camera_and_input", "InputBinding_Destruct", GAME_MEMBER(InputBinding_Destruct)},
    {EXE_ROW(fn::binding::copy), "auto_camera_and_input", "InputBinding_CopyConstruct", GAME_MEMBER(InputBinding_CopyConstruct)},
    {EXE_ROW(fn::binding::reserve), "auto_camera_and_input", "InputBindingVector_Reserve", GAME_MEMBER(InputBindingVector_Reserve)},
    {EXE_ROW(fn::camera::BSP_InputBinding_ConstructFromDescriptor), "auto_camera_and_input", "InputBinding_ConstructFromDescriptor", GAME_MEMBER(InputBinding_ConstructFromDescriptor)},
    {EXE_ROW(fn::camera::BSP_InputBindingVector_Resize), "auto_camera_and_input", "InputBindingVector_Resize", GAME_MEMBER(InputBindingVector_Resize)},
    {EXE_ROW(fn::camera::BSP_InputAction_AppendDescriptorBinding), "auto_camera_and_input", "InputAction_AppendDescriptorBinding", GAME_MEMBER(InputAction_AppendDescriptorBinding)},
    {EXE_ROW(fn::camera_and_input::InputAction_RemoveMatchingBinding), "auto_camera_and_input", "InputAction_RemoveMatchingBinding", GAME_MEMBER(InputAction_RemoveMatchingBinding)},
};
extern "C" const x32::Fn k3a_00A92840 = GAME_MEMBER(InputActions_RetargetMouseBindings_Provisional); extern "C" void k3_00A92840(x32::Cpu& c) { k3a_00A92840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93500 = GAME_MEMBER(InputBindingVector_Resize); extern "C" void k3_00A93500(x32::Cpu& c) { k3a_00A93500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92B70 = GAME_MEMBER(InputAction_ReplaceListener); extern "C" void k3_00A92B70(x32::Cpu& c) { k3a_00A92B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92EE0 = GAME_MEMBER(NativeInputModifierVector_Assign); extern "C" void k3_00A92EE0(x32::Cpu& c) { k3a_00A92EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93070 = GAME_MEMBER(InputBinding_Destruct); extern "C" void k3_00A93070(x32::Cpu& c) { k3a_00A93070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93100 = GAME_MEMBER(InputBinding_CopyConstruct); extern "C" void k3_00A93100(x32::Cpu& c) { k3a_00A93100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93220 = GAME_MEMBER(InputBindingVector_Reserve); extern "C" void k3_00A93220(x32::Cpu& c) { k3a_00A93220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93350 = GAME_MEMBER(InputBinding_ConstructFromDescriptor); extern "C" void k3_00A93350(x32::Cpu& c) { k3a_00A93350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93620 = GAME_MEMBER(InputAction_AppendDescriptorBinding); extern "C" void k3_00A93620(x32::Cpu& c) { k3a_00A93620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92910 = GAME_MEMBER(InputManager_ActionsShareBinding); extern "C" void k3_00A92910(x32::Cpu& c) { k3a_00A92910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
