// lua_types.h - short and safe ways to work with Lua values: read an argument, find the unit, give a result back.
#pragma once
#include "game_calls.h"
#include <cstdint>                                                           // UINTPTR_MAX (PassedLuaObject)

namespace lua_cpp {
// A local LuaObject, given back at the end of the block. A forgotten one would be written to later: the owner corrects the index of all objects in its list.
// That also holds when a Lua error leaves the function: /EHsc runs these destructors for a longjmp too.
struct LuaValue : LuaObject {
    LuaValue() { kind = kEmpty; }
    ~LuaValue() { destruct(this); }
    LuaValue(const LuaValue&) = delete;
    LuaValue& operator=(const LuaValue&) = delete;
};
// LuaObject and NativeString parameters that the game passes by value: the called function gives them back
struct LuaObjectArg { uint32_t words[5]; };
// The called function must end the CALLER's words: a LuaObject hangs in its owner's slot list by its address. 32 bits: by value, as the exe.
// 64 bits: by reference to the guest's argument words. g++ (Linux) copies a struct taken by value into a host copy; ending that copy left the
// guest copy listed, so its Lua stack slot was never popped (one slot per call): B20.11 unitlib (349 units) ran the owner past its 340 slots
// and LoadUnitLib stopped with "attempt to index a number value" (fix_unitlib 23.12). MSVC x64 hands a reference the same way (hidden pointer).
#if !defined(UINTPTR_MAX)
#error "UINTPTR_MAX: <cstdint> missing"
#elif UINTPTR_MAX > 0xFFFFFFFFu
using PassedLuaObject = LuaObjectArg&;
#else
using PassedLuaObject = LuaObjectArg;
#endif
struct TakenArgument {
    LuaObject* object;
    explicit TakenArgument(LuaObjectArg& passed) : object(reinterpret_cast<LuaObject*>(&passed)) {}
    ~TakenArgument() { destruct(object); }
    TakenArgument(const TakenArgument&) = delete;
    TakenArgument& operator=(const TakenArgument&) = delete;
    operator LuaObject*() const { return object; }
};
struct TakenString : NativeString {
    TakenString(uint32_t length_, char* text_) { length = length_; text = text_; }
    ~TakenString() { releaseString(*this); }
    TakenString(const TakenString&) = delete;
    TakenString& operator=(const TakenString&) = delete;
};
// a string inside an object that is taken apart
struct DyingString {
    const NativeString& text;
    ~DyingString() { releaseString(text); }
};

// ---- strings
inline void makeEmpty(NativeString* string) { string->length = 0; string->text = nullptr; }
inline const char* textOf(const NativeString& string) { return string.text != nullptr ? static_cast<const char*>(string.text) : ""; }
struct TextString : NativeString {                                           // a string of the game made from a text
    explicit TextString(const char* from) { makeEmpty(this); setString(this, from); }
    ~TextString() { releaseString(*this); }
    TextString(const TextString&) = delete;
    TextString& operator=(const TextString&) = delete;
};
inline void copyString(NativeString* to, const NativeString* from) {
    if (to == from) return;
    resizeString(to, from->length, true);
    if (from->length != 0) std::memcpy(to->text, from->text, to->length);
}
inline bool equalsNoCase(uint32_t length, const char* text, const char* other) {       // no text = empty
    if (text == nullptr) return other == nullptr || *other == 0;
    if (other == nullptr) return length == 0;
    return sameTextNoCase(text, other);
}
struct FileList {                                                            // the files that mods add to a script
    Ptr32<NativeString> first;
    int32_t count, capacity;
    explicit FileList(const NativeString* script) {
        first = nullptr;
        count = capacity = 0;
        appendScriptOverrides(script, this);
    }
    ~FileList() {
        resizeStrings(this, 0);
        freeArray(first);
    }
    FileList(const FileList&) = delete;
    FileList& operator=(const FileList&) = delete;
    const NativeString* begin() const { return first; }
    const NativeString* end() const { return first + count; }
};
inline void clearVariants(VariantVector* values) {
    resizeVariants(values, 0);
    freeArray(values->first);
}
inline void deleteVariants(VariantVector* values) {
    clearVariants(values);
    freeBlock(values);
}

// ---- numbers by name
inline void setNumber(LuaObject* table, const char* name, float value) { const TempString key(name); setNumber(table, &key, value); }
inline void setInteger(LuaObject* table, const char* name, int32_t value) { const TempString key(name); setInteger(table, &key, value); }
inline float numberField(const LuaObject* table, const char* name) { LuaValue slot; return toFloat(getByName(table, &slot, name)); }
// for (TableWalk at(table); at.more(); at.next()) use at.key, at.value
struct TableWalk {
    const LuaObject* table;
    LuaObject key, value;
    explicit TableWalk(const LuaObject* table_) : table(table_) {
        construct(&key);
        construct(&value);
        firstEntry(table, &key, &value);
    }
    ~TableWalk() { destruct(&value); destruct(&key); }
    TableWalk(const TableWalk&) = delete;
    TableWalk& operator=(const TableWalk&) = delete;
    bool more() const { return !isEnd(table, &key); }
    void next() { nextEntry(table, &key, &value); }
};

// ---- A function called by a script:   BindingCall call(L);   Unit* const unit = call.unit(0);   ...   call.push(result);   return call.results();
// Arguments count from 0. A missing number is 0, a unit that is gone is nullptr.
struct BindingCall {
    LuaStateOwner owner;
    LuaObject frame;                                                         // the arguments
    explicit BindingCall(LuaState* L) {
        borrowState(&owner, L);
        frame.kind = kEmpty;
        openCallFrame(&owner, &frame);
    }
    ~BindingCall() {
        destruct(&frame);
        closeOwner(&owner);
    }
    BindingCall(const BindingCall&) = delete;
    BindingCall& operator=(const BindingCall&) = delete;

