// by hand: fix_ai, 15.12.2026; the judge: proven
#include "mission_save_name_tables_by_string_key_calls.h"

namespace game::save_mission_save_name_tables_by_string_key {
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

// the keys of those fields that are tables
void collectKeys(LuaObject& table, LuaObject& key, LuaObject& value, Vector<String>& names, Vector<s32>& indices, Vector<float>& numbers) {
    for (exe::LuaObject_IterateFirst(&table, &key, &value); !exe::LuaObject_IsUnbound(&table, &key); exe::LuaObject_IterateNext(&table, &key, &value)) {
        if (!exe::LuaObject_IsTable(&value)) continue;
        if (exe::LuaObject_IsString(&key)) {
            OwnedString name;
            exe::NativeString_Assign(&name, exe::LuaObject_GetString(&key));
            exe::VectorString_PushBack(&names, &name);
        }
        else if (exe::LuaObject_IsInteger(&key)) {
            const s32 index = exe::LuaObject_GetInteger(&key);
            exe::Vector4_PushBack(&indices, &index);
        }
        else if (exe::LuaObject_IsNumber(&key)) {
            const float number = exe::LuaObject_GetNumber(&key);
            exe::VectorFloat_PushBack(&numbers, &number);
        }
    }
}

void nameFields(LuaObject& table, const String& path) {
    LuaObject key{}, value{};
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    Vector<String> names{};
    Vector<s32> indices{};
    Vector<float> numbers{};
    collectKeys(table, key, value, names, indices, numbers);
    for (u32 i = 0; names.has(i); ++i) {
        const OnGameStack<StringCall, sizeof(StringCall)> call;
        call.get()->key.assign(names.first.get()[i]);
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::NameTablesByStringKey(&path, 1, call.get());
    }
    for (u32 i = 0; indices.has(i); ++i) {
        const s32 index = indices.first.get()[i];
        const OnGameStack<IntCall, sizeof(IntCall)> call;
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::NameTablesByIntKey(&path, index, call.get());
    }
    for (u32 i = 0; numbers.has(i); ++i) {
        const OnGameStack<NumberCall, sizeof(NumberCall)> call;
        call.get()->key = numbers.first.get()[i];
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        exe::NameTablesByNumberKey(&path, 0, call.get());
    }
    if (numbers.first) exe::free(numbers.first);
    if (indices.first) exe::free(indices.first);
    if (names.first) {
        for (String* name = names.first.get(); name != names.last.get(); ++name) name->destroy();
        exe::free(names.first);
    }
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&key);
}

// 6B1870
// gives the table in parent[key] the field "__" with its path, and so all tables in it; a table that has one already was seen before
void MissionSave_NameTablesByStringKey(const String* parentPath, u32 keyIsString, s32, s32, s32, s32, s32, s32, char*) {
    auto& given = argumentObject<StringCall>(1);
    LuaObject table{};
    exe::LuaObject_GetByNativeString(&given.table, &table, &given.key);
    LuaObject old{};
    const bool isNew = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&table, &old, game::exe::var::rdata::rdata_CF82F0));
    exe::LuaObject_Destruct(&old);
    if (isNew) {
        OwnedString path;
        makePath(path, parentPath, u8(keyIsString) != 0, given.key);
        exe::LuaObject_SetString(&table, game::exe::var::rdata::rdata_CF82F0, &path);
        nameFields(table, path);
    }
    exe::LuaObject_Destruct(&table);
    exe::LuaObject_Destruct(&given.table);
    given.key.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionSave_NameTablesByStringKey), "save_mission_save_name_tables_by_string_key", "MissionSave_NameTablesByStringKey", GAME_REGISTERS(MissionSave_NameTablesByStringKey)},
};
const bool installed = install(rows);
}  // namespace
}
