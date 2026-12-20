// xcamera_and_input69e860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input69e860e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input69e860e {
namespace {
// 69F110
void function_69F110() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6A1CC0
s32 function_6A1CC0(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::function_4F60E0(i + value2, i);
    return value;
}

// 6A2160
Object_6* function_6A2160(Object_5* self, Object_6* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_6A1CC0(arg5, self->field_8, arg3);
        exe::STL_DwordVectorRange_Destroy(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 6A30C0
s32 function_6A30C0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_DwordVector16(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 6A9A40
// to polish: block left with break
void InputSettings_SetBindingSlot(InputSettings* self, s32 arg1, Object_17* object, s32 arg3, InputSettings* inputSettings, float x5) {
    if (self->field_50 == 0) {
        auto* n9C = exe::STL_InputDeviceMap_Index_N9C(&self->field_8, arg1);
        const s32 value = addressOf(advance(n9C, 12));
        auto* n28 = exe::STL_DescriptorVectorMap_Index_N28(value, object);
        checked::checkIndex<20>(n28, arg3);
        const u32 value2 = u32(arg3) * 20;
        Object_24* object2 = pointer<Object_24>(n28->field_4 + value2);
        object2->field_0 = inputSettings->scripts;
        object2->field_4 = inputSettings->field_4;
        object2->field_8 = inputSettings->field_8.field_0;
        object2->field_C.address = inputSettings->field_8.field_4.address;
        object2->field_10 = inputSettings->field_8.field_8;
        const bool yes = 0.0f > x5;
        const s32 value3 = addressOf(advance(n9C, 108));
        struct { Object_19 part; u8 rest[4]; } local_{};
        Object_19& local = local_.part;
        auto* result = exe::function_48F930(exe::STL_BitVectorMap_Index_N2C(value3, object), &local, arg3);
        auto* result2 = exe::function_48E330(result);
        const u32 value4 = 1u << s32(result->field_8 & 0x1Fu);
        if (!yes) {
            *result2 &= ~s32(value4);
        }
        else {
            *result2 |= value4;
        }
        auto* child_4 = n9C->field_5C.field_4.get();
        auto* object3 = &n9C->field_5C;
        String string{};
        u32 local2[3]{};
        Object_20 local3{};
        s32 length2{};
        u32* result3{};
        s32 value_0{};
        Object_28* n282{};
        Object_29* object4{};
        s32 value_02{};
        s32 value5{};
        Object_30* object5{};
        s32 value6{};
        s32 stricmp{};
        Object_31* n283{};
        Object_25* result4{};
        Object_32* n284{};
        Object_33* object6{};
        Object_25* result5{};
        bool yes2{};
        Object_27* child_42{};
        u32 value7{};
        checked::checkIteratorRange(addressOf(child_4), at<u32>(object3, 8));
        for (;;) {
            auto* child_8 = object3->field_8.get();
            local.field_4.address = addressOf(child_4);
            checked::checkIteratorRange(at<u32>(object3, 4), addressOf(child_8));
            checked::checkIterator(addressOf(object3) == addressOf(object3));
            if (child_4 == child_8) break;
            bool leave = false;
            do {
                checked::checkIterator(addressOf(child_4) < at<u32>(object3, 8));
                checked::checkIndexShift<3>(child_4, 0);
                child_42 = child_4->field_4.get();
                length2 = child_42->items_0[0].length;
                value_0 = object->field_0;
                if (length2 == value_0) {
                    if (length2 == 0) {
                        stricmp = value_0 != 0 ? -1 : 0;
                    }
                    else if (value_0 == 0) {
                        stricmp = 1;
                    }
                    else {
                        stricmp = exe::stricmp(child_42->items_0[0].characters, object->field_4);
                    }
                    if (stricmp == 0) {
                        value5 = 0;
                        break;
                    }
                }
                checked::checkIndexShift<3>(child_4, 1);
                if (!exe::NativeString_EqualsInsensitive(as<decltype(child_42->field_8)>(advance(child_4->field_4, 8)), object)) {
                    checked::checkIterator(addressOf(child_4) < at<u32>(object3, 8));
                    child_4 = advance(child_4, 16);
                    leave = true;
                    break;
                }
                value5 = 1;
            } while (false);
            if (leave) continue;
            const bool yes3 = value5 == 0;
            checked::checkIndexShift<3>(child_4, yes3);
            auto* string2 = as<String>(advance(child_4->field_4.get(), yes3 * 8));
            string.length = 0;
            string.characters.address = 0;
            string.assign(*string2);
            do {
                if (!exe::InputSettings_SuppressAlternateBinding(inputSettings)) {
                    n283 = as<Object_31>(exe::STL_DescriptorVectorMap_Index_N28(value, &string));
                    checked::checkIndex<20>(n283, arg3);
                    object4 = pointer<Object_29>(n283->field_4 + value2);
                    value_02 = object4->field_0;
                    if ((value_02 != 1 || object4->field_C < 8u) && (value_02 != 2 || object4->field_C < 60u)) break;
                    local3.field_1C = 0;
                    n284 = as<Object_32>(exe::STL_DescriptorVectorMap_Index_N28(value, &string));
                    checked::checkIndex<20>(n284, arg3);
                    object5 = pointer<Object_30>(n284->field_4 + value2);
                    value6 = at<s32>(&local3, 28);
                    object5->field_0 = -1;
                    object5->field_4 = 0;
                    object5->field_8 = 0;
                    object5->field_C = -1;
                    object5->field_10 = value6;
                    result5 = exe::function_48F930(exe::STL_BitVectorMap_Index_N2C(value3, &string), &local3, arg3);
                    result3 = exe::function_48E330(result5);
                    child_4 = local.field_4.get();
                    value7 = 1u << s32(result5->field_8 & 0x1Fu);
                }
                else {
                    n282 = as<Object_28>(exe::STL_DescriptorVectorMap_Index_N28(value, &string));
                    checked::checkIndex<20>(n282, arg3);
                    object6 = pointer<Object_33>(n282->field_4 + value2);
                    object6->field_0 = inputSettings->scripts;
                    object6->field_4 = inputSettings->field_4;
                    object6->field_8 = inputSettings->field_8.field_0;
                    object6->field_C.address = inputSettings->field_8.field_4.address;
                    object6->field_10 = inputSettings->field_8.field_8;
                    yes2 = x5 >= 0.0f;
                    result4 = exe::function_48F930(exe::STL_BitVectorMap_Index_N2C(value3, &string), local2, arg3);
                    result3 = exe::function_48E330(result4);
                    value7 = 1u << s32(result4->field_8 & 0x1Fu);
                    if (yes2) {
                        *result3 |= value7;
                        break;
                    }
                }
                *result3 &= ~s32(value7);
            } while (false);
            auto* characters = string.characters.get();
            if (!characters) {
                checked::checkIterator(addressOf(child_4) < at<u32>(object3, 8));
                child_4 = advance(child_4, 16);
            }
            else {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                checked::checkIterator(addressOf(child_4) < at<u32>(object3, 8));
                child_4 = advance(child_4, 16);
            }
        }
    }
}

// 6A9E70
void InputConfiguration_SetDeviceAxisValue(InputConfiguration* self, s32 arg1, s32 arg2, float x3) {
    *exe::WeatherFloatMap_LookupOrInsert(advance(exe::STL_InputDeviceMap_Index_N9C(&self->field_8, arg1), 36), arg2) = x3;
}

// 6A9EA0
bool InputSettings_DeviceHasBindingKind2(InputSettings* self, s32 arg1) {
    auto* n9C = as<Object_37>(exe::STL_InputDeviceMap_Index_N9C(&self->field_8, arg1));
    auto* child_0 = n9C->field_C.field_4->field_0.get();
    auto* object = &n9C->field_C;
    Object_36 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == child_4) return false;
        s32 value = 0;
        s32 value2 = 0;
        do {
            checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
            checked::checkIndex<20>(advance(child_0, 20), value);
            if (at<s32>(child_0->field_18, value2) == 2) return true;
            value2 += 20;
            ++value;
        } while (value2 < 40);
        exe::function_552DB0(&local);
        child_0 = local.field_4.get();
    }
}

// 6AA090
bool InputSettings_UseAlternateAxisSlots(InputSettings* self, s32 arg1, Object_41* object) {
    auto* n9C = as<Object_42>(exe::STL_InputDeviceMap_Index_N9C(&self->field_8, arg1));
    auto* child_4 = n9C->field_5C.field_4.get();
    auto* object2 = &n9C->field_5C;
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object2, 8));
    for (;;) {
        auto* child_8 = object2->field_8.get();
        checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_4 == child_8) return false;
        checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        checked::checkIndexShift<3>(child_4, 1);
        auto* child_42 = child_4->field_4.get();
        auto* object3 = as<decltype(child_42->field_8)>(advance(child_42, 8));
        const s32 value_0 = object3->field_0;
        const s32 value_02 = object->field_0;
        if (value_02 == value_0) {
            s32 stricmp{};
            if (value_02 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(object->field_4, object3->field_4);
            }
            if (stricmp == 0) {
                checked::checkIndexShift<3>(child_4, 1);
                auto* child_43 = child_4->field_4.get();
                auto* object4 = as<decltype(child_43->field_8)>(advance(child_43, 8));
                checked::checkIndexShift<3>(child_4, 0);
                auto* child_44 = child_4->field_4.get();
                auto* n28 = exe::STL_WordVectorMap_Index_N28(n9C, object4);
                if (exe::InputCodeVector_EqualsOrdered(exe::STL_WordVectorMap_Index_N28(n9C, child_44), n28)) return true;
            }
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        child_4 = advance(child_4, 16);
    }
}

