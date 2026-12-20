// lua_object.h - the game's wrapper around Lua values: read and write tables, walk over them, open a Lua state.
// The hottest functions of the script side: millions of calls while a mission loads.
#pragma once
#include "lua_types.h"

namespace lua_cpp::lua_object {

// ---- one value
// puts the object into its owner's list, in the row of its stack place, so that its index is corrected when the stack below it shrinks
inline void track(LuaObject* object) { addTracked(object->owner, object->owner->placeShift + object->index, object); }
inline void untrack(LuaObject* object, bool pop) {
    if (object->kind == kEmpty) return;
    releaseTracked(object->owner, object, object->index, pop);
    object->kind = kEmpty;
}
inline void becomePlace(LuaObject* object, LuaStateOwner* owner, int32_t index, bool tracked) {
    object->owner = owner;
    object->kind = kOnStack;
    object->index = index;
    object->value0C = 0;
    object->tracked = tracked;
    if (tracked) track(object);
}
inline void becomeTop(LuaObject* object, LuaStateOwner* owner) { becomePlace(object, owner, luaGetTop(owner->state), true); }
inline int32_t typeOf(const LuaObject* object) {
    if (object->kind == kEmpty) return kNone;
    return object->kind == kOnStack ? luaType(object->state(), object->index) : kTable;
}

inline bool __fastcall isBoolean(const LuaObject* self, Edx) { return typeOf(self) == kBoolean; }
inline float __fastcall getNumber(const LuaObject* self, Edx) { return static_cast<float>(luaToNumber(self->state(), self->index)); }
inline NativeString* __fastcall getTypeName(const LuaObject* self, Edx, NativeString* out) {
    typeName(out, typeOf(self));
    return out;
}
inline LuaObject* __fastcall copyConstructObject(LuaObject* self, Edx, const LuaObject* from) {   // B66FA0: four dwords and the byte at +10; +11..13 are left as they are
    self->owner = from->owner;
    self->kind = from->kind;
    self->index = from->index;
    self->value0C = from->value0C;
    self->tracked = from->tracked;
    if (self->tracked != 0) track(self);
    return self;
}
inline void __fastcall destructObject(LuaObject* self, Edx) { untrack(self, true); }

// a text as result of a script function
inline void __fastcall pushCString(const LuaObject* self, Edx, const char* text) {
    luaCheckStack(self->state(), 1);
    luaPushText(self->state(), text);
}

// ---- tables
inline void __fastcall setCString(const LuaObject* self, Edx, const char* name, const char* text) {
    LuaState* const L = self->state();
    luaCheckStack(L, 2);
    luaPushText(L, name);
    luaPushText(L, text);
    luaSetTable(L, self->index);
}
// table[index]; of a call frame: its argument number index
inline LuaObject* __fastcall getByIndexObject(const LuaObject* self, Edx, LuaObject* out, int32_t index) {
    if (self->kind != kOnStack) {
        becomePlace(out, self->owner, self->index + index, false);
        return out;
    }
    LuaState* const L = self->state();
    luaCheckStack(L, 1);
    luaPushNumber(L, index);
    luaGetTable(L, self->index);
    becomeTop(out, self->owner);
    return out;
}
inline LuaObject* __fastcall getByNameObject(const LuaObject* self, Edx, LuaObject* out, const char* name) {
    LuaState* const L = self->state();
    const int32_t table = self->kind == kGlobalTable ? static_cast<int32_t>(kGlobals) : self->index;
    luaCheckStack(L, 1);
    luaPushText(L, name, std::strlen(name));
    luaGetTable(L, table);
    becomeTop(out, self->owner);
    return out;
}
inline LuaObject* __fastcall getByNativeString(const LuaObject* self, Edx, LuaObject* out, const NativeString* name) {
    getByName(self, out, textOf(*name));
    return out;
}
// the value behind a path "a.b.c" as text, "invalid" when there is none
inline NativeString* __fastcall getPathAsString(const LuaObject* self, Edx, NativeString* out, const char* path) {
    LuaValue value;
    bool found;
    getByPath(self, &value, path, &found);
    if (found) toDisplayString(&value, out);
    else setString(out, "invalid");
    return out;
}
// a new empty table on the stack
inline LuaObject* __fastcall newTable(const LuaObject* self, Edx, LuaObject* out) {
    luaCreateTable(self->state(), 0, 0);
    becomePlace(out, self->owner, luaGetTop(self->state()), false);
    return out;
}
// the next key and value of a table; both are empty at the end
inline void __fastcall iterateNext(const LuaObject* self, Edx, LuaObject* key, LuaObject* value) {
    LuaState* const L = self->state();
    untrack(value, true);
    const bool keyOnTop = key->index == luaGetTop(L);                       // the old key is already where lua_next wants it and takes away
    if (!keyOnTop) luaPushValue(L, key->index);
    untrack(key, !keyOnTop);
    if (!luaNext(L, self->index)) return;
    const auto placeOnStack = [self](LuaObject* object, int32_t index) {    // B67227 / B67273: as becomePlace, but +0C is left as it is
        object->owner = self->owner;
        object->kind = kOnStack;
        object->index = index;
        object->tracked = true;
        track(object);
    };
    placeOnStack(key, luaGetTop(L) - 1);
    placeOnStack(value, luaGetTop(L));
}
// {r, g, b, a}, each 0 .. 255 -> the four bytes of a D3D colour
inline uint8_t* __fastcall readPackedBgra(const LuaObject* self, Edx, uint8_t* colour) {
    constexpr uint32_t byteOf[4] = {2, 1, 0, 3};
    for (int32_t i = 0; i < 4; ++i) {
        LuaValue slot;
        colour[byteOf[i]] = static_cast<uint8_t>(static_cast<int32_t>(getNumber(getByIndex(self, &slot, i + 1), 0)));
    }
    return colour;
}

// ---- std::vector<LuaObject>
inline void __fastcall constructCopyAt(LuaObject* place, const LuaObject* from) { if (place != nullptr) copyConstruct(place, from); }
// [first, last) to the places that end at `end`; returns the first place written
inline LuaObject* __cdecl copyBackward(const LuaObject* first, const LuaObject* last, LuaObject* end) {
    while (last != first) assign(--end, --last);
    return end;
}
inline void __fastcall fillCopies(LuaObject* first, uint32_t count, const LuaObject* from, uint32_t, uint32_t, uint32_t) {
    for (; count > 0; --count, ++first) constructCopyAt(first, from);
}

// ---- Lua states
inline void __fastcall registerDoFile(LuaStateOwner* self, Edx) {
    luaPushFunction(self->state, kDoFile);
    luaSetField(self->state, kGlobals, "DoFile");
}
// wraps a lua_State that belongs to somebody else
inline LuaStateOwner* __fastcall constructBorrowed(LuaStateOwner* self, Edx, LuaState* state) {
    releaseBigList(self);                                                    // of a dead owner at this place
    self->ownsState = 0;
    self->placeShift = 0;
    self->value010 = 0;
    for (TrackedPlace& place : self->places) place.count = 0;
    self->placesUsed = 0;
    self->state = state;
    registerDoFile(self, 0);
    return self;
}
// runs a script file, then every file the mods add to it
inline void __fastcall runScriptWithOverrides(LuaStateOwner* self, Edx, const NativeString* script, uint32_t flags) {
    runScript(self, script, flags);
    for (const NativeString& file : FileList(script)) runScript(self, &file, flags);
}
// the script function DoFile(name)
inline int32_t __fastcall doFileCallback(LuaState* L, Edx) {
    BindingCall call(L);
    const TextArgument script(call, 0);
    runScriptAndOverrides(&call.owner, &script, 0);
    return 0;
}

inline void openLibraries(LuaState* L, const LuaFunctionRow* library, uint32_t wanted) {
    for (uint32_t bit = 1; library->function != 0; ++library, bit <<= 1) {
        if ((wanted & bit) == 0) continue;
        luaPushFunction(L, library->function);
        luaPushText(L, library->name);
        luaCall(L, 1, 0);
    }
}
inline void runText(LuaState* L, const char* code) { if (luaLoadText(L, code)) luaProtectedCall(L, 0, kMultipleResults); }
// a new lua_State with the libraries chosen by the bits of `libraries`, the variables of the platform and Scripts\fundamentals.lua
inline void __fastcall openState(LuaStateOwner* self, Edx, uint32_t libraries) {
    LuaState* const L = luaNewState();
    self->ownsState = 1;
    self->state = L;
    luaAtPanic(L, kMissionPanic);
    openLibraries(L, missionLibraries(), libraries | 1);                     // the basic functions always
    self->stackTop = luaGetTop(L);
    runText(L, "PC=true");
    runText(L, isConsoleBuild() ? "X360COMP=true" : "X360COMP=false");
    if (const char* const region = regionName()) {
        if (sameTextNoCase(region, "EU")) runText(L, "REGION=\"EU\"");
        else if (sameTextNoCase(region, "USA")) runText(L, "REGION=\"USA\"");
        else if (sameTextNoCase(region, "JAP")) runText(L, "REGION=\"JAP\"");
    }
    registerDoFile(self, 0);
    const FundamentalsScript* const script = fundamentalsScript();
    luaLoadBuffer(L, script->code, script->size, "Scripts\\fundamentals.lua");
    luaCall(L, 0, kMultipleResults);
}

// the older wrapper, used by the menus
struct LuaMachine {
    uint32_t vtable;
    Ptr32<LuaState> state;
    uint8_t ownsState;
};
inline bool __fastcall machineToBoolean(LuaMachine* self, Edx, int32_t index) { return luaToBoolean(self->state, index); }
inline void __fastcall machinePushString(LuaMachine* self, Edx, const char* text) { luaPushText(self->state, text); }
inline void __fastcall machineGetTable(LuaMachine* self, Edx, int32_t index) { luaGetTable(self->state, index); }
inline LuaMachine* __fastcall machineConstruct(LuaMachine* self, Edx) {
    constexpr int32_t kSetPause = 6;                                         // LUA_GCSETPAUSE; 100 = collect again at once: little memory, more work
    self->vtable = kLuaMachineVtable;
    LuaState* const L = luaNewState();
    self->state = L;
    luaAtPanic(L, kMenuPanic);
    luaCollect(L, kSetPause, 100);
    openLibraries(L, menuLibraries(), ~0u);
    self->ownsState = 1;
    return self;
}

// ---- basic functions of Lua itself, as in lbaselib.c
inline int32_t __fastcall pairs(LuaState* L, Edx) {
    luaCheckType(L, 1, kTable);
    luaPushValue(L, upvalue(1));
    luaPushValue(L, 1);
    luaPushNil(L);
    return 3;
}
// newproxy([true | proxy]): a userdata without content; true = with a new metatable, a proxy = with the metatable of that one
inline int32_t __fastcall newProxy(LuaState* L, Edx) {
    const int32_t knownMetatables = upvalue(1);
    luaSetTop(L, 1);
    luaNewUserData(L, 0);
    if (!luaToBoolean(L, 1)) return 1;
    if (luaType(L, 1) == kBoolean) {
        luaCreateTable(L, 0, 0);
        luaPushValue(L, -1);
        luaPushBoolean(L, true);
        luaRawSet(L, knownMetatables);
    } else {
        bool valid = false;
        if (luaGetMetatable(L, 1)) {
            luaRawGet(L, knownMetatables);
            valid = luaToBoolean(L, -1);
            luaSetTop(L, -2);
        }
        if (!valid) luaArgumentError(L, 1, "boolean or proxy expected");
        luaGetMetatable(L, 1);
    }
    luaSetMetatable(L, 2);
    return 1;
}
inline void setWithHelper(LuaState* L, const char* name, uint32_t function, uint32_t helper) {
    luaPushFunction(L, helper);
    luaPushFunction(L, function, 1);
    luaSetField(L, -2, name);
}
inline int32_t __fastcall openBase(LuaState* L, Edx) {
    luaPushValue(L, kGlobals);
    luaSetField(L, kGlobals, "_G");
    luaRegister(L, "_G", basicFunctions());
    luaPushText(L, "Lua 5.1", 7);
    luaSetField(L, kGlobals, "_VERSION");
    setWithHelper(L, "ipairs", kIpairs, kIpairsStep);
    setWithHelper(L, "pairs", kPairs, kPairsStep);
    luaCreateTable(L, 0, 1);                                                 // newproxy's table of known metatables, with weak keys and values, its own metatable
    luaPushValue(L, -1);
    luaSetMetatable(L, -2);
    luaPushText(L, "kv", 2);
    luaSetField(L, -2, "__mode");
    luaPushFunction(L, kNewProxy, 1);
    luaSetField(L, kGlobals, "newproxy");
    luaRegister(L, "coroutine", coroutineFunctions());
    return 2;
}

// a layer of the interface: the path of its script from its name
struct GuiLayer { uint8_t unknown000[0x100]; NativeString scriptName; };
inline NativeString* __fastcall composeLayerScriptPath(const GuiLayer* self, Edx, NativeString* out) {
    NativeString name;                                                       // handed over: the called function gives it back
    makeEmpty(&name);
    copyString(&name, &self->scriptName);
    layerScriptPath(out, name);
    return out;
}
}  // namespace lua_cpp::lua_object
