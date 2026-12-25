// xscripta37650e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta37650e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscripta37650e {
namespace {
// A37650
s32 LuaBinding_AIEnableGrouping(LuaBinding* self) {
    if (!(g_F8AB80 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB80) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB7C = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject2{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    LuaObject luaObject3{};
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject2, &luaObject3, 1);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0);
    auto* fromLuaEntityArgument = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
    const bool boolean = exe::LuaObject_GetBoolean(argumentAt);
    if (!::script::gone(fromLuaEntityArgument, "AIEnableGrouping", "the unit has no group")) fromLuaEntityArgument->field_5648 = boolean;
    exe::LuaObject_Destruct(&luaObject3, boolean);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A37790
s32 LuaBinding_AIMergeGroups(LuaBinding* self) {
    if (!(g_F8AB88 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB88) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB84 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject2{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0);
    auto* fromLuaEntityArgument = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
    exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 1);
    auto* other = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
    if (!::script::gone(fromLuaEntityArgument, "AIMergeGroups", "the unit has no group") && !::script::gone(pointer<void>(addressOf(other)), "AIMergeGroups", "the unit has no group")) {
        exe::AiGroup_Merge(fromLuaEntityArgument, other);
        fromLuaEntityArgument->field_5648 = 0;
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A378C0
s32 LuaBinding_AIGetGroupInfo(LuaBinding* self, s32 extra) {
    if (!(g_F8AB90 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB90) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB8C = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    LuaObject luaObject2{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0);
    auto* fromLuaEntityArgument = exe::AiGroup_FromLuaEntityArgument_placed(&luaObject);
    LuaObject luaObject3{};
    exe::LuaObject_NewTable(&luaObject2, &luaObject3);
    if (!::script::gone(fromLuaEntityArgument, "AIGetGroupInfo", "the unit has no group")) exe::AiGroup_FillLuaInfo(fromLuaEntityArgument, extra, &luaObject3);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, resultCount));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// ---- functions whose arguments come in registers
void enter_A378C0(Cpu& c) { enterPrivate(c, 0, [&] { return LuaBinding_AIGetGroupInfo(incoming<LuaBinding*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AIEnableGrouping), "auto_script", "LuaBinding_AIEnableGrouping", GAME_MEMBER(LuaBinding_AIEnableGrouping)},
    {EXE_ROW(fn::script::LuaBinding_AIMergeGroups), "auto_script", "LuaBinding_AIMergeGroups", GAME_MEMBER(LuaBinding_AIMergeGroups)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_AIGetGroupInfo), "auto_script", "LuaBinding_AIGetGroupInfo", enter_A378C0},
};
const bool installed = install(rows);
}  // namespace
}
