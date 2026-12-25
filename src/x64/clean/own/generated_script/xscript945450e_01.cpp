// xscript945450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript945450e_calls.h"

namespace game::xscript945450e {
namespace {
// 945450
// to polish: 4 places without a name
Object_7* lua_spawn_light(s32 value) {
    Object_1 local{};
    local.field_0 = 0;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    if (!(g_F89B58 & 1)) {
        global<u32>(game::exe::var::data::data_F89B58) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F89B54 = 0;
        if (characters != 0) {
            const s32 value2 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    struct { Object_5 part; u8 rest[1220]; } local3_{};
    Object_5& local3 = local3_.part;
    exe::LuaStateOwner_ConstructBorrowed(&local3.field_180, value);
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&local3.field_180, &luaObject);
    LuaObject luaObject2{};
    struct { LuaObject part; u8 rest[8]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1)));
    struct { LuaObject part; u8 rest[8]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    Object_7* vector3{};
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) < 3) {
        vector3 = pointer<Object_7>(game::exe::var::nowhere);
    }
    else {
        auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 2);
        local.field_0 = 1;
        vector3 = exe::LuaObject_ReadVector3(&luaObject3, argumentAt);
    }
    string.length = bitsOf(vector3->field_0);
    string.characters.address = bitsOf(vector3->field_4);
    at<float>(&string, 8) = vector3->field_8;
    if (part<u8>(local.field_0, 0) & 1) exe::LuaObject_Destruct(&luaObject4, vector3);
    auto* argumentAt2 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, ((exe::NativeTaggedB6_ReadDword0C(&luaObject) < 4) - 1) & 3);
    auto* argumentAt3 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 0);
    const s32 string2 = exe::LuaObject_GetString(argumentAt2);
    const s32 string3 = exe::LuaObject_GetString(argumentAt3);
    auto* spawnEntityByName = exe::Game_SpawnEntityByName(g_E188A8, string3, string2, 0);
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, spawnEntityByName));
    Matrix matrix{};
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.w2 = 0.0f;
    matrix.place = luaObject2.words;
    matrix.field_34 = luaObject2.kind;
    matrix.field_38 = luaObject2.index;
    matrix.row = 1.0f;
    matrix.field_14 = 1.0f;
    matrix.field_28 = 1.0f;
    matrix.one = 1.0f;
    local.field_0 = bitsOf(-0.0f - floatOf(string.length));
    Matrix matrix2{};
    exe::Matrix_Copy4x4X87(&matrix2, exe::Matrix_BuildRotationX(&local3.field_C0, &local));
    float local2{};
    local2 = -0.0f - floatOf(string.characters.address);
    Matrix matrix4{};
    exe::Matrix_Copy4x4X87(&matrix4, exe::Matrix_BuildRotationY(&local3.field_40, &local2));
    string.length = bitsOf(-0.0f - at<float>(&string, 8));
    Matrix matrix3{};
    exe::Matrix_Copy4x4X87(&matrix3, exe::Matrix_BuildRotationZ(&local3.field_140, &string));
    exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix3, advance(&local3, 256), &matrix4), advance(&local3, 128), &matrix2), &local3, &matrix);
    if (spawnEntityByName) {
        callVirtual(spawnEntityByName, 34, {&local3});
        callVirtual(spawnEntityByName, 54);
    }
    else x32::glog("script: SpawnLight: the scene has no hidden unit of that name");   // memreview
    exe::SceneDatabase_ResolveDeferredReferences(g_E18680, 2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&local3.field_180);
    return resultCount;
}

// 945850
Object_7* SpawnManager_LuaIsIDRequested(SpawnManager* self, s32 arg1) {
    String string{};
    if (!(g_F89B60 & 1)) {
        global<u32>(game::exe::var::data::data_F89B60) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F89B5C = 0;
        if (characters != 0) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, arg1);
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0))));
    auto* child_0 = self->field_4->field_0.get();
    const s32 length2 = string.length;
    s32 value2 = 0;
    while (child_0 != self->field_4.get()) {
        auto* child_8 = child_0->field_8.get();
        const s32 value_0 = child_8->field_B8.field_0;
        auto* object = &child_8->field_B8;
        bool yes{};
        if (value_0 == length2) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = length2 != 0 ? -1 : 0;
            }
            else if (length2 == 0) {
                stricmp = length2 + 1;
            }
            else {
                stricmp = exe::stricmp(object->field_4, string.characters);
            }
            yes = stricmp == 0;
        }
        else {
            yes = false;
        }
        value2 = u8(value2) | yes;
        checked::checkIterator(child_0 != self->field_4.get());
        child_0 = child_0->field_0.get();
        if (u8(value2) != 0) break;
    }
    exe::LuaObject_PushBoolean(&luaObject, u8(value2));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    const s32 characters2 = string.characters.address;
    Object_7* returnBlock{};
    if (characters2 == 0) {
        returnBlock = resultCount;
    }
    else {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
    }
    exe::LuaObject_Destruct(&luaObject, returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::lua_spawn_light), "auto_script", "lua_spawn_light", GAME_MEMBER(lua_spawn_light)},
    {EXE_ROW(fn::script::BSP_SpawnManager_LuaIsIDRequested), "auto_script", "SpawnManager_LuaIsIDRequested", GAME_MEMBER(SpawnManager_LuaIsIDRequested)},
};
const bool installed = install(rows);
}  // namespace
}
