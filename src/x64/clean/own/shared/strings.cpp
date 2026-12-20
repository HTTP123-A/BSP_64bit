// strings.cpp - the functions of the game's string. A string owns a block of length + 1 bytes of the small block pool.
#include "containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace game {
void String::resize(s32 newLength, bool keepText) {
    if (newLength == length) return;                                      // the exe compares first: an unchanged (even broken) length stays as it is
    newLength = std::max(newLength, 0);                                   // the game took a negative length for 4 billion
    if (newLength == 0) {
        destroy();
        construct();
        return;
    }
    char* block = static_cast<char*>(poolAllocate(static_cast<u32>(newLength) + 1));
    if (keepText && characters)                                           // the exe takes the smaller length UNSIGNED (41DDA0 cmp/jbe): an old length of -1 keeps newLength bytes, not 4 GB
        std::memcpy(block, characters.get(), std::min(static_cast<u32>(length), static_cast<u32>(newLength)));
    destroy();
    block[newLength] = 0;
    length = newLength;
    setRef(characters, block);
}
void String::assign(std::string_view from) {
    const s32 size = static_cast<s32>(from.size());
    if (characters && from.data() >= characters.get() && from.data() <= characters.get() + length) {                      // a part of this string
        std::memmove(characters.get(), from.data(), from.size());
        resize(size, true);
        return;
    }
    resize(size, false);
    if (size > 0) std::memcpy(characters.get(), from.data(), from.size());
}
void String::append(std::string_view from) {
    if (from.empty()) return;
    const s32 before = length, size = static_cast<s32>(from.size());
    const bool ownText = characters && from.data() >= characters.get() && from.data() < characters.get() + length;
    const size_t at = ownText ? static_cast<size_t>(from.data() - characters.get()) : 0;
    resize(before + size, true);
    std::memcpy(characters.get() + before, ownText ? characters.get() + at : from.data(), from.size());
}
// a number as a String, as the exe's constructors do it (4260B0 / 711370 / 43BDF0): printed into a String of its own (a pool block),
// copied into s, that String freed
static String* constructPrinted(String* s, const NumberText& number) {
    s->construct();
    const OwnedString printed{std::string_view(number)};
    s->assign(printed);
    return s;
}
void String::appendNumber(s32 value) {                                    // as 4CACA0: the number first as a String of its own (4260B0), appended, freed
    OwnedString number;
    constructPrinted(&number, NumberText(value));
    if (number.length == 0) return;
    const s32 before = length;
    resize(before + number.length, true);
    std::memcpy(characters.get() + before, number.characters.get(), static_cast<size_t>(number.length));
}
void String::appendNumber(float value) { append(NumberText(value)); }
void String::erase(s32 at, s32 count) {
    if (static_cast<u32>(at) >= static_cast<u32>(length) || count <= 0) return;
    count = std::min(count, length - at);
    std::memmove(characters.get() + at, characters.get() + at + count, static_cast<size_t>(length - at - count));
    resize(length - count, true);
}

int compareNames(const char* a, const char* b) { return _stricmp(a, b); }

NumberText::NumberText(s32 value) : length(std::snprintf(text, sizeof text, "%d", value)) {}
NumberText::NumberText(u32 value) : length(std::snprintf(text, sizeof text, "%u", value)) {}
// "%f" as the game's old runtime prints it: 17 digits, then zeros; the middle between two texts goes away from zero (today's runtimes take the even digit)
NumberText::NumberText(float value) {
    constexpr int kDigits = 17, kBehindPoint = 6;
    char all[32];
    std::snprintf(all, sizeof all, "%+.*e", kDigits - 1, static_cast<double>(value));                                      // "+1.2345678901234567e+01"
    if (!std::isfinite(value)) {
        length = std::snprintf(text, sizeof text, "%f", static_cast<double>(value));
        return;
    }
    char digits[kDigits + 2] = "0";                                       // a 0 in front takes the carry
    digits[1] = all[1];
    std::memcpy(digits + 2, all + 3, kDigits - 1);
    const int whole = std::atoi(all + kDigits + 3) + 2;                   // how many of them stand in front of the point
    const int kept = whole + kBehindPoint;
    if (kept >= 0 && kept <= kDigits && digits[kept] >= '5') {
        int i = kept - 1;
        for (; i >= 0 && digits[i] == '9'; --i) digits[i] = '0';
        if (i >= 0) ++digits[i];
    }
    const auto digit = [&](int i) { return i >= 0 && i <= kDigits && i < kept ? digits[i] : '0'; };
    char* to = text;
    if (all[0] == '-') *to++ = '-';
    const int first = whole > 1 && digit(0) == '0' ? 1 : 0;               // at least one digit in front of the point
    for (int i = std::min(first, whole - 1); i < whole; ++i) *to++ = digit(i);
    *to++ = '.';
    for (int i = whole; i < kept; ++i) *to++ = digit(i);
    *to = 0;
    length = static_cast<s32>(to - text);
}

