// xcamera_and_input6971c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input6971c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input6971c0e {
namespace {
// 6971C0
Object_3* NativeInputModifierVector_PushBack(Object_1* self, Object_2* modifier) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeInputModifierVector_Reserve(self, value);
    }
    Object_3* object = pointer<Object_3>(self->field_0 + self->field_4 * 20);
    if (object) {
        object->field_0 = modifier->field_0;
        object->field_4 = modifier->field_4;
        object->field_8 = modifier->field_8;
        object->field_C = modifier->field_C;
        object->field_10 = modifier->field_10;
    }
    ++self->field_4;
    return object;
}

// 697220
void NativeInputModifierVector_Resize(Object_1* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeInputModifierVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 20;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_4* object = pointer<Object_4>(self->field_0 + value);
            if (object) {
                object->field_0 = -1;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
            }
            value += 20;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// 6974F0
Object_7* InputConfiguration_DecodeDescriptor(InputConfiguration* self, Object_7* object, LuaObject* luaObject, s32 arg3) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(luaObject, &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject2, integer);
    s32 integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(luaObject, &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject2, integer2);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(luaObject, &luaObject2, 3));
    exe::LuaObject_Destruct(&luaObject2, isNil);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    s32 integer3{};
    if (!isNil) {
        integer3 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(luaObject, &luaObject3, 3));
        exe::LuaObject_Destruct(&luaObject3, integer3);
    }
    else {
        integer3 = 0;
    }
    if (g_F88A30 != 0 && (self->field_4C9 != 0 || self->field_4CC != 0) && u8(arg3) != 0) {
        auto* child_4 = self->field_4D0.field_4.get();
        auto* object2 = &self->field_4D0;
        bool leave = false;
        checked::checkIteratorRange(addressOf(child_4), at<u32>(object2, 8));
        for (;;) {
            auto* child_8 = object2->field_8.get();
            checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_8));
            checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (child_4 == child_8) {
                leave = true;
                break;
            }
            checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
            checked::checkIndex<4>(child_4, 0);
            auto* child_42 = child_4->field_4.get();
            if (integer2 == child_42->field_0) break;
            checked::checkIndex<4>(child_4, 1);
            auto* child_43 = child_4->field_4.get();
            if (integer2 == child_43->field_4) {
                checked::checkIndex<4>(child_4, 0);
                integer2 = child_4->field_4->field_0;
                leave = true;
                break;
            }
            checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
            child_4 = advance(child_4, 16);
        }
        if (!leave) {
            checked::checkIndex<4>(child_4, 1);
            integer2 = child_4->field_4->field_4;
        }
    }
    object->field_C = integer2;
    object->field_4 = integer3;
    object->field_0 = integer;
    object->field_8 = 0;
    object->field_10 = 0;
    return object;
}

// 698680
InputConfiguration* InputConfiguration_Construct(InputConfiguration* self) {
    exe::LuaStateOwner_Construct(self);
    self->field_4D0.field_4.address = 0;
    self->field_4D0.field_8.address = 0;
    self->field_4DC = 0;
    self->field_4E4 = 0;
    self->field_4E8 = 0;
    self->field_4EC = 0;
    self->field_4F4 = 0;
    self->field_4F8 = 0;
    self->field_4FC = 0;
    self->field_504 = 0;
    self->field_508 = 0;
    self->field_50C = 0;
    self->field_514 = 0;
    self->field_518 = 0;
    self->field_51C = 0;
    self->field_4C8 = 0;
    self->field_4CB = 0;
    self->field_4CA = 0;
    self->field_4C9 = 0;
    self->field_520 = 0;
    return self;
}

// 699B80
u8 InputConfiguration_SetDeviceFlags(InputConfiguration* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 load = u8(arg1);
    const s32 value = u8(arg3);
    const s32 value2 = u8(arg2);
    const s32 value3 = u8(arg4);
    if (self->field_4C9 != u8(load) || self->field_4CA != u8(value2) || self->field_4CB != u8(value) || self->field_4CC != u8(value3)) {
        self->field_4C9 = u8(load);
        self->field_4CA = u8(value2);
        self->field_4CB = u8(value);
        self->field_4CC = u8(value3);
        if (self->field_520 != 0) {
            exe::InputConfiguration_Clear(self);
            load = exe::InputConfiguration_Load(self, value2);
        }
    }
    return u8(load);
}

// 699BF0
bool InputSettings_SuppressAlternateBinding(InputSettings* self) {
    const s32 scripts = self->scripts;
    if ((scripts != 1 || self->keyboard < 8u) && (scripts != 2 || self->keyboard < 60u)) return false;
    return true;
}

