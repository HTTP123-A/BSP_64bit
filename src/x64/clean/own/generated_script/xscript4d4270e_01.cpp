// xscript4d4270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript4d4270e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript4d4270e {
namespace {
// 4D4270
void function_4D4270(Object_1* self, u32, ReferencePointerRange* referencePointerRange, u32 arg3, Ref<Object_3>* to) {
    auto* to2 = (*to).get();
    Ref<Object_3> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    auto* referencePointerRange_4 = self->referencePointerRange_4.get();
    const u32 value = referencePointerRange_4 ? u32(self->field_C - s32(addressOf(referencePointerRange_4)) >> 2) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = referencePointerRange_4 ? s32(self->referencePointerRange_8.address - addressOf(referencePointerRange_4)) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4CF5B0();
        const s32 value3 = referencePointerRange_4 ? s32(self->referencePointerRange_8.address - addressOf(referencePointerRange_4)) >> 2 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* referencePointerRange_8 = self->referencePointerRange_8.get();
            if (u32(s32(addressOf(referencePointerRange_8) - addressOf(referencePointerRange)) >> 2) >= arg3) {
                const s32 value4 = arg3 * 4;
                ReferencePointerRange* referencePointerRange2 = pointer<ReferencePointerRange>(s32(addressOf(referencePointerRange_8)) - value4);
                self->referencePointerRange_8.address = addressOf(exe::function_4D2810(self, referencePointerRange2, referencePointerRange_8, referencePointerRange_8));
                exe::function_4CC5A0(referencePointerRange, referencePointerRange2, referencePointerRange_8);
                exe::TMPL_RefPtrRange_Fill(referencePointerRange, advance(referencePointerRange, value4), &local);
            }
            else {
                const s32 value5 = arg3 * 4;
                exe::function_4D2810(self, referencePointerRange, referencePointerRange_8, advance(referencePointerRange, value5));
                auto* referencePointerRange_82 = self->referencePointerRange_8.get();
                exe::function_4CED80(self, referencePointerRange_82, s32(arg3) - (s32(addressOf(referencePointerRange_82) - addressOf(referencePointerRange)) >> 2), &local);
                self->referencePointerRange_8.address = addressOf(advance(self->referencePointerRange_8.get(), value5));
                exe::TMPL_RefPtrRange_Fill(referencePointerRange, s32(self->referencePointerRange_8.address) - value5, &local);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = referencePointerRange_4 ? s32(self->referencePointerRange_8.address - addressOf(referencePointerRange_4)) >> 2 : 0;
            if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
                const s32 value8 = referencePointerRange_4 ? s32(self->referencePointerRange_8.address - addressOf(referencePointerRange_4)) >> 2 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
            }
            auto* result = exe::function_4B8960(bad_alloc_std);
            auto* result2 = exe::function_4CED80(self, exe::function_4C94E0(self->referencePointerRange_4, referencePointerRange, result, self, arg3, 0), arg3, &local);
            exe::function_4C94E0(referencePointerRange, self->referencePointerRange_8, result2, self, arg3, addressOf(referencePointerRange) & 0xFFFFFF00u);
            auto* referencePointerRange_42 = self->referencePointerRange_4.get();
            const s32 value9 = referencePointerRange_42 ? s32(self->referencePointerRange_8.address - addressOf(referencePointerRange_42)) >> 2 : 0;
            const s32 value10 = s32(arg3) + value9;
            if (referencePointerRange_42) {
                exe::ReferencePointerRange_Release(referencePointerRange_42, self->referencePointerRange_8, self, arg3);
                exe::free(self->referencePointerRange_4);
            }
            self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
            self->referencePointerRange_8.address = addressOf(result + value10);
            self->referencePointerRange_4.address = addressOf(result);
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// 4FAB40
u8 VehicleClassLua_IsHeavyCruiser(s32 arg1) {
    char local3[20]{};
    char local4[17]{};
    exe::LuaObject_Destruct(local4, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, local4), local3, kText_VehicleClass));
    char local2[20]{};
    exe::LuaObject_Construct(local2);
    char local5[20]{};
    exe::LuaObject_Destruct(local5, exe::LuaObject_Assign(local2, exe::LuaObject_GetByIndex(local3, local5, arg1)));
    char local[20]{};
    exe::LuaObject_GetByName(local2, local, kText_HeavyCruiser);
    char* isBoolean = pointer<char>(exe::LuaObject_IsBoolean(local));
    s32 value{};
    if (u8(addressOf(isBoolean)) != 0) {
        isBoolean = pointer<char>(exe::LuaObject_GetBoolean(local));
        if (u8(addressOf(isBoolean)) == 1) {
            value = u8(addressOf(isBoolean));
            exe::LuaObject_Destruct(local3, exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, isBoolean)));
            return u8(value);
        }
    }
    value = 0;
    exe::LuaObject_Destruct(local3, exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, isBoolean)));
    return u8(value);
}

