// xscene8f29a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f29a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8f29a0e {
namespace {
// 8F29A0
// to polish: 2 places without a name
void SceneNameHash_InsertOrReplace(SceneNameHash* self, String* string, Object_3* object) {
    Object_4& local = argumentObject<Object_4>(1);
    auto* child_0 = local.field_0.get();
    auto* node = exe::SceneNameHash_FindNode(self, child_0, &local);
    if (node) {
        auto* child_8 = node->field_8.get();
        if (child_8) {
            callVirtual(child_8, 0, {1});
            node->field_8.address = 0;
        }
        node->field_8.address = local.field_4.address;
        return;
    }
    auto* allocate14h = exe::EnumNodePool_Allocate14h(game::exe::var::propertyLibraryNodePool::object);
    if (!allocate14h) {
        allocate14h = nullptr;
    }
    else {
        allocate14h->length = 0;
        allocate14h->characters.address = 0;
    }
    allocate14h->assign(*child_0);
    at<s32>(allocate14h, 8) = local.field_4.address;
    auto* child_02 = local.field_0.get();
    at<s32>(allocate14h, 12) = self->items_8[s32(addressOf(child_02))].address;
    self->items_8[s32(addressOf(child_02))].address = addressOf(allocate14h);
    ++self->field_4;
}

// 8F2B90
void EnumTable_InsertOrReplaceCEnumByName(EnumTable* self, String* string, s32 arg2) {
    String string2{};
    exe::NativeString_Assign(&string2, string);
    exe::EnumTable_InsertOrReplaceCEnum(advance(self, 4), &string2, arg2);
    string2.destroy();
}

// 8F2C10
u8 EnumTable_ContainsName(EnumTable* self, String* string) {
    Ref<String> local{};
    local.address = addressOf(string);
    String string2{};
    exe::NativeString_Assign(&string2, local);
    const s32 node = exe::EnumTable_FindNode(advance(self, 4), &string2, &local);
    auto* characters = string2.characters.get();
    const bool yes = node != 0;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return yes;
}

// 8F2CF0
void PropertyMap_RenameKeyCString(PropertyMap* self, String* string, String* string2) {
    String string4{};
    exe::NativeString_Assign(&string4, string2);
    String string3{};
    exe::NativeString_Assign(&string3, string);
    exe::PropertyMap_RenameKey(advance(self, 4), &string3, &string4);
    string3.destroy();
    string4.destroy();
}

// 8F2DB0
u8 SceneNameHash_ContainsName(SceneNameHash* self, String* string) {
    Object_4 local{};
    local.field_0.address = addressOf(string);
    String string2{};
    exe::NativeString_Assign(&string2, local.field_0);
    auto* node = exe::SceneNameHash_FindNode(&self->field_4, &string2, &local);
    auto* characters = string2.characters.get();
    const bool yes = node != nullptr;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return yes;
}

// 8F2E40
void SceneEnum_InsertID(SceneEnum* self, String* string, s32 arg2) {
    String string2{};
    exe::NativeString_Assign(&string2, string);
    auto* enumSymbol = &self->field_4;
    u32 local{};
    const s32 node = exe::EnumSymbol_FindNode(enumSymbol, &string2, &local);
    auto* characters = string2.characters.get();
    const bool yes = node != 0;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    if (yes) {
        exe::function_4254B0(characters, kText_CEnum_s_Duplicated_ID_s_d, &self->field_11C, string, arg2);
        return;
    }
    s32 value_10C = self->field_10C;
    if (arg2 < value_10C) value_10C = arg2;
    self->field_10C = value_10C;
    if (arg2 > value_10C) value_10C = arg2;
    self->field_110 = value_10C;
    exe::NativeString_Assign(&string2, string);
    exe::EnumSymbolMap_InsertWord(enumSymbol, &string2, arg2);
    string2.destroy();
}

// 8F3370
SceneProperty* SceneProperty_SetValueFromToken(SceneProperty* self, s32 extra, String* string) {
    if (self->type != 2) {
        self->field_C = exe::EnumSymbol_ReadWord(self->enumSymbol_28, extra, string);
        return self;
    }
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        exe::free(value_C);
        self->field_C = 0;
    }
    self->field_C = exe::NativeString_Duplicate(string);
    return self;
}

// 8F33F0
ScenePropertyBag* ScenePropertyBag_Insert(ScenePropertyBag* self, String* key, Object_13* record) {
    String string{};
    exe::NativeString_Assign(&string, key);
    exe::PropertyMap_InsertOrReplaceNode_Provisional(as<PropertyMap>(self->items_4), &string, record);
    string.destroy();
    record->scenePropertyBag_30.address = addressOf(self);
    if (record->field_34 == 0) {
        const s32 value_10C = self->field_10C;
        self->field_10C = value_10C + 1;
        record->field_34 = value_10C;
    }
    return self;
}