// 6AA1C0
void InputSettings_CopyPrimaryToShadow(InputSettings* self) {
    auto* child_0 = &self->field_8;
    auto* child_02 = self->field_8.field_4->field_0.get();
    Object_47 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(child_0);
    u32 local2[2]{};
    u32 local3[2]{};
    u32 local4[2]{};
    for (;;) {
        auto* child_4 = self->field_8.field_4.get();
        checked::checkIteratorOwner(addressOf(child_0), addressOf(&self->field_8));
        if (child_02 == child_4) return;
        checked::checkIterator(child_0 != nullptr);
        if (addressOf(child_02) == at<u32>(child_0, 4)) {
            checked::checkIterator(false);
            checked::checkIterator(addressOf(child_02) != at<u32>(child_0, 4));
        }
        const s32 n9C = addressOf(exe::STL_InputDeviceMap_Index_N9C(&self->field_6C, &child_02->field_C));
        auto* object = &child_02->field_20;
        Object_49* object2 = pointer<Object_49>(n9C + 12);
        if (object2 != object) {
            auto* child_42 = object2->field_4.get();
            exe::STL_StringDescriptorVectorTree_EraseRange_N28(object2, local2, object2, *child_42, object2, child_42);
            exe::function_55A160(object2, object);
        }
        auto* object3 = &child_02->field_38;
        Object_50* object4 = pointer<Object_50>(n9C + 36);
        if (object4 != object3) {
            auto* child_43 = object4->field_4.get();
            exe::STL_StringScalarTree_EraseRange_N1C(object4, local3, object4, *child_43, object4, child_43);
            exe::function_499680(object4, object3);
        }
        auto* object5 = &child_02->field_80;
        Object_51* object6 = pointer<Object_51>(n9C + 108);
        if (object6 != object5) {
            auto* child_44 = object6->field_4.get();
            exe::STL_StringBitVectorTree_EraseRange_N2C(object6, local4, object6, *child_44, object6, child_44);
            exe::function_55A890(object6, object5);
        }
        exe::STL_InputDeviceIterator_Next(&local);
        child_02 = local.field_4.get();
        child_0 = local.field_0.get();
    }
}

