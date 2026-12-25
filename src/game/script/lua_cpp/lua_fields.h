// lua_fields.h - single fields of Lua tables (numbers, texts, vectors) and the reader that game classes load their settings with.
#pragma once
#include "lua_types.h"

namespace lua_cpp::lua_fields {

inline void __fastcall readVector2(Vec2* out, Edx, PassedLuaObject passed) {
    const TakenArgument table(passed);
    LuaValue ySlot, xSlot;                                                // as the exe BD51E0: y is taken first, then x, both stay until the end (x ends first): the same heap order
    const LuaObject* y = getByName(table, &ySlot, "y");
    const LuaObject* x = getByName(table, &xSlot, "x");
    out->x = toFloat(x);
    out->y = toFloat(y);
}
inline void __fastcall writeVector2(const Vec2* from, Edx, PassedLuaObject passed) {
    const TakenArgument table(passed);
    setNumber(table, "x", from->x);
    setNumber(table, "y", from->y);
}
inline void __fastcall setVector3Fields(LuaObject* table, const Vec3* value) {
    setNumber(table, "x", value->x);
    setNumber(table, "y", value->y);
    setNumber(table, "z", value->z);
}
// the fields may come in any order and some may be missing: those are 0
inline Vec3* __fastcall readXyz(Vec3* out, const LuaObject* table) {
    Vec3 read = {0.0f, 0.0f, 0.0f};
    for (TableWalk at(table); at.more(); at.next()) {
        if (equalsText(&at.key, "x")) read.x = toFloat(&at.value);
        else if (equalsText(&at.key, "y")) read.y = toFloat(&at.value);
        else if (equalsText(&at.key, "z")) read.z = toFloat(&at.value);
    }
    *out = read;
    return out;
}
// *out = table[name], empty when it is no text
inline void __fastcall readStringField(const char* name, NativeString* out, PassedLuaObject passed) {
    const TakenArgument table(passed);
    LuaValue slot;
    const char* const text = toText(getByName(table, &slot, name));
    resizeString(out, text != nullptr ? static_cast<uint32_t>(std::strlen(text)) : 0u, false);
    if (out->text != nullptr) std::memcpy(out->text, text, out->length);
}
inline void __fastcall readNumberField(const char* name, float* out, PassedLuaObject passed) {
    const TakenArgument table(passed);
    *out = numberField(table, name);
}

// ---- LuaReader: a stack of open tables; a class asks it for its fields one by one
struct LuaReader {
    uint32_t vtable;
    Vector<LuaObject> tables;                                                // the innermost one is the last
    const LuaObject* innermost() const { return tables.last - 1; }
};
static_assert(sizeof(LuaReader) == 0x14);
inline LuaReader* __fastcall destructReader(LuaReader* self, Edx, uint8_t freeMemory) {
    destroyTables(&self->tables);
    if ((freeMemory & 1) != 0) freeBlock(self);
    return self;
}
inline void __fastcall destructHolder(LuaReader* self, Edx) { destroyTables(&self->tables); }

enum KeyKind : int32_t { kTextKey = 0, kIntegerKey = 1, kFloatKey = 2 };
struct TableKey {
    int32_t kind;
    union { Ptr32<const char> text; int32_t integer; float number; };
};
static_assert(sizeof(TableKey) == 8);
// *out = table[key], nil for an unknown kind of key
inline LuaObject* __fastcall lookupChild(LuaObject* out, const LuaObject* table, int32_t kind, uint32_t value) {
    TableKey key;
    std::memcpy(&key.integer, &value, sizeof value);
    construct(out);
    LuaValue slot;
    switch (kind) {
        case kTextKey: assign(out, getByName(table, &slot, static_cast<const char*>(key.text))); break;
        case kIntegerKey: assign(out, getByIndex(table, &slot, key.integer)); break;
        case kFloatKey: assign(out, getByIndex(table, &slot, static_cast<int32_t>(key.number))); break;
    }
    return out;
}

struct KeyList {
    TableKey keys[250];
    int32_t count;
};
// all keys of the innermost table
inline void __fastcall enumerateKeys(const LuaReader* self, Edx, KeyList* list) {
    list->count = 0;
    LuaValue table;
    assign(&table, self->innermost());                                       // a copy: the walk may not see the list of tables grow
    for (TableWalk at(&table); at.more() && list->count < 250; at.next()) {
        TableKey& key = list->keys[list->count];
        if (isString(&at.key)) {
            key.kind = kTextKey;
            key.text = toText(&at.key);
        } else if (isInteger(&at.key)) {
            key.kind = kIntegerKey;
            key.integer = toInteger(&at.key);
        } else if (isNumber(&at.key)) {
            key.kind = kFloatKey;
            key.number = toFloat(&at.key);
        } else continue;
        ++list->count;
    }
}
// a field of the innermost table into a variable, the default when it is missing
inline void __fastcall readFieldOrDefault(const LuaReader* self, Edx, int32_t keyKind, uint32_t keyValue, uint32_t variableKind, uint32_t variable, uint32_t defaultKind, uint32_t defaultPlace) {
    const VariablePlace to = {variableKind, variable}, preset = {defaultKind, defaultPlace};
    LuaValue value;
    childByKey(&value, self->innermost(), keyKind, keyValue);
    if (isNil(&value)) storeDefault(&to, &preset);
    else storeValue(&value, &to);
}

// ---- classes and orders that read or describe themselves
inline void __fastcall readRunwayClass(RunwayClass* self, Edx, const LuaObject* table) {
    readVehicleClass(self, table);
    self->width = numberField(table, "RunwayWidth");
    self->length = numberField(table, "RunwayLength");
}
struct MoveCommand { uint32_t vtable, unknown04; Vec3 place; };
// {commandType = ..., targetPos = {x, y, z}}
inline void __fastcall describeMoveCommand(const MoveCommand* self, Edx, LuaObject* table) {
    const uint32_t type = vcall<uint32_t, 4>(self);
    setText(table, "commandType", commandName(type));
    { const TempString name("targetPos"); setNewTable(table, &name); }
    LuaValue slot;
    setVector(getByName(table, &slot, "targetPos"), &self->place);
}
inline void* __fastcall findWidgetFromArgument(const LuaObject* argument, Edx) {
    const TextString path(toText(argument));
    return findWidget(&path);
}
}  // namespace lua_cpp::lua_fields
