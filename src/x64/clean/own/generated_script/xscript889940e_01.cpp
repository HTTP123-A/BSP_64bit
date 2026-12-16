// xscript889940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript889940e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript889940e {
namespace {
// 889940
BSP* byte_message_9f_construct(BSP* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 159);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = u8(arg1);
    self->order = 1;
    self->model = kTable_SessionMessage;
    return self;
}

// 88A330
void Entity_SetThinkScriptName(Entity* self, String* scriptName) {
    if (self->field_1D8 == 0 && scriptName) exe::EntityList_PushBackEntity(game::exe::var::data::data_F89ABC, self);
    const s32 value_1D8 = self->field_1D8;
    if (value_1D8 != 0) {
        exe::free(value_1D8);
        self->field_1D8 = 0;
    }
    if (scriptName) self->field_1D8 = exe::NativeString_Duplicate(scriptName);
    self->field_1DC = 0;
}

// 88A810
LuaObject* LuaObject_ReadCommandTarget(LuaObject* self, LuaObject* luaObject) {
    LuaObject luaObject3{};
    exe::LuaObject_GetByLiteral(luaObject, &luaObject3, kText_ID);
    LuaObject luaObject2{};
    Object_5* fromLuaTable{};
    if (!exe::LuaObject_IsNil(&luaObject3)) {
        fromLuaTable = exe::ObjectHandle_FromLuaTable(luaObject);
        self->index = g_F87574;
        self->accuracy20percentRange = g_F87578;
        self->tracked = g_F8757C;
        self->words = 0;
        self->kind.address = addressOf(fromLuaTable);
        if (fromLuaTable) {
            part<u8>(self->words, 0) = 1;
            fromLuaTable = pointer<Object_5>(fromLuaTable->field_174);
            self->field_2 = addressOf(fromLuaTable);
            self->owned = 0.0f;
            exe::LuaObject_Destruct(&luaObject3, fromLuaTable);
            return self;
        }
    }
    else {
        fromLuaTable = exe::LuaObject_ReadVector3(&luaObject2, luaObject);
        self->words = 0;
        part<u8>(self->words, 1) = 1;
        self->index = fromLuaTable->field_0;
        self->accuracy20percentRange = fromLuaTable->field_4;
        self->tracked = fromLuaTable->field_8;
        self->kind.address = 0;
    }
    self->field_2 = 0;
    part<u8>(self->words, 0) = 0;
    self->owned = 0.0f;
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable);
    return self;
}

// 88A900
s32 lua_table_collect_ptr_fields(Object_6* self, LuaObject* luaObject) {
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    LuaObject luaObject3{};
    exe::LuaObject_Construct(&luaObject3);
    exe::LuaObject_IterateFirst(luaObject, &luaObject2, &luaObject3);
    Object_5* isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(&luaObject2));
    LuaObject luaObject4{};
    while (u8(addressOf(isUnbound)) == 0) {
        auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject3, &luaObject4, kText_Ptr));
        exe::LuaObject_Destruct(&luaObject4, toUserdata);
        const s32 value_8 = self->field_8;
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::TMPL_PtrArray_Reserve(self, value);
        }
        Ref<Object_5>* p = pointer<Ref<Object_5>>(self->field_0 + self->field_4 * 4);
        if (p) (*p).address = addressOf(toUserdata);
        ++self->field_4;
        exe::LuaObject_IterateNext(luaObject, &luaObject2, &luaObject3);
        isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(&luaObject2));
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, isUnbound));
    return 1;
}

// 88B120
void variant_map_walk(Object_7* self) {
    auto* child_0 = self->field_4->field_0.get();
    MissionLuaVariant missionLuaVariant{};
    missionLuaVariant.field_4.address = addressOf(child_0);
    missionLuaVariant.field_0.address = addressOf(self);
    for (;;) {
        auto* child_4 = self->field_4.get();
        if (child_0 == child_4) return;
        exe::variant_walk(&child_0->field_1C);
        exe::MissionLuaVariant_AdvancePair(&missionLuaVariant);
        child_0 = missionLuaVariant.field_4.get();
    }
}

// 88B190
void variant_walk(Object_10* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && value_4 != 1 && value_4 == 5) exe::variant_map_walk(self->field_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::byte_message_9f_construct), "auto_script", "byte_message_9f_construct", GAME_MEMBER(byte_message_9f_construct)},
    {EXE_ROW(fn::entity::setThinkScriptName), "auto_script", "Entity_SetThinkScriptName", GAME_MEMBER(Entity_SetThinkScriptName)},
    {EXE_ROW(fn::ai::BSP_LuaObject_ReadCommandTarget), "auto_script", "LuaObject_ReadCommandTarget", GAME_REGISTERS(LuaObject_ReadCommandTarget)},
    {EXE_ROW(fn::script::lua_table_collect_ptr_fields), "auto_script", "lua_table_collect_ptr_fields", GAME_REGISTERS(lua_table_collect_ptr_fields)},
    {EXE_ROW(fn::other::variant_map_walk_0088b120), "auto_script", "variant_map_walk", GAME_MEMBER(variant_map_walk)},
    {EXE_ROW(fn::other::variant_walk_0088b190), "auto_script", "variant_walk", GAME_MEMBER(variant_walk)},
};
extern "C" const x32::Fn k3a_0088A330 = GAME_MEMBER(Entity_SetThinkScriptName); extern "C" void k3_0088A330(x32::Cpu& c) { k3a_0088A330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A810 = GAME_REGISTERS(LuaObject_ReadCommandTarget); extern "C" void k3_0088A810(x32::Cpu& c) { k3a_0088A810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B120 = GAME_MEMBER(variant_map_walk); extern "C" void k3_0088B120(x32::Cpu& c) { k3a_0088B120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B190 = GAME_MEMBER(variant_walk); extern "C" void k3_0088B190(x32::Cpu& c) { k3a_0088B190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
