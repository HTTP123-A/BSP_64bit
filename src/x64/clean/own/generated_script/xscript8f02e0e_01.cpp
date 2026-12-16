// xscript8f02e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8f02e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8f02e0e {
namespace {
// 8F02E0
bool ScenePropertyDecl_IsLuaSLetter(ScenePropertyDecl* self) {
    const s32 value_118 = self->field_118;
    if (value_118 != 0) return exe::stricmp(value_118, kText_LUA_S) == 0;
    return false;
}

// 8F2F70
void SceneEnum_DeclareSymbolsFromLua(SceneEnum* self, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    auto* characters = string.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::emptyPropertyName);
    auto* object = as<Object_4>(self->items_11C);
    s32 characters2{};
    do {
        characters2 = *characters;
        object->field_0 = u8(characters2);
        ++characters;
        object = advance(object, 1);
    } while (u8(characters2) != 0);
    auto* string2 = &self->field_114;
    exe::NativeString_Resize(string2, 5, 0);
    auto* characters3 = string2->characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_LUA_S), u32(string2->length));
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject4), &luaObject2, &string));
    s32 isTable = exe::LuaObject_IsTable(&luaObject2);
    Object_5 local{};
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    if (u8(isTable) != 0) {
        exe::LuaObject_Construct(&luaObject);
        exe::LuaObject_Construct(&luaObject3);
        exe::LuaObject_IterateFirst(&luaObject2, &luaObject, &luaObject3);
        s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject);
        while (u8(isUnbound) == 0) {
            auto* toDisplayString = exe::LuaObject_ToDisplayString(exe::LuaObject_GetByName(&luaObject3, &luaObject5, kText_Name), 6, &local);
            s32 value_4 = toDisplayString->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyPropertyName;
            exe::SceneEnum_InsertID(self, 6, value_4, exe::LuaObject_GetInteger(&luaObject));
            s32 value_42 = local.field_4;
            if (value_42 != 0) {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_0 + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                value_42 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_42, sizedStoragePool, 1);
            }
            exe::LuaObject_Destruct(&luaObject5, value_42);
            exe::LuaObject_IterateNext(&luaObject2, &luaObject, &luaObject3);
            isUnbound = exe::LuaObject_IsUnbound(&luaObject);
        }
        isTable = exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, isUnbound));
    }
    exe::LuaObject_Destruct(&luaObject2, isTable);
    string.destroy();
}

// 8F84A0
SpawnRefFrame* SpawnRefFrame_Assign(SpawnRefFrame* self, Object_11* object) {
    auto* observer_14 = object->observer_14.get();
    self->observer_14.address = addressOf(observer_14);
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    exe::Matrix_Copy4x4X87(&self->field_18, &object->field_18);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ScenePropertyDecl_IsLuaSLetter), "auto_script", "ScenePropertyDecl_IsLuaSLetter", GAME_MEMBER(ScenePropertyDecl_IsLuaSLetter)},
    {EXE_ROW(fn::script::SceneEnum_DeclareSymbolsFromLua), "auto_script", "SceneEnum_DeclareSymbolsFromLua", GAME_MEMBER(SceneEnum_DeclareSymbolsFromLua)},
    {EXE_ROW(fn::spawnRefFrame::assign), "auto_script", "SpawnRefFrame_Assign", GAME_MEMBER(SpawnRefFrame_Assign)},
};
extern "C" const x32::Fn k3a_008F84A0 = GAME_MEMBER(SpawnRefFrame_Assign); extern "C" void k3_008F84A0(x32::Cpu& c) { k3a_008F84A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
