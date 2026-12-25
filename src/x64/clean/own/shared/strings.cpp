// strings.cpp - the functions of the game's string, and the length of its wide string. Both are the same thing: a length and a block of the pool of small
// blocks that holds length + 1 characters (one byte or two each), the last one 0; an empty text has no block.
#include "containers.h"
#include "string_value.h"
#include "wide_string.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include <charconv>
#include <climits>
#include <cmath>
#include <cstdio>
#include <climits>
#include <cstdlib>

namespace game {
namespace {
template <class Character> u32 textBytes(s32 length) { return (static_cast<u32>(length) + 1) * static_cast<u32>(sizeof(Character)); }      // with the 0 at the end

// Some 10,000 calls a second in a battle. New characters are not set, only the 0 behind them. The new block is taken before the old one goes back, so the two never share memory.
// Length -1 is asked for by some callers (one less than an empty text): the game then holds a block of no bytes and writes the 0 in front of it. So do we, the
// text is told apart from an empty one by its length.
// Safe where the exe was not: any other length below 0 makes the text empty; the exe asked the heap for 2 to 4 GB, got nothing and ended.
template <class Character> void resizeText(s32& length, Ref<Character>& characters, s32 newLength, bool keepText) {
    if (newLength == length) return;                                      // the exe compares first: an unchanged (even broken) length stays as it is
    if (newLength == 0 || newLength < -1) {
        if (characters) poolRelease(characters.get(), textBytes<Character>(length));
        characters.address = 0;
        length = 0;
        return;
    }
    auto* const block = static_cast<Character*>(poolAllocate(textBytes<Character>(newLength)));
    if (characters) {
        // the smaller length without a sign, as the exe: an old length of -1 keeps newLength characters, not 4 GB
        if (keepText) std::memcpy(block, characters.get(), std::min(static_cast<u32>(length), static_cast<u32>(newLength)) * sizeof(Character));
        poolRelease(characters.get(), textBytes<Character>(length));
    }
    setRef(characters, block);
    length = newLength;
    block[newLength] = 0;
}
}  // namespace

void String::resize(s32 newLength, bool keepText) { resizeText(length, characters, newLength, keepText); }
void WideString::resize(s32 newLength, bool keepText) { resizeText(length, characters, newLength, keepText); }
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
    if (from.empty() || length < 0 || from.size() > size_t(INT_MAX - length)) return;
    assign(string_value::join(view(), from));
}
void String::appendNumber(s32 value) { append(NumberText(value)); }
void String::appendNumber(float value) { append(NumberText(value)); }
void String::erase(s32 at, s32 count) {
    if (at < 0 || at >= length || !count) return;
    const u32 end = static_cast<u32>(at) + static_cast<u32>(count);
    if (end > static_cast<u32>(length)) count = length - at;
    if (count < 0) {
        // A wrapped range grows the block. Only the old length survives the resize.
        const s32 before = length;
        if (before > INT_MAX + count) return;
        resize(before - count, true);
        std::memmove(characters.get() + at, characters.get() + end, size_t(before - at));
        return;
    }
    std::memmove(characters.get() + at, characters.get() + at + count, static_cast<size_t>(length - at - count));
    resize(length - count, true);
}

int compareNames(const char* a, const char* b) { return _stricmp(a, b); }

