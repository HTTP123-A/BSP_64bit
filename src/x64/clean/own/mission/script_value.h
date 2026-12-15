// script_value.h - a value of the mission scripts (Lua), and the pairs of a table.
#pragma once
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
    ScriptValue(const ScriptValue& table, const char* name) { call(calls::kValueAtName, &table, {this, name}); }
    ScriptValue(const ScriptValue& table, const ScriptKey& key) {
        if (key.isName) call(calls::kValueAtName, &table, {this, key.name.text()});
        else call(calls::kValueAtIndex, &table, {this, key.index});
    }
    ~ScriptValue() { call(calls::kValueEnd, this); }
    ScriptValue(const ScriptValue&) = delete;
    ScriptValue& operator=(const ScriptValue&) = delete;
    void become(const ScriptValue& other) { call(calls::kValueAssign, this, {&other}); }

    Type type() const { return call<Type>(calls::kValueType, this); }
    bool is(Type wanted) const { return type() == wanted; }
    bool has(const char* name) const { return !ScriptValue(*this, name).is(kNil); }
    const char* text() const { const char* text = call<const char*>(calls::kAsText, this); return text ? text : ""; }
    float number() const { return game::callFloat(calls::kNumber, this); }
    float numberOr(float otherwise) const { return is(kNumber) ? number() : otherwise; }
    s32 wholeOr(s32 otherwise) const { return is(kNumber) ? static_cast<s32>(number()) : otherwise; }
    const char* textOr(const char* otherwise) const { return is(kText) ? text() : otherwise; }
    bool yesNo() const { return call<bool>(calls::kYesNo, this); }
    ScriptKey key() const {                                               // of a value that is a key itself. Two returns: MSVC wants a copy for ?:
        if (is(kText)) return ScriptKey(text());
        return ScriptKey(call<s32>(calls::kAsWhole, this));
    }
    template <class T> T* userdata() const { return call<T*>(calls::kAsUserdata, this); }
    u32 identity() const { return call(calls::kAsPointer, this); }        // the same for the same table or function

    void set(const ScriptKey& key, const char* text) {                    // text in the memory of the game
        if (key.isName) call(calls::kSetTextAtName, this, {key.name.text(), text});
        else call(calls::kSetTextAtIndex, this, {key.index, text});
    }
    void set(const ScriptKey& key, const ScriptValue& value) {
        if (key.isName) { const String name = key.name; call(calls::kSetValueAtName, this, {&name, &value}); }           // keys may lie where the game cannot
        else call(calls::kSetValueAtIndex, this, {key.index, &value});                                                     // reach them, the stack is in its reach
    }
    void setUserdata(const ScriptKey& key, const void* to) {
        if (key.isName) { const String name = key.name; call(calls::kSetUserdataAtName, this, {&name, to}); }
        else call(calls::kSetUserdataAtIndex, this, {key.index, to});
    }
    void set(const ScriptKey& key, float number) {
        if (key.isName) { const String name = key.name; call(calls::kSetNumberAtName, this, {&name, number}); }
        else call(calls::kSetNumberAtIndex, this, {key.index, number});
    }
    void set(const ScriptKey& key, bool value) {
        if (key.isName) { const String name = key.name; call(calls::kSetYesNoAtName, this, {&name, value}); }
        else call(calls::kSetYesNoAtIndex, this, {key.index, value});
    }
    void setEmptyTable(const ScriptKey& key) {
        if (key.isName) { const String name = key.name; call(calls::kSetTableAtName, this, {&name}); }
        else call(calls::kSetTableAtIndex, this, {key.index});
    }
    void setNil(const char* name) { const OwnedString key(name); call(calls::kSetNilAtName, this, {&key}); }
    void setYes(const char* name) { const OwnedString key(name); call(calls::kSetYesNoAtName, this, {&key, 1}); }

    struct Pair {
        ScriptKey key;
        Type type;
        u32 identity;
        template <class KEY> Pair(KEY key, const ScriptValue& value) : key(key), type(value.type()), identity(type == kFunction ? value.identity() : 0) {}
    };
    // calls action(key, value) for every pair in the order of the table, which must not change meanwhile
    template <class ACTION> void forEach(ACTION action) const {
        ScriptValue key, value;
        for (call(calls::kFirstPair, this, {&key, &value}); !call<bool>(calls::kPairsOver, this, {&key}); call(calls::kNextPair, this, {&key, &value})) action(key, value);
    }
    // all pairs, those with names first, then those with whole numbers. Other keys are left out: the game cannot save them. The table may be changed afterwards
    std::deque<Pair> pairs() const {
        std::deque<Pair> all;
        for (const bool wantsNames : {true, false}) {
            ScriptValue key, value;
            for (call(calls::kFirstPair, this, {&key, &value}); !call<bool>(calls::kPairsOver, this, {&key}); call(calls::kNextPair, this, {&key, &value})) {
                if (key.is(kText) != wantsNames) continue;
                if (wantsNames) all.emplace_back(key.text(), value);
                else if (call<bool>(calls::kIsWhole, &key)) all.emplace_back(call<s32>(calls::kAsWhole, &key), value);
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
    ScriptGlobals() : ScriptGlobals(reinterpret_cast<u8*>(&theGame()) + kScriptsOfGame) {}
    explicit ScriptGlobals(void* scripts) { call(calls::kGlobalsOf, scripts, {this}); }                                        // of another state
private:
    enum { kScriptsOfGame = 0x1A0C };
};

// a table file of the game, run in a script state of its own
class ScriptFile {
public:
    explicit ScriptFile(const char* path) {
        constexpr s32 kLibraries = 0x41;                                  // ? which functions the file may use
        call(calls::kConstructScripts, scripts_);
        call(calls::kOpenScripts, scripts_, {kLibraries});
        const OwnedString name(path);
        call(calls::kRunFile, scripts_, {&name, 0});
    }
    ~ScriptFile() { call(calls::kEndScripts, scripts_); }
    ScriptFile(const ScriptFile&) = delete;
    ScriptFile& operator=(const ScriptFile&) = delete;
    ScriptGlobals globals() { return ScriptGlobals(scripts_); }
private:
    alignas(8) u8 scripts_[0x4C8]{};
};
}  // namespace mission