// 8F3490
void ScenePropertyBag_AddByteArrayProperty(ScenePropertyBag* self, s32 extra, String* string, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<SceneProperty>(allocate(56u));
    Object_13* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::SceneProperty_ConstructType8RawStorage(allocate2, arg2, arg3, arg4);
    }
    exe::ScenePropertyBag_Insert(self, extra, string, result);
}

// 8F3510
void ScenePropertyBag_AddFloatArrayProperty(ScenePropertyBag* self, s32 extra, String* string, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<SceneProperty>(allocate(56u));
    Object_13* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::SceneProperty_ConstructFourByteArrayRawStorage(allocate2, arg3, arg2, arg4);
    }
    exe::ScenePropertyBag_Insert(self, extra, string, result);
}

// 8F3590
void ScenePropertyBag_AddIntArrayProperty(ScenePropertyBag* self, s32 extra, String* string, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocate2 = as<SceneProperty>(allocate(56u));
    Object_13* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::SceneProperty_ConstructType10RawStorage(allocate2, arg3, arg2, arg4);
    }
    exe::ScenePropertyBag_Insert(self, extra, string, result);
}

// ---- functions whose arguments come in registers
void enter_8F3370(Cpu& c) { enterPrivate(c, 1, [&] { return SceneProperty_SetValueFromToken(incoming<SceneProperty*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0)); }); }
void enter_8F3490(Cpu& c) { enterPrivate(c, 4, [&] { return ScenePropertyBag_AddByteArrayProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }
void enter_8F3510(Cpu& c) { enterPrivate(c, 4, [&] { return ScenePropertyBag_AddFloatArrayProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }
void enter_8F3590(Cpu& c) { enterPrivate(c, 4, [&] { return ScenePropertyBag_AddIntArrayProperty(incoming<ScenePropertyBag*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneNameHash_InsertOrReplace), "auto_scene", "SceneNameHash_InsertOrReplace", GAME_MEMBER(SceneNameHash_InsertOrReplace)},
    {EXE_ROW(fn::other::BSP_EnumTable_InsertOrReplaceCEnumByName), "auto_scene", "EnumTable_InsertOrReplaceCEnumByName", GAME_MEMBER(EnumTable_InsertOrReplaceCEnumByName)},
    {EXE_ROW(fn::other::BSP_EnumTable_ContainsName), "auto_scene", "EnumTable_ContainsName", GAME_MEMBER(EnumTable_ContainsName)},
    {EXE_ROW(fn::scene::PropertyMap_RenameKeyCString), "auto_scene", "PropertyMap_RenameKeyCString", GAME_MEMBER(PropertyMap_RenameKeyCString)},
    {EXE_ROW(fn::other::BSP_SceneNameHash_ContainsName), "auto_scene", "SceneNameHash_ContainsName", GAME_MEMBER(SceneNameHash_ContainsName)},
    {EXE_ROW(fn::other::BSP_SceneEnum_InsertID), "auto_scene", "SceneEnum_InsertID", GAME_MEMBER(SceneEnum_InsertID)},
    {s32(game::exe::fn::other::BSP_SceneProperty_SetValueFromToken), "auto_scene", "SceneProperty_SetValueFromToken", enter_8F3370},
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_Insert), "auto_scene", "ScenePropertyBag_Insert", GAME_MEMBER(ScenePropertyBag_Insert)},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddByteArrayProperty), "auto_scene", "ScenePropertyBag_AddByteArrayProperty", enter_8F3490},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddFloatArrayProperty), "auto_scene", "ScenePropertyBag_AddFloatArrayProperty", enter_8F3510},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_AddIntArrayProperty), "auto_scene", "ScenePropertyBag_AddIntArrayProperty", enter_8F3590},
};
extern "C" const x32::Fn k3a_008F29A0 = GAME_MEMBER(SceneNameHash_InsertOrReplace); extern "C" void k3_008F29A0(x32::Cpu& c) { k3a_008F29A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F2E40 = GAME_MEMBER(SceneEnum_InsertID); extern "C" void k3_008F2E40(x32::Cpu& c) { k3a_008F2E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008F3510 = &::game::xscene8f29a0e::enter_8F3510; extern "C" void k3_008F3510(x32::Cpu& c) { k3a_008F3510(c); }   // K3 direct target (batch 6: adapter of this module)
