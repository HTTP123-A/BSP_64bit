// xscript74c630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript74c630e_calls.h"

namespace game::xscript74c630e {
namespace {
// 74C630
// to polish: block left with break
s32 LandingShipClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    exe::ShipClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_BigLandingShip), 0);
    self->isHeavyCruiser = booleanOrDefault;
    exe::LuaObject_Destruct(&luaObject2, booleanOrDefault);
    const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_LandedDamage), 0);
    self->field_80C = integerOrDefault;
    exe::LuaObject_Destruct(&luaObject2, integerOrDefault);
    const s32 integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_LandedCapturePower), 0);
    self->field_810 = integerOrDefault2;
    exe::LuaObject_Destruct(&luaObject2, integerOrDefault2);
    const s32 integerOrDefault3 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_LandingTroopType), 1);
    self->field_814 = integerOrDefault3;
    exe::LuaObject_Destruct(&luaObject2, integerOrDefault3);
    const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Rocketer), 0);
    self->field_809 = booleanOrDefault2;
    exe::LuaObject_Destruct(&luaObject2, booleanOrDefault2);
    struct { LuaObject part; u8 rest[16]; } luaObject9_{};
    LuaObject& luaObject9 = luaObject9_.part;
    auto* byName = exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject9), &luaObject2, kText_LandingTroopClass);
    struct { LuaObject part; u8 rest[16]; } luaObject8_{};
    LuaObject& luaObject8 = luaObject8_.part;
    exe::LuaObject_Destruct(&luaObject9, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByIndex(byName, &luaObject8, self->field_814)));
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_GetByName(&luaObject8, &luaObject4, kText_Classes);
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    exe::LuaObject_Construct(&luaObject5);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    exe::LuaObject_IterateFirst(&luaObject4, &luaObject5, &luaObject3);
    String string{};
    String string2{};
    struct { LuaObject part; u8 rest[16]; } luaObject7_{};
    LuaObject& luaObject7 = luaObject7_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject10_{};
    LuaObject& luaObject10 = luaObject10_.part;
    Object_5* string3{};
    s32 orLoad{};
    while (!exe::LuaObject_IsUnbound(&luaObject3)) {
        auto* string4 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject3, &luaObject10, kText_Type));
        string.length = 0;
        string.characters.address = 0;
        s32 resize = exe::NativeString_Resize(&string, s32(std::strlen(as<char>(string4))), 1);
        auto* characters = string.characters.get();
        if (characters) resize = addressOf(std::memcpy(characters, string4, u32(string.length + 1)));
        do {
            exe::LuaObject_Destruct(&luaObject10, resize);
            if (characters) {
                if (exe::stricmp(characters, kText_Soldier) == 0) {
                    string3 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject3, &luaObject7, kText_ClassName));
                    string2.construct(as<char>(string3));
                    orLoad = exe::SoldierClass_GetOrLoad(&string2);
                    string2.destroy();
                }
                else {
                    if (exe::stricmp(characters, kText_Vehicle) != 0) break;
                    orLoad = exe::VehicleVisualClass_GetOrCreate(exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&luaObject3, &luaObject7, kText_ClassId)), 1, characters));
                }
                exe::LuaObject_Destruct(&luaObject7, orLoad);
            }
        } while (false);
        if (characters) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
        exe::LuaObject_IterateNext(&luaObject4, &luaObject5, &luaObject3);
    }
    if (self->isHeavyCruiser == 0) {
        auto* singleton2 = exe::GameSettings_GetSingleton(0);
        auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton2);
        const s32 value_1C = shipTuningBlock->field_1C;
        self->field_56C = value_1C;
        self->field_568 = value_1C;
        self->field_564 = value_1C;
        self->field_560 = value_1C;
        auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton2));
        self->field_570 = shipTuningBlock2->field_18;
    }
    else {
        auto* singleton3 = exe::GameSettings_GetSingleton(0);
        auto* shipTuningBlock3 = exe::GameplaySettings_GetShipTuningBlock(singleton3);
        const s32 value_24 = shipTuningBlock3->field_24;
        self->field_56C = value_24;
        self->field_568 = value_24;
        self->field_564 = value_24;
        self->field_560 = value_24;
        auto* shipTuningBlock4 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton3));
        self->field_570 = shipTuningBlock4->field_20;
    }
    self->field_81A = 0;
    self->field_819 = 0;
    self->field_818 = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject6_{};
    LuaObject& luaObject6 = luaObject6_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject6, kText_SubType);
    s32 isString = exe::LuaObject_IsString(&luaObject6);
    if (u8(isString) == 0) {
        self->field_819 = 1;
    }
    else {
        auto* string5 = exe::LuaObject_GetString(&luaObject6);
        string2.length = addressOf(string5);
        string.length = 0;
        string.characters.address = 0;
        auto* object2 = advance(string5, 1);
        Object_5* object3{};
        for (;;) {
            object3 = advance(string5, 1);
            if (string5->field_0 == 0) break;
            string5 = object3;
        }
        char* characters2{};
        do {
            isString = exe::NativeString_Resize(&string, s32(addressOf(object3) - addressOf(object2)), 1);
            characters2 = string.characters.get();
            if (characters2) {
                std::memcpy(characters2, pointer<void>(string2.length), u32(string.length + 1));
                const u32 stricmp = exe::stricmp(characters2, kText_LCVP);
                isString = (stricmp & 0xFFFFFF00u) | (stricmp == 0u);
                if (u8(isString) != 0) {
                    self->field_818 = 1;
                    break;
                }
                const u32 stricmp2 = exe::stricmp(characters2, kText_LSM);
                isString = (stricmp2 & 0xFFFFFF00u) | (stricmp2 == 0u);
                if (u8(isString) != 0) {
                    self->field_81A = 1;
                    break;
                }
            }
            self->field_819 = 1;
        } while (false);
        if (characters2) {
            Object_5* object4 = pointer<Object_5>(string.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            isString = exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters2, object4, 1);
        }
    }
    return exe::LuaObject_Destruct(&luaObject8, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject6, isString)))));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LandingShipClass_ReadLuaFields), "auto_script", "LandingShipClass_ReadLuaFields", GAME_MEMBER(LandingShipClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
