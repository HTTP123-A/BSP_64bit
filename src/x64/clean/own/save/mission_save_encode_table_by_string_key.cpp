// by hand: fix_ai, 15.12.2026; the judge: proven
#include "mission_save_encode_table_by_string_key_calls.h"

namespace game::save_mission_save_encode_table_by_string_key {
namespace {
// path + "|" + key; a key that is a number gets a "#" before it
void makePath(String& path, const String* parent, bool keyIsString, const String& key) {
    OwnedString mark, separator;
    exe::NativeString_Assign(&mark, keyIsString ? game::exe::var::strings::empty : game::exe::var::rdata::rdata_CF828C);
    exe::NativeString_Assign(&separator, game::exe::var::rdata::rdata_CF100C);
    OwnedString parentAndSeparator, withMark;
    const String* start = exe::NativeString_Concat(exe::NativeString_Concat(parent, &parentAndSeparator, &separator), &withMark, &mark);
    exe::NativeString_Concat(start, &path, &key);
}

// the keys of one sort of fields, by the type of the key
struct Keys {
    Vector<String> names;
    Vector<s32> indices;
    Vector<float> numbers;
};

void addKey(Keys& keys, LuaObject& key) {
    if (exe::LuaObject_IsString(&key)) {
        OwnedString name;
        exe::NativeString_Assign(&name, exe::LuaObject_GetString(&key));
        exe::VectorString_PushBack(&keys.names, &name);
    }
    else if (exe::LuaObject_IsInteger(&key)) {
        const s32 index = exe::LuaObject_GetInteger(&key);
        exe::VectorInt_PushBack(&keys.indices, &index);
    }
    else if (exe::LuaObject_IsNumber(&key)) {
        const float number = exe::LuaObject_GetNumber(&key);
        exe::VectorFloat_PushBack(&keys.numbers, &number);
    }
}

void encodeTables(const Keys& keys, LuaObject& table, const String& path) {
    for (u32 i = 0; keys.names.has(i); ++i) {
        const OnGameStack<StringCall, sizeof(StringCall)> call;
        call.get()->key.assign(keys.names.first.get()[i]);
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::EncodeTableByStringKey(&path, 1, call.get());
    }
    for (u32 i = 0; keys.indices.has(i); ++i) {
        const s32 index = keys.indices.first.get()[i];
        const OnGameStack<IntCall, sizeof(IntCall)> call;
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::EncodeTableByIntKey(&path, index, call.get());
    }
    for (u32 i = 0; keys.numbers.has(i); ++i) {
        const OnGameStack<NumberCall, sizeof(NumberCall)> call;
        call.get()->key = keys.numbers.first.get()[i];
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::EncodeTableByNumberKey(&path, 0, call.get());
    }
}

void encodeReferences(const Keys& keys, LuaObject& table, u32 byString, u32 byInt, u32 byNumber) {
    for (u32 i = 0; keys.names.has(i); ++i) {
        const OnGameStack<StringReference, sizeof(StringReference)> call;
        call.get()->key.assign(keys.names.first.get()[i]);
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::EncodeReference(byString, call.get());
    }
    for (u32 i = 0; keys.indices.has(i); ++i) {
        const s32 index = keys.indices.first.get()[i];
        const OnGameStack<LuaObject, sizeof(LuaObject)> copy;
        exe::LuaObject_CopyConstruct(copy.get(), &table);
        exe::EncodeReference(byInt, index, copy.get());
    }
    for (u32 i = 0; keys.numbers.has(i); ++i) {
        const OnGameStack<NumberReference, sizeof(NumberReference)> call;
        call.get()->key = keys.numbers.first.get()[i];
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::EncodeReference(byNumber, call.get());
    }
}

void encodeFields(LuaObject& table, const String& path) {
    LuaObject key{}, value{};
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    Keys tables{}, entities{}, functions{};
    for (exe::LuaObject_IterateFirst(&table, &key, &value); !exe::LuaObject_IsUnbound(&table, &key); exe::LuaObject_IterateNext(&table, &key, &value)) {
        if (exe::LuaObject_IsTable(&value)) addKey(tables, key);
        else if (exe::LuaObject_IsLightUserdata(&value)) addKey(entities, key);
        else if (exe::LuaObject_IsFunction(&value)) addKey(functions, key);
    }
    encodeTables(tables, table, path);
    encodeReferences(entities, table, game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByStringKey, game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByIntKey, game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByNumberKey);
    encodeReferences(functions, table, game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByStringKey, game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByIntKey, game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByNumberKey);
    const Keys* const all[] = {&functions, &entities, &tables};
    for (const Keys* keys : all) if (keys->numbers.first) exe::free(keys->numbers.first);
    for (const Keys* keys : all) if (keys->indices.first) exe::free(keys->indices.first);
    for (const Keys* keys : all) {
        if (!keys->names.first) continue;
        for (String* name = keys->names.first.get(); name != keys->names.last.get(); ++name) name->destroy();
        exe::free(keys->names.first);
    }
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&key);
}

bool hasNoName(LuaObject& table) {
    LuaObject old{};
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&table, &old, game::exe::var::rdata::rdata_CF82F0));
    exe::LuaObject_Destruct(&old);
    return isNil;
}

// 6B3FD0
// prepares the table in parent[key] for the save: it gets the field "__" with its path, and its tables, entities and functions are encoded.
// A table that has a name already was seen before: "T:" and its path stands for it.
void MissionSave_EncodeTableByStringKey(const String* parentPath, u32 keyIsString, s32, s32, s32, s32, s32, s32, char*, s32) {
    auto& given = argumentObject<StringCall>(1);
    LuaObject table{};
    exe::LuaObject_GetByNativeString(&given.table, &table, &given.key);
    if (u8(given.always) != 0 || hasNoName(table)) {
        OwnedString path;
        makePath(path, parentPath, u8(keyIsString) != 0, given.key);
        exe::LuaObject_SetString(&table, game::exe::var::rdata::rdata_CF82F0, &path);
        encodeFields(table, path);
    }
    else {
        LuaObject old{};
        {
            OwnedString path, mark, whole;
            exe::NativeString_Assign(&path, exe::LuaObject_GetString(exe::LuaObject_GetByName(&table, &old, game::exe::var::rdata::rdata_CF82F0)));
            const String* encoded = exe::NativeString_Concat(exe::NativeString_Assign(&mark, game::exe::var::rdata::rdata_CF8298), &whole, &path);
            exe::LuaObject_SetStringField(&given.table, &given.key, encoded);
        }
        exe::LuaObject_Destruct(&old);
    }
    exe::LuaObject_Destruct(&table);
    exe::LuaObject_Destruct(&given.table);
    given.key.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeTableByStringKey), "save_mission_save_encode_table_by_string_key", "MissionSave_EncodeTableByStringKey", GAME_REGISTERS(MissionSave_EncodeTableByStringKey)},
};
const bool installed = install(rows);
}  // namespace
}
