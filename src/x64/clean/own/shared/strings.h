// strings.h - the game's string. Every text in a game object (names, keys, paths) has this form: 8 bytes, length and text.
//
//   String       lies inside a game object or is passed by the game. It has no destructor: the game object that owns it destroys it
//   OwnedString  a String of our own: give it to the game by address, it frees itself
// Reading never needs a null check: view() and text() of an empty string are empty.
#pragma once
#include "memory.h"
#include "own/shared/string_bytes.h"
#include <cstring>

namespace game {
struct String {
    s32 length;
    Ref<char> characters;                                                 // 0-terminated; null while empty

    StringBytes bytes() { return {characters.get(), length}; }
    const char* text() const { return characters ? characters.get() : ""; }
    std::string_view view() const { return {text(), static_cast<size_t>(characters ? length : 0)}; }
    bool isEmpty() const { return length == 0; }

    void construct() { length = 0; characters.address = 0; }              // for raw memory: forgets what was there
    void construct(std::string_view from) { construct(); assign(from); }
    void construct(const String& from) { construct(); assign(from); }     // the copy of the game: this string is emptied first, so a copy of itself is empty (B2FC60, B31C20)
    void destroy() { if (characters) poolRelease(characters.get(), static_cast<u32>(length) + 1); }      // like the game: the fields keep their values
    void resize(s32 newLength, bool keepText);                            // new characters are not set, only the end is
    void assign(std::string_view from);                                   // from may be a part of this string
    void assign(const String& from) {                                     // step by step like the game: the other string is read again after the new block
        if (this == &from) return;
        resize(from.length, true);
        if (from.length != 0) std::memcpy(characters.get(), from.characters.get(), static_cast<u32>(length));
    }
    void append(std::string_view from);
    void appendNumber(s32 value);
    void appendNumber(float value);
    void erase(s32 at, s32 count);
};
static_assert(sizeof(String) == 8);

struct OwnedString : String {
    OwnedString() { construct(); }
    explicit OwnedString(std::string_view from) { construct(from); }
    ~OwnedString() { destroy(); }
    OwnedString(const OwnedString&) = delete;
    OwnedString& operator=(const OwnedString&) = delete;
};

// ---- names are compared without case. Order as in the game: an empty name comes first
int compareNames(const char* a, const char* b);
inline int compareNames(const String& a, const String& b) {
    if (a.isEmpty() || b.isEmpty()) return static_cast<int>(!a.isEmpty()) - static_cast<int>(!b.isEmpty());
    return compareNames(a.text(), b.text());
}
inline bool sameName(const String& a, const String& b) { return a.length == b.length && compareNames(a, b) == 0; }
// String != of the game (449AF0): no length test, only empty against not empty, then stricmp of the texts
inline bool differentNames(const String& a, const String& b) {
    if (a.length == 0) return b.length != 0;
    if (b.length == 0) return true;
    return compareNames(a.text(), b.text()) != 0;
}
inline bool sameName(const String& a, const char* b) { return compareNames(a.text(), b ? b : "") == 0; }
struct NameOrder { bool operator()(const String& a, const String& b) const { return compareNames(a, b) < 0; } };

// a number as the game writes it into names and labels
struct NumberText {
    char text[64];
    s32 length;
    explicit NumberText(s32 value);
    explicit NumberText(u32 value);
    explicit NumberText(float value);                                     // six digits behind the point
    operator std::string_view() const { return {text, static_cast<size_t>(length)}; }
};

// ---- text put together piece by piece; the formats can be changed by the user of the object
struct TextBuilder {
    String text, integerFormat, floatFormat;
};
static_assert(sizeof(TextBuilder) == 0x18);
}  // namespace game
