// call.h - what a script function needs: its arguments, its results, and the table that names it.
//   static void setShipSpeed(Call& call) { if (Ship* const ship = call.object<Ship>(0)) ship->driver->... = call.number(1); }
//   const Row kRows[] = {ROW(0x890D30, "SetShipSpeed", setShipSpeed)};   SCRIPT_MODULE(script_ships, kRows)
// Arguments count from 0. A missing number is 0. A unit that is gone is nullptr: our functions then do nothing (the game read address 0 and ended).
#pragma once
#include "types.h"
#include "../shared/owners.h"
#include "../gui_rows.h"
#include "../exe/addresses.h"

namespace script {
struct Call : lua_cpp::BindingCall {
    explicit Call(LuaState* L) : BindingCall(L) {}
    bool has(int32_t k) const { return count() > k; }
    template <class T = Unit> T* object(int32_t k) const { return reinterpret_cast<T*>(BindingCall::unit(k)); }
    template <class T = Unit> T* pointed(int32_t k) const { return static_cast<T*>(BindingCall::pointerField(k)); }      // field Ptr without any test
    float number(int32_t k) const { return BindingCall::number(k); }
    float number(int32_t k, float otherwise) const { return has(k) ? BindingCall::number(k) : otherwise; }
    int32_t integer(int32_t k) const { return BindingCall::integer(k); }
    int32_t integer(int32_t k, int32_t otherwise) const { return has(k) ? BindingCall::integer(k) : otherwise; }
    bool boolean(int32_t k) const { return BindingCall::boolean(k); }
    bool boolean(int32_t k, bool otherwise) const { return has(k) ? BindingCall::boolean(k) : otherwise; }
    Vec3 vector(int32_t k) const { return std::bit_cast<Vec3>(BindingCall::vector(k)); }
    // all entries of a table
    template <class Work> static void forEachEntry(const LuaObject* table, Work work) {
        LuaValue key, value;
        for (lua_cpp::firstEntry(table, &key, &value); !lua_cpp::isEnd(table, &key); lua_cpp::nextEntry(table, &key, &value)) work(static_cast<const LuaObject*>(&value));
    }
    const char* textOrNull(int32_t k) const { return read(k, [](const LuaObject* o) { return lua_cpp::toText(o); }); }       // null: it is no text
    const char* text(int32_t k) const { return read(k, [](const LuaObject* o) { const char* s = lua_cpp::toText(o); return s != nullptr ? s : ""; }); }      // lives as long as the call
    bool isUnit(int32_t k) const { return read(k, [](const LuaObject* o) { return lua_cpp::isUnit(o); }); }
    bool isNumber(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return lua_cpp::isNumber(o); }); }
    bool isInteger(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return thiscall<bool, ::game::exe::fn::mission::isWhole>(o); }); }
    bool isTable(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return thiscall<bool, ::game::exe::fn::luaObject::isTable>(o); }); }
    bool isNil(int32_t k) const { return read(k, [](const LuaObject* o) { return lua_cpp::isNil(o); }); }
    bool isBoolean(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return thiscall<bool, ::game::exe::fn::luaObject::isBoolean>(o); }); }
    bool isString(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return lua_cpp::isString(o); }); }
    bool isVector(int32_t k) const { return has(k) && read(k, [](const LuaObject* o) { return thiscall<bool, ::game::exe::fn::luaObject::isVector3Table>(o); }); }

    // results, in the order in which they are pushed
    using BindingCall::push;
    void pushText(const char* text) { lua_cpp::luaPushText(owner.state, text != nullptr ? text : ""); }
    void pushVector(const Vec3& v) { fillVector(lua_cpp::LuaTable(*this).value, v); }
    static void fillVector(const LuaObject& table, const Vec3& v) { lua_cpp::setVector(const_cast<LuaObject*>(&table), reinterpret_cast<const lua_cpp::Vec3*>(&v)); }
    // the table of a unit in the scripts: thisTable["number"]; nil for no unit
    void pushUnit(const Unit* unit) {
        if (unit == nullptr) return pushNil();
        LuaValue all, one;
        char key[12];
        std::snprintf(key, sizeof key, "%d", unit->number);
        lua_cpp::getByName(lua_cpp::getByName(&frame, &all, "thisTable"), &one, key);
        lua_cpp::luaPushValue(owner.state, one.index);
    }
};
inline bool thirdOfThree(const Call& call) { return call.count() == 3 && call.boolean(2); }                // with a fourth argument the game does not look at the third

// a text argument as a string of the game
struct Text : game::OwnedString {
    Text(const Call& call, int32_t k) : OwnedString(call.text(k)) {}
};

struct BindingText {
    const char* name;
    const char* failure;
    unsigned flagWord;
};
inline constexpr BindingText bindingTexts[] = {
#include "binding_text.inc"
};
constexpr unsigned bindingIndex(const char* name) {
    for (unsigned i = 0; i < sizeof(bindingTexts) / sizeof(*bindingTexts); ++i) {
        const char* a = bindingTexts[i].name;
        const char* b = name;
        while (*a && *a == *b) { ++a; ++b; }
        if (*a == *b) return i;
    }
    throw "Missing binding text";
}

inline void prepareBinding(const BindingText& text) {
    // Both temporaries use the game's string pool. Only the category is guarded.
    if (text.failure) { game::OwnedString message(text.failure); }
    if (!text.flagWord) return;
    struct Category { uint32_t value, flags; };
    auto& category = owners::slot<Category>(game::exe::var::data::data_F87914
        + (text.flagWord - 1) * sizeof(uint32_t));
    if (!(category.flags & 1)) {
        category.flags |= 1;
        game::OwnedString label("luakod");
        category.value = 0;
    }
}

template <unsigned Index, void (*Body)(Call&)> int32_t __fastcall entry(LuaState* L, int) {
    prepareBinding(bindingTexts[Index]);
    Call call(L);
    Body(call);
    return call.results();
}
using Row = x32::GuiRow;
#define ROW(address, name, body) X64_GUI_ROW(address, CC_FASTCALL, (script::entry<script::bindingIndex(name), &body>), name, 0, 0)
#define SCRIPT_MODULE(module, rows) \
    static const bool done_##module = x32::gui_register(#module, rows, sizeof rows / sizeof rows[0]); \
    extern "C" int x64_keep_##module() { return done_##module; }
}  // namespace script
