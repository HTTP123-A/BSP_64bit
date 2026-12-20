// xscript8ca7b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript8ca7b0e_calls.h"

namespace game::xscript8ca7b0e {
namespace {
// 8CA7B0
void function_8CA7B0(s32 value, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    Out_of_range_std* out_of_range_std = pointer<Out_of_range_std>(value + 1456);
    Object_1 local{};
    exe::STL_IntSet_Find_N14(out_of_range_std, &local, &local2);
    const s32 value_0 = local.field_0;
    const s32 value_4 = out_of_range_std->field_4;
    checked::checkIteratorOwner(u32(value_0), addressOf(out_of_range_std));
    const s32 value_42 = local.field_4;
    if (value_42 != value_4) exe::function_4CDEC0(out_of_range_std, &local, value_0, value_42);
}

// 8CB920
char* LuaBinding_ScoringGrantUnlock(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Scoring_GrantUnlock_failed));
    string.destroy();
    if (!(g_F88848 & 1)) {
        global<u32>(game::exe::var::data::data_F88848) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88844 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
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
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
    u32 local[3]{};
    exe::STL_NativeStringSetCI_Insert(g_E188A8 + 1740, local, &string);
    auto* characters2 = string.characters.get();
    if (characters2) {
        char* p2 = pointer<char>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, characters2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::forbidInputCall), "auto_script", "function_8CA7B0", GAME_MEMBER(function_8CA7B0)},
    {EXE_ROW(fn::script::LuaBinding_ScoringGrantUnlock), "auto_script", "LuaBinding_ScoringGrantUnlock", GAME_MEMBER(LuaBinding_ScoringGrantUnlock)},
};
const bool installed = install(rows);
}  // namespace
}
