// xscript8c8390e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8c8390e_calls.h"

namespace game::xscript8c8390e {
namespace {
// 8C8390
s32 LuaBinding_DebugTrap(LuaBinding* self) {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { Object_3 part; u8 rest[16]; } local_{};
    Object_3& local = local_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_1C);
    exe::MissionLuaResultSink_Construct(&local.field_8);
    String string{};
    string.construct(pointer<char>(kText_debug_traceback));
    exe::MissionLuaHost_CallNamed(g_E188A8->scriptHost, 0, &string, 0, 0, -1, &local.field_8, 0);
    string.destroy();
    local.field_0 = 0;
    local.field_4.address = 0;
    exe::MissionLuaResultSink_AppendAllAsText(&local.field_8, &local);
    if (exe::NativeTaggedB6_ReadDword0C(&local.field_1C) != 0) {
        struct { LuaObject part; u8 rest[16]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        auto* string2 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&local.field_1C, &luaObject, 0));
        exe::function_4254B0(string2, string2);
        exe::LuaObject_Destruct(&luaObject, string2);
    }
    auto* child_4 = local.field_4.get();
    auto* p = child_4 ? child_4 : pointer<char>(game::exe::var::data::data_F8790C);
    exe::function_4254B0(p, p);
    if (child_4) {
        const s32 value = local.field_0 + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, value, 1);
    }
    exe::LuaObject_Destruct(&local.field_1C, exe::LuaVariantVector_Tidy(&local.field_8));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return 0;
}

// 8C8560
// to polish: 9 places without a name
s32 LuaBinding_class_enumeration(LuaBinding* self) {
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject5);
    exe::Game_PumpFrontEndFrame();
    exe::Game_DestroyWorldContainers(g_E188A8, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject6_{};
    LuaObject& luaObject6 = luaObject6_.part;
    exe::LuaObject_Destruct(&luaObject6, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject6), &luaObject2, kText_VehicleClass));
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject5) == 0) {
        struct { LuaObject part; u8 rest[16]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        exe::LuaObject_Construct(&luaObject);
        struct { LuaObject part; u8 rest[16]; } luaObject3_{};
        LuaObject& luaObject3 = luaObject3_.part;
        exe::LuaObject_Construct(&luaObject3);
        exe::LuaObject_IterateFirst(&luaObject2, &luaObject, &luaObject3);
        LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
        u32 value = 0u;
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        struct { LuaObject part; u8 rest[16]; } luaObject7_{};
        LuaObject& luaObject7 = luaObject7_.part;
        while (u8(addressOf(isUnbound)) == 0) {
            auto* integer = exe::LuaObject_GetInteger(&luaObject);
            at<s32>(&string, 8) = addressOf(integer);
            if (s32(addressOf(integer)) >= 0) {
                if (integer == pointer<LuaObject>(0x15E)) exe::function_4254B0(integer, kText_kukac);
                if (value & 2) {
                    value &= 0xFDu;
                    integer = exe::LuaObject_Destruct(&luaObject4, integer);
                }
                if (value & 1) {
                    value &= 0xFEu;
                    exe::LuaObject_Destruct(&luaObject7, integer);
                }
                auto* string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject3, &luaObject4, kText_Type));
                string.length = 0;
                string.characters.address = 0;
                auto* resize = exe::NativeString_Resize(&string, s32(std::strlen(as<char>(string2))), 1);
                auto* characters = string.characters.get();
                const s32 length2 = string.length;
                if (characters) resize = as<LuaObject>(std::memcpy(characters, string2, u32(length2 + 1)));
                exe::LuaObject_Destruct(&luaObject4, resize);
                s32 value2{};
                if ((!characters || (exe::stricmp(characters, kText_LandVehicle) != 0 && exe::stricmp(characters, kText_LandFort) != 0)) && !exe::NativeString_EqualsCStringInsensitive(&string, kText_CommandBuilding)) {
                    value2 = 0;
                }
                else {
                    value2 = 1;
                }
                if (u8(value2) == 0) {
                    auto* game2 = g_E188A8.get();
                    at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40) = 0;
                    exe::Game_PumpFrontEndFrame();
                    const s32 value3 = u8(callVirtual<s32>(exe::VehicleClass_GetOrCreate(at<s32>(&string, 8), 1, 0), 6, {15}));
                    exe::Game_DestroyWorldContainers(g_E188A8, value3);
                    if (u8(value3) != 0) {
                        auto* game3 = g_E188A8.get();
                        at<s32>(pointer<u8>(at<s32>(game3, game3->localPlayer * 4 + 6348)), 40) = 1;
                        exe::Game_PumpFrontEndFrame();
                        exe::VehicleClass_GetOrCreate(at<s32>(&string, 8), 1, value3);
                        exe::Game_DestroyWorldContainers(g_E188A8, value3);
                    }
                    if (characters) {
                        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                    }
                }
                else {
                    exe::Game_PumpFrontEndFrame();
                    if (characters) {
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
                    }
                }
            }
            exe::LuaObject_IterateNext(&luaObject2, &luaObject, &luaObject3);
            isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
        }
        exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, isUnbound));
    }
    else {
        auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject5, &luaObject4, 0));
        exe::LuaObject_Destruct(&luaObject4, integer2);
        exe::Game_PumpFrontEndFrame();
        exe::VehicleClass_GetOrCreate(integer2, 1, 0);
        exe::Game_DestroyWorldContainers(g_E188A8, 0);
    }
    exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject2, exe::Game_PumpFrontEndFrame()));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return 0;
}

// 8C9350
// to polish: 2 places without a name
void LuaObject_GetOptionalString(LuaObject* self, String* string) {
    if (!exe::LuaObject_IsNil(self)) {
        String string2{};
        auto* assign = exe::NativeString_Assign(&string2, exe::LuaObject_GetString(self));
        struct { String part; u8 rest[4]; } string3_{};
        String& string3 = string3_.part;
        string3.length = 0;
        string3.characters.address = 0;
        s32 length2{};
        char* characters{};
        if (&string3 == assign) {
            length2 = 0;
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string3, assign->length, 1);
            length2 = string3.length;
            characters = string3.characters.get();
            if (assign->length != 0) std::memcpy(characters, assign->characters.get(), u32(length2));
        }
        at<u8>(&string3, 8) = 1;
        if (string != &string3) {
            exe::NativeString_Resize(string, length2, 1);
            if (length2 != 0) std::memcpy(string->characters.get(), characters, u32(string->length));
        }
        at<u8>(string, 8) = 1;
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        string2.destroy();
    }
}

// ---- functions whose arguments come in registers
void enter_8C9350(Cpu& c) { enterPrivate(c, 0, [&] { return LuaObject_GetOptionalString(incoming<LuaObject*>(c.ecx), incoming<String*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_DebugTrap), "auto_script", "LuaBinding_DebugTrap", GAME_MEMBER(LuaBinding_DebugTrap)},
    {EXE_ROW(fn::script::LuaBinding_class_enumeration), "auto_script", "LuaBinding_class_enumeration", GAME_MEMBER(LuaBinding_class_enumeration)},
    {s32(game::exe::fn::script::BSP_LuaObject_GetOptionalString), "auto_script", "LuaObject_GetOptionalString", enter_8C9350},
};
const bool installed = install(rows);
}  // namespace
}
