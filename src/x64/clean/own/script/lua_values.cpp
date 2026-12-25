// lua_values.cpp - LuaObject, the game's handle of one Lua value: what kind of value it is, reading it, writing fields of a table, results of script functions.
// Every script function and every class that reads a table goes through these. A LuaObject is a place on the Lua stack; "tracked" ones are listed in the owner, which
// corrects their place when something below them leaves the stack.
#include "replace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "lua_object.h"
#include "lua_handles.h"
#include "../lua64/has_object.h"

namespace script {
namespace {
using namespace lua_cpp;
namespace game = ::game;                                                    // and not the function lua_cpp::game()
namespace wrapper = lua_cpp::lua_object;
enum MoreTypes : int32_t { kPointer = 2, kNumber = 3, kText = 4, kFunction = 6, kUserData = 7, kThread = 8 };

// ---- which kind of value. Only a place on the stack is asked; the global table and a call frame count as tables
int32_t stackType(const LuaObject* self) { return self->kind == kOnStack ? luaType(self->state(), self->index) : kNone; }
int32_t typeOf(const LuaObject* self) { return wrapper::typeOf(self); }
bool holdsNil(const LuaObject* self) { return stackType(self) == kNil; }
bool holdsNumber(const LuaObject* self) { return stackType(self) == kNumber; }
bool holdsText(const LuaObject* self) { return stackType(self) == kText; }
bool holdsPointer(const LuaObject* self) { return stackType(self) == kPointer; }
bool holdsFunction(const LuaObject* self) { return stackType(self) == kFunction; }
bool holdsTable(const LuaObject* self) { return typeOf(self) == kTable; }
bool holdsWholeNumber(const LuaObject* self) {
    if (!holdsNumber(self)) return false;
    const float value = toFloat(self);
    return std::fabs(value) < 2147483648.0f && value == std::trunc(value);
}
bool equalsWord(const LuaObject* self, const char* word) {
    if (!holdsText(self)) return false;
    const char* const text = toText(self);
    return text != nullptr && std::strcmp(text, word != nullptr ? word : "") == 0;
}

// ---- the value
bool booleanOf(const LuaObject* self) { return luaToBoolean(self->state(), self->index); }
int32_t integerOf(const LuaObject* self) { return static_cast<int32_t>(static_cast<int64_t>(luaToNumber(self->state(), self->index))); }
const char* textOf(const LuaObject* self) { return luaToText(self->state(), self->index); }
void* pointerOf(const LuaObject* self) { return objectAt(self->state(), self->index); }
const void* anyPointerOf(const LuaObject* self) { return luaToPointer(self->state(), self->index); }

// numbers 1 .. N of a table
template <int32_t N> void readNumbers(const LuaObject* table, float (&out)[N]) {
    for (int32_t i = 0; i < N; ++i) {
        LuaValue entry;
        out[i] = toFloat(getByIndex(table, &entry, i + 1));
    }
}
template <int32_t N> struct Numbers { float values[N]; };
template <int32_t N> Numbers<N>* vectorOf(const LuaObject* self, Numbers<N>* out) {
    readNumbers(self, out->values);
    return out;
}
Numbers<3>* vector3Or(const LuaObject* self, Numbers<3>* out, const Numbers<3>* otherwise) {
    if (holdsTable(self)) return vectorOf(self, out);
    *out = *otherwise;
    return out;
}
// a table of four numbers; one with a fifth entry is something else
Numbers<4>* vector4Or(const LuaObject* self, Numbers<4>* out, const Numbers<4>* otherwise) {
    bool isVector = holdsTable(self);
    if (isVector) {
        LuaValue fifth;
        isVector = holdsNil(getByIndex(self, &fifth, 5));
    }
    if (isVector) vectorOf(self, out);
    else *out = *otherwise;
    return out;                                                           // the readers of colours take it from there (0x86A0CD, 0x86A144)
}
NativeString* textOr(const LuaObject* self, NativeString* out, const char* otherwise) {
    setString(out, holdsText(self) ? toText(self) : otherwise);
    return out;
}

// ---- a value as text for messages
void setNumberText(NativeString* out, const game::NumberText& number) { setString(out, number.text); }
const char* nameOfType(int32_t type) {
    switch (type) {
        case kNone: return "none";
        case kNil: return "nil";
        case kPointer: return "lightuserdata";
        case kTable: return "table";
        case kFunction: return "function";
        case kUserData: return "userdata";
        case kThread: return "thread";
        default: return "Unknown";
    }
}
NativeString* describe(const LuaObject* self, NativeString* out) {
    const int32_t type = typeOf(self);
    if (type == kBoolean) setString(out, toBoolean(self) ? "true" : "false");
    else if (type == kNumber) setNumberText(out, game::NumberText(toFloat(self)));
    else setString(out, type == kText ? toText(self) : nameOfType(type));
    return out;
}
// the same, but whole numbers without decimals
NativeString* describeShort(const LuaObject* self, NativeString* out) {
    if (holdsWholeNumber(self)) setNumberText(out, game::NumberText(integerOf(self)));
    else if (holdsPointer(self)) setString(out, "ptr");
    else if (const int32_t type = stackType(self); type == kNil || type == kBoolean || type == kNumber || type == kText || type == kFunction || holdsTable(self)) describe(self, out);
    else typeName(out, typeOf(self));
    return out;
}

// ---- results of a script function: pushed behind its arguments
struct Room {                                                                // the stack of the object with room for so many values more
    LuaState* L;
    Room(const LuaObject* object, int32_t places) : L(object->state()) { luaCheckStack(L, places); }
    operator LuaState*() const { return L; }
};
int32_t resultsOf(const LuaObject* frame) { return luaGetTop(frame->state()) - frame->value0C; }        // value0C of a call frame: the number of its arguments
void pushNil(const LuaObject* self) { luaPushNil(Room(self, 1)); }
void pushBoolean(const LuaObject* self, uint8_t value) { luaPushBoolean(Room(self, 1), value != 0); }
void pushFloat(const LuaObject* self, float value) { luaPushNumber(Room(self, 1), value); }
void pushInteger(const LuaObject* self, int32_t value) { luaPushNumber(Room(self, 1), value); }
void pushCopy(const LuaObject* self) { luaPushValue(Room(self, 1), self->index); }
void pushString(LuaState* L, const NativeString* text) { luaPushText(L, lua_cpp::textOf(*text), text->length); }
void pushText(const LuaObject* self, const NativeString* text) { pushString(Room(self, 1), text); }

// ---- table[key] = value
void pushValue(LuaState* L, std::nullptr_t) { luaPushNil(L); }
void pushValue(LuaState* L, bool value) { luaPushBoolean(L, value); }
void pushValue(LuaState* L, float value) { luaPushNumber(L, value); }
void pushValue(LuaState* L, int32_t value) { luaPushNumber(L, value); }
void pushValue(LuaState* L, const char* text) { luaPushText(L, text); }
void pushValue(LuaState* L, const NativeString* text) { pushString(L, text); }
void pushValue(LuaState* L, const LuaObject* value) { luaPushValue(L, value->index); }
void pushValue(LuaState* L, void* object) { luaPushHandle(L, handleOf(object)); }
struct NewTable {};
void pushValue(LuaState* L, NewTable) { luaCreateTable(L, 0, 0); }
template <class Key, class Value> void set(const LuaObject* table, Key key, Value value) {
    luaCheckStack(table->state(), 2);
    pushValue(table->state(), key);
    pushValue(table->state(), value);
    luaSetTable(table->state(), table->index);
}
// one entry point for each kind of key and value
template <class Key, class Value> void setField(const LuaObject* self, Key key, Value value) { set(self, key, value); }
template <class Key> void setBoolean(const LuaObject* self, Key key, uint8_t value) { set(self, key, value != 0); }
template <class Key> void setNil(const LuaObject* self, Key key) { set(self, key, nullptr); }
template <class Key> void setTable(const LuaObject* self, Key key) { set(self, key, NewTable{}); }
using Name = const NativeString*;

// ---- handles
LuaObject* assignFrom(LuaObject* self, const LuaObject* from) {
    wrapper::untrack(self, true);
    self->owner = from->owner;
    self->kind = from->kind;
    self->index = from->index;
    self->tracked = from->tracked;
    if (self->tracked != 0) wrapper::track(self);
    return self;
}
void firstOf(const LuaObject* self, LuaObject* key, LuaObject* value) {      // both are empty when the table is
    LuaState* const L = self->state();
    wrapper::untrack(value, true);
    wrapper::untrack(key, true);
    luaCheckStack(L, 3);
    luaPushNil(L);
    if (!luaNext(L, self->index)) return;
    const int32_t top = luaGetTop(L);
    wrapper::becomePlace(key, self->owner, top - 1, true);
    wrapper::becomePlace(value, self->owner, top, true);
}
LuaObject* argumentOf(const LuaObject* self, LuaObject* out, int32_t index) { return getByIndex(self, out, index); }
LuaObject* fieldOf(const LuaObject* self, LuaObject* out, const char* name) { return getByName(self, out, name); }
LuaObject* globalsOf(LuaStateOwner* owner, LuaObject* out) {
    *out = LuaObject{};
    out->owner = owner;
    out->kind = 1;                                                           // the global table, not on the stack
    out->index = kGlobals;
    return out;
}
LuaObject* callFrameOf(LuaStateOwner* owner, LuaObject* out) {
    *out = LuaObject{};
    out->owner = owner;
    out->kind = kGlobalTable;                                                // a call frame: entry i = argument i, names = globals
    out->index = 1;
    out->value0C = luaGetTop(owner->state);
    return out;
}

// one name of a path: a field, or the entry of that number when there is no such field
void enter(LuaObject* at, std::string_view name) {
    const game::OwnedString key(name);
    LuaValue child;
    getByName(at, &child, key.text());
    if (holdsNil(&child)) {
        const int32_t number = std::atoi(key.text());
        if (number != 0 || name == "0") {
            LuaValue entry;
            assign(&child, getByIndex(at, &entry, number));
        }
    }
    assign(at, &child);
}
// "a.b.3": *out = table.a.b[3]. An empty name or a step into something that is no table: not found, *out = the last table reached
LuaObject* resolvePath(const LuaObject* self, LuaObject* out, Name path, uint8_t* found) {
    copyConstruct(out, self);
    *found = 1;
    std::string_view rest(lua_cpp::textOf(*path), path->text != nullptr ? path->length : 0);
    while (!rest.empty()) {
        const size_t dot = rest.find('.');
        const std::string_view name = rest.substr(0, dot);
        rest = dot == rest.npos ? std::string_view() : rest.substr(dot + 1);
        if (name.empty()) {
            *found = 0;
            break;
        }
        if (holdsTable(out)) enter(out, name);
        else *found = 0;
    }
    return out;
}

#define ROW(address, name, function) {address, "script_lua_values", name, GAME_MEMBER(function)}
x32::Rep rows[] = {
    ROW(0xB65F80, "LuaObject_GetType", typeOf),
    ROW(0xB65FB0, "LuaObject_IsNil", holdsNil),
    ROW(0xB66050, "LuaObject_IsNumber", holdsNumber),
    ROW(0xB660A0, "LuaObject_IsString", holdsText),
    ROW(0xB660F0, "LuaObject_EqualsCString", equalsWord),
    ROW(0xB66160, "LuaObject_IsLightUserdata", holdsPointer),
    ROW(0xB661B0, "LuaObject_IsTable", holdsTable),
    ROW(0xB66200, "LuaObject_IsFunction", holdsFunction),
    ROW(0xB66250, "LuaObject_GetBoolean", booleanOf),
    ROW(0xB66290, "LuaObject_GetInteger", integerOf),
    ROW(0xB662B0, "LuaObject_GetString", textOf),
    ROW(0xB662D0, "LuaObject_ToUserdata", pointerOf),
    ROW(0xB662E0, "LuaObject_ToPointer", anyPointerOf),
    ROW(0xB663D0, "LuaObject_PushValue", pushCopy),
    ROW(0xB66400, "LuaObject_ResultCount", resultsOf),
    ROW(0xB66430, "LuaObject_PushNil", pushNil),
    ROW(0xB66450, "LuaObject_PushBoolean", pushBoolean),
    ROW(0xB66480, "LuaObject_PushFloat", pushFloat),
    ROW(0xB664B0, "LuaObject_PushInteger", pushInteger),
    ROW(0xB664E0, "LuaObject_SetNilAtIndex", setNil<int32_t>),
    ROW(0xB66530, "LuaObject_SetBooleanAtIndex", setBoolean<int32_t>),
    ROW(0xB66580, "LuaObject_SetNumericElement", (setField<int32_t, float>)),
    ROW(0xB665D0, "LuaObject_SetIntegerAtIndex", (setField<int32_t, int32_t>)),
    ROW(0xB66620, "LuaObject_SetLightUserdataAtIndex", (setField<int32_t, void*>)),
    ROW(0xB66670, "LuaObject_SetNewTableAtIndex", setTable<int32_t>),
    ROW(0xB666C0, "LuaObject_SetObjectAtIndex", (setField<int32_t, const LuaObject*>)),
    ROW(0xB66740, "LuaObject_SetStringAtIndex", (setField<int32_t, const char*>)),
    ROW(0xB66A60, "LuaObject_IsInteger", holdsWholeNumber),
    ROW(0xB672B0, "LuaObject_PushNativeString", pushText),
    ROW(0xB672F0, "LuaObject_SetLStringAtIndex", (setField<int32_t, Name>)),
    ROW(0xB67350, "LuaObject_SetNil", setNil<Name>),
    ROW(0xB673A0, "LuaObject_SetBoolean", setBoolean<Name>),
    ROW(0xB67400, "LuaObject_SetNumberField", (setField<Name, float>)),
    ROW(0xB67460, "LuaObject_SetNativeStringInteger", (setField<Name, int32_t>)),
    ROW(0xB674C0, "LuaObject_SetStringField", (setField<Name, Name>)),
    ROW(0xB67530, "LuaObject_SetLightUserdata", (setField<Name, void*>)),
    ROW(0xB67580, "LuaObject_SetNewTable", setTable<Name>),
    ROW(0xB675D0, "LuaObject_SetObject", (setField<Name, const LuaObject*>)),
    ROW(0xB67630, "LuaObject_SetString", (setField<const char*, Name>)),
    ROW(0xB67080, "LuaObject_IterateFirst", firstOf),
    ROW(0xB67690, "LuaObject_Assign", assignFrom),
    ROW(0xB677E0, "LuaObject_ArgumentAt", argumentOf),
    ROW(0xB67910, "LuaObject_GetByLiteral", fieldOf),
    ROW(0xB67980, "LuaStateOwner_GetGlobals", globalsOf),
    ROW(0xB679B0, "LuaObject_OpenCallFrame", callFrameOf),
    ROW(0xB679F0, "LuaObject_GetVector2", vectorOf<2>),
    ROW(0xB67A80, "LuaObject_GetVector3", vectorOf<3>),
    ROW(0xB67C40, "LuaObject_GetFloat4", vectorOf<4>),
    ROW(0xB67D40, "LuaObject_GetVector4OrDefault", vector4Or),
    ROW(0xB680A0, "LuaObject_GetVector3OrDefault", vector3Or),
    ROW(0xB685C0, "LuaObject_ConstructStringOrDefault", textOr),
    ROW(0xB68630, "LuaObject_ToDisplayString", describe),
    ROW(0xB69130, "LuaObject_ToShortDisplayString", describeShort),
    ROW(0xB68D70, "LuaObject_ResolveDotPath", resolvePath),
};
extern "C" const x32::Fn k3a_00B65F80 = (GAME_MEMBER(typeOf)); extern "C" void k3_00B65F80(x32::Cpu& c) { k3a_00B65F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B65FB0 = (GAME_MEMBER(holdsNil)); extern "C" void k3_00B65FB0(x32::Cpu& c) { k3a_00B65FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66050 = (GAME_MEMBER(holdsNumber)); extern "C" void k3_00B66050(x32::Cpu& c) { k3a_00B66050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B660A0 = (GAME_MEMBER(holdsText)); extern "C" void k3_00B660A0(x32::Cpu& c) { k3a_00B660A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B660F0 = (GAME_MEMBER(equalsWord)); extern "C" void k3_00B660F0(x32::Cpu& c) { k3a_00B660F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66160 = (GAME_MEMBER(holdsPointer)); extern "C" void k3_00B66160(x32::Cpu& c) { k3a_00B66160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B661B0 = (GAME_MEMBER(holdsTable)); extern "C" void k3_00B661B0(x32::Cpu& c) { k3a_00B661B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66200 = (GAME_MEMBER(holdsFunction)); extern "C" void k3_00B66200(x32::Cpu& c) { k3a_00B66200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66250 = (GAME_MEMBER(booleanOf)); extern "C" void k3_00B66250(x32::Cpu& c) { k3a_00B66250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66290 = (GAME_MEMBER(integerOf)); extern "C" void k3_00B66290(x32::Cpu& c) { k3a_00B66290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B662B0 = (GAME_MEMBER(textOf)); extern "C" void k3_00B662B0(x32::Cpu& c) { k3a_00B662B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B662D0 = (GAME_MEMBER(pointerOf)); extern "C" void k3_00B662D0(x32::Cpu& c) { k3a_00B662D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B662E0 = (GAME_MEMBER(anyPointerOf)); extern "C" void k3_00B662E0(x32::Cpu& c) { k3a_00B662E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B663D0 = (GAME_MEMBER(pushCopy)); extern "C" void k3_00B663D0(x32::Cpu& c) { k3a_00B663D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66400 = (GAME_MEMBER(resultsOf)); extern "C" void k3_00B66400(x32::Cpu& c) { k3a_00B66400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66430 = (GAME_MEMBER(pushNil)); extern "C" void k3_00B66430(x32::Cpu& c) { k3a_00B66430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66450 = (GAME_MEMBER(pushBoolean)); extern "C" void k3_00B66450(x32::Cpu& c) { k3a_00B66450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66480 = (GAME_MEMBER(pushFloat)); extern "C" void k3_00B66480(x32::Cpu& c) { k3a_00B66480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B664B0 = (GAME_MEMBER(pushInteger)); extern "C" void k3_00B664B0(x32::Cpu& c) { k3a_00B664B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66580 = (GAME_MEMBER((setField<int32_t, float>))); extern "C" void k3_00B66580(x32::Cpu& c) { k3a_00B66580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B665D0 = (GAME_MEMBER((setField<int32_t, int32_t>))); extern "C" void k3_00B665D0(x32::Cpu& c) { k3a_00B665D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66620 = (GAME_MEMBER((setField<int32_t, void*>))); extern "C" void k3_00B66620(x32::Cpu& c) { k3a_00B66620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66670 = (GAME_MEMBER(setTable<int32_t>)); extern "C" void k3_00B66670(x32::Cpu& c) { k3a_00B66670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B666C0 = (GAME_MEMBER((setField<int32_t, const LuaObject*>))); extern "C" void k3_00B666C0(x32::Cpu& c) { k3a_00B666C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66A60 = (GAME_MEMBER(holdsWholeNumber)); extern "C" void k3_00B66A60(x32::Cpu& c) { k3a_00B66A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B672B0 = (GAME_MEMBER(pushText)); extern "C" void k3_00B672B0(x32::Cpu& c) { k3a_00B672B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67350 = (GAME_MEMBER(setNil<Name>)); extern "C" void k3_00B67350(x32::Cpu& c) { k3a_00B67350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67400 = (GAME_MEMBER((setField<Name, float>))); extern "C" void k3_00B67400(x32::Cpu& c) { k3a_00B67400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67460 = (GAME_MEMBER((setField<Name, int32_t>))); extern "C" void k3_00B67460(x32::Cpu& c) { k3a_00B67460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67530 = (GAME_MEMBER((setField<Name, void*>))); extern "C" void k3_00B67530(x32::Cpu& c) { k3a_00B67530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67580 = (GAME_MEMBER(setTable<Name>)); extern "C" void k3_00B67580(x32::Cpu& c) { k3a_00B67580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B675D0 = (GAME_MEMBER((setField<Name, const LuaObject*>))); extern "C" void k3_00B675D0(x32::Cpu& c) { k3a_00B675D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67630 = (GAME_MEMBER((setField<const char*, Name>))); extern "C" void k3_00B67630(x32::Cpu& c) { k3a_00B67630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67690 = (GAME_MEMBER(assignFrom)); extern "C" void k3_00B67690(x32::Cpu& c) { k3a_00B67690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B677E0 = (GAME_MEMBER(argumentOf)); extern "C" void k3_00B677E0(x32::Cpu& c) { k3a_00B677E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67910 = (GAME_MEMBER(fieldOf)); extern "C" void k3_00B67910(x32::Cpu& c) { k3a_00B67910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67980 = (GAME_MEMBER(globalsOf)); extern "C" void k3_00B67980(x32::Cpu& c) { k3a_00B67980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B679B0 = (GAME_MEMBER(callFrameOf)); extern "C" void k3_00B679B0(x32::Cpu& c) { k3a_00B679B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B679F0 = (GAME_MEMBER(vectorOf<2>)); extern "C" void k3_00B679F0(x32::Cpu& c) { k3a_00B679F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67A80 = (GAME_MEMBER(vectorOf<3>)); extern "C" void k3_00B67A80(x32::Cpu& c) { k3a_00B67A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67C40 = (GAME_MEMBER(vectorOf<4>)); extern "C" void k3_00B67C40(x32::Cpu& c) { k3a_00B67C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B67D40 = (GAME_MEMBER(vector4Or)); extern "C" void k3_00B67D40(x32::Cpu& c) { k3a_00B67D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B680A0 = (GAME_MEMBER(vector3Or)); extern "C" void k3_00B680A0(x32::Cpu& c) { k3a_00B680A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B685C0 = (GAME_MEMBER(textOr)); extern "C" void k3_00B685C0(x32::Cpu& c) { k3a_00B685C0(c); }   // K3 direct target
}  // namespace
REPLACE_MODULE(script_lua_values, rows)
void* objectAt(LuaState* L, int32_t index) {
    void* const word = luaToUserData(L, index);
    void* const object = word != nullptr && luaType(L, index) == kPointer ? objectOf(game::addressOf(word)) : word;
    // the rows of the exe hand it on in 32 bits: an object of a script is a unit or an effect of the game, below 4 GB. Above: stop, never cut it
    if (reinterpret_cast<std::uintptr_t>(object) >> 32) game::ownerStop("script object above 4 GB: the exe would get it cut to 32 bits", object);
    return object;
}
// own/lua64/dead_units.h asks this for the units in the arguments of a script
static const bool isAsked = (hasObject = [](unsigned word) { return objectOf(word) != nullptr; }, true);
}  // namespace script
// the last step of a destructor, before the memory goes back: ue_game32.cpp (units), point_effect.h (effects)
extern "C" void x64_script_object_ended(const void* object) { script::endObject(object); }
// script_bindings.h, function Effect: a save knows units only
extern "C" void x64_script_got_effect(const void* effect) { script::Handles::get().markEffect(effect); }
