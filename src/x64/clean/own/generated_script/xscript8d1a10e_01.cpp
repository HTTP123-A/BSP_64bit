// xscript8d1a10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8d1a10e_calls.h"

namespace game::xscript8d1a10e {
namespace {
// 8D1A10
PerfTimingRegistry* PerfTimingRegistry_Construct(PerfTimingRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_PerfTimingRegistry;
    auto* result = exe::function_88A520();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_10;
    auto* allocateBlankNode = exe::STL_WarningTree28_AllocateBlankNode();
    object2->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// 8D1AB0
void PerfTimingRegistry_Destruct(PerfTimingRegistry* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::STL_NativeStringIntTree_EraseRange(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_4.field_4.get();
    auto* object2 = &self->field_4;
    exe::function_8CFD30(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    g_F87908 = 0;
    self->field_0 = kText_A;
}

// 8D1C50
s32 LuaBinding_PerfTimingStart(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_PerfTimingStart_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0))));
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(exe::PerfTimingRegistry_GetSingleton(0) + 16, &string);
    if (*index == 0) {
        const s32 allocate2 = addressOf(allocate(1u));
        *exe::function_8CFB20(exe::PerfTimingRegistry_GetSingleton(0) + 4, &string) = allocate2;
    }
    ++*index;
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    auto* characters = string.characters.get();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    exe::LuaObject_Destruct(&luaObject, characters);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::PerfTimingRegistry_Construct), "auto_script", "PerfTimingRegistry_Construct", GAME_MEMBER(PerfTimingRegistry_Construct)},
    {EXE_ROW(fn::script::PerfTimingRegistry_Destruct), "auto_script", "PerfTimingRegistry_Destruct", GAME_MEMBER(PerfTimingRegistry_Destruct)},
    {EXE_ROW(fn::script::LuaBinding_PerfTimingStart), "auto_script", "LuaBinding_PerfTimingStart", GAME_MEMBER(LuaBinding_PerfTimingStart)},
};
const bool installed = install(rows);
}  // namespace
}
