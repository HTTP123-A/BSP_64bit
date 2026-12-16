// xcamera_and_inputa99710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa99710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa99710e {
namespace {
// A99710
// to polish: 3 places without a name
String* JoystickInputDevice_ControlName(JoystickInputDevice* self, String* string, s32 arg2) {
    exe::NativeString_Assign(string, s32(game::exe::var::strings::empty));
    const s32 value = arg2 * 3;
    auto* object = as<Object_5>(advance(self, value * 4 + 668));
    if (at<s32>(self, value * 4 + 668) == 0) return string;
    auto* string3 = as<String>(advance(self->objects.get(), object->field_4 * 28));
    string->assign(*string3);
    const s32 value_0 = object->field_0;
    String string2{};
    s32 value2{};
    char* characters{};
    if (value_0 != 3 && value_0 != 5) {
        if (value_0 != 4 && value_0 != 6) {
            if (value_0 == 7) {
                exe::NativeString_Assign(&string2, kText_Up);
                exe::NativeString_Append(string, &string2);
                exe::NativeString_DestroyStorage(&string2);
                return string;
            }
            if (value_0 == 8) {
                exe::NativeString_Assign(&string2, kText_Down);
                exe::NativeString_Append(string, &string2);
                exe::NativeString_DestroyStorage(&string2);
            }
            return string;
        }
        exe::NativeString_Assign(&string2, kText_Right);
        exe::NativeString_Append(string, &string2);
        characters = string2.characters.get();
        if (!characters) return string;
        value2 = string2.length + 1;
    }
    else {
        exe::NativeString_Assign(&string2, kText_Left);
        const s32 length2 = string2.length;
        characters = string2.characters.get();
        if (length2 != 0) {
            const s32 length3 = string->length;
            exe::NativeString_Resize(string, length2 + length3, 1);
            std::memcpy(string->characters.get() + length3, characters, u32(length2));
        }
        if (!characters) return string;
        value2 = length2 + 1;
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    return string;
}

// A99920
s32 JoystickInputDevice_ObjectCallbackA(s32 arg1, JoystickInputDevice* joystickInputDevice) {
    return exe::JoystickInputDevice_DescribeObject(joystickInputDevice, arg1);
}

// A99940
// to polish: block left with break, long
JoystickInputDevice* JoystickInputDevice_Construct(JoystickInputDevice* self, Object_9* object, Object_6* object2) {
    Object_11& local4 = argumentObject<Object_11>(1);
    exe::GamepadInputDevice_Initialize_Provisional(self);
    auto* string = &self->productName;
    self->assignedSlot = kTable_JoystickInputDevice;
    string->length = 0;
    string->characters.address = 0;
    const s32 value = addressOf(advance(local4.field_4.get(), 300));
    self->effectKind = 0;
    self->directionMode = 0;
    s32 value2{};
    if (value == 0) {
        value2 = 0;
    }
    else {
        value2 = s32(std::strlen(as<char>(pointer<void>(value))));
    }
    exe::NativeString_Resize(string, value2, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value), u32(string->length));
    bool leave{};
    bool yes{};
    do {
        auto* characters2 = string->characters.get();
        leave = false;
        if (characters2) {
            const s32 strstr = exe::strstr(characters2, kText_Xbox);
            if (strstr != 0 && strstr - s32(string->characters.address) != -1) break;
        }
        auto* characters3 = string->characters.get();
        if (characters3) {
            const s32 strstr2 = exe::strstr(characters3, kText_XBOX);
            if (strstr2 != 0 && strstr2 - s32(string->characters.address) != -1) break;
        }
        auto* characters4 = string->characters.get();
        if (!characters4) {
            yes = false;
            leave = true;
        }
        else {
            const s32 strstr3 = exe::strstr(characters4, kText_XBox);
            if (strstr3 == 0 || strstr3 - s32(string->characters.address) == -1) {
                yes = false;
                leave = true;
            }
        }
    } while (false);
    if (!leave) {
        auto* characters5 = string->characters.get();
        if (!characters5) {
            yes = false;
        }
        else {
            const s32 strstr4 = exe::strstr(characters5, kText__360);
            yes = strstr4 != 0 && strstr4 - s32(string->characters.address) != -1;
        }
    }
    self->xbox360 = yes;
    self->valid = 0;
    self->effects.field_0 = 0;
    self->effects.field_4 = 0;
    self->field_B20 = -1;
    self->feedbackAxisOffsets = -1;
    self->feedbackAxisCount = 0;
    auto* object3 = &self->field_2A4;
    s32 value3 = 90;
    for (;;) {
        at<s32>(object3, -8) = 0;
        at<s32>(object3, -4) = -1;
        object3->field_0 = 0;
        object3 = advance(object3, 12);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    auto* p = &self->directInput;
    callInterface(local4.field_0.get(), 3, {advance(local4.field_4.get(), 4), p, 0});
    self->objectCount = 0;
    self->describedCount = 0;
    std::memset(&self->usedButtonSlots, 0, 60u);
    auto* p2 = (*p).get();
    self->nextAxisBinding = 1;
    callInterface(p2, 4, {kFunction_JoystickInputDevice_CountObjectsCallbackA, self, 0});
    const s32 objectCount = self->objectCount;
    const u32 value5 = (highProductUnsigned(u32(objectCount), 28u) != 0u ? -1 : 0) | objectCount * 28;
    const u32 value6 = value5 + 4;
    auto* new_ = exe::operator_new((value6 < value5 ? -1 : 0) | value6);
    local4.field_0.address = addressOf(new_);
    Object_6* child_4{};
    if (!new_) {
        child_4 = nullptr;
    }
    else {
        new_->table = objectCount;
        auto* object4 = as<Object_6>(new_->items_4);
        local4.field_4.address = addressOf(object4);
        exe::function_BF7CD1(object4, 28, objectCount, kFunction_JoystickObject_InitializeName_Provisional, kFunction_JoystickObject_DestroyName_Provisional);
        child_4 = local4.field_4.get();
    }
    self->objects.address = addressOf(child_4);
    const s32 value7 = 0;
    for (s32 i = 0; i < self->objectCount; ++i) at<u8>(self->objects, i * 28 + 12) = 0;
    const s32 objectCount2 = self->objectCount;
    self->previousState = addressOf(exe::operator_new((highProductUnsigned(u32(objectCount2), 4u) != 0u ? -1 : 0) | objectCount2 * 4));
    const s32 objectCount3 = self->objectCount;
    const s32 new_2 = addressOf(exe::operator_new((highProductUnsigned(u32(objectCount3), 4u) != 0u ? -1 : 0) | objectCount3 * 4));
    const s32 objectCount4 = self->objectCount;
    self->currentState = new_2;
    self->field_280 = objectCount4 * 4;
    self->dataFormat = 24;
    self->field_278 = 16;
    self->field_27C = 1;
    self->field_284 = objectCount4;
    self->formatObjects = addressOf(exe::operator_new((highProductUnsigned(u32(objectCount4), 16u) != 0u ? -1 : 0) | objectCount4 * 16));
    callInterface((*p).get(), 4, {kFunction_JoystickInputDevice_ObjectCallbackA, self, 0});
    callInterface((*p).get(), 11, {&self->dataFormat});
    Object_12 local3{};
    if (self->describedCount > 0) {
        local4.field_4.address = 0;
        s32 value8 = 0;
        do {
            auto* p3 = (*p).get();
            local3.field_8 = value8 * 4;
            local3.field_0 = 24;
            local3.field_4 = 16;
            local3.field_C = 1;
            if (callInterface<s32>(p3, 5, {4, &local3}) == 0) {
                auto* object5 = as<Object_7>(&self->objects->items_C[s32(local4.field_4.address)]);
                object5->field_0 = 1;
                object5->field_4 = local3.field_10;
                object5->field_8 = local3.field_14;
                object5->field_C = local3.field_14 - object5->field_4;
            }
            local4.field_4.address = addressOf(advance(local4.field_4.get(), 28));
            ++value8;
        } while (value8 < self->describedCount);
    }
    s32* p4 = pointer<s32>((*p)->table + 52);
    const s32 provisional = exe::Platform_GetWindow_Provisional(g_109CF04);
    auto* p5 = (*p).get();
    call(u32(*p4), p5, {p5, provisional, 5});
    if (self->feedbackAxisCount != 0) {
        auto* p6 = (*p).get();
        local3.field_0 = 20;
        local3.field_4 = 16;
        local3.field_8 = 0;
        local3.field_C = 0;
        local3.field_10 = 0;
        callInterface(p6, 6, {9, &local3});
        Object_10 local{};
        local.field_0 = 0;
        local.field_4 = 0;
        local4.field_0.address = 0;
        Object_11 local2{};
        local2.field_0.address = 0;
        local2.field_4.address = 0;
        std::memset(&local3.field_18, 0, 56u);
        const s32 feedbackAxisCount = self->feedbackAxisCount;
        local3.field_20 = -1;
        local3.field_2C = -1;
        local3.field_38.address = addressOf(&self->feedbackAxisOffsets);
        local3.field_3C.address = addressOf(&local);
        const s32 effectKind = self->effectKind;
        local3.field_18 = 56;
        local3.field_1C = 18;
        local3.field_24 = 0;
        local3.field_28 = 10000;
        local3.field_30 = 0;
        local3.field_34 = feedbackAxisCount;
        local3.field_40 = 0;
        local3.field_4C = 0;
        if (effectKind == 0) {
            local3.field_44 = 4;
            local3.field_48.address = addressOf(&local4);
        }
        else if (effectKind == 1) {
            local3.field_44 = 8;
            local3.field_48.address = addressOf(&local2);
        }
        auto* object6 = &self->effects;
        local4.field_4.address = addressOf(pointer<Object_6>(0x2));
        s32 effectKind2{};
        s32 value9{};
        Object_6* child_42{};
        do {
            do {
                effectKind2 = self->effectKind;
                if (effectKind2 == 0) {
                    value9 = game::exe::var::rdata::rdata_D78F5C;
                }
                else {
                    if (effectKind2 != 1) break;
                    value9 = game::exe::var::rdata::rdata_D78F6C;
                }
                callInterface((*p).get(), 18, {value9, &local3.field_18, object6, 0});
            } while (false);
            object6 = advance(object6, 4);
            child_42 = local4.field_4.get();
            local4.field_4.address = addressOf(advance(child_42, -1));
        } while (child_42 != pointer<Object_6>(0x1));
    }
    self->inhibited = 0;
    self->field_6D4 = 0;
    self->lastInputObject = 0;
    self->activityDeadline = 0.0f;
    exe::JoystickInputDevice_Poll(self, 0);
    exe::JoystickInputDevice_Poll(self, 0);
    return self;
}

// A99E90
// to polish: 2 places without a name
void MouseDevice_UpdateButtonHistory(MouseDevice* self) {
    auto* object = as<Object_15>(self->items_C);
    const s32 value = -12 - s32(addressOf(self));
    for (;;) {
        object->field_100 = u8(object->items_0[0]);
        object->items_0[0] = callVirtual<s32>(self, 8, {advance(object, value)});
        object = advance(object, 1);
        if (s32(addressOf(advance(object, value))) >= 256) return;
    }
}

// A99F10
s32 native_mouse_accumulated_x(MouseInputDevice* self) {
    return self->field_228;
}

// A99F20
s32 native_mouse_accumulated_y(MouseInputDevice* self) {
    return self->field_22C;
}

// A99F30
s32 native_mouse_accumulated_z(MouseInputDevice* self) {
    return self->doubleClickSeconds;
}

// A99F40
s32 set_native_mouse_accumulated_x(MouseInputDevice* self, s32 arg1) {
    self->field_228 = arg1;
    return arg1;
}

// A99F50
s32 set_native_mouse_accumulated_y(MouseInputDevice* self, s32 arg1) {
    self->field_22C = arg1;
    return arg1;
}

// A99F60
s32 set_native_mouse_accumulated_z(MouseInputDevice* self, s32 arg1) {
    self->doubleClickSeconds = arg1;
    return arg1;
}

// A9A100
s32 native_mouse_device_name() {
    return kText_Mouse;
}

// A9A140
void MouseInput_SetCooperativeLevel_Provisional(MouseInput* self, s32 arg1) {
    auto* object = (*self->field_20C.get()).get();
    auto* platform = g_109CF04.get();
    const s32 provisional = exe::Platform_GetWindow_Provisional(platform);
    call(u32(object->field_34), platform, {self->field_20C, provisional, arg1});
    self->field_234 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_ControlName), "auto_camera_and_input", "JoystickInputDevice_ControlName", GAME_MEMBER(JoystickInputDevice_ControlName)},
    {EXE_ROW(fn::camera::BSP_JoystickInputDevice_ObjectCallbackA), "auto_camera_and_input", "JoystickInputDevice_ObjectCallbackA", GAME_STDCALL(JoystickInputDevice_ObjectCallbackA)},
    {EXE_ROW(fn::camera::BSP_JoystickInputDevice_Construct), "auto_camera_and_input", "JoystickInputDevice_Construct", GAME_MEMBER(JoystickInputDevice_Construct)},
    {EXE_ROW(fn::mouse::updateButtonHistory), "auto_camera_and_input", "MouseDevice_UpdateButtonHistory", GAME_MEMBER(MouseDevice_UpdateButtonHistory)},
    {EXE_ROW(fn::camera_and_input::native_mouse_accumulated_x), "auto_camera_and_input", "native_mouse_accumulated_x", GAME_MEMBER(native_mouse_accumulated_x)},
    {EXE_ROW(fn::camera_and_input::native_mouse_accumulated_y), "auto_camera_and_input", "native_mouse_accumulated_y", GAME_MEMBER(native_mouse_accumulated_y)},
    {EXE_ROW(fn::camera_and_input::native_mouse_accumulated_z), "auto_camera_and_input", "native_mouse_accumulated_z", GAME_MEMBER(native_mouse_accumulated_z)},
    {EXE_ROW(fn::camera_and_input::set_native_mouse_accumulated_x), "auto_camera_and_input", "set_native_mouse_accumulated_x", GAME_MEMBER(set_native_mouse_accumulated_x)},
    {EXE_ROW(fn::camera_and_input::set_native_mouse_accumulated_y), "auto_camera_and_input", "set_native_mouse_accumulated_y", GAME_MEMBER(set_native_mouse_accumulated_y)},
    {EXE_ROW(fn::camera_and_input::set_native_mouse_accumulated_z), "auto_camera_and_input", "set_native_mouse_accumulated_z", GAME_MEMBER(set_native_mouse_accumulated_z)},
    {EXE_ROW(fn::camera_and_input::native_mouse_device_name), "auto_camera_and_input", "native_mouse_device_name", GAME_STDCALL(native_mouse_device_name)},
    {EXE_ROW(fn::camera_and_input::MouseInput_SetCooperativeLevel_Provisional), "auto_camera_and_input", "MouseInput_SetCooperativeLevel_Provisional", GAME_MEMBER(MouseInput_SetCooperativeLevel_Provisional)},
};
extern "C" const x32::Fn k3a_00A99940 = GAME_MEMBER(JoystickInputDevice_Construct); extern "C" void k3_00A99940(x32::Cpu& c) { k3a_00A99940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
