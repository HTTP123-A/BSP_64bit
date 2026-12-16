// lua_reader.cpp - LuaReader: a stack of open tables from which units, bullets and scenes read their settings field by field; LuaWriter fills tables the same way.
//   reader.enterKey("Physics"); reader.readField("Mass", &mass); reader.leaveKey();
#include "replace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "lua_fields.h"
#include "../exe/addresses.h"

namespace script { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace script {
namespace {
using namespace lua_cpp;
namespace game = ::game;                                                    // and not the function lua_cpp::game()
using lua_fields::KeyKind; using lua_fields::LuaReader; using lua_fields::TableKey;

enum VariableKind : uint32_t { kTextVariable = 0, kInteger = 1, kFloat = 2, kFlag = 3, kColour = 4, kVector3 = 5, kVector2 = 6, kMatrix = 7, kVector4 = 8, kNumberInText = 10 };

void* placeAt(uint32_t address) { return reinterpret_cast<void*>(static_cast<uintptr_t>(address)); }
void addTable(Vector<LuaObject>* tables, const LuaObject* table) { script::thiscall<void, ::game::exe::fn::saved::appendLua>(tables, table); }
uint32_t colourOfNumber(int32_t number) { return game::callRegisters<uint32_t>(global<uint32_t>(::game::exe::var::script::colourOfNumberValue), placeAt(static_cast<uint32_t>(number)), 0, {}); }
uint32_t colourOfTable(const LuaObject* table) { return game::callRegisters<uint32_t>(global<uint32_t>(::game::exe::var::script::colourOfTableValue), table, 0, {}); }

// ---- one value of Lua into a variable
void storeText(NativeString* to, const char* text) {
    resizeString(to, text != nullptr ? static_cast<uint32_t>(std::strlen(text)) : 0u, false);
    if (to->text != nullptr) std::memcpy(to->text, text != nullptr ? text : "", to->length);
}
float entryOf(const LuaObject* table, int32_t index) {
    LuaValue entry;
    return toFloat(getByIndex(table, &entry, index));
}
void storeNumbers(const LuaObject* table, float* to, int32_t count) {
    for (int32_t i = 0; i < count; ++i) to[i] = entryOf(table, i + 1);
}
void __fastcall storeValueOf(const LuaObject* value, const VariablePlace* to) {
    void* const place = placeAt(to->address);
    switch (to->kind) {
        case kTextVariable: return storeText(static_cast<NativeString*>(place), toText(value));
        case kInteger: *static_cast<int32_t*>(place) = toInteger(value); return;
        case kFloat: *static_cast<float*>(place) = toFloat(value); return;
        case kFlag: *static_cast<uint8_t*>(place) = toBoolean(value); return;
        case kColour:
            if (isInteger(value)) *static_cast<uint32_t*>(place) = colourOfNumber(toInteger(value));
            else if (script::thiscall<bool, ::game::exe::fn::luaObject::isTable>(value)) *static_cast<uint32_t*>(place) = colourOfTable(value);
            return;
        case kVector3: return storeNumbers(value, static_cast<float*>(place), 3);
        case kVector2: return storeNumbers(value, static_cast<float*>(place), 2);
        case kVector4: return storeNumbers(value, static_cast<float*>(place), 4);
        case kMatrix:
            for (int32_t row = 0; row < 4; ++row) {
                LuaValue numbers;
                storeNumbers(getByIndex(value, &numbers, row + 1), static_cast<float*>(place) + 4 * row, 4);
            }
            return;
        case kNumberInText:
            if (const char* const text = toText(value)) *static_cast<int32_t*>(place) = std::atoi(text);
            return;
    }
}
// small defaults stand in the place itself, bigger ones behind it
void storeDefaultOf(const VariablePlace* to, const VariablePlace* preset) {
    void* const place = placeAt(to->address);
    const void* const from = placeAt(preset->address);
    switch (to->kind) {
        case kTextVariable: return storeText(static_cast<NativeString*>(place), static_cast<const char*>(from));
        case kInteger: case kFloat: case kColour: case kNumberInText: *static_cast<uint32_t*>(place) = preset->address; return;
        case kFlag: *static_cast<uint8_t*>(place) = static_cast<uint8_t>(preset->address); return;
        case kVector3: std::memcpy(place, from, 12); return;
        case kVector2: std::memcpy(place, from, 8); return;
        case kMatrix: std::memcpy(place, from, 64); return;
        case kVector4: std::memcpy(place, from, 16); return;
    }
}

// ---- the stack of tables
template <uint32_t TABLE> LuaReader* constructWith(LuaReader* self, LuaObjectArg& passed) {
    const TakenArgument table(passed);
    self->vtable = TABLE;
    self->tables.first = self->tables.last = self->tables.capacityEnd = nullptr;
    addTable(&self->tables, table);
    return self;
}
bool hasKey(const LuaReader* self, int32_t keyKind, uint32_t key) {
    LuaValue value;
    childByKey(&value, self->innermost(), keyKind, key);
    return !isNil(&value);
}
void readField(const LuaReader* self, int32_t keyKind, uint32_t key, uint32_t variableKind, uint32_t variable) {
    const VariablePlace to = {variableKind, variable};
    LuaValue value;
    childByKey(&value, self->innermost(), keyKind, key);
    storeValueOf(&value, &to);
}
void enterKey(LuaReader* self, int32_t keyKind, uint32_t key) {
    LuaValue value;
    childByKey(&value, self->innermost(), keyKind, key);
    addTable(&self->tables, &value);
}
void removeLast(Vector<LuaObject>* tables) {
    if (tables->first == tables->last) return;
    destruct(tables->last - 1);
    tables->last = tables->last - 1;
}
void leaveKey(LuaReader* self) { removeLast(&self->tables); }
void setNewTable(const LuaObject* self, int32_t keyKind, uint32_t value) {   // table[key] = {}
    TableKey key;
    std::memcpy(&key.integer, &value, sizeof value);
    if (keyKind == lua_fields::kTextKey) {
        const TempString name(key.text);
        script::thiscall<void, ::game::exe::fn::mission::setTableAtName>(self, static_cast<const void*>(&name));
    } else if (keyKind == lua_fields::kIntegerKey) script::thiscall<void, ::game::exe::fn::mission::setTableAtIndex>(self, key.integer);
    else if (keyKind == lua_fields::kFloatKey) script::thiscall<void, ::game::exe::fn::mission::setTableAtIndex>(self, static_cast<int32_t>(key.number));
}
void enterNewTable(LuaReader* self, int32_t keyKind, uint32_t key) {
    setNewTable(self->innermost(), keyKind, key);
    enterKey(self, keyKind, key);
}

#define ROW(address, name, function) {address, "script_lua_reader", name, GAME_MEMBER(function)}
x32::Rep rows[] = {
    ROW(0x4425C0, "LuaReader_Construct", constructWith<exe::vtable::LuaReader>),
    ROW(0x90E920, "LuaObjectHolder_Construct", constructWith<exe::vtable::ScriptHolder>),
    ROW(0xBD8E20, "LuaReader_EnterKey", enterKey),
    ROW(0xBD7A20, "LuaReader_LeaveKey", leaveKey),
    ROW(0xBD7A30, "LuaWriter_LeaveTable", leaveKey),
    ROW(0xBD7130, "LuaObjectVector_PopBack", removeLast),
    ROW(0xBD5EB0, "LuaReader_HasKey", hasKey),
    ROW(0xBD6830, "LuaReader_ReadField", readField),
    {0xBD63B0, "script_lua_reader", "LuaReader_StoreValue", GAME_REGISTERS(storeValueOf)},
    ROW(0xBD61C0, "LuaReader_StoreDefault", storeDefaultOf),
    ROW(0xBD6300, "LuaObject_SetNewTableNamed", setNewTable),
    ROW(0xBD8EC0, "LuaWriter_EnterNewTable", enterNewTable),
};
extern "C" const x32::Fn k3a_004425C0 = (GAME_MEMBER(constructWith<exe::vtable::LuaReader>)); extern "C" void k3_004425C0(x32::Cpu& c) { k3a_004425C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD5EB0 = (GAME_MEMBER(hasKey)); extern "C" void k3_00BD5EB0(x32::Cpu& c) { k3a_00BD5EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD6830 = (GAME_MEMBER(readField)); extern "C" void k3_00BD6830(x32::Cpu& c) { k3a_00BD6830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD8E20 = (GAME_MEMBER(enterKey)); extern "C" void k3_00BD8E20(x32::Cpu& c) { k3a_00BD8E20(c); }   // K3 direct target
}  // namespace
REPLACE_MODULE(script_lua_reader, rows)
}  // namespace script
