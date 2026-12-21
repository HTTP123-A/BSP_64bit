// xcamera_and_inputa92840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa92840e_calls.h"
#include "own/input/binding_bridge.h"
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

void InputAction_ReplaceListener(::input::Action* action) {
    auto* next = as<::input::Listener>(allocate(sizeof(::input::Listener)));
    if (next) {
        next->table = kTable_LogicalTextureBase;
        next->references = 1;
        next->table = kTable_InputActionListener;
        std::memset(&next->pressedQuickly, 0, offsetof(::input::Listener, armedPress) - offsetof(::input::Listener, pressedQuickly));
        ::input::beginListener(next);
    }
    auto* previous = action->listener.get();
    if (previous && !call(imported(kImport_InterlockedDecrement), 0, {&previous->references}))
        callVirtual(previous, 0);
    action->listener.address = addressOf(next);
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

void InputBinding_Destruct(::input::Binding* binding) {
    exe::NativeInputModifierVector_Resize(&binding->mustBeUp, 0);
    exe::free(binding->mustBeUp.items);
    exe::NativeInputModifierVector_Resize(&binding->mustBeDown, 0);
    exe::free(binding->mustBeDown.items);
}

::input::Binding* InputBinding_CopyConstruct(::input::Binding* to, const ::input::Binding* from) {
    to->isUsable = from->isUsable;
    to->isCurved = from->isCurved;
    to->deviceClass = from->deviceClass;
    to->deviceNumber = from->deviceNumber;
    to->device = from->device;
    to->control = from->control;
    to->scaleFlags = from->scaleFlags;
    to->mustBeDown = {};
    exe::NativeInputModifierVector_Assign(&to->mustBeDown, &from->mustBeDown);
    to->mustBeUp = {};
    exe::NativeInputModifierVector_Assign(&to->mustBeUp, &from->mustBeUp);
    to->sensitivity = from->sensitivity;
    return to;
}

void InputBindingVector_Reserve(::input::BindingShell* shell, s32 requested) {
    ::input::BindingEdit edit(shell);
    auto& list = edit.value;
    if (requested < 1) requested = 1;
    if (list.capacity >= requested) return;
    const u32 bytes = static_cast<u32>(requested) * static_cast<u32>(sizeof(::input::Binding));
    auto* block = pointer<::input::Binding>(exe::operator_new(bytes));
    list.relocate([&](s32 i) {
        if (auto* to = edit.element(block, i)) exe::InputBinding_CopyConstruct(to, edit.at(i));
    }, [&](s32 i) { InputBinding_Destruct(edit.at(i)); });
    exe::free(list.items);
    list.items = block;
    list.capacity = requested;
}

struct Descriptor {
    s32 deviceClass, deviceNumber;
    u32 device, control;
    std::array<u8, 4> scaleFlags;
};

::input::Binding* InputBinding_ConstructFromDescriptor(::input::Binding* binding, const Descriptor* source,
                                                      Object_13* required, Object_13* forbidden, float scale) {
    binding->isUsable = false;
    binding->deviceClass = source->deviceClass;
    binding->deviceNumber = source->deviceNumber;
    binding->device.address = source->device;
    binding->control = source->control;
    binding->scaleFlags = source->scaleFlags;
    binding->mustBeDown = {};
    exe::NativeInputModifierVector_Assign(&binding->mustBeDown, required);
    binding->mustBeUp = {};
    exe::NativeInputModifierVector_Assign(&binding->mustBeUp, forbidden);
    binding->sensitivity = scale;
    binding->isCurved = source->deviceClass == ::input::kPad;
    return binding;
}

void InputBindingVector_Resize(::input::BindingShell* shell, s32 size) {
    ::input::BindingEdit edit(shell);
    if (size > edit.value.capacity) exe::InputBindingVector_Reserve(shell, size);
    edit.value.resize(size, [&](s32 i) {
        if (auto* binding = edit.at(i)) {
            binding->isUsable = binding->isCurved = false;
            binding->deviceClass = -1;
            binding->deviceNumber = 0;
            binding->device.address = 0;
            binding->control = 0;
            binding->scaleFlags[0] = 0;
            binding->mustBeDown = {};
            binding->mustBeUp = {};
            binding->sensitivity = 1.0f;
        }
    }, [&](s32 i) {
        shell->count = i;
        InputBinding_Destruct(edit.at(i));
    });
}

void InputAction_AppendDescriptorBinding(::input::Action* action, Descriptor* descriptor,
                                         Object_13* required, Object_13* forbidden, float scale) {
    OnGameStack<::input::Binding, sizeof(::input::Binding)> binding;
    exe::InputBinding_ConstructFromDescriptor(binding.get(), descriptor, required, forbidden, scale);
    exe::NativeInputBindingVector_AppendCopy(&action->bindings, binding.get());
    exe::InputBinding_Destruct(binding.get());
}

void InputAction_RemoveMatchingBinding(::input::Action* action, const Descriptor* source) {
    ::input::BindingEdit edit(&action->bindings);
    const u32 count = static_cast<u32>(edit.value.count);
    u32 index = 0;
    for (; index != count; ++index) {
        const auto& item = *edit.at(static_cast<s32>(index));
        if (source->deviceClass == item.deviceClass && source->deviceNumber == item.deviceNumber &&
            source->control == item.control) break;
    }
    auto* last = edit.at(static_cast<s32>(count - 1));
    auto* to = edit.at(static_cast<s32>(index));
    if (to != last) {
        to->isUsable = last->isUsable;
        to->isCurved = last->isCurved;
        to->deviceClass = last->deviceClass;
        to->deviceNumber = last->deviceNumber;
        to->device = last->device;
        to->control = last->control;
        to->scaleFlags = last->scaleFlags;
        exe::NativeInputModifierVector_Assign(&to->mustBeDown, &last->mustBeDown);
        exe::NativeInputModifierVector_Assign(&to->mustBeUp, &last->mustBeUp);
        to->sensitivity = last->sensitivity;
    }
    exe::InputBinding_Destruct(last);
    edit.value.count = static_cast<s32>(count - 1);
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