// 4FD7C0
void VehicleClassLua_GetType(s32 arg1, String* string) {
    char local2[20]{};
    char local3[17]{};
    exe::LuaObject_Destruct(local3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, local3), local2, kText_VehicleClass));
    char local[20]{};
    exe::LuaObject_GetByIndex(local2, local, arg1);
    char local4[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local, local4, kText_Type));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local4, characters)));
}

// 4FD8D0
void VehicleClassLua_GetUnlockDlcMinimum(s32 index, s32 out, String* host) {
    if (out == -1) {
        exe::NativeString_Resize(host, 1, 0);
        auto* characters = host->characters.get();
        if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE43BC), u32(host->length));
        return;
    }
    char local2[20]{};
    char local3[17]{};
    exe::LuaObject_Destruct(local3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, local3), local2, kText_VehicleClass));
    char local[20]{};
    exe::LuaObject_GetByIndex(local2, local, out);
    String string{};
    char local4[20]{};
    auto* result = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(local, local4, kText_UnlockDLCMinimum), index, &string, s32(game::exe::var::rdata::rdata_CE43BC));
    String* resize{};
    if (host == result) {
        resize = result;
    }
    else {
        resize = exe::NativeString_Resize(host, result->length, 1);
        if (result->length != 0) resize = as<String>(std::memcpy(host->characters.get(), result->characters.get(), u32(host->length)));
    }
    string.destroy();
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local4, resize)));
}

// 4FDA50
void VehicleClassLua_GetNameOrNoUnlock(s32 arg1, String* string) {
    if (arg1 == -1) {
        exe::NativeString_Resize(string, 19, 0);
        auto* characters = string->characters.get();
        if (characters) std::memcpy(characters, pointer<void>(kText_FE_unitlib_nounlock), u32(string->length));
        return;
    }
    char local2[20]{};
    char local3[17]{};
    exe::LuaObject_Destruct(local3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, local3), local2, kText_VehicleClass));
    char local[20]{};
    exe::LuaObject_GetByIndex(local2, local, arg1);
    char local4[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local, local4, kText_Name));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters2 = string->characters.get();
    if (characters2) characters2 = as<char>(std::memcpy(characters2, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local4, characters2)));
}

// 4FDF20
void LuaObject_ReadStringField_4FDF20(char* self, String* string, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char (&local2)[20] = argumentObject<char[20]>(1);
    char local[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local2, local, self));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, characters));
}

// 4FE080
void LuaObject_ReadStringField_4FE080(char* self, String* string, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char (&local2)[20] = argumentObject<char[20]>(1);
    char local[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local2, local, self));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, characters));
}

// 4FE130
void LuaObject_ReadStringField_4FE130(char* self, String* string, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char (&local2)[20] = argumentObject<char[20]>(1);
    char local[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(local2, local, self));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, characters));
}

// 4FE1E0
void LuaObject_ReadStringByIndex(char* self, String* string, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    char (&local2)[20] = argumentObject<char[20]>(1);
    char local[20]{};
    const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(local2, local, at<s32>(self, 0)));
    s32 value{};
    if (string2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string->length)));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, characters));
}

// 501D10
void TacticalLibrary_ReadLuaStringField(TacticalLibrary* self, String* string, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, String* string2) {
    char (&local2)[24] = argumentObject<char[24]>(1);
    char local[20]{};
    exe::LuaObject_GetByIndex(local2, local, self->field_0);
    String* isNil = pointer<String>(exe::LuaObject_IsNil(local));
    String string3{};
    String* assign{};
    u32 value{};
    if (u8(addressOf(isNil)) == 0) {
        assign = exe::NativeString_Assign(&string3, exe::LuaObject_GetString(local));
        value = 1u;
        isNil = assign;
    }
    else {
        assign = pointer<String>(at<s32>(local2, 20));
        value = 0u;
    }
    if (string != assign) {
        isNil = exe::NativeString_Resize(string, assign->length, 1);
        if (assign->length != 0) isNil = as<String>(std::memcpy(string->characters.get(), assign->characters.get(), u32(string->length)));
    }
    if (value & 1) string3.destroy();
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, isNil));
}

