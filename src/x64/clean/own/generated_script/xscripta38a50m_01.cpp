// xscripta38a50m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscripta38a50m_calls.h"

namespace game::xscripta38a50m {
namespace {
// A38A50
Ref<Object_6>* LuaBinding_AICreateGroup(LuaBinding* self) {
    struct { Object_2 part; u8 rest[16]; } local_{};
    Object_2& local = local_.part;
    if (!(g_F8ABD8 & 1)) {
        global<u32>(game::exe::var::data::data_F8ABD8) |= 1;
        exe::NativeString_Assign(&local.field_10, kText_luakod);
        auto* characters = local.field_10.characters.get();
        g_F8ABD4 = 0;
        if (characters) {
            const s32 value = local.field_10.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &local.field_2C);
    local.field_4.address = 0;
    local.field_8.address = 0;
    local.field_C = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_Destruct(&local.field_18, exe::LuaObject_IterateFirst(exe::LuaObject_ArgumentAt(&local.field_2C, &local.field_18, 0), &luaObject, &luaObject2));
    exe::LuaObject_ArgumentAt(&local.field_2C, &local.field_18, 0);
    const bool isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    exe::LuaObject_Destruct(&local.field_18, isUnbound);
    if (!isUnbound) {
        u32 local2[2]{};
        bool isUnbound2{};
        do {
            auto* ptrField = exe::LuaTable_GetPtrField(&luaObject2);
            auto* child_4 = local.field_4.get();
            auto* child_8 = local.field_8.get();
            local.field_10.length = addressOf(ptrField);
            if (child_4 && u32(s32(addressOf(child_8) - addressOf(child_4)) >> 2) < u32(local.field_C - s32(addressOf(child_4)) >> 2)) {
                child_8->aiGroup_0.address = addressOf(ptrField);
                local.field_8.address = addressOf(&child_8->field_4);
            }
            else {
                checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
                exe::function_647A10(&local, local2, &local, child_8, &local.field_10);
            }
            exe::LuaObject_Destruct(&local.field_18, exe::LuaObject_IterateNext(exe::LuaObject_ArgumentAt(&local.field_2C, &local.field_18, 0), &luaObject, &luaObject2));
            exe::LuaObject_ArgumentAt(&local.field_2C, &local.field_18, 0);
            isUnbound2 = exe::LuaObject_IsUnbound(&luaObject);
            exe::LuaObject_Destruct(&local.field_18, isUnbound2);
        } while (!isUnbound2);
    }
    u32 value2 = 0u;
    AiGroup* construct = nullptr;
    for (;;) {
        auto* child_42 = local.field_4.get();
        if (!child_42 || value2 >= u32(s32(local.field_8.address - addressOf(child_42)) >> 2)) break;
        auto* child_422 = advance(child_42, s32(value2 << 2))->get();
        if (::script::gone(child_422, "AICreateGroup")) {
            ++value2;
            continue;
        }
        auto* aiGroup_16C = child_422->aiGroup_16C.get();
        if (aiGroup_16C) exe::AiGroup_RemoveEntity(aiGroup_16C, child_422, 1);
        if (!construct) {
            auto* allocate2 = as<AiGroup>(allocate(22112u));
            local.field_10.length = addressOf(allocate2);
            if (!allocate2) {
                ++value2;
                construct = nullptr;
            }
            else {
                construct = exe::AiGroup_Construct(allocate2, child_422);
                ++value2;
            }
        }
        else {
            exe::AiGroup_AddEntity(construct, child_422);
            ++value2;
        }
    }
    if (!::script::gone(construct, "AICreateGroup", "the list has no living unit")) construct->field_5648 = 0;
    auto* resultCount = exe::LuaObject_ResultCount(&local.field_2C);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, resultCount));
    auto* child_43 = local.field_4.get();
    if (child_43) child_43 = exe::free(child_43);
    local.field_4.address = 0;
    local.field_8.address = 0;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_2C, child_43);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AICreateGroup), "auto_script", "LuaBinding_AICreateGroup", GAME_MEMBER(LuaBinding_AICreateGroup)},
};
const bool installed = install(rows);
}  // namespace
}
