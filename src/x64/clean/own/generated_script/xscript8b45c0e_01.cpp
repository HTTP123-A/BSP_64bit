// xscript8b45c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8b45c0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8b45c0e {
namespace {
// 8BA0F0
// to polish: block left with break
s32 LuaScoring_SetShipScore(LuaScoring* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Scoring_SetShipScore_failed));
    string.destroy();
    if (!(g_F884CC & 1)) {
        global<u32>(game::exe::var::data::data_F884CC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F884C8 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    char* sizedStoragePool_18EC{};
    s32 value{};
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
        auto* object_5 = g_E188A8.get();
        sizedStoragePool_18EC = object_5->sizedStoragePool_18EC.get();
        char* integer{};
        if (object_5->field_1FE4 == 0) {
            if (exe::NativeTaggedB6_ReadDword0C(&luaObject) != 3) {
                value = 0;
                break;
            }
            integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
        }
        else {
            integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
            sizedStoragePool_18EC = integer;
        }
        exe::LuaObject_Destruct(&luaObject2, integer);
        value = 1;
    } while (false);
    String string2{};
    exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, value))));
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* integer2 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, value + 1));
    exe::LuaObject_Destruct(&luaObject3, integer2);
    exe::MissionScoring_SetSlotShipScore(g_E188A8->missionScoring_21A0, sizedStoragePool_18EC, &string2, integer2);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    auto* characters2 = string2.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string2.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    exe::LuaObject_Destruct(&luaObject, characters2);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaScoring_SetShipScore), "auto_script", "LuaScoring_SetShipScore", GAME_MEMBER(LuaScoring_SetShipScore)},
};
const bool installed = install(rows);
}  // namespace
}
