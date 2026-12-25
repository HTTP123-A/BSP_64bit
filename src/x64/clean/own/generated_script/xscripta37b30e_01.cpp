// xscripta37b30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta37b30e_calls.h"

namespace game::xscripta37b30e {
namespace {
// A37B30
s32 LuaBinding_AISetHintWeight(LuaBinding* self) {
    if (!(g_F8ABA0 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABA0) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB9C = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    LuaObject* luaObject5{};
    s32 destruct{};
    s32 resultCount{};
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) == 2) {
        auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1);
        auto* argumentAt2 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
        const float number = exe::LuaObject_GetNumber(argumentAt);
        destruct = exe::LuaObject_Destruct(&luaObject2, exe::AiHintWeight_SetGlobal(exe::LuaTable_GetPtrField(argumentAt2), number));
        luaObject5 = &luaObject3;
    }
    else {
        if (exe::NativeTaggedB6_ReadDword0C(&luaObject) != 3) {
            resultCount = exe::LuaObject_ResultCount(&luaObject);
            exe::LuaObject_Destruct(&luaObject, resultCount);
            exe::LuaStateOwner_Close(&luaStateOwner);
            return resultCount;
        }
        auto* argumentAt3 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject4, 2);
        auto* argumentAt4 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1);
        auto* argumentAt5 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0);
        const float number2 = exe::LuaObject_GetNumber(argumentAt3);
        const s32 integer = exe::LuaObject_GetInteger(argumentAt4);
        destruct = exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, exe::AiHintWeight_SetForParty(exe::LuaTable_GetPtrField(argumentAt5), integer, number2)));
        luaObject5 = &luaObject4;
    }
    exe::LuaObject_Destruct(luaObject5, destruct);
    resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A37D50
s32 LuaBinding_AISetDefendResourcePercent(LuaBinding* self) {
    String string{};
    if (!(g_F8ABA8 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABA8) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8ABA4 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    const s32 effectiveGameModeIndex = exe::Ai_EffectiveGameModeIndex();
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    float length2{};
    if (0.0f > floatOf(string.length)) {
        length2 = 0.0f;
    }
    else {
        length2 = floatOf(string.length);
        if (length2 > 1.0f) length2 = 1.0f;
    }
    table_F8A8BC[effectiveGameModeIndex] = length2;
    exe::LuaObject_Destruct(&luaObject2, 0);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AISetHintWeight), "auto_script", "LuaBinding_AISetHintWeight", GAME_MEMBER(LuaBinding_AISetHintWeight)},
    {EXE_ROW(fn::script::LuaBinding_AISetDefendResourcePercent), "auto_script", "LuaBinding_AISetDefendResourcePercent", GAME_MEMBER(LuaBinding_AISetDefendResourcePercent)},
};
const bool installed = install(rows);
}  // namespace
}