// 6AA2D0
void InputSettings_CopyShadowToPrimary(InputSettings* self) {
    auto* child_0 = &self->field_8;
    auto* child_02 = self->field_8.field_4->field_0.get();
    Object_52 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(child_0);
    u32 local2[2]{};
    u32 local3[2]{};
    u32 local4[2]{};
    for (;;) {
        auto* child_4 = self->field_8.field_4.get();
        checked::checkIteratorOwner(addressOf(child_0), addressOf(&self->field_8));
        if (child_02 == child_4) return;
        checked::checkIterator(child_0 != nullptr);
        if (addressOf(child_02) == at<u32>(child_0, 4)) {
            checked::checkIterator(false);
            checked::checkIterator(addressOf(child_02) != at<u32>(child_0, 4));
        }
        const s32 n9C = addressOf(exe::STL_InputDeviceMap_Index_N9C(&self->field_6C, &child_02->field_C));
        Object_49* object = pointer<Object_49>(n9C + 12);
        auto* object2 = &child_02->field_20;
        if (object2 != object) {
            auto* child_42 = object2->field_4.get();
            exe::STL_StringDescriptorVectorTree_EraseRange_N28(object2, local2, object2, *child_42, object2, child_42);
            exe::function_55A160(object2, object);
        }
        Object_50* object3 = pointer<Object_50>(n9C + 36);
        auto* object4 = &child_02->field_38;
        if (object4 != object3) {
            auto* child_43 = object4->field_4.get();
            exe::STL_StringScalarTree_EraseRange_N1C(object4, local3, object4, *child_43, object4, child_43);
            exe::function_499680(object4, object3);
        }
        Object_51* object5 = pointer<Object_51>(n9C + 108);
        auto* object6 = &child_02->field_80;
        if (object6 != object5) {
            auto* child_44 = object6->field_4.get();
            exe::STL_StringBitVectorTree_EraseRange_N2C(object6, local4, object6, *child_44, object6, child_44);
            exe::function_55A890(object6, object5);
        }
        exe::STL_InputDeviceIterator_Next(&local);
        child_02 = local.field_4.get();
        child_0 = local.field_0.get();
    }
}

