// xscripta37eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta37eb0e_calls.h"

namespace game::xscripta37eb0e {
namespace {
// A37EB0
s32 LuaBinding_AISetSpawnSceneUnitsWeightMul(LuaBinding* self) {
    String string{};
    if (!(g_F8ABB0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABB0) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABAC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    s32 resultCount{};
    float length2{};
    if (0.001f > floatOf(string.length)) {
        length2 = 0.001f;
    }
    else {
        length2 = floatOf(string.length);
        if (length2 > 1.0f) {
            g_E0E35C = 1.0f;
            exe::LuaObject_Destruct(&luaObject2, 0);
            resultCount = exe::LuaObject_ResultCount(&luaObject);
            exe::LuaObject_Destruct(&luaObject, resultCount);
            exe::LuaStateOwner_Close(&luaStateOwner);
            return resultCount;
        }
    }
    g_E0E35C = length2;
    exe::LuaObject_Destruct(&luaObject2, 0);
    resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38010
// to polish: 3 places without a name
s32 LuaBinding_AISetQuickSpawnTargetPos(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    if (!(g_F8ABB8 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABB8) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABB4 = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, integer);
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1));
    const s32 value = boolean;
    exe::LuaObject_Destruct(&luaObject2, boolean);
    if (u8(value) != 0) {
        struct { LuaObject part; u8 rest[16]; } luaObject3_{};
        LuaObject& luaObject3 = luaObject3_.part;
        const s32 vector3 = exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 2));
        string.length = bitsOf(at<float>(pointer<VehicleClass>(vector3), 0));
        string.characters.address = bitsOf(part<float>(pointer<VehicleClass>(vector3)->items_1, 3));
        at<float>(&string, 8) = pointer<VehicleClass>(vector3)->field_8;
        exe::LuaObject_Destruct(&luaObject3, vector3);
    }
    Object_7* object2 = pointer<Object_7>(integer * 28);
    object2->field_F8A8D4 = u8(value);
    if (u8(value) != 0) {
        object2->field_F8A8D8 = floatOf(string.length);
        object2->field_F8A8DC = floatOf(string.characters.address);
        object2->field_F8A8E0 = at<float>(&string, 8);
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38200
s32 LuaBinding_AIGetTargetWeight(LuaBinding* self) {
    String string{};
    if (!(g_F8ABC0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABC0) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABBC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const s32 orCreate = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0)), 1, 2);
    exe::LuaObject_Destruct(&luaObject3, orCreate);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    const s32 orCreate2 = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 1)), 1, 2);
    exe::LuaObject_Destruct(&luaObject4, orCreate2);
    string.length = bitsOf(0.0f);
    if (orCreate != 0 && orCreate2 != 0) {
        string.length = 0;
        struct { LuaObject part; u8 rest[16]; } luaObject2_{};
        LuaObject& luaObject2 = luaObject2_.part;
        if (exe::NativeTaggedB6_ReadDword0C(&luaObject) == 3) {
            const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 2));
            string.length = integer;
            exe::LuaObject_Destruct(&luaObject2, integer);
        }
        bool yes{};
        if (exe::NativeTaggedB6_ReadDword0C(&luaObject) == 4) {
            yes = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 3));
            exe::LuaObject_Destruct(&luaObject2, yes);
        }
        else {
            yes = false;
        }
        string.length = bitsOf(exe::Ai_TargetWeight(orCreate, string.length, orCreate2, yes));
    }
    exe::LuaObject_PushFloat(&luaObject, string.length);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38430
