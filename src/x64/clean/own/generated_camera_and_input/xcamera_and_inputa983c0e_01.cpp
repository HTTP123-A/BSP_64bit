// xcamera_and_inputa983c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa983c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa983c0e {
namespace {
// A983C0
s32 InputBackend_EnumerateDevices_Provisional(InputDeviceManager* self) {
    self->field_F4 = 0;
    return callInterface<s32>(self->field_E0.get(), 4, {0, kFunction_InputDeviceManager_EnumDevicesCallbackA, self, 1});
}

// A98400
s32 JoystickInputDevice_ResetFeedback(JoystickInputDevice* self) {
    callInterface(pointer<void>(part<s32>(self->assignedSlot, 544)), 22, {2});
    callInterface(pointer<void>(part<s32>(self->assignedSlot, 544)), 22, {32});
    return callInterface<s32>(pointer<void>(part<s32>(self->assignedSlot, 544)), 22, {1});
}

// A98750
// to polish: 2 places without a name
s32 JoystickInputDevice_QueryRelative(JoystickInputDevice* self, s32 arg1) {
    const s32 value = arg1 * 3;
    auto* object = as<Object_5>(advance(self, value * 4));
    if (at<s32>(self, value * 4 + 668) != 0 && object->field_2A4 != 0) return 1;
    return 0;
}

// A98940
// to polish: 41 places without a name
float JoystickInputDevice_BindingValue(JoystickInputDevice* self, Object_6* object) {
    const s32 value_0 = object->field_0;
    switch (value_0) {
    case 1: {
        if (at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 100)), object->field_4 * 4) == 0) return 0.0f;
        break;
    }
    case 2: {
        const s32 value_4 = object->field_4;
        s32* p = pointer<s32>(part<s32>(self->usedButtonSlots, 100));
        const s32 value = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), value_4 * 28 + 24);
        if (p[value_4] == value - (value >> 31) >> 1) return 0.0f;
        Object_7* object2 = pointer<Object_7>(part<s32>(self->usedButtonSlots, 92));
        const s32 value2 = value_4 * 7;
        const float x = float(p[value_4] - at<s32>(object2, value2 * 4 + 16));
        const float x2 = x / float(at<s32>(object2, value2 * 4 + 24));
        return x2 + x2 - 1.0f;
    }
    case 3: {
        const s32 value_42 = object->field_4;
        s32* p2 = pointer<s32>(part<s32>(self->usedButtonSlots, 100));
        const s32 value3 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), value_42 * 28 + 24);
        if (p2[value_42] >= value3 - (value3 >> 31) >> 1) return 0.0f;
        Object_7* object3 = pointer<Object_7>(part<s32>(self->usedButtonSlots, 92));
        const s32 value4 = value_42 * 7;
        const float x3 = float(p2[value_42] - at<s32>(object3, value4 * 4 + 16));
        const float x4 = 1.0f - x3 / float(at<s32>(object3, value4 * 4 + 24));
        return x4;
    }
    case 4: {
        const s32 value_43 = object->field_4;
        s32* p3 = pointer<s32>(part<s32>(self->usedButtonSlots, 100));
        const s32 value5 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), value_43 * 28 + 24);
        if (p3[value_43] <= value5 - (value5 >> 31) >> 1) return 0.0f;
        Object_7* object4 = pointer<Object_7>(part<s32>(self->usedButtonSlots, 92));
        const s32 value6 = value_43 * 7;
        const float x5 = float(p3[value_43] - at<s32>(object4, value6 * 4 + 16));
        return x5 / float(at<s32>(object4, value6 * 4 + 24));
    }
    case 5: {
        const s32 value7 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 100)), object->field_4 * 4);
        if (value7 != 22500 && value7 != 27000 && value7 != 31500) return 0.0f;
        break;
    }
    case 6: {
        const s32 value8 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 100)), object->field_4 * 4);
        if (value8 != 4500 && value8 != 9000 && value8 != 13500) return 0.0f;
        break;
    }
    case 7: {
        const s32 value9 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 100)), object->field_4 * 4);
        if (value9 != 31500 && value9 != 0 && value9 != 4500) return 0.0f;
        break;
    }
    case 8: {
        const s32 value10 = at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 100)), object->field_4 * 4);
        if (value10 != 13500 && value10 != 18000 && value10 != 22500) return 0.0f;
        break;
    }
    default: {
        return 0.0f;
    }
    }
    return 1.0f;
}