    int32_t count() const { return argumentCount(&frame); }
    Unit* unit(int32_t k) const { return read(k, [](const LuaObject* o) { return toUnit(o); }); }
    template <class Kind> Kind* unitAs(int32_t k) const { return static_cast<Kind*>(unit(k)); }
    float number(int32_t k) const { return read(k, [](const LuaObject* o) { return toFloat(o); }); }
    int32_t integer(int32_t k) const { return read(k, [](const LuaObject* o) { return toInteger(o); }); }
    // a number that chooses one of `count` things, the first called `first`: its place 0 .. count - 1, or -1 when there is no such thing (then the
    // function does nothing; the exe read or wrote beside the list)
    int32_t place(int32_t k, int32_t count, int32_t first = 0) const {
        const int64_t at = int64_t(integer(k)) - first;
        return at >= 0 && at < count ? static_cast<int32_t>(at) : -1;
    }
    bool boolean(int32_t k) const { return read(k, [](const LuaObject* o) { return toBoolean(o); }); }
    void* pointer(int32_t k) const { return read(k, [](const LuaObject* o) { return toPointer(o); }); }
    void* pointerField(int32_t k) const { return read(k, [](const LuaObject* o) { return toPointerField(o); }); }
    Vec3 vector(int32_t k) const { return read(k, [](const LuaObject* o) { return toVector(o); }); }
    CommandTarget target(int32_t k) const { return read(k, [](const LuaObject* o) { CommandTarget out; readCommandTarget(&out, o); return out; }); }

    template <class T> void push(T value) { pushResult(&frame, value); }     // number, integer or true / false
    void pushNil() { luaPushNil(owner.state); }
    int32_t results() const { return resultCount(&frame); }

    template <class Read> auto read(int32_t k, Read use) const -> decltype(use((const LuaObject*)nullptr)) {   // the type spelled: g++ needs it before the uses below (MSVC waits)
        LuaValue slot;
        return use(getArgument(&frame, &slot, k));
    }
};
struct TextArgument : NativeString {                                         // a copy of a text argument
    TextArgument(const BindingCall& call, int32_t k) {
        makeEmpty(this);
        call.read(k, [this](const LuaObject* o) { setString(this, toText(o)); });
    }
    ~TextArgument() { releaseString(*this); }
    TextArgument(const TextArgument&) = delete;
    TextArgument& operator=(const TextArgument&) = delete;
};
struct LuaTable {                                                            // a new table as result of the call
    LuaValue value;
    explicit LuaTable(const BindingCall& call) { pushTable(&call.frame, &value); }
    void set(int32_t index, const LuaObject* object) { setObject(&value, index, object); }
    void set(const char* name, const void* pointer) { const TextString key(name); setPointer(&value, &key, pointer); }
};

// ---- units
inline const Vec3& position(Unit* unit) {                                    // metres, y = height
    if (unit->poseIsFresh == 0) refreshPose(unit);
    return unit->worldPosition;
}
// the unit itself, the planes of a squadron, the members of a group
template <class Work> inline void forEachMember(Unit* unit, Work work) {
    work(unit);
    if (isKind(unit, kSquadron)) {
        const auto* const squadron = static_cast<const Squadron*>(unit);
        for (int32_t i = 0; i < squadron->planeCount; ++i) work(static_cast<Unit*>(squadron->planes[i]));
    } else if (isKind(unit, kGroup)) {
        const auto* const group = static_cast<const Group*>(unit);
        for (const Ptr32<Unit>* member = group->first; member != group->end; ++member) work(static_cast<Unit*>(*member));
    }
}
}  // namespace lua_cpp
