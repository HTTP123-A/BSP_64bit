// xscript894c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript894c00e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscript894c00e {
namespace {
// 894C00
AirOps* LuaBinding_IsAreaEmpty(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_IsAreaEmpty_failed));
    string.destroy();
    if (!(g_F87B7C & 1)) {
        global<u32>(game::exe::var::data::data_F87B7C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87B78 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[8]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject3);
    Object_3 local{};
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    local.field_10 = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject3, &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject2, 0);
    LuaObject luaObject{};
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_ReadVector3(&luaObject, exe::LuaObject_ArgumentAt(&luaObject3, &luaObject2, 0)));
    const float words = luaObject.words;
    const float x_10 = local.field_10;
    luaObject.kind = 0.0f;
    local.field_4 = 1;
    Vec3 place2{};
    place2.x = words - x_10;
    place2.y = 0.0f - x_10;
    const float index = luaObject.index;
    place2.z = index - x_10;
    Vec3 place{};
    place.x = words + x_10;
    place.y = 0.0f + x_10;
    place.z = index + x_10;
    AirOps* resultCount{};
    if (!exe::spatial_any_ship_in_box(exe::SpatialIndex_GetSingleton(0), &place2, &place) && (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &luaObject, &local) || !(local.field_0 > -1e+01f))) {
        const float x_102 = local.field_10;
        local.field_8 = luaObject.words + x_102;
        local.field_C = luaObject.kind + x_102;
        string.length = bitsOf(x_102 + luaObject.index);
        luaObject2.words = local.field_8;
        luaObject2.kind = local.field_C;
        luaObject2.index = floatOf(string.length);
        if (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &luaObject2, &local) || !(local.field_0 > -1e+01f)) {
            const float x_103 = local.field_10;
            string.length = bitsOf(luaObject.words - x_103);
            local.field_C = luaObject.kind - x_103;
            local.field_8 = luaObject.index - x_103;
            luaObject2.words = floatOf(string.length);
            luaObject2.kind = local.field_C;
            luaObject2.index = local.field_8;
            if (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &luaObject2, &local) || !(local.field_0 > -1e+01f)) {
                exe::LuaObject_PushBoolean(&luaObject3, at<s32>(&local, 4));
                resultCount = exe::LuaObject_ResultCount(&luaObject3);
                exe::LuaObject_Destruct(&luaObject3, resultCount);
                exe::LuaStateOwner_Close(&luaStateOwner);
                return resultCount;
            }
        }
    }
    local.field_4 = 0;
    exe::LuaObject_PushBoolean(&luaObject3, at<s32>(&local, 4));
    resultCount = exe::LuaObject_ResultCount(&luaObject3);
    exe::LuaObject_Destruct(&luaObject3, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8975B0
AirOps* LuaBinding_RemoveAllAirBasePlanes(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_RemoveAllAirBasePlanes_failed));
    string.destroy();
    if (!(g_F87C2C & 1)) {
        global<u32>(game::exe::var::data::data_F87C2C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87C28 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    if (!::script::gone(fromLuaTable, "RemoveAllAirBasePlanes")) {
        auto* block = exe::AirOps_GetBlock(fromLuaTable, 0);
        if (!::script::gone(pointer<void>(addressOf(block)), "RemoveAllAirBasePlanes", "the unit has no planes")) exe::AirOps_RemoveAllStock(block);
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_IsAreaEmpty), "auto_script", "LuaBinding_IsAreaEmpty", GAME_MEMBER(LuaBinding_IsAreaEmpty)},
    {EXE_ROW(fn::script::LuaBinding_RemoveAllAirBasePlanes), "auto_script", "LuaBinding_RemoveAllAirBasePlanes", GAME_MEMBER(LuaBinding_RemoveAllAirBasePlanes)},
};
const bool installed = install(rows);
}  // namespace
}