// A98B90
s32 JoystickInputDevice_CountObjectsCallbackA(Object_8* object, Object_9* object2) {
    if (object->field_18 & 0x1Fu) ++object2->field_22C;
    return 1;
}

// A98BB0
s32 JoystickInputDevice_SetRelativeBinding(JoystickInputDevice* self, s32 arg1, s32 arg2) {
    const s32 value = arg1 * 3;
    at<u8>(self, value * 4 + 676) = u8(arg2);
    return value;
}

// A98BD0
// to polish: 2 places without a name, block left with break
bool JoystickInputDevice_QueryDown(JoystickInputDevice* self, s32 arg1) {
    do {
        if (self->xbox360 != 0) {
            float leftTrigger{};
            if (arg1 == 21) {
                leftTrigger = self->leftTrigger;
            }
            else {
                if (arg1 != 22) {
                    if (arg1 == 64) return false;
                    break;
                }
                leftTrigger = self->field_B44;
            }
            if (!(leftTrigger > 0.5f)) return false;
            return true;
        }
    } while (false);
    if (self->usedButtonSlots[88] == 0 || self->inhibited != 0) return false;
    const s32 value = arg1 * 3;
    auto* object = as<Object_6>(advance(self, value * 4 + 668));
    if (at<s32>(self, value * 4 + 668) == 0) return false;
    return exe::JoystickInputDevice_BindingDown(self, object);
}

// A98C50
// to polish: 2 places without a name
float JoystickInputDevice_QueryValue(JoystickInputDevice* self, s32 arg1) {
    if (self->xbox360 != 0) {
        if (arg1 == 21) return self->leftTrigger;
        if (arg1 == 22) return self->field_B44;
        if (arg1 == 64) return 0.0f;
    }
    if (self->usedButtonSlots[88] == 0 || self->inhibited != 0) return 0.0f;
    const s32 value = arg1 * 3;
    auto* object = as<Object_6>(advance(self, value * 4 + 668));
    if (at<s32>(self, value * 4 + 668) == 0) return 0.0f;
    return exe::JoystickInputDevice_BindingValue(self, object);
}

// A98CC0
// to polish: 6 places without a name, block left with break
void GamepadForce_SetJoystickOutput(JoystickInputDevice* self, s32 arg1, s32 arg2) {
    Object_10& local3 = argumentObject<Object_10>(1);
    const s32 value_0 = local3.field_0;
    if (at<s32>(&self->effects, value_0 * 4) == 0) return;
    auto* result = callVirtual<Object_12*>(g_1090AB0.get(), 5);
    if (float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))) > self->activityDeadline) {
        local3.field_4 = 0.0f;
    }
    Object_11 local2{};
    std::memset(&local2, 0, 56u);
    local2.field_8 = -1;
    local2.field_14 = -1;
    const s32 value = part<s32>(self->bindings, 2164);
    local2.field_0 = 56;
    local2.field_4 = 18;
    local2.field_C = 0;
    local2.field_10 = 10000;
    local2.field_18 = 0;
    local2.field_1C = 0;
    local2.field_20 = 0;
    local2.field_24 = 0;
    local2.field_28 = 0;
    local2.field_34 = 0;
    Object_10 local{};
    Object_10* object{};
    if (value == 0) {
        const s32 value2 = s32(local3.field_4 * 1e+04f);
        const s32 value3 = part<s32>(self->bindings, 2168);
        local3.field_0 = value2;
        if (value3 != 0 && value3 == 1 && value_0 == value3) local3.field_0 = -value2;
        local2.field_2C = 4;
        object = &local3;
    }
    else {
        if (value != 1) {
            callInterface(pointer<void>(at<s32>(&self->effects, value_0 * 4)), 6, {&local2, 0x20000100});
            return;
        }
        s32 value4{};
        do {
            value4 = s32(local3.field_4 * 1e+04f);
            const s32 value5 = part<s32>(self->bindings, 2168);
            local.field_0 = value4;
            if (value5 == 0) {
                if (value_0 != 1) break;
                const s32 value6 = value4 / 3;
                value4 = value6;
            }
            else {
                if (value5 != 1 || value_0 != value5) break;
                value4 = -value4;
            }
            local.field_0 = value4;
        } while (false);
        local.field_4 = floatOf(value4);
        local2.field_2C = 8;
        object = &local;
    }
    local2.field_30.address = addressOf(object);
    callInterface(pointer<void>(at<s32>(&self->effects, value_0 * 4)), 6, {&local2, 0x20000100});
}

