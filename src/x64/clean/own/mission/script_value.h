// script_value.h - a value of the mission scripts (Lua), and the pairs of a table.
#pragma once
#include "../shared/owners.h"
#include "mission_game.h"
#include <deque>

namespace mission {
struct ScriptKey {
    bool isName;
    s32 index = 0;
    OwnedString name;                                                     // in the memory of the game: its functions read it there
    explicit ScriptKey(const char* name) : isName(true), name(name) {}
    explicit ScriptKey(s32 index) : isName(false), index(index) {}
};

// The game keeps a list of all these places, so a value ends where it was made and is never copied.
class ScriptValue {
public:
    enum Type : s32 { kNone = -1, kNil = 0, kYesNo = 1, kUserdata = 2, kNumber = 3, kText = 4, kTable = 5, kFunction = 6 };
    ScriptValue() = default;
    ScriptValue(const ScriptValue& table, const char* name) { call(exe::fn::lua::byName, &table, {this, name}); }
    ScriptValue(const ScriptValue& table, const ScriptKey& key) {
        if (key.isName) call(exe::fn::lua::byName, &table, {this, key.name.text()});
        else call(exe::fn::lua::byIndex, &table, {this, key.index});
    }
    ~ScriptValue() { call(exe::fn::lua::end, this); }
    ScriptValue(const ScriptValue&) = delete;
    ScriptValue& operator=(const ScriptValue&) = delete;
    void become(const ScriptValue& other) { call(exe::fn::mission::valueAssign, this, {&other}); }

    Type type() const { return call<Type>(exe::fn::mission::valueType, this); }
    bool is(Type wanted) const { return type() == wanted; }
    bool has(const char* name) const { return !ScriptValue(*this, name).is(kNil); }
    const char* text() const { const char* text = call<const char*>(exe::fn::lua::text, this); return text ? text : ""; }
    float number() const { return game::callFloat(exe::fn::scriptArgs::toNumber, this); }
    float numberOr(float otherwise) const { return is(kNumber) ? number() : otherwise; }
    s32 wholeOr(s32 otherwise) const { return is(kNumber) ? static_cast<s32>(number()) : otherwise; }
    const char* textOr(const char* otherwise) const { return is(kText) ? text() : otherwise; }
    bool yesNo() const { return call<bool>(exe::fn::mission::yesNo, this); }
    ScriptKey key() const {                                               // of a value that is a key itself. Two returns: MSVC wants a copy for ?:
        if (is(kText)) return ScriptKey(text());
        return ScriptKey(call<s32>(exe::fn::scriptArgs::toInteger, this));
    }
    template <class T> T* userdata() const { return call<T*>(exe::fn::mission::asUserdata, this); }
    u32 identity() const { return call(exe::fn::mission::asPointer, this); }        // the same for the same table or function

    void set(const ScriptKey& key, const char* text) {                    // text in the memory of the game
        if (key.isName) call(exe::fn::mission::setTextAtName, this, {key.name.text(), text});
        else call(exe::fn::mission::setTextAtIndex, this, {key.index, text});
    }
    void set(const ScriptKey& key, const ScriptValue& value) {
        if (key.isName) { const String name = key.name; call(exe::fn::mission::setValueAtName, this, {&name, &value}); }           // keys may lie where the game cannot
        else call(exe::fn::mission::setValueAtIndex, this, {key.index, &value});                                                     // reach them, the stack is in its reach
    }
    void setUserdata(const ScriptKey& key, const void* to) {
        if (key.isName) { const String name = key.name; call(exe::fn::mission::setUserdataAtName, this, {&name, to}); }
        else call(exe::fn::mission::setUserdataAtIndex, this, {key.index, to});
    }
    void set(const ScriptKey& key, float number) {
        if (key.isName) { const String name = key.name; call(exe::fn::mission::setNumberAtName, this, {&name, number}); }
        else call(exe::fn::mission::setNumberAtIndex, this, {key.index, number});
    }
    void set(const ScriptKey& key, bool value) {
        if (key.isName) { const String name = key.name; call(exe::fn::lua::setBool, this, {&name, value}); }
        else call(exe::fn::mission::setYesNoAtIndex, this, {key.index, value});
    }
    void setEmptyTable(const ScriptKey& key) {
        if (key.isName) { const String name = key.name; call(exe::fn::mission::setTableAtName, this, {&name}); }
        else call(exe::fn::mission::setTableAtIndex, this, {key.index});
    }
    void setNil(const char* name) { const OwnedString key(name); call(exe::fn::mission::setNilAtName, this, {&key}); }
    void setYes(const char* name) { const OwnedString key(name); call(exe::fn::lua::setBool, this, {&key, 1}); }

    struct Pair {
        ScriptKey key;
        Type type;
        u32 identity;
        template <class KEY> Pair(KEY key, const ScriptValue& value) : key(key), type(value.type()), identity(type == kFunction ? value.identity() : 0) {}
    };
    // calls action(key, value) for every pair in the order of the table, which must not change meanwhile
    template <class ACTION> void forEach(ACTION action) const {
        ScriptValue key, value;
        for (call(exe::fn::mission::firstPair, this, {&key, &value}); !call<bool>(exe::fn::mission::pairsOver, this, {&key}); call(exe::fn::mission::nextPair, this, {&key, &value})) action(key, value);
    }
    // all pairs, those with names first, then those with whole numbers. Other keys are left out: the game cannot save them. The table may be changed afterwards
    std::deque<Pair> pairs() const {
        std::deque<Pair> all;
        for (const bool wantsNames : {true, false}) {
            ScriptValue key, value;
            for (call(exe::fn::mission::firstPair, this, {&key, &value}); !call<bool>(exe::fn::mission::pairsOver, this, {&key}); call(exe::fn::mission::nextPair, this, {&key, &value})) {
                if (key.is(kText) != wantsNames) continue;
                if (wantsNames) all.emplace_back(key.text(), value);
                else if (call<bool>(exe::fn::mission::isWhole, &key)) all.emplace_back(call<s32>(exe::fn::scriptArgs::toInteger, &key), value);
            }
        }
        return all;
    }
private:
    u32 owner_ = 0;
    s32 kind_ = 0, place_ = -1;
    u32 unknown0C_ = 0;
    u8 isKept_ = 0, unknown11_[3]{};
};
static_assert(sizeof(ScriptValue) == 0x14);

// all global names of the mission scripts
class ScriptGlobals : public ScriptValue {
public:
    ScriptGlobals() : ScriptGlobals(reinterpret_cast<u8*>(&(*owners::game<Ref<Game>>().get())) + kScriptsOfGame) {}
    explicit ScriptGlobals(void* scripts) { call(exe::fn::lua::globals, scripts, {this}); }                                        // of another state
private:
    enum { kScriptsOfGame = 0x1A0C };
};

// a table file of the game, run in a script state of its own
class ScriptFile {
public:
    explicit ScriptFile(const char* path) {
        constexpr s32 kLibraries = 65;                                  // ? which functions the file may use
        call(exe::fn::mission::constructScripts, scripts_);
        call(exe::fn::mission::openScripts, scripts_, {kLibraries});
        const OwnedString name(path);
        call(exe::fn::mission::runFile, scripts_, {&name, 0});
    }
    ~ScriptFile() { call(exe::fn::mission::endScripts, scripts_); }
    ScriptFile(const ScriptFile&) = delete;
    ScriptFile& operator=(const ScriptFile&) = delete;
    ScriptGlobals globals() { return ScriptGlobals(scripts_); }
private:
    alignas(8) u8 scripts_[0x4C8]{};
};
}  // namespace mission