// 548360
void HudWeaponGroupScreen_TriggerAAHint(HudWeaponGroupScreen* self) {
    if (self->field_5 != 0 && self->field_24 != 0 && self->entries->field_14 != 0 && self->field_44 == 2) {
        auto* object_9 = g_E188D8.get();
        if (object_9 && callVirtual<bool>(object_9, 23, {24}) && callVirtual<bool>(g_E188D8->field_3D0.get(), 23, {16})) {
            String string{};
            exe::NativeString_Assign(&string, kText_LVLAA);
            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(&string), &string, 0);
            exe::NativeString_DestroyStorage(&string);
        }
    }
}

// 54D3C0
s32 function_54D3C0(Object_11* self) {
    return s32(self->field_54);
}

// ---- functions whose arguments come in registers
void enter_4FD8D0(Cpu& c) { enterPrivate(c, 2, [&] { return VehicleClassLua_GetUnlockDlcMinimum(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<String*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_4D4270), "auto_script", "function_4D4270", GAME_MEMBER(function_4D4270)},
    {EXE_ROW(fn::script::BSP_VehicleClassLua_IsHeavyCruiser), "auto_script", "VehicleClassLua_IsHeavyCruiser", GAME_STDCALL(VehicleClassLua_IsHeavyCruiser)},
    {EXE_ROW(fn::script::BSP_VehicleClassLua_GetType), "auto_script", "VehicleClassLua_GetType", GAME_STDCALL(VehicleClassLua_GetType)},
    {s32(game::exe::fn::script::BSP_VehicleClassLua_GetUnlockDlcMinimum), "auto_script", "VehicleClassLua_GetUnlockDlcMinimum", enter_4FD8D0},
    {EXE_ROW(fn::script::BSP_VehicleClassLua_GetNameOrNoUnlock), "auto_script", "VehicleClassLua_GetNameOrNoUnlock", GAME_STDCALL(VehicleClassLua_GetNameOrNoUnlock)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadStringField_004fdf20), "auto_script", "LuaObject_ReadStringField_4FDF20", GAME_REGISTERS(LuaObject_ReadStringField_4FDF20)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadStringField_004fe080), "auto_script", "LuaObject_ReadStringField_4FE080", GAME_REGISTERS(LuaObject_ReadStringField_4FE080)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadStringField_004fe130), "auto_script", "LuaObject_ReadStringField_4FE130", GAME_REGISTERS(LuaObject_ReadStringField_4FE130)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadStringByIndex_004fe1e0), "auto_script", "LuaObject_ReadStringByIndex", GAME_REGISTERS(LuaObject_ReadStringByIndex)},
    {EXE_ROW(fn::script::BSP_TacticalLibrary_ReadLuaStringField), "auto_script", "TacticalLibrary_ReadLuaStringField", GAME_REGISTERS(TacticalLibrary_ReadLuaStringField)},
    {EXE_ROW(fn::weaponGroups::showAaHint), "auto_script", "HudWeaponGroupScreen_TriggerAAHint", GAME_MEMBER(HudWeaponGroupScreen_TriggerAAHint)},
    {EXE_ROW(fn::script::hintSecondsCall), "auto_script", "function_54D3C0", GAME_MEMBER(function_54D3C0)},
};
extern "C" const x32::Fn k3a_004FDA50 = GAME_STDCALL(VehicleClassLua_GetNameOrNoUnlock); extern "C" void k3_004FDA50(x32::Cpu& c) { k3a_004FDA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FAB40 = GAME_STDCALL(VehicleClassLua_IsHeavyCruiser); extern "C" void k3_004FAB40(x32::Cpu& c) { k3a_004FAB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FD7C0 = GAME_STDCALL(VehicleClassLua_GetType); extern "C" void k3_004FD7C0(x32::Cpu& c) { k3a_004FD7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054D3C0 = GAME_MEMBER(function_54D3C0); extern "C" void k3_0054D3C0(x32::Cpu& c) { k3a_0054D3C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004FD8D0 = &::game::xscript4d4270e::enter_4FD8D0; extern "C" void k3_004FD8D0(x32::Cpu& c) { k3a_004FD8D0(c); }   // K3 direct target (batch 6: adapter of this module)