// 69C8A0
s32 function_69C8A0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 69D580
s32 function_69D580(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 69DD80
bool function_69DD80(Object_12* object, Object_12* object2, s32 arg3, s32 arg4) {
    checked::checkIterator(arg3 != 0);
    checked::checkIteratorPoint(pointer<u8>(arg3), u32(arg4) + ((addressOf(object2) - addressOf(object)) & 0xFFFFFFFCu));
    if (object != object2) {
        const s32 value = arg4 - s32(addressOf(object));
        while (object->field_0 == at<s32>(object, value)) {
            object = advance(object, 4);
            if (object == object2) break;
        }
    }
    return object == object2;
}

// 69E1F0
s32 function_69E1F0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN20(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 69E500
void InputBinding_GetDisplayName(String* string, Object_14* object) {
    if (object->field_0 == 2 && exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 2, object->field_4)) {
        auto* provisional = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 2, object->field_4);
        if (!provisional) {
            exe::NativeString_AssignCString(string, s32(game::exe::var::strings::empty));
        }
        else {
            String string2{};
            exe::NativeString_AssignHeader(string, callVirtual<s32>(provisional, 15, {&string2, object->field_C}));
            string2.destroy();
        }
    }
}

// 69E750
Object_17* function_69E750(Object_16* self, Object_17* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_69D580(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::NativeInputModifierVector_PushBack), "auto_camera_and_input", "NativeInputModifierVector_PushBack", GAME_MEMBER(NativeInputModifierVector_PushBack)},
    {EXE_ROW(fn::camera::BSP_NativeInputModifierVector_Resize), "auto_camera_and_input", "NativeInputModifierVector_Resize", GAME_MEMBER(NativeInputModifierVector_Resize)},
    {EXE_ROW(fn::camera_and_input::InputConfiguration_DecodeDescriptor), "auto_camera_and_input", "InputConfiguration_DecodeDescriptor", GAME_MEMBER(InputConfiguration_DecodeDescriptor)},
    {EXE_ROW(fn::camera_and_input::InputConfiguration_Construct), "auto_camera_and_input", "InputConfiguration_Construct", GAME_MEMBER(InputConfiguration_Construct)},
    {EXE_ROW(fn::camera::BSP_InputConfiguration_SetDeviceFlags), "auto_camera_and_input", "InputConfiguration_SetDeviceFlags", GAME_MEMBER(InputConfiguration_SetDeviceFlags)},
    {EXE_ROW(fn::camera::BSP_InputSettings_SuppressAlternateBinding), "auto_camera_and_input", "InputSettings_SuppressAlternateBinding", GAME_MEMBER(InputSettings_SuppressAlternateBinding)},
    {EXE_ROW(fn::camera_and_input::function_69C8A0), "auto_camera_and_input", "function_69C8A0", GAME_CDECL(function_69C8A0)},
    {EXE_ROW(fn::camera_and_input::fn_69D580), "auto_camera_and_input", "function_69D580", GAME_CDECL(function_69D580)},
    {EXE_ROW(fn::camera_and_input::fn_69DD80), "auto_camera_and_input", "function_69DD80", GAME_CDECL(function_69DD80)},
    {EXE_ROW(fn::camera_and_input::fn_69E1F0), "auto_camera_and_input", "function_69E1F0", GAME_MEMBER(function_69E1F0)},
    {EXE_ROW(fn::camera_and_input::InputBinding_GetDisplayName), "auto_camera_and_input", "InputBinding_GetDisplayName", GAME_STDCALL(InputBinding_GetDisplayName)},
    {EXE_ROW(fn::camera_and_input::fn_69E750), "auto_camera_and_input", "function_69E750", GAME_MEMBER(function_69E750)},
};
extern "C" const x32::Fn k3a_00697220 = GAME_MEMBER(NativeInputModifierVector_Resize); extern "C" void k3_00697220(x32::Cpu& c) { k3a_00697220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00699B80 = GAME_MEMBER(InputConfiguration_SetDeviceFlags); extern "C" void k3_00699B80(x32::Cpu& c) { k3a_00699B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069D580 = GAME_CDECL(function_69D580); extern "C" void k3_0069D580(x32::Cpu& c) { k3a_0069D580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069DD80 = GAME_CDECL(function_69DD80); extern "C" void k3_0069DD80(x32::Cpu& c) { k3a_0069DD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E1F0 = GAME_MEMBER(function_69E1F0); extern "C" void k3_0069E1F0(x32::Cpu& c) { k3a_0069E1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E750 = GAME_MEMBER(function_69E750); extern "C" void k3_0069E750(x32::Cpu& c) { k3a_0069E750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00699BF0 = GAME_MEMBER(InputSettings_SuppressAlternateBinding); extern "C" void k3_00699BF0(x32::Cpu& c) { k3a_00699BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