// to polish: block left with break, long
s32 LuaBinding_AISetTargetWeight(LuaBinding* self) {
    String string{};
    if (!(g_F8ABC8 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABC8) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABC4 = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    Ai ai{};
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
        const bool isString = exe::LuaObject_IsString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0));
        exe::LuaObject_Destruct(&luaObject, isString);
        if (!isString) {
            const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0));
            ai.field_0 = integer;
            exe::LuaObject_Destruct(&luaObject, integer);
            ai.field_1D = 1;
        }
        else {
            string.length = 0;
            string.characters.address = 0;
            const u32 string2 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0));
            s32 value{};
            if (string2 == 0u) {
                value = 0;
            }
            else {
                value = s32(std::strlen(as<char>(pointer<void>(string2))));
            }
            s32 resize = exe::NativeString_Resize(&string, value, 0);
            const u32 characters2 = string.characters.address;
            if (characters2 != 0u) resize = addressOf(std::memcpy(pointer<void>(characters2), pointer<void>(string2), u32(string.length)));
            exe::LuaObject_Destruct(&luaObject, resize);
            const s32 dataOrEmpty = exe::NativeString_DataOrEmpty(&string);
            s32 value2 = 0;
            bool leave = false;
            do {
                const s32 entry_E0CD80 = table_E0CD80[value2];
                const s32 strcmp = exe::strcmp(dataOrEmpty, entry_E0CD80);
                if (strcmp == 0) {
                    leave = true;
                    break;
                }
                ++value2;
            } while (value2 < 97);
            if (!leave) {
                value2 = -1;
                ai.field_0 = value2;
                ai.field_1D = 0;
                if (characters2 == 0u) break;
            }
            else {
                ai.field_0 = value2;
                ai.field_1D = 0;
                if (characters2 == 0u) break;
            }
            Object_5* object2 = pointer<Object_5>(string.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, object2, 1);
        }
    } while (false);
    const bool isString2 = exe::LuaObject_IsString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject, isString2);
    if (!isString2) {
        const s32 integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 1));
        ai.field_4 = integer2;
        exe::LuaObject_Destruct(&luaObject, integer2);
        ai.field_1E = 1;
    }
    else {
        string.length = 0;
        string.characters.address = 0;
        const u32 string3 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 1));
        u32 memcpy{};
        u32 allocateBlock{};
        if (string3 == 0u) {
            memcpy = string3;
            allocateBlock = 0u;
        }
        else {
            const u32 value3 = string3 + 1;
            u32 value4 = string3;
            memcpy = string3;
            do {
                memcpy = (memcpy & 0xFFFFFF00u) | *pointer<char>(value4);
                ++value4;
            } while (u8(memcpy) != 0);
            const s32 value5 = value4 - value3;
            if (value5 == 0) {
                allocateBlock = 0u;
            }
            else {
                allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(value3), value5 + 1, 1);
                string.characters.address = allocateBlock;
                string.length = value5;
                pointer<char>(allocateBlock)[value5] = 0;
                if (allocateBlock == 0u) {
                    memcpy = allocateBlock;
                }
                else {
                    memcpy = addressOf(std::memcpy(pointer<void>(allocateBlock), pointer<void>(string3), u32(value5)));
                }
            }
        }
        exe::LuaObject_Destruct(&luaObject, memcpy);
        const s32 dataOrEmpty2 = exe::NativeString_DataOrEmpty(&string);
        s32 value6 = 0;
        bool leave2 = false;
        do {
            const s32 entry_E0CD802 = table_E0CD80[value6];
            const s32 strcmp2 = exe::strcmp(dataOrEmpty2, entry_E0CD802);
            if (strcmp2 == 0) {
                leave2 = true;
                break;
            }
            ++value6;
        } while (value6 < 97);
        if (!leave2) value6 = -1;
        ai.field_4 = value6;
        ai.field_1E = 0;
        if (allocateBlock != 0u) {
            Object_5* object3 = pointer<Object_5>(string.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, allocateBlock, object3, 1);
        }
    }
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 2));
    ai.field_8 = boolean;
    exe::LuaObject_Destruct(&luaObject, boolean);
    LuaObject* argumentAt{};
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject2) <= 4) {
        ai.field_10 = 0;
        argumentAt = exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 3);
    }
    else {
        ai.field_10 = 1;
        const s32 integer3 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 3));
        ai.field_14 = integer3;
        exe::LuaObject_Destruct(&luaObject, integer3);
        const s32 integer4 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 4));
        ai.field_18 = integer4;
        exe::LuaObject_Destruct(&luaObject, integer4);
        const bool boolean2 = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 5));
        ai.field_1C = boolean2;
        exe::LuaObject_Destruct(&luaObject, boolean2);
        argumentAt = exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 6);
    }
    ai.field_C = exe::LuaObject_GetNumber(argumentAt);
    exe::LuaObject_Destruct(&luaObject, 0);
    exe::Ai_ForcedTargetWeightInsert(&ai, 1, -1);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A38960
s32 LuaBinding_AIReloadGlobals(LuaBinding* self) {
    if (!(g_F8ABD0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABD0) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        const u32 characters = string.characters.address;
        g_F8ABCC = 0;
        if (characters != 0u) {
            Object_5* object = pointer<Object_5>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::AiGlobals_Reload();
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AISetSpawnSceneUnitsWeightMul), "auto_script", "LuaBinding_AISetSpawnSceneUnitsWeightMul", GAME_MEMBER(LuaBinding_AISetSpawnSceneUnitsWeightMul)},
    {EXE_ROW(fn::script::LuaBinding_AISetQuickSpawnTargetPos), "auto_script", "LuaBinding_AISetQuickSpawnTargetPos", GAME_MEMBER(LuaBinding_AISetQuickSpawnTargetPos)},
    {EXE_ROW(fn::script::LuaBinding_AIGetTargetWeight), "auto_script", "LuaBinding_AIGetTargetWeight", GAME_MEMBER(LuaBinding_AIGetTargetWeight)},
    {EXE_ROW(fn::script::LuaBinding_AISetTargetWeight), "auto_script", "LuaBinding_AISetTargetWeight", GAME_MEMBER(LuaBinding_AISetTargetWeight)},
    {EXE_ROW(fn::script::LuaBinding_AIReloadGlobals), "auto_script", "LuaBinding_AIReloadGlobals", GAME_MEMBER(LuaBinding_AIReloadGlobals)},
};
const bool installed = install(rows);
}  // namespace
}