NumberText::NumberText(s32 value) {
    char* end = std::to_chars(text, text + sizeof text, value).ptr;
    *end = 0;
    length = static_cast<s32>(end - text);
}
NumberText::NumberText(u32 value) {
    char* end = std::to_chars(text, text + sizeof text, value).ptr;
    *end = 0;
    length = static_cast<s32>(end - text);
}
// "%f" as the game's old runtime prints it: 17 digits, then zeros; the middle between two texts goes away from zero (today's runtimes take the even digit)
NumberText::NumberText(float value) {
    constexpr int kDigits = 17, kBehindPoint = 6;
    char all[32];
    if (!std::isfinite(value)) {
        length = std::snprintf(text, sizeof text, "%f", static_cast<double>(value));
        return;
    }
    all[0] = std::signbit(value) ? '-' : '+';
    std::to_chars(all + 1, all + sizeof all, std::fabs(static_cast<double>(value)),
                  std::chars_format::scientific, kDigits - 1);
    char digits[kDigits + 2] = "0";                                       // a 0 in front takes the carry
    digits[1] = all[1];
    std::memcpy(digits + 2, all + 3, kDigits - 1);
    // Every finite float has a two-digit decimal exponent.
    const char* exp = all + kDigits + 3;
    const int magnitude = 10 * (exp[1] - '0') + (exp[2] - '0');
    const int whole = 2 + (*exp == '-' ? -magnitude : magnitude);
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

// the game often hands a text that may be missing
std::string_view viewOf(const char* text) { return text ? std::string_view(text) : std::string_view(); }

String* initialize(String* s) { s->construct(); return s; }
const char* textOf(String* s) { return s->text(); }
void resize(String* s, s32 length, bool keepText) { s->resize(length, keepText); }
void resizeWide(WideString* text, s32 length, bool keepText) { text->resize(length, keepText); }
void destroy(String* s) { s->destroy(); }
String* assignText(String* s, const char* from) { s->assign(viewOf(from)); return s; }
String* assignString(String* s, const String* from) { s->assign(*from); return s; }
String* constructText(String* s, const char* from) { s->construct(viewOf(from)); return s; }
String* constructCopy(String* s, const String* from) { s->construct(*from); return s; }
String* constructInteger(String* s, s32 value) { s->construct(NumberText(value)); return s; }
String* constructUnsigned(String* s, u32 value) { s->construct(NumberText(value)); return s; }
String* constructFloat(String* s, float value) { s->construct(NumberText(value)); return s; }
String* constructWide(String* s, const u16* from) {                       // only the low byte of each character
    s->construct();
    // Count whole words, but stop copying at the first zero low byte.
    if (!from) return s;
    s32 copied = 0;
    while (static_cast<char>(from[copied])) ++copied;
    s32 length = copied;
    while (from[length]) ++length;
    s->resize(length, false);
    char* to = s->characters.get();
    for (s32 i = 0; i < copied; ++i) to[i] = static_cast<char>(from[i]);
    if (copied < length) to[copied] = 0;
    return s;
}
void append(String* s, const String* more) { s->append(more->view()); }
void appendInteger(String* s, s32 value) { s->appendNumber(value); }
void appendFloat(String* s, float value) { s->appendNumber(value); }
void erase(String* s, s32 at, s32 count) { s->erase(at, count); }

// out = s + more. Step by step as the game: out is emptied first, and more is read again after the larger block is there, so out may be s ("" + more) or more (s + s)
String* concat(const String* s, String* out, const String* more) {
    out->construct(*s);
    const s32 before = out->length, added = more->length;
    if (added > 0) {
        out->resize(before + added, true);
        std::memcpy(out->characters.get() + before, more->characters.get(), static_cast<u32>(added));
    }
    return out;
}
String* concatInteger(String* s, String* out, s32 value) {
    out->construct(string_value::join(s->view(), NumberText(value)));
    return out;
}
String* concatFloat(String* s, String* out, float value) {
    out->construct(string_value::join(s->view(), NumberText(value)));
    return out;
}
String* concatPrefix(String* out, const char* prefix, const String* more) {
    const OwnedString left(viewOf(prefix));
    return concat(&left, out, more);
}
// count characters from the place at on, fewer when s ends before. A place in front of the text takes its characters off the count.
// The end is worked out without a sign: count -1 from place 0 is the whole text (callers pass "where the last dot stands", -1 = there is none).
// A 0 inside the text ends the part, zeros fill it up (strncpy).
// Safe where the exe was not: a count below 0 in the middle of the text gives an empty one; the exe filled 4 GB with zeros and ended.
String* substring(const String* s, String* out, s32 at, s32 count) {
    const u32 size = static_cast<u32>(s->length), first = at < 0 ? 0 : static_cast<u32>(at);
    u32 taken = static_cast<u32>(count) + (at < 0 ? static_cast<u32>(at) : 0);
    if (s->characters && first < size && first + taken > size) taken = size - first;
    if (!s->characters || first >= size || static_cast<s32>(taken) <= 0) {
        out->construct();
        return out;
    }
    OwnedString part;                                                     // out may be s: it is emptied only now
    part.resize(static_cast<s32>(taken), true);
    std::strncpy(part.characters.get(), s->characters.get() + first, taken);
    out->construct(part);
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
bool hasAt(String* s, const String* part, u32 at) { return s->bytes().hasAt(part->text(), at); }
s32 toInteger(String* s) { return std::atol(s->text()); }

s32 findLast(String* s, const String* part, u32 from) {
    return s->bytes().findLast(part->characters ? part->view() : std::string_view{}, from);
}
s32 findLastOf(String* s, const char* set, s32 from) { return s->bytes().findLastOf(set, from); }
s32 findFirstOf(String* s, const char* set, s32 from) { return s->bytes().findFirstOf(set, from); }
void replaceCharacter(String* s, char old, char now, s32 from) { s->bytes().replace(old, now, from); }
void lowercase(String* s) { s->bytes().lowercase(); }
void trimRight(String* s, const char* set) {                              // the first character always stays
    if (!set || !*set || !s->characters || s->length <= 0) return;
    auto bytes = s->view();
    while (bytes.size() > 1 && std::strchr(set, bytes.back())) bytes.remove_suffix(1);
    s->resize(static_cast<s32>(bytes.size()), true);
}
void trimLeft(String* s, const char* set) {
    if (set && *set && s->characters)
        s->erase(0, static_cast<s32>(std::strspn(s->text(), set)));
}
void replaceParts(String* s, const String* old, const String* now, s32 most) {                                            // most 0 or below = all of them
    if (old->length <= 0 || !old->characters) return;
    const auto result = string_value::replace(s->view(), old->view(), now->view(), most);
    if (result != s->view()) s->assign(result);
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
template <class T> TextBuilder* appendFormatted(TextBuilder* b, const char* format, T value) {
    char text[64];
    const int count = std::snprintf(text, sizeof text, format, value);
    if (count <= 0 || count >= static_cast<int>(sizeof text)) return b;
    b->text.append(viewOf(text));
    return b;
}
TextBuilder* buildString(TextBuilder* b, const String* more) { b->text.append(more->view()); return b; }
TextBuilder* buildText(TextBuilder* b, const char* more) {
    b->text.append(viewOf(more));
    return b;
}
TextBuilder* buildInteger(TextBuilder* b, s32 value) { return appendFormatted(b, b->integerFormat.text(), value); }
TextBuilder* buildFloat(TextBuilder* b, float value) {
    const char* spec = b->floatFormat.text();
    double number = value;
    while ((spec = std::strchr(spec, '%')) != nullptr) {
        if (*++spec != '%') break;
        ++spec;
    }
    if (spec) {
        spec += std::strspn(spec, "-+ #0123456789");
        int places = 6;
        if (*spec == '.') {
            ++spec;
            places = 0;
            while (*spec >= '0' && *spec <= '9' && places < 64)
                places = 10 * places + (*spec++ - '0');
        }
        if ((*spec == 'f' || *spec == 'F') && places < 64) {
            // Five is odd, so scaling by 2^places detects the same exact ties as 10^places.
            double whole;
            if (std::modf(std::ldexp(std::fabs(number), places), &whole) == 0.5)
                number = std::nextafter(number, std::copysign(HUGE_VAL, number));
        }
    }
    return appendFormatted(b, b->floatFormat.text(), number);
}

constexpr auto destroyStorage = GAME_MEMBER(destroy);
x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_NativeStringHeader_InitializeEmpty), "shared_strings", "initialize", GAME_MEMBER(initialize)},
    {EXE_ROW(fn::other::BSP_NativeString_DataOrEmpty), "shared_strings", "textOf", GAME_MEMBER(textOf)},
    {EXE_ROW(fn::other::BSP_NativeString_Resize), "shared_strings", "resize", GAME_MEMBER(resize)},
    {EXE_ROW(fn::menu::resizeWide), "shared_strings", "resizeWide", GAME_MEMBER(resizeWide)},
    {EXE_ROW(fn::other::BSP_NativeString_DestroyStorage), "shared_strings", "destroy", destroyStorage},
    {EXE_ROW(fn::other::BSP_PooledString_ReleaseStorage), "lanec_shared_strings", "PooledString_ReleaseStorage", destroyStorage},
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
    {EXE_ROW(fn::text::duplicateOnHeap), "shared_strings", "duplicate", GAME_MEMBER(duplicate)},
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
extern "C" const x32::Fn k3a_0041DD40 = GAME_MEMBER(resize); extern "C" void k3_0041DD40(x32::Cpu& c) { k3a_0041DD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E350 = GAME_MEMBER(assignText); extern "C" void k3_0041E350(x32::Cpu& c) { k3a_0041E350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E870 = GAME_MEMBER(constructText); extern "C" void k3_0041E870(x32::Cpu& c) { k3a_0041E870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425850 = GAME_MEMBER(equalsText); extern "C" void k3_00425850(x32::Cpu& c) { k3a_00425850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425BD0 = GAME_MEMBER(toInteger); extern "C" void k3_00425BD0(x32::Cpu& c) { k3a_00425BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425E10 = GAME_MEMBER(append); extern "C" void k3_00425E10(x32::Cpu& c) { k3a_00425E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425F40 = GAME_MEMBER(assignString); extern "C" void k3_00425F40(x32::Cpu& c) { k3a_00425F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425F80 = GAME_MEMBER(destroyBuilder); extern "C" void k3_00425F80(x32::Cpu& c) { k3a_00425F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426060 = GAME_MEMBER(constructCopy); extern "C" void k3_00426060(x32::Cpu& c) { k3a_00426060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004261A0 = GAME_MEMBER(concat); extern "C" void k3_004261A0(x32::Cpu& c) { k3a_004261A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426500 = GAME_MEMBER(constructBuilder); extern "C" void k3_00426500(x32::Cpu& c) { k3a_00426500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00435C40 = GAME_MEMBER(equals); extern "C" void k3_00435C40(x32::Cpu& c) { k3a_00435C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438E40 = GAME_MEMBER(duplicate); extern "C" void k3_00438E40(x32::Cpu& c) { k3a_00438E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043C130 = GAME_REGISTERS(concatPrefix); extern "C" void k3_0043C130(x32::Cpu& c) { k3a_0043C130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00443D00 = GAME_STDCALL(isBefore); extern "C" void k3_00443D00(x32::Cpu& c) { k3a_00443D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00449AF0 = GAME_MEMBER(differs); extern "C" void k3_00449AF0(x32::Cpu& c) { k3a_00449AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467CF0 = GAME_MEMBER(findLast); extern "C" void k3_00467CF0(x32::Cpu& c) { k3a_00467CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00469840 = GAME_MEMBER(substring); extern "C" void k3_00469840(x32::Cpu& c) { k3a_00469840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CACA0 = GAME_MEMBER(appendInteger); extern "C" void k3_004CACA0(x32::Cpu& c) { k3a_004CACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C53E0 = GAME_MEMBER(resizeWide); extern "C" void k3_004C53E0(x32::Cpu& c) { k3a_004C53E0(c); }   // K3 direct target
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