// 6AA460
void InputSettings_Destruct(InputSettings* self) {
    self->scripts = kTable_InputSettings;
    auto* luaStateOwner = &self->field_78;
    exe::LuaStateOwner_Close(luaStateOwner);
    exe::LuaStateOwner_Close_B669A0(luaStateOwner);
    auto* child_4 = self->field_6C.field_4.get();
    auto* object = &self->field_6C;
    u32 local[2]{};
    exe::STL_InputDeviceTree_EraseRange(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_60.field_4.get();
    auto* object2 = &self->field_60;
    exe::STL_ControllerNameTree_EraseRange(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_43 = self->field_54.field_4.get();
    auto* object3 = &self->field_54;
    exe::STL_Tree_EraseRange_IntKey_N18B(object3, local, object3, *child_43, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    const s32 value_4 = self->field_40.field_4;
    auto* object4 = &self->field_40;
    if (value_4 != 0) {
        exe::STL_DwordVectorRange_Destroy(value_4, object4->field_8, object4, self);
        exe::free(object4->field_4);
    }
    object4->field_4 = 0;
    object4->field_8 = 0;
    object4->field_C = 0;
    const s32 value_42 = self->lifetime.field_4;
    auto* object5 = &self->lifetime;
    if (value_42 != 0) {
        exe::STL_StringVectorGroupRange_Destroy(value_42, object5->field_8, object5, self);
        exe::free(object5->field_4);
    }
    object5->field_4 = 0;
    object5->field_8 = 0;
    object5->field_C = 0;
    auto* child_44 = self->field_24.field_4.get();
    auto* object6 = &self->field_24;
    exe::STL_Tree_EraseRange_StrKeyCI_N2C(object6, local, object6, *child_44, object6, child_44);
    exe::free(object6->field_4);
    object6->field_4.address = 0;
    object6->field_8 = 0;
    const s32 value_43 = self->field_14.field_4;
    auto* object7 = &self->field_14;
    if (value_43 != 0) {
        exe::STL_NativeStringRange_Destroy(value_43, object7->field_8, object7, self);
        exe::free(object7->field_4);
    }
    object7->field_4 = 0;
    object7->field_8 = 0;
    object7->field_C = 0;
    auto* child_45 = self->field_8.field_4.get();
    auto* object8 = &self->field_8;
    exe::STL_InputDeviceTree_EraseRange(object8, local, object8, child_45->field_0, object8, child_45);
    exe::free(object8->field_4);
    object8->field_4.address = 0;
    object8->field_8 = 0;
    g_E198E8 = 0;
    self->scripts = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_69F110), "auto_camera_and_input", "function_69F110", GAME_STDCALL(function_69F110)},
    {EXE_ROW(fn::camera_and_input::fn_6A1CC0), "auto_camera_and_input", "function_6A1CC0", GAME_CDECL(function_6A1CC0)},
    {EXE_ROW(fn::camera_and_input::fn_6A2160), "auto_camera_and_input", "function_6A2160", GAME_MEMBER(function_6A2160)},
    {EXE_ROW(fn::camera_and_input::fn_6A30C0), "auto_camera_and_input", "function_6A30C0", GAME_MEMBER(function_6A30C0)},
    {EXE_ROW(fn::camera_and_input::InputSettings_SetBindingSlot), "auto_camera_and_input", "InputSettings_SetBindingSlot", GAME_MEMBER(InputSettings_SetBindingSlot)},
    {EXE_ROW(fn::camera::BSP_InputConfiguration_SetDeviceAxisValue), "auto_camera_and_input", "InputConfiguration_SetDeviceAxisValue", GAME_MEMBER(InputConfiguration_SetDeviceAxisValue)},
    {EXE_ROW(fn::camera_and_input::InputSettings_DeviceHasBindingKind2), "auto_camera_and_input", "InputSettings_DeviceHasBindingKind2", GAME_MEMBER(InputSettings_DeviceHasBindingKind2)},
    {EXE_ROW(fn::camera::BSP_InputSettings_UseAlternateAxisSlots), "auto_camera_and_input", "InputSettings_UseAlternateAxisSlots", GAME_MEMBER(InputSettings_UseAlternateAxisSlots)},
    {EXE_ROW(fn::camera_and_input::InputSettings_CopyPrimaryToShadow), "auto_camera_and_input", "InputSettings_CopyPrimaryToShadow", GAME_MEMBER(InputSettings_CopyPrimaryToShadow)},
    {EXE_ROW(fn::inputSettings::copyShadowToPrimary), "auto_camera_and_input", "InputSettings_CopyShadowToPrimary", GAME_MEMBER(InputSettings_CopyShadowToPrimary)},
    {EXE_ROW(fn::camera_and_input::InputSettings_Destruct), "auto_camera_and_input", "InputSettings_Destruct", GAME_MEMBER(InputSettings_Destruct)},
};
extern "C" const x32::Fn k3a_0069F110 = GAME_STDCALL(function_69F110); extern "C" void k3_0069F110(x32::Cpu& c) { k3a_0069F110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A1CC0 = GAME_CDECL(function_6A1CC0); extern "C" void k3_006A1CC0(x32::Cpu& c) { k3a_006A1CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A2160 = GAME_MEMBER(function_6A2160); extern "C" void k3_006A2160(x32::Cpu& c) { k3a_006A2160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A30C0 = GAME_MEMBER(function_6A30C0); extern "C" void k3_006A30C0(x32::Cpu& c) { k3a_006A30C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A9E70 = GAME_MEMBER(InputConfiguration_SetDeviceAxisValue); extern "C" void k3_006A9E70(x32::Cpu& c) { k3a_006A9E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AA2D0 = GAME_MEMBER(InputSettings_CopyShadowToPrimary); extern "C" void k3_006AA2D0(x32::Cpu& c) { k3a_006AA2D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
