// by hand: fix_menu, 15.12.2026; the judge: proven
#include "load_decode_table_by_number_key_calls.h"

namespace game::mission_load_decode_table_by_number_key {
namespace {
// the keys of those fields that have the same kind of value
struct Keys {
    Vector<String> names;
    Vector<float> numbers;

    void add(LuaObject& key) {
        if (exe::LuaObject_IsString(&key)) {
            OwnedString name;
            exe::NativeString_Assign(&name, exe::LuaObject_GetString(&key));
            exe::VectorString_PushBack(&names, &name);
        }
        else if (exe::LuaObject_IsNumber(&key)) {
            const float number = exe::LuaObject_GetNumber(&key);
            exe::VectorFloat_PushBack(&numbers, &number);
        }
    }
    void freeNumbers() {
        if (numbers.first) exe::free(numbers.first);
    }
    void freeNames() {
        if (!names.first) return;
        for (String* name = names.first.get(); name != names.last.get(); ++name) name->destroy();
        exe::free(names.first);
    }
};

void decode(LuaObject& table, const Keys& keys, void (*byName)(const StringCall*), void (*byNumber)(const NumberCall*)) {
    for (u32 i = 0; keys.names.has(i); ++i) {
        const OnGameStack<StringCall, sizeof(StringCall)> call;
        call.get()->key.assign(keys.names.first.get()[i]);
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        byName(call.get());
    }
    for (u32 i = 0; keys.numbers.has(i); ++i) {
        const OnGameStack<NumberCall, sizeof(NumberCall)> call;
        call.get()->key = keys.numbers.first.get()[i];
        exe::LuaObject_CopyConstruct(&call.get()->table, &table);
        byNumber(call.get());
    }
}

void decodeFields(LuaObject& table) {
    LuaObject key{}, value{};
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    Keys tables{}, texts{};
    for (exe::LuaObject_IterateFirst(&table, &key, &value); !exe::LuaObject_IsUnbound(&table, &key); exe::LuaObject_IterateNext(&table, &key, &value)) {
        if (exe::LuaObject_IsTable(&value)) tables.add(key);
        else if (exe::LuaObject_IsString(&value)) texts.add(key);
    }
    decode(table, tables, exe::DecodeTableByStringKey, exe::DecodeTableByNumberKey);
    decode(table, texts, exe::DecodeSlotByStringKey, exe::DecodeSlotByNumberKey);
    texts.freeNumbers();
    tables.freeNumbers();
    texts.freeNames();
    tables.freeNames();
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&key);
}

// 6B0BE0
// decodes the table in parent[key] of a loaded mission and all tables in it, each of them once
void MissionLoad_DecodeTableByNumberKey(u32, s32, s32, s32, s32, s32, float) {
    auto& given = argumentObject<NumberCall>(1);
    LuaObject table{};
    exe::LuaObject_GetByIndex(&given.table, &table, s32(given.key));
    LuaObject mark{};
    const bool isNew = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&table, &mark, game::exe::var::rdata::rdata_CF82EC));
    exe::LuaObject_Destruct(&mark);
    if (isNew) {
        String done{};
        exe::NativeString_Assign(&done, game::exe::var::rdata::rdata_CF82EC);
        exe::LuaObject_SetBoolean(&table, &done, 1);
        done.destroy();
        decodeFields(table);
    }
    exe::LuaObject_Destruct(&table);
    exe::LuaObject_Destruct(&given.table);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLoad_DecodeTableByNumberKey), "mission_load_decode_table_by_number_key", "MissionLoad_DecodeTableByNumberKey", GAME_MEMBER(MissionLoad_DecodeTableByNumberKey)},
};
const bool installed = install(rows);
}  // namespace
}
