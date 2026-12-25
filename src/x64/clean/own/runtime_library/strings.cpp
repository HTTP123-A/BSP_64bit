// strings.cpp - text functions of the C library: safe copies, comparison without case, the parts of a path, the environment. "Characters" of the
// multibyte functions may be two bytes long (code pages of East Asia): a lead byte and what follows it.
#include "own/runtime_library/library.h"
#include <climits>

namespace runtime_library {
namespace {
// what the two copies share. count bytes at most, or kAll; gives where the copy stopped and what room was left
struct Copied { char* end; const char* rest; u32 room; u32 count; };
Copied copyBytes(char* to, u32 room, const char* from, u32 count) {
    Copied c{to, from, room, count};
    for (;;) {
        const char letter = *c.rest++;
        *c.end++ = letter;
        if (!letter || --c.room == 0) break;
        if (count != kAll && --c.count == 0) break;
    }
    return c;
}
enum class Check { kNothingToDo, kBad, kEmpty, kCopy };
Check check(const char* to, u32 room, u32 count) {
    if (!count && !to && !room) return Check::kNothingToDo;
    if (!to || !room) return Check::kBad;
    return count ? Check::kCopy : Check::kEmpty;
}
s32 emptyAndRefuse(char* to, Error error) { *to = 0; return refuse(error); }
}  // namespace

// BFDF80
s32 copyText(char* to, u32 room, const char* from, u32 count) {
    switch (check(to, room, count)) {
    case Check::kNothingToDo: return 0;
    case Check::kBad: return refuse(kInvalid);
    case Check::kEmpty: *to = 0; return 0;
    default: break;
    }
    if (!from) return emptyAndRefuse(to, kInvalid);
    const Copied c = copyBytes(to, room, from, count);
    if (!c.count) *c.end = 0;
    if (c.room) return 0;
    if (count != kAll) return emptyAndRefuse(to, kRange);
    to[room - 1] = 0;
    return kTruncated;
}

// C28559
s32 copyCharacters(char* to, u32 room, const char* from, u32 count, const void* wanted) {
    switch (check(to, room, count)) {
    case Check::kNothingToDo: return 0;
    case Check::kBad: return refuse(kInvalid);
    case Check::kEmpty: *to = 0; return 0;
    default: break;
    }
    if (!from) return emptyAndRefuse(to, kInvalid);
    const WithLocale locale(wanted);
    if (!locale.multibyte->isMultibyte) return copyText(to, room, from, count);
    // an odd number of lead bytes up to and with this place: the last one has lost its second byte
    const auto isCut = [&](const char* last) {
        const char* p = last;
        while (p >= to && locale.multibyte->isLead(static_cast<u8>(*p))) --p;
        return ((last - p) & 1) != 0;
    };
    const auto badCharacter = [](char* at) { *at = 0; errorNumber() = kBadSequence; return static_cast<s32>(kBadSequence); };
    Copied c = copyBytes(to, room, from, count);
    if (!c.count) *c.end++ = 0;
    if (c.room) return c.end - to >= 2 && isCut(c.end - 2) ? badCharacter(c.end - 2) : 0;
    if ((!*c.rest || c.count == 1) && isCut(c.end - 1)) return badCharacter(c.end - 1);
    if (count != kAll) return emptyAndRefuse(to, kRange);
    to[room > 1 && isCut(to + room - 2) ? room - 2 : room - 1] = 0;
    return kTruncated;
}

// BFAD7B
s32 compareNoCase(const char* a, const char* b, u32 count, const void* wanted) {
    if (!count) return 0;
    const WithLocale locale(wanted);
    if (!a || !b || count > INT_MAX) { refuse(kInvalid); return kNotComparable; }
    if (!locale.locale->letters) return library<s32>(fn::crt::compareAsciiNoCase, {a, b, count});
    const auto lower = [&locale](char c) { return library<s32>(fn::crt::lowerLetter, {static_cast<u8>(c), static_cast<const LocaleOfCall*>(&locale)}); };
    for (;;) {
        const s32 x = lower(*a++), y = lower(*b++);
        if (--count == 0 || !x || x != y) return x - y;
    }
}

namespace {
// CompareString through the library; 1, 2, 3 = less, equal, greater, 0 = failed
s32 collate(const LocaleOfCall& locale, u32 language, u32 codePage, const char* a, const char* b, u32 count) {
    constexpr u32 kNoCase = 4097;                                  // SORT_STRINGSORT | NORM_IGNORECASE
    const s32 order = library<s32>(fn::crt::compareStrings, {&locale, language, kNoCase, a, count, b, count, codePage});
    return order ? order - 2 : kNotComparable;
}

// C2B0FA
// _strnicoll_l
s32 collateBytes(const char* a, const char* b, u32 count, const void* wanted) {
    const WithLocale locale(wanted);
    if (!count) return 0;
    if (!a || !b || count > INT_MAX) { refuse(kInvalid); return kNotComparable; }
    if (!locale.locale->collate) return compareNoCase(a, b, count, static_cast<const LocaleOfCall*>(&locale));
    const s32 order = collate(locale, locale.locale->collate, locale.locale->collateCodePage, a, b, count);
    if (order == kNotComparable) errorNumber() = kInvalid;
    return order;
}

// C1C463
s32 collateNoCasePlain(const char* a, const char* b, u32 count) { return collateNoCase(a, b, count, nullptr); }
// C0F6BF
s32 copyCharactersPlain(char* to, u32 room, const char* from, u32 count) { return copyCharacters(to, room, from, count, nullptr); }

// C03DE0
u32 lengthOf(const char* text) { return static_cast<u32>(std::strlen(text)); }

// C0386E
// _towupper_l
u32 upperWide(u32 letterWord, const void* wanted) {
    constexpr u32 kNoLetter = 0xFFFF, kIsLower = 2, kToUpper = 512;        // WEOF, _LOWER, LCMAP_UPPERCASE
    u16 letter = static_cast<u16>(letterWord);
    if (letter == kNoLetter) return kNoLetter;
    const WithLocale locale(wanted);
    const LocaleTable& table = *locale.locale.get();
    const LocaleOfCall* tables = &locale;
    if (!table.letters) return letter >= 'a' && letter <= 'z' ? static_cast<u32>(letter - ('a' - 'A')) : letter;
    if (letter < 256) return library(fn::crt::isWideKind, {letter, kIsLower, tables}) ? table.upper[letter] : letter;
    u16 upper = 0;
    return library(fn::crt::mapWideString, {tables, table.letters, kToUpper, &letter, 1, &upper, 1, table.codePage}) ? upper : letter;
}
// C0391C
u32 upperWidePlain(u32 letter) { return upperWide(letter, nullptr); }

bool isLead(const char* p) { const WithLocale locale(nullptr); return locale.multibyte->isLead(static_cast<u8>(*p)); }

// ---- _splitpath
struct Part {                                                      // a place for one part of the path; both null = not wanted
    char* to; u32 room;
    bool isConsistent() const { return (to != nullptr) == (room != 0); }
    bool take(const char* from, u32 bytes) const {                 // false = no room
        if (!to) return true;
        if (room <= bytes) return false;
        copyCharacters(to, kAll, from, bytes, nullptr);
        return true;
    }
    void clear() const { if (to) *to = 0; }
};

// BF8B45
// _splitpath_s
s32 splitPathInto(const char* path, char* drive, u32 driveRoom, char* folder, u32 folderRoom, char* name, u32 nameRoom, char* ending, u32 endingRoom) {
    const Part parts[] = {{drive, driveRoom}, {folder, folderRoom}, {name, nameRoom}, {ending, endingRoom}};
    const auto& [driveOut, folderOut, nameOut, endingOut] = parts;
    const auto giveUp = [&parts](bool badArguments) -> s32 {
        for (const Part& p : parts) if (p.to && p.room) *p.to = 0;
        if (badArguments) return refuse(kInvalid);
        errorNumber() = kRange;
        return kRange;
    };
    if (!path) return giveUp(true);
    for (const Part& p : parts) if (!p.isConsistent()) return giveUp(true);
    constexpr u32 kDriveBytes = 2;                                 // "C:"
    if (path[0] && path[1] == ':') {
        if (!driveOut.take(path, kDriveBytes)) return giveUp(false);
        path += kDriveBytes;
    } else driveOut.clear();
    const char *slashEnd = nullptr, *dot = nullptr, *end = path;
    for (; *end; ++end) {
        if (isLead(end)) ++end;                                    // the second byte may look like a backslash
        else if (*end == '/' || *end == '\\') slashEnd = end + 1;
        else if (*end == '.') dot = end;
    }
    const auto bytes = [](const char* from, const char* to) { return static_cast<u32>(to - from); };
    if (slashEnd) {
        if (!folderOut.take(path, bytes(path, slashEnd))) return giveUp(false);
        path = slashEnd;
    } else folderOut.clear();
    const bool hasEnding = dot && dot >= path;
    if (!nameOut.take(path, bytes(path, hasEnding ? dot : end))) return giveUp(false);
    if (!hasEnding) endingOut.clear();
    else if (!endingOut.take(dot, bytes(dot, end))) return giveUp(false);
    return 0;
}

// BF8D35
s32 splitPath(const char* path, char* drive, char* folder, char* name, char* ending) {
    constexpr u32 kDrive = 3, kPart = 256;                         // _MAX_DRIVE, _MAX_DIR = _MAX_FNAME = _MAX_EXT
    return splitPathInto(path, drive, drive ? kDrive : 0, folder, folder ? kPart : 0, name, name ? kPart : 0, ending, ending ? kPart : 0);
}
}  // namespace

// C1C377
s32 collateNoCase(const char* a, const char* b, u32 count, const void* wanted) {
    const WithLocale locale(wanted);
    if (!count) return 0;
    if (!a || !b || count > INT_MAX) { refuse(kInvalid); return kNotComparable; }
    if (!locale.multibyte->isMultibyte) return collateBytes(a, b, count, wanted);
    return collate(locale, locale.multibyte->locale, locale.multibyte->codePage, a, b, count);
}

// C00342
char* environmentValue(const char* name) {
    if (!*state::environmentIsRead) return nullptr;     // the environment is not read yet
    Ref<Ref<char>>& lines = *state::environment;
    if (!lines && (!*state::wideEnvironment || library(fn::crt::makeNarrowEnvironment))) return nullptr;
    if (!lines || !name) return nullptr;
    const u32 length = lengthOf(name);
    for (const Ref<char>* line = lines.get(); *line; ++line) {
        char* text = line->get();
        if (lengthOf(text) > length && text[length] == '=' && collateNoCasePlain(text, name, length) == 0) return text + length + 1;
    }
    return nullptr;
}

namespace {
// C00653
// _dupenv_s: a copy of a value of the environment; bytes counts the terminator, too
s32 copyValue(u32* value, u32* bytes, const char* name) {
    if (!value) return refuse(kInvalid);
    *value = 0;
    if (bytes) *bytes = 0;
    if (!name) return refuse(kInvalid);
    const char* found = environmentValue(name);
    if (!found) return 0;
    const u32 size = lengthOf(found) + 1;
    char* copy = static_cast<char*>(allocateZeroPlain(size, 1));
    *value = word(copy);
    if (!copy) { errorNumber() = kNoMemory; return errorNumber(); }
    std::memcpy(copy, found, size);
    if (bytes) *bytes = size;
    return 0;
}
s32 copyEnvironmentValue(u32* value, u32* bytes, const char* name) { return whileLocked(kLockEnvironment, [=] { return copyValue(value, bytes, name); }); }

x32::Rep rows[] = {
    {0xBFDF80, "runtime_strings", "copyText", GAME_CDECL(copyText)},
    {0xC28559, "runtime_strings", "copyCharacters", GAME_CDECL(copyCharacters)},
    {0xC0F6BF, "runtime_strings", "copyCharactersPlain", GAME_CDECL(copyCharactersPlain)},
    {0xBFAD7B, "runtime_strings", "compareNoCase", GAME_CDECL(compareNoCase)},
    {0xC2B0FA, "runtime_strings", "collateBytes", GAME_CDECL(collateBytes)},
    {0xC1C377, "runtime_strings", "collateNoCase", GAME_CDECL(collateNoCase)},
    {0xC1C463, "runtime_strings", "collateNoCasePlain", GAME_CDECL(collateNoCasePlain)},
    {0xC03DE0, "runtime_strings", "lengthOf", GAME_CDECL(lengthOf)},
    {0xC0386E, "runtime_strings", "upperWide", GAME_CDECL(upperWide)},
    {0xC0391C, "runtime_strings", "upperWidePlain", GAME_CDECL(upperWidePlain)},
    {0xBF8B45, "runtime_strings", "splitPathInto", GAME_CDECL(splitPathInto)},
    {0xBF8D35, "runtime_strings", "splitPath", GAME_CDECL(splitPath)},
    {0xC00342, "runtime_strings", "environmentValue", GAME_CDECL(environmentValue)},
    {0xC00653, "runtime_strings", "copyEnvironmentValue", GAME_CDECL(copyEnvironmentValue)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