// ---- the replaced functions
namespace {
constexpr s32 kNotFound = -1;

// the game often hands a text that may be missing
std::string_view viewOf(const char* text) { return text ? std::string_view(text) : std::string_view(); }

String* initialize(String* s) { s->construct(); return s; }
const char* textOf(String* s) { return s->text(); }
void resize(String* s, s32 length, bool keepText) { s->resize(length, keepText); }
void destroy(String* s) { s->destroy(); }
String* assignText(String* s, const char* from) { s->assign(viewOf(from)); return s; }
String* assignString(String* s, const String* from) { s->assign(from->view()); return s; }
String* constructText(String* s, const char* from) { s->construct(viewOf(from)); return s; }
String* constructCopy(String* s, const String* from) { s->construct(s == from ? std::string_view() : from->view()); return s; }
String* constructInteger(String* s, s32 value) { return constructPrinted(s, NumberText(value)); }
String* constructUnsigned(String* s, u32 value) { return constructPrinted(s, NumberText(value)); }
String* constructFloat(String* s, float value) { return constructPrinted(s, NumberText(value)); }
String* constructWide(String* s, const u16* from) {                       // only the low byte of each character
    s->construct();
    s32 length = 0;
    while (from && from[length] != 0) ++length;
    s->resize(length, false);
    for (s32 i = 0; i < length; ++i) s->characters[i] = static_cast<char>(from[i]);
    return s;
}
void append(String* s, const String* more) { s->append(more->view()); }
void appendInteger(String* s, s32 value) { s->appendNumber(value); }
void appendFloat(String* s, float value) { s->appendNumber(value); }
void erase(String* s, s32 at, s32 count) { s->erase(at, count); }

// out = raw memory of the caller, and never the string itself
String* joined(String* out, std::string_view a, std::string_view b) {
    out->construct();
    out->resize(static_cast<s32>(a.size() + b.size()), false);
    if (!a.empty()) std::memcpy(out->characters.get(), a.data(), a.size());
    if (!b.empty()) std::memcpy(out->characters.get() + a.size(), b.data(), b.size());
    return out;
}
// the result is emptied before the texts are read (6AF2DE): it may be one of them
String* concat(String* s, String* out, const String* more) { out->construct(); return joined(out, s->view(), more->view()); }
String* concatInteger(String* s, String* out, s32 value) { out->construct(); return joined(out, s->view(), NumberText(value)); }
String* concatFloat(String* s, String* out, float value) { out->construct(); return joined(out, s->view(), NumberText(value)); }
String* concatPrefix(String* out, const char* prefix, const String* more) { return joined(out, viewOf(prefix), more->view()); }
String* substring(String* s, String* out, s32 at, s32 count) {
    const std::string_view all = s->view();
    if (at < 0) {
        count += at;
        at = 0;
    }
    out->construct(static_cast<size_t>(at) < all.size() && count > 0 ? all.substr(static_cast<size_t>(at), static_cast<size_t>(count)) : std::string_view());
    return out;
}
char* duplicate(const char* from) {                                       // on the heap, for callers that keep a plain text
    if (!from) return nullptr;
    const u32 bytes = static_cast<u32>(std::strlen(from)) + 1;
    return static_cast<char*>(std::memcpy(allocate(bytes), from, bytes));
}

bool equalsText(String* s, const char* other) {                           // 425850: no text = equal to null or ""; no other = equal when empty; else stricmp
    if (!s->characters) return !other || *other == 0;
    if (!other) return s->length == 0;
    return compareNames(s->characters.get(), other) == 0;
}
bool equals(String* s, const String* other) { return sameName(*s, *other); }
bool differs(String* s, const String* other) { return compareNames(*s, *other) != 0; }
bool isBefore(const String* a, const String* b) { return compareNames(*a, *b) < 0; }
bool hasAt(String* s, const String* part, u32 at) {
    if (!s->characters || at > static_cast<u32>(s->length)) return false;
    const char* text = s->characters.get() + at;                          // up to the 0, not by length: the game has names with a 0 inside
    const char* wanted = part->text();
    while (*text && *text == *wanted) ++text, ++wanted;
    return *wanted == 0;
}
s32 toInteger(String* s) { return std::atol(s->text()); }

s32 findLast(String* s, const String* part, u32 from) {                   // place 0 is never looked at: callers search for something behind a name
    if (!s->characters || !part->characters) return kNotFound;
    // as the exe 467CF0: from the last place the part fits before min(from, length) down to 1, compared with strncmp (stops at a 0 in the text, as the game's)
    for (s32 at = static_cast<s32>(std::min(from, static_cast<u32>(s->length))) - part->length; at > 0; --at)
        if (std::strncmp(s->characters.get() + at, part->characters.get(), static_cast<size_t>(part->length)) == 0) return at;
    return kNotFound;
}
s32 findLastOf(String* s, const char* set, s32 from) {
    if (s->isEmpty() || !set || from < 0) return kNotFound;
    return static_cast<s32>(s->view().find_last_of(set, static_cast<size_t>(from)));
}
s32 findFirstOf(String* s, const char* set, s32 from) {                 // as 5B69B0
    if (!s->characters || s->isEmpty() || !set) return kNotFound;
    if (from < 0) from = 0;                                               // the exe tests the length only for a start of 0 or more
    else if (static_cast<u32>(from) > static_cast<u32>(s->length)) return kNotFound;                                         // without a sign (5B69D7 ja)
    const s32 at = from + static_cast<s32>(std::strcspn(s->characters.get() + from, set));                                     // a 0 inside the text ends the search, too
    return at == s->length ? kNotFound : at;
}
void replaceCharacter(String* s, char old, char now, s32 from) {
    for (s32 i = std::max(from, 0); s->characters && i < s->length; ++i)
        if (s->characters[i] == old) s->characters[i] = now;
}
void trimRight(String* s, const char* set) {                              // the first character always stays
    if (!set || !*set || !s->characters || s->isEmpty()) return;
    const u32 first = s->characters.address;                              // 32-bit places as the game: a broken length wraps the same way
    u32 at = first + static_cast<u32>(s->length) - 1;
    const auto isTrimmed = [set](char c) { return c == 0 || std::strchr(set, c) != nullptr; };              // strchr finds the end zero, too
    while (at > first) {
        Ref<char> here; here.address = at;
        if (!isTrimmed(*here.get())) break;
        --at;
    }
    s->resize(static_cast<s32>(at - first + 1), true);
}
void trimLeft(String* s, const char* set) {
    if (!set || s->isEmpty()) return;
    s->erase(0, static_cast<s32>(std::min(s->view().find_first_not_of(set), s->view().size())));
}
void lowercase(String* s) {
    for (s32 i = 0; s->characters && i < s->length; ++i)
        if (s->characters[i] >= 'A' && s->characters[i] <= 'Z') s->characters[i] += 'a' - 'A';
}
void replaceParts(String* s, const String* old, const String* now, s32 most) {                                            // most 0 or below = all of them
    if (old->isEmpty()) return;                                           // the game never came back from here
    for (size_t at = 0; (at = s->view().find(old->view(), at)) != std::string_view::npos;) {
        OwnedString whole;
        whole.resize(s->length - old->length + now->length, false);
        char* to = whole.characters.get();
        const std::string_view before = s->view().substr(0, at), behind = s->view().substr(at + static_cast<size_t>(old->length));
        if (to) {
            to = std::copy(before.begin(), before.end(), to);
            to = std::copy(now->view().begin(), now->view().end(), to);
            std::copy(behind.begin(), behind.end(), to);
        }
        std::swap(static_cast<String&>(whole), *s);
        at += static_cast<size_t>(now->length);
        if (--most == 0) return;
    }
}

// ---- strings inside larger objects, destroyed by functions of their own
template <int OFFSET> void destroyAt(u8* object) { reinterpret_cast<String*>(object + OFFSET)->destroy(); }
void destroyWideAt8(u8* object) {
    const String& wide = *reinterpret_cast<String*>(object + 8);          // two bytes a character
    if (wide.characters) poolRelease(wide.characters.get(), 2 * static_cast<u32>(wide.length) + 2);
}
void destroyPair(String* pair) {
    pair[1].destroy();
    pair[0].destroy();
}

// ---- text builder
TextBuilder* constructBuilder(TextBuilder* b) {
    b->text.construct();
    b->integerFormat.construct("%d");
    b->floatFormat.construct("%.3f");
    return b;
}
void destroyBuilder(TextBuilder* b) {
    b->floatFormat.destroy();
    b->integerFormat.destroy();
    b->text.destroy();
}
// as BD1BB0 / BD1D90: printed, the text (up to its first 0) made a string of its own (a pool block), appended, that string freed
template <class T> TextBuilder* appendFormatted(TextBuilder* b, const String& format, T value) {
    char text[512] = {};
    std::snprintf(text, sizeof text, format.text(), value);
    const OwnedString piece(viewOf(text));
    b->text.append(piece.view());
    return b;
}
TextBuilder* buildString(TextBuilder* b, const String* more) { b->text.append(more->view()); return b; }
TextBuilder* buildText(TextBuilder* b, const char* more) { b->text.append(viewOf(more)); return b; }
TextBuilder* buildInteger(TextBuilder* b, s32 value) { return appendFormatted(b, b->integerFormat, value); }
TextBuilder* buildFloat(TextBuilder* b, float value) { return appendFormatted(b, b->floatFormat, static_cast<double>(value)); }

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_NativeStringHeader_InitializeEmpty), "shared_strings", "initialize", GAME_MEMBER(initialize)},
    {EXE_ROW(fn::other::BSP_NativeString_DataOrEmpty), "shared_strings", "textOf", GAME_MEMBER(textOf)},
    {EXE_ROW(fn::other::BSP_NativeString_Resize), "shared_strings", "resize", GAME_MEMBER(resize)},
    {EXE_ROW(fn::other::BSP_NativeString_DestroyStorage), "shared_strings", "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::shared_strings::destroyArgument), "shared_strings", "destroyArgument", GAME_STDCALL(destroy)},
    {EXE_ROW(fn::other::BSP_NativeString_AssignCString), "shared_strings", "assignText", GAME_MEMBER(assignText)},
    {EXE_ROW(fn::other::BSP_NativeString_AssignHeader), "shared_strings", "assignString", GAME_MEMBER(assignString)},
    {EXE_ROW(fn::other::BSP_NativeString_Assign), "shared_strings", "constructText", GAME_MEMBER(constructText)},
    {EXE_ROW(fn::other::BSP_NativeString_CopyConstruct), "shared_strings", "constructCopy", GAME_MEMBER(constructCopy)},
    {EXE_ROW(fn::other::BSP_NativeString_FromInt), "shared_strings", "constructInteger", GAME_MEMBER(constructInteger)},
    {EXE_ROW(fn::other::BSP_NativeString_FromUnsigned), "shared_strings", "constructUnsigned", GAME_MEMBER(constructUnsigned)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructFromFloat), "shared_strings", "constructFloat", GAME_MEMBER(constructFloat)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructFromWideLowBytes), "shared_strings", "constructWide", GAME_MEMBER(constructWide)},
    {EXE_ROW(fn::other::BSP_NativeString_Append), "shared_strings", "append", GAME_MEMBER(append)},
    {EXE_ROW(fn::other::BSP_NativeString_AppendInt), "shared_strings", "appendInteger", GAME_MEMBER(appendInteger)},
    {EXE_ROW(fn::other::BSP_NativeString_AppendFloat), "shared_strings", "appendFloat", GAME_MEMBER(appendFloat)},
    {EXE_ROW(fn::other::BSP_NativeString_Erase_005558f0), "shared_strings", "erase", GAME_MEMBER(erase)},
    {EXE_ROW(fn::other::BSP_NativeString_Concat), "shared_strings", "concat", GAME_MEMBER(concat)},
    {EXE_ROW(fn::other::BSP_NativeString_ConcatInt), "shared_strings", "concatInteger", GAME_MEMBER(concatInteger)},
    {EXE_ROW(fn::other::BSP_NativeString_ConcatFloat), "shared_strings", "concatFloat", GAME_MEMBER(concatFloat)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructPrefixedHeader), "shared_strings", "concatPrefix", GAME_REGISTERS(concatPrefix)},
    {EXE_ROW(fn::other::BSP_NativeString_Substring), "shared_strings", "substring", GAME_MEMBER(substring)},
    {EXE_ROW(fn::other::BSP_NativeString_Duplicate), "shared_strings", "duplicate", GAME_MEMBER(duplicate)},
    {EXE_ROW(fn::nativeString::equalsCStringInsensitive), "shared_strings", "equalsText", GAME_MEMBER(equalsText)},
    {EXE_ROW(fn::menu::equalNames), "shared_strings", "equals", GAME_MEMBER(equals)},
    {EXE_ROW(fn::other::BSP_NativeString_NotEqualCaseInsensitive), "shared_strings", "differs", GAME_MEMBER(differs)},
    {EXE_ROW(fn::other::BSP_NativeString_LessCaseInsensitive), "shared_strings", "isBefore", GAME_STDCALL(isBefore)},
    {EXE_ROW(fn::other::BSP_NativeString_MatchesAtOffset), "shared_strings", "hasAt", GAME_MEMBER(hasAt)},
    {EXE_ROW(fn::other::BSP_NativeString_ToLong), "shared_strings", "toInteger", GAME_MEMBER(toInteger)},
    {EXE_ROW(fn::other::BSP_NativeString_ReverseFindHeader), "shared_strings", "findLast", GAME_MEMBER(findLast)},
    {EXE_ROW(fn::other::BSP_NativeString_ReverseFindAnyByte), "shared_strings", "findLastOf", GAME_MEMBER(findLastOf)},
    {EXE_ROW(fn::shared_strings::findFirstOf), "shared_strings", "findFirstOf", GAME_MEMBER(findFirstOf)},
    {EXE_ROW(fn::shared_strings::replaceCharacter), "shared_strings", "replaceCharacter", GAME_MEMBER(replaceCharacter)},
    {EXE_ROW(fn::other::BSP_NativeString_TrimRightSet), "shared_strings", "trimRight", GAME_MEMBER(trimRight)},
    {EXE_ROW(fn::other::BSP_NativeString_TrimLeftSet), "shared_strings", "trimLeft", GAME_MEMBER(trimLeft)},
    {EXE_ROW(fn::other::BSP_String_ReplaceSubstrings), "shared_strings", "replaceParts", GAME_MEMBER(replaceParts)},
    {EXE_ROW(fn::shared_strings::destroyAt4), "shared_strings", "destroyAt4", GAME_STDCALL(destroyAt<4>)},
    {EXE_ROW(fn::shared_strings::destroyAt8), "shared_strings", "destroyAt8", GAME_MEMBER(destroyAt<8>)},
    {EXE_ROW(fn::shared_strings::destroyArgumentAt8), "shared_strings", "destroyArgumentAt8", GAME_STDCALL(destroyAt<8>)},
    {EXE_ROW(fn::shared_strings::destroyWideAt8), "shared_strings", "destroyWideAt8", GAME_STDCALL(destroyWideAt8)},
    {EXE_ROW(fn::other::BSP_String_LowercaseAscii), "shared_strings", "lowercase", GAME_MEMBER(lowercase)},
    {EXE_ROW(fn::other::BSP_NativeStringPair_DestroyStorage_0061F210), "shared_strings", "destroyPair", GAME_MEMBER(destroyPair)},
    {EXE_ROW(fn::other::BSP_StringBuilder_ConstructFormats), "shared_strings", "constructBuilder", GAME_MEMBER(constructBuilder)},
    {EXE_ROW(fn::other::BSP_StringBuilder_Construct), "shared_strings", "constructBuilderToo", GAME_MEMBER(constructBuilder)},
    {EXE_ROW(fn::other::BSP_StringBuilder_Destroy), "shared_strings", "destroyBuilder", GAME_MEMBER(destroyBuilder)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendHeader), "shared_strings", "buildString", GAME_MEMBER(buildString)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendCString), "shared_strings", "buildText", GAME_MEMBER(buildText)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendInt), "shared_strings", "buildInteger", GAME_MEMBER(buildInteger)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendUnsignedBits), "shared_strings", "buildUnsigned", GAME_MEMBER(buildInteger)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendFloat), "shared_strings", "buildFloat", GAME_MEMBER(buildFloat)},
};
extern "C" const x32::Fn k3a_0041DD20 = GAME_MEMBER(destroy); extern "C" void k3_0041DD20(x32::Cpu& c) { k3a_0041DD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E350 = GAME_MEMBER(assignText); extern "C" void k3_0041E350(x32::Cpu& c) { k3a_0041E350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E870 = GAME_MEMBER(constructText); extern "C" void k3_0041E870(x32::Cpu& c) { k3a_0041E870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425850 = GAME_MEMBER(equalsText); extern "C" void k3_00425850(x32::Cpu& c) { k3a_00425850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425BD0 = GAME_MEMBER(toInteger); extern "C" void k3_00425BD0(x32::Cpu& c) { k3a_00425BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425E10 = GAME_MEMBER(append); extern "C" void k3_00425E10(x32::Cpu& c) { k3a_00425E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425F40 = GAME_MEMBER(assignString); extern "C" void k3_00425F40(x32::Cpu& c) { k3a_00425F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425F80 = GAME_MEMBER(destroyBuilder); extern "C" void k3_00425F80(x32::Cpu& c) { k3a_00425F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426060 = GAME_MEMBER(constructCopy); extern "C" void k3_00426060(x32::Cpu& c) { k3a_00426060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426500 = GAME_MEMBER(constructBuilder); extern "C" void k3_00426500(x32::Cpu& c) { k3a_00426500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00435C40 = GAME_MEMBER(equals); extern "C" void k3_00435C40(x32::Cpu& c) { k3a_00435C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438E40 = GAME_MEMBER(duplicate); extern "C" void k3_00438E40(x32::Cpu& c) { k3a_00438E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00443D00 = GAME_STDCALL(isBefore); extern "C" void k3_00443D00(x32::Cpu& c) { k3a_00443D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00449AF0 = GAME_MEMBER(differs); extern "C" void k3_00449AF0(x32::Cpu& c) { k3a_00449AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467CF0 = GAME_MEMBER(findLast); extern "C" void k3_00467CF0(x32::Cpu& c) { k3a_00467CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CACA0 = GAME_MEMBER(appendInteger); extern "C" void k3_004CACA0(x32::Cpu& c) { k3a_004CACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005558F0 = GAME_MEMBER(erase); extern "C" void k3_005558F0(x32::Cpu& c) { k3a_005558F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00584110 = GAME_MEMBER(trimRight); extern "C" void k3_00584110(x32::Cpu& c) { k3a_00584110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00585EB0 = GAME_MEMBER(trimLeft); extern "C" void k3_00585EB0(x32::Cpu& c) { k3a_00585EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AF2B0 = GAME_MEMBER(concatFloat); extern "C" void k3_006AF2B0(x32::Cpu& c) { k3a_006AF2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00781740 = GAME_MEMBER(appendFloat); extern "C" void k3_00781740(x32::Cpu& c) { k3a_00781740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1A20 = GAME_MEMBER(buildString); extern "C" void k3_00BD1A20(x32::Cpu& c) { k3a_00BD1A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1BB0 = GAME_MEMBER(buildInteger); extern "C" void k3_00BD1BB0(x32::Cpu& c) { k3a_00BD1BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1CA0 = GAME_MEMBER(buildInteger); extern "C" void k3_00BD1CA0(x32::Cpu& c) { k3a_00BD1CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043E9A0 = GAME_MEMBER(hasAt); extern "C" void k3_0043E9A0(x32::Cpu& c) { k3a_0043E9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BCB80 = GAME_MEMBER(findLastOf); extern "C" void k3_004BCB80(x32::Cpu& c) { k3a_004BCB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