// A991F0
// to polish: 3 places without a name
void JoystickInputDevice_Destroy(JoystickInputDevice* self) {
    part<s32>(self->assignedSlot, 0) = kTable_JoystickInputDevice;
    exe::free(part<s32>(self->usedButtonSlots, 96));
    exe::free(part<s32>(self->usedButtonSlots, 100));
    Object_7* object = pointer<Object_7>(part<s32>(self->usedButtonSlots, 92));
    if (object) {
        exe::destroyArray(object, 28, at<s32>(object, -4), kFunction_JoystickObject_DestroyName_Provisional);
        exe::free(advance(object, -4));
    }
    exe::free(part<s32>(self->usedButtonSlots, 84));
    auto* object2 = &self->effects;
    s32 value = 2;
    for (;;) {
        if (object2->field_0) callInterface(object2->field_0.get(), 11, {});
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    self->productName.destroy();
    exe::GamepadForce_DestroyState(self);
}

// A992E0
char* JoystickInputDevice_ProductName_Provisional(JoystickInputDevice* self) {
    auto* characters = self->productName.characters.get();
    if (characters) return characters;
    return pointer<char>(game::exe::var::data::data_F8BC03);
}

// A992F0
// to polish: 33 places without a name, block left with break, long
s32 JoystickInputDevice_DescribeObject(JoystickInputDevice* self, Object_13* object) {
    if (!(object->field_18 & 0x1Fu)) return 1;
    void* p = &object->field_20;
    String* string = pointer<String>(part<s32>(self->usedButtonSlots, 92) + self->describedCount * 28);
    s32 value{};
    if (!p) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(p)));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, p, u32(string->length));
    Object_14* object2 = pointer<Object_14>(self->describedCount * 16 + part<s32>(self->usedButtonSlots, 84));
    object2->field_0 = 0;
    object2->field_4 = self->describedCount * 4;
    object2->field_8 = at<s32>(object, 24);
    object2->field_C = object->field_1C;
    if (object->field_18 & 0xCu && u16(u32(at<s32>(object, 24)) >> 8) < 60) {
        at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), self->describedCount * 28 + 8) = 0;
        s32 value2 = 0;
        bool leave = false;
        while ((value2 >= 4 && value2 <= 7) || self->usedButtonSlots[value2] == 1) {
            const s32 value3 = value2 + 1;
            if ((value3 < 4 || value3 > 7) && at<u8>(self, value2 + 565) != 1) {
                ++value2;
                break;
            }
            if ((value2 < 2 || value2 > 5) && at<u8>(self, value2 + 566) != 1) {
                value2 += 2;
                break;
            }
            const s32 value4 = value2 + 3;
            if ((value4 < 4 || value4 > 7) && at<u8>(self, value2 + 567) != 1) {
                value2 += 3;
                break;
            }
            const s32 value5 = value2 + 4;
            if ((value5 < 4 || value5 > 7) && at<u8>(self, value2 + 568) != 1) {
                value2 += 4;
                break;
            }
            const s32 value6 = value2 + 5;
            if ((value6 < 4 || value6 > 7) && at<u8>(self, value2 + 569) != 1) {
                value2 += 5;
                break;
            }
            value2 += 6;
            if (value2 >= 60) {
                leave = true;
                break;
            }
        }
        if (!leave && value2 < 60) {
            self->usedButtonSlots[value2] = 1;
            at<s32>(self, value2 * 12 + 668) = 1;
            at<s32>(self, (value2 * 3 + 168) * 4) = self->describedCount;
        }
    }
    const u32 value7 = at<s32>(object, 24);
    if (value7 & 3 && u16(value7 >> 8) < 30) {
        at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), self->describedCount * 28 + 8) = 1;
        at<s32>(self, part<s32>(self->usedButtonSlots, 60) * 12 + 1388) = 2;
        at<s32>(self, (part<s32>(self->usedButtonSlots, 60) + 116) * 12) = self->describedCount;
        const s32 value8 = part<s32>(self->usedButtonSlots, 60);
        if (value8 == 1) {
            part<s32>(self->usedButtonSlots, 60) = 0;
        }
        else if (value8 == 0) {
            part<s32>(self->usedButtonSlots, 60) = 3;
        }
        else if (value8 == 3) {
            part<s32>(self->usedButtonSlots, 60) = 2;
        }
        else if (value8 == 2) {
            part<s32>(self->usedButtonSlots, 60) = 4;
        }
        else if (value8 >= 4) part<s32>(self->usedButtonSlots, 60) = value8 + 1;
    }
    do {
        if (object->field_18 & 0x10u) {
            at<s32>(pointer<u8>(part<s32>(self->usedButtonSlots, 92)), self->describedCount * 28 + 8) = 2;
            s32 value9{};
            if (self->usedButtonSlots[4] == 1) {
                value9 = 20;
                bool leave2 = false;
                while (self->usedButtonSlots[value9] == 1) {
                    if (at<u8>(self, value9 + 565) != 1) {
                        ++value9;
                        break;
                    }
                    if (at<u8>(self, value9 + 566) != 1) {
                        value9 += 2;
                        break;
                    }
                    if (at<u8>(self, value9 + 567) != 1) {
                        value9 += 3;
                        break;
                    }
                    if (at<u8>(self, value9 + 568) != 1) {
                        value9 += 4;
                        break;
                    }
                    value9 += 5;
                    if (value9 >= 60) {
                        leave2 = true;
                        break;
                    }
                }
                if (leave2) break;
                if (value9 >= 60) break;
            }
            else {
                value9 = 4;
            }
            self->usedButtonSlots[value9] = 1;
            at<s32>(self, value9 * 12 + 668) = 5;
            at<s32>(self, (value9 * 3 + 168) * 4) = self->describedCount;
            bool leave3 = false;
            while (self->usedButtonSlots[value9] == 1) {
                ++value9;
                if (value9 >= 60) {
                    leave3 = true;
                    break;
                }
            }
            if (leave3) break;
            if (value9 < 60) {
                self->usedButtonSlots[value9] = 1;
                at<s32>(self, value9 * 12 + 668) = 6;
                at<s32>(self, (value9 * 3 + 168) * 4) = self->describedCount;
                bool leave4 = false;
                while (self->usedButtonSlots[value9] == 1) {
                    ++value9;
                    if (value9 >= 60) {
                        leave4 = true;
                        break;
                    }
                }
                if (leave4) break;
                if (value9 < 60) {
                    self->usedButtonSlots[value9] = 1;
                    at<s32>(self, value9 * 12 + 668) = 7;
                    at<s32>(self, (value9 * 3 + 168) * 4) = self->describedCount;
                    bool leave5 = false;
                    while (self->usedButtonSlots[value9] == 1) {
                        ++value9;
                        if (value9 >= 60) {
                            leave5 = true;
                            break;
                        }
                    }
                    if (leave5) break;
                    if (value9 < 60) {
                        self->usedButtonSlots[value9] = 1;
                        at<s32>(self, value9 * 12 + 668) = 8;
                        at<s32>(self, (value9 * 3 + 168) * 4) = self->describedCount;
                    }
                }
            }
        }
    } while (false);
    if (part<u8>(object->field_1C, 0) & 1) {
        if (part<s32>(self->bindings, 2176) == -1) {
            const s32 value_4 = object2->field_4;
            ++self->describedCount;
            part<s32>(self->bindings, 2176) = value_4;
            part<s32>(self->bindings, 2172) = 1;
            return 1;
        }
        if (part<s32>(self->bindings, 2180) == -1) {
            part<s32>(self->bindings, 2180) = object2->field_4;
            part<s32>(self->bindings, 2172) = 2;
        }
    }
    ++self->describedCount;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputBackend_EnumerateDevices_Provisional), "auto_camera_and_input", "InputBackend_EnumerateDevices_Provisional", GAME_MEMBER(InputBackend_EnumerateDevices_Provisional)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_ResetFeedback), "auto_camera_and_input", "JoystickInputDevice_ResetFeedback", GAME_MEMBER(JoystickInputDevice_ResetFeedback)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_QueryRelative), "auto_camera_and_input", "JoystickInputDevice_QueryRelative", GAME_MEMBER(JoystickInputDevice_QueryRelative)},
    {EXE_ROW(fn::camera::BSP_JoystickInputDevice_BindingValue), "auto_camera_and_input", "JoystickInputDevice_BindingValue", GAME_MEMBER(JoystickInputDevice_BindingValue)},
    {EXE_ROW(fn::camera::BSP_JoystickInputDevice_CountObjectsCallbackA), "auto_camera_and_input", "JoystickInputDevice_CountObjectsCallbackA", GAME_STDCALL(JoystickInputDevice_CountObjectsCallbackA)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_SetRelativeBinding), "auto_camera_and_input", "JoystickInputDevice_SetRelativeBinding", GAME_MEMBER(JoystickInputDevice_SetRelativeBinding)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_QueryDown), "auto_camera_and_input", "JoystickInputDevice_QueryDown", GAME_MEMBER(JoystickInputDevice_QueryDown)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_QueryValue), "auto_camera_and_input", "JoystickInputDevice_QueryValue", GAME_MEMBER(JoystickInputDevice_QueryValue)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_SetJoystickOutput), "auto_camera_and_input", "GamepadForce_SetJoystickOutput", GAME_MEMBER(GamepadForce_SetJoystickOutput)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_Destroy), "auto_camera_and_input", "JoystickInputDevice_Destroy", GAME_MEMBER(JoystickInputDevice_Destroy)},
    {EXE_ROW(fn::camera_and_input::JoystickInputDevice_ProductName_Provisional), "auto_camera_and_input", "JoystickInputDevice_ProductName_Provisional", GAME_MEMBER(JoystickInputDevice_ProductName_Provisional)},
    {EXE_ROW(fn::camera::BSP_JoystickInputDevice_DescribeObject), "auto_camera_and_input", "JoystickInputDevice_DescribeObject", GAME_MEMBER(JoystickInputDevice_DescribeObject)},
};
extern "C" const x32::Fn k3a_00A992F0 = GAME_MEMBER(JoystickInputDevice_DescribeObject); extern "C" void k3_00A992F0(x32::Cpu& c) { k3a_00A992F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A98940 = GAME_MEMBER(JoystickInputDevice_BindingValue); extern "C" void k3_00A98940(x32::Cpu& c) { k3a_00A98940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
