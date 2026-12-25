// xscript9596f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript9596f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript9596f0e {
namespace {
// 9596F0
s32 function_9596F0(s32 arg1, s32 arg2, s32 arg3) {
    exe::copy_14(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 9597E0
Object_3* uninitialized_copy_14(Object_1* self, Object_1* object, Object_3* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            auto* string = as<String>(advance(object2, 8));
            object2->field_0 = self->field_0;
            auto* string2 = &self->field_8;
            object2->field_4 = self->field_4;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
        self = advance(self, 20);
    }
}

// 95A740
void uninitialized_fill_n_14(Object_4* self, s32 extra, Object_5* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            auto* string = as<String>(advance(self, 8));
            part<float>(self->items_0, 0) = object->field_0;
            auto* string2 = &object->field_8;
            part<float>(self->items_0, 4) = object->field_4;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            part<s32>(self->items_0, 16) = object->field_10;
        }
        --extra;
        self = advance(self, 20);
    }
}

// 95C090
Object_7* function_95C090(Object_6* self, Object_7* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_9596F0(arg5, self->field_8, arg3);
        exe::function_7480A0(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 95C0F0
void* function_95C0F0(u32 value, Object_4* object, s32 arg2, Object_5* object2) {
    exe::uninitialized_fill_n_14(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 20));
}

// 95C1C0
// to polish: 7 places without a name, block left with break
Scene* Scene_ClassPreloadAliasForLuaClass(Scene* self, s32 extra) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    String string2{};
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    char* characters{};
    do {
        at<s32>(&string, 16) = addressOf(self);
        at<s32>(&string, 8) = 0;
        auto* singleton = exe::VehicleClassRegistry_GetSingleton(self);
        at<s32>(&string, 12) = singleton->vehicleClass_10[extra].address;
        auto* singleton2 = exe::VehicleClassRegistry_GetSingleton(0);
        auto* vehicleClass_10 = singleton2->vehicleClass_10[extra].get();
        exe::NativeString_Assign(self, kText_Class);
        at<s32>(&string, 8) = 1;
        exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_VehicleClass));
        exe::LuaObject_GetByIndex(&luaObject2, &luaObject, vehicleClass_10);
        exe::LuaObject_Destruct(&luaObject4, exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject, &luaObject4, kText_Type))));
        characters = string2.characters.get();
        if ((!characters || exe::stricmp(characters, kText_ReconPlane) != 0) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_SmallReconPlane) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_LargeReconPlane) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_Fighter) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_DiveBomber) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_TorpedoBomber) && !exe::NativeString_EqualsCStringInsensitive(&string2, kText_Kamikaze)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_LevelBomber)) break;
        }
        auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject, &luaObject5, kText_Race), 0);
        exe::LuaObject_Destruct(&luaObject5, integerOrDefault);
        string.length = 0;
        if (integerOrDefault == pointer<LuaObject>(0x1) || integerOrDefault == pointer<LuaObject>(0x4)) string.length = 1;
        auto* singleton3 = exe::VehicleClassRegistry_GetSingleton(0);
        auto* vehicleClass_102 = singleton3->vehicleClass_10[s32(addressOf(vehicleClass_10))].get();
        auto* singleton4 = exe::VehicleClassRegistry_GetSingleton(0);
        auto* vehicleClassPartyRows = &singleton4->field_4010;
        if (s32(addressOf(vehicleClass_102)) >= singleton4->field_4014) {
            exe::VehicleClassPartyRows_Resize(vehicleClassPartyRows, advance(vehicleClass_102, 1));
        }
        at<u8>(vehicleClassPartyRows->field_0, s32(addressOf(vehicleClass_102)) * 3 + string.length) = 1;
        s32 value{};
        if (!exe::VehicleClass_IsEnemyOfLocalParty(vehicleClass_10)) {
            value = kText_own;
        }
        else {
            value = kText_enemy;
        }
        exe::NativeString_Assign(&string, value);
        const s32 length2 = string.length;
        auto* characters2 = string.characters.get();
        if (length2 != 0) {
            const s32 value_0 = self->field_0;
            exe::NativeString_Resize(self, length2 + value_0, 1);
            std::memcpy(pointer<void>(self->field_4 + value_0), characters2, u32(length2));
        }
        if (characters2) {
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters2, length2 + 1, 1);
        }
        characters = string2.characters.get();
    } while (false);
    auto* appendInt = exe::NativeString_AppendInt(self, at<s32>(&string, 12));
    if (characters) {
        const s32 value2 = string2.length + 1;
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        appendInt = exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, appendInt));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_9596F0), "auto_script", "function_9596F0", GAME_CDECL(function_9596F0)},
    {EXE_ROW(fn::app::uninitialized_copy_14_009597e0), "auto_script", "uninitialized_copy_14", GAME_REGISTERS(uninitialized_copy_14)},
    {EXE_ROW(fn::app::uninitialized_fill_n_14_0095a740), "auto_script", "uninitialized_fill_n_14", GAME_REGISTERS(uninitialized_fill_n_14)},
    {EXE_ROW(fn::script::fn_95C090), "auto_script", "function_95C090", GAME_MEMBER(function_95C090)},
    {EXE_ROW(fn::script::fn_95C0F0), "auto_script", "function_95C0F0", GAME_MEMBER(function_95C0F0)},
    {EXE_ROW(fn::script::Scene_ClassPreloadAliasForLuaClass), "auto_script", "Scene_ClassPreloadAliasForLuaClass", GAME_REGISTERS(Scene_ClassPreloadAliasForLuaClass)},
};
extern "C" const x32::Fn k3a_009596F0 = GAME_CDECL(function_9596F0); extern "C" void k3_009596F0(x32::Cpu& c) { k3a_009596F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009597E0 = GAME_REGISTERS(uninitialized_copy_14); extern "C" void k3_009597E0(x32::Cpu& c) { k3a_009597E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095A740 = GAME_REGISTERS(uninitialized_fill_n_14); extern "C" void k3_0095A740(x32::Cpu& c) { k3a_0095A740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095C090 = GAME_MEMBER(function_95C090); extern "C" void k3_0095C090(x32::Cpu& c) { k3a_0095C090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095C0F0 = GAME_MEMBER(function_95C0F0); extern "C" void k3_0095C0F0(x32::Cpu& c) { k3a_0095C0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
