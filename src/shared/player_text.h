// player_text.h - a text for the player that is put together at run time (a name, a number inside a sentence), so that every language can say it its own way.
// The game looks a whole text up in its table (own/menu/localization_resolve_key.cpp: a key, or L.<hash of the English>). "Slot 3: rearming, ready in 2:10"
// is never in a table. So the code hands over the format and the values apart, as one byte string:
//     format \2 value 1 \2 value 2 ..        playerText("Slot %1: rearming, ready in %2", {"3", "2:10"})
// The game looks the FORMAT up (L.<hash of "Slot %1: rearming, ready in %2">) and puts the values where %1 .. %9 stand: a translation may move or repeat
// them, and there is no %d / %s a translator could get wrong (every value is a text already). A value is looked up too ("free", a unit's name key);
// what no table has is shown as it is. The Lua twin is luaLocText (tools/loc/loctext_patch.py): same bytes.
//   - The format is always a literal in the source, never built: tools/checks/hardcoded_text.py reads it from there and wants it in every language.
//   - A '|' in a value would split the text (the game's list of keys): it travels as \3 and is a '|' again when the value is looked up.
//   - '%' without a digit 1..9 behind it is a plain '%'.
// Plain C++: the tests compile it alone (tests/player_text), with MSVC and g++.
#ifndef BSP_PLAYER_TEXT_H                                                // no #pragma once: a test can see this file and its staged copy
#define BSP_PLAYER_TEXT_H
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>

namespace text {

constexpr char kValueMark = 2, kBarInValue = 3;
constexpr std::size_t kMostValues = 9;

// FNV-1a 64 of the bytes of a text: the key of a literal is L.<16 hex digits> (tools/loc/strings.py literal_id)
inline std::uint64_t literalKey(const char* bytes, std::size_t length) {
    std::uint64_t h = 0xCBF29CE484222325ull;
    for (std::size_t i = 0; i < length; ++i) h = (h ^ static_cast<unsigned char>(bytes[i])) * 0x100000001B3ull;
    return h;
}

inline std::string playerText(const char* format, std::initializer_list<std::string> values) {
    std::string out = format;
    for (const std::string& v : values) {
        out += kValueMark;
        for (const char c : v) out += c == '|' ? kBarInValue : c == kValueMark ? ' ' : c;
    }
    return out;
}

// the parts of such a text; values.length 0 = a plain text
struct Pieces {
    std::size_t formatLength = 0, count = 0;
    std::size_t from[kMostValues] = {}, length[kMostValues] = {};
};
inline Pieces piecesOf(const char* bytes, std::size_t length) {
    Pieces p;
    std::size_t i = 0;
    while (i < length && bytes[i] != kValueMark) ++i;
    p.formatLength = i;
    while (i < length && p.count < kMostValues) {
        const std::size_t from = ++i;
        while (i < length && bytes[i] != kValueMark) ++i;
        p.from[p.count] = from;
        p.length[p.count++] = i - from;
    }
    return p;
}

// walks a format of 8- or 16-bit characters: character(c) for its own ones, value(k) where %(k+1) stands. A number without a value (a wrong
// translation, which the checks refuse) shows as it is written.
template <typename Unit, typename Character, typename Value>
inline void expand(const Unit* format, std::size_t length, std::size_t count, Character&& character, Value&& value) {
    for (std::size_t i = 0; i < length; ++i) {
        const unsigned digit = format[i] == Unit('%') && i + 1 < length ? static_cast<unsigned>(format[i + 1]) - '1' : kMostValues;
        if (digit < count) { value(static_cast<std::size_t>(digit)); ++i; }
        else character(format[i]);
    }
}

// the text in English with its values, for the log
inline std::string inEnglish(const std::string& s) {
    const Pieces p = piecesOf(s.data(), s.size());
    std::string out;
    expand(s.data(), p.formatLength, p.count, [&](char c) { out += c; },
           [&](std::size_t k) { for (const char c : s.substr(p.from[k], p.length[k])) out += c == kBarInValue ? '|' : c; });
    return out;
}

}  // namespace text
#endif
