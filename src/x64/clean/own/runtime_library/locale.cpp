// locale.cpp - the tables of letters: which one a call works with, the table for a multibyte code page (_setmbcp), and the two questions to Windows
// (LCMapString, GetStringType) that take narrow text and go through UTF-16.
#include "own/runtime_library/library.h"
#include <algorithm>

namespace runtime_library {
namespace { MultibyteTable* updateMultibyte(); }

// BF7E24
void LocaleOfCall::take(const void* wanted) {
    marked = 0;
    if (wanted) {                                                  // a _locale_t is the same two pointers
        const u32* tables = static_cast<const u32*>(wanted);
        locale.address = tables[0];
        multibyte.address = tables[1];
        return;
    }
    setRef(thread, threadData());
    const auto follows = [this] { return !(thread->ownLocale & *state::localeStatus); };     // the thread has no locale of its own
    locale = thread->locale;
    multibyte = thread->multibyte;
    if (locale.address != state::locale->address && follows()) locale.address = library(fn::crt::updateThreadLocale);
    if (multibyte.address != state::multibyte->address && follows()) setRef(multibyte, updateMultibyte());
    if (thread->ownLocale & 2) return;
    thread->ownLocale |= 2;                                        // nobody changes the tables until the call is over
    marked = 1;
}

namespace {
constexpr u32 kTableLetters = 256;
LocaleOfCall* takeLocale(LocaleOfCall* self, const void* wanted) { self->take(wanted); return self; }

bool isFirst(const MultibyteTable* table) { return table == &*state::firstMultibyte; }
void dropTable(Ref<MultibyteTable> table) { if (!system(var::imports::interlockedDecrement, {table}) && !isFirst(table.get())) release(table.get()); }
void useTable(Ref<MultibyteTable> table) { system(var::imports::interlockedIncrement, {table}); }

// C0CC02
// __updatetmbcinfo: the thread takes the table that is valid for the program now
MultibyteTable* updateMultibyte() {
    ThreadData* data = threadData();
    const bool keepsItsOwn = (data->ownLocale & *state::localeStatus) && data->locale;
    MultibyteTable* table = keepsItsOwn ? data->multibyte.get() : whileLocked(kLockMultibyte, [data] {
        const Ref<MultibyteTable> old = data->multibyte, current = *state::multibyte;
        if (old.address != current.address) {
            if (old) dropTable(old);
            data->multibyte = *state::multibyte;
            useTable(data->multibyte);
        }
        return data->multibyte.get();
    });
    constexpr s32 kNoLocale = 32;                                  // _RT_LOCALE
    if (!table) library(fn::crt::exitWithMessage, {kNoLocale});
    return table;
}

// C0CCA6
// getSystemCP: the special numbers of _setmbcp
s32 realCodePage(s32 codePage) {
    enum : s32 { kOem = -2, kAnsi_ = -3, kOfLocale = -4 };
    const WithLocale locale(nullptr);
    s32& asked = *state::systemCodePageAsked;
    asked = codePage == kOem || codePage == kAnsi_ || codePage == kOfLocale;
    switch (codePage) {
    case kOem: return system<s32>(var::imports::getOemCodePage);
    case kAnsi_: return system<s32>(var::imports::getAnsiCodePage);
    case kOfLocale: return static_cast<s32>(locale.locale->codePage);
    default: return codePage;
    }
}

void realCodePageEntry(Cpu& c) { c.eax = static_cast<u32>(realCodePage(static_cast<s32>(c.esi))); c.esp += 4; }      // the number comes in esi

struct CodePageInfo { u32 longest; u8 unknown4[2]; u8 leads[12]; u8 unknown18[2]; };      // CPINFO; leads: first and last byte of each range, ends with 0
static_assert(sizeof(CodePageInfo) == 20);
bool ask(u32 codePage, CodePageInfo& info) { return system(var::imports::getCodePageInfo, {codePage, &info}) != 0; }

struct CodePageRecord { u32 codePage; u16 wideRanges[6]; u8 ranges[4][8]; };              // code_page_info
static_assert(sizeof(CodePageRecord) == 48);
constexpr u32 kKnownPages = 5;

// C0C9F4
u32 localeOfCodePage(u32 codePage) {
    switch (codePage) {
    case 932: return 1041;                                         // Japanese
    case 936: return 2052;                                         // Chinese, simplified
    case 949: return 1042;                                         // Korean
    case 950: return 1028;                                         // Chinese, traditional
    default: return 0;
    }
}

// C0CA23
void setPlain(MultibyteTable& t) {
    const MultibyteTable& first = *state::firstMultibyte;
    t.codePage = 0; t.isMultibyte = 0; t.locale = 0;
    std::memset(t.wideRanges, 0, sizeof t.wideRanges);
    std::memcpy(t.kinds, first.kinds, sizeof t.kinds);
    std::memcpy(t.otherCase, first.otherCase, sizeof t.otherCase);
}

s32 mapNarrow(const LocaleOfCall& locale, u32 language, u32 flags, const char* from, s32 count, char* to, s32 room, u32 codePage, s32 strict);
s32 kindsOfNarrow(const LocaleOfCall& locale, u32 type, const char* from, s32 count, u16* kinds, u32 codePage, u32 language, s32 strict);
enum MapFlag : u32 { kToLower = 256, kToUpper = 512, kSortKey = 1024 };                   // LCMapString
constexpr u32 kKindsOfLetters = 1;                                 // CT_CTYPE1
constexpr u16 kWideUpper = 1, kWideLower = 2;                      // C1_UPPER, C1_LOWER

// C0CA78
// setSBUpLow: letters and their other case for the single bytes of the code page
void setCases(MultibyteTable& t) {
    CodePageInfo info;
    const auto set = [&t](u32 c, u8 kind, u32 other) { t.kindOf(c) |= kind; t.otherCase[c] = static_cast<u8>(other); };
    if (!ask(t.codePage, info)) {
        for (u32 c = 0; c < kTableLetters; ++c) {
            if (c >= 'A' && c <= 'Z') set(c, MultibyteTable::kUpper, c + ('a' - 'A'));
            else if (c >= 'a' && c <= 'z') set(c, MultibyteTable::kLower, c - ('a' - 'A'));
            else t.otherCase[c] = 0;
        }
        return;
    }
    char letters[kTableLetters], lower[kTableLetters], upper[kTableLetters];
    u16 kinds[kTableLetters];
    for (u32 c = 0; c < kTableLetters; ++c) letters[c] = static_cast<char>(c);
    letters[0] = ' ';
    for (const u8* lead = info.leads; *lead; lead += 2) for (u32 c = lead[0]; c <= lead[1]; ++c) letters[c] = ' ';     // half a character is no letter
    { const WithLocale l(nullptr); kindsOfNarrow(l, kKindsOfLetters, letters, kTableLetters, kinds, t.codePage, t.locale, 0); }
    { const WithLocale l(nullptr); mapNarrow(l, t.locale, kToLower, letters, kTableLetters, lower, kTableLetters, t.codePage, 0); }
    { const WithLocale l(nullptr); mapNarrow(l, t.locale, kToUpper, letters, kTableLetters, upper, kTableLetters, t.codePage, 0); }
    for (u32 c = 0; c < kTableLetters; ++c) {
        if (kinds[c] & kWideUpper) set(c, MultibyteTable::kUpper, static_cast<u8>(lower[c]));
        else if (kinds[c] & kWideLower) set(c, MultibyteTable::kLower, static_cast<u8>(upper[c]));
        else t.otherCase[c] = 0;
    }
}
void setCasesEntry(Cpu& c) { const Cpu before = c; setCases(*resultOf<MultibyteTable*>(c.esi)); c = before; c.esp += 4; }      // the table comes in esi

// C0CD20
// _setmbcp_nolock: fills the table; -1 = Windows does not know the code page
s32 fillTable(s32 wanted, MultibyteTable* t) {
    enum : u32 { kUtf7Page = 65000, kUtf8Page = 65001 };
    const u32 codePage = static_cast<u32>(realCodePage(wanted));
    if (!codePage) { setPlain(*t); return 0; }
    const CodePageRecord* records = resultOf<const CodePageRecord*>(var::crt::codePageRecords);
    const CodePageRecord* known = std::find_if(records, records + kKnownPages, [codePage](const CodePageRecord& r) { return r.codePage == codePage; });
    if (known != records + kKnownPages) {
        std::memset(t->kinds, 0, sizeof t->kinds);
        for (u32 kind = 0; kind < std::size(known->ranges); ++kind)
            for (const u8* r = known->ranges[kind]; r[0] && r[1]; r += 2)
                for (u32 c = r[0]; c <= r[1]; ++c) t->kindOf(c) |= (*state::rangeKinds)[kind];
        t->codePage = codePage;
        t->isMultibyte = 1;
        t->locale = localeOfCodePage(codePage);
        std::memcpy(t->wideRanges, known->wideRanges, sizeof t->wideRanges);
        setCases(*t);
        return 0;
    }
    if (codePage == kUtf7Page || codePage == kUtf8Page || !system(var::imports::isValidCodePage, {codePage & 0xFFFF})) return -1;
    CodePageInfo info;
    if (!ask(codePage, info)) {
        if (!*state::systemCodePageAsked) return -1;
        setPlain(*t);
        return 0;
    }
    std::memset(t->kinds, 0, sizeof t->kinds);
    t->codePage = codePage;
    t->locale = 0;
    t->isMultibyte = info.longest > 1;
    if (t->isMultibyte) {
        for (const u8* r = info.leads; r[0] && r[1]; r += 2) for (u32 c = r[0]; c <= r[1]; ++c) t->kindOf(c) |= MultibyteTable::kLeadByte;
        for (u32 c = 1; c < 255; ++c) t->kindOf(c) |= MultibyteTable::kUnknown8;
        t->locale = localeOfCodePage(codePage);
    }
    std::memset(t->wideRanges, 0, sizeof t->wideRanges);
    setCases(*t);
    return 0;
}

// ---- a text between two calls of Windows: short ones on our stack, long ones from the heap
template <class Letter> class ShortText {
    static constexpr u32 kHeader = 8, kOnStack = 1024;             // as the exe (_malloca)
    Letter here[kOnStack / sizeof(Letter)];
    void* heap = nullptr;
public:
    Letter* text = nullptr;
    explicit ShortText(s32 length) {
        if (length <= 0 || static_cast<u32>(length) > (~31u) / sizeof(Letter)) return;
        const u32 bytes = static_cast<u32>(length * sizeof(Letter)) + kHeader;
        if (bytes <= kOnStack) { text = here; return; }
        heap = allocate(bytes);
        if (heap) text = static_cast<Letter*>(heap) + kHeader / sizeof(Letter);
    }
    ~ShortText() { if (heap) release(heap); }
    ShortText(const ShortText&) = delete;
};
using WideText = ShortText<u16>;

s32 widen(u32 codePage, s32 strict, const char* from, s32 count, u16* to, s32 room) {
    constexpr u32 kComposed = 1, kRefuseBad = 8;                   // MB_PRECOMPOSED, MB_ERR_INVALID_CHARS
    return system<s32>(var::import::kernel32_MultiByteToWideChar, {codePage, kComposed | (strict ? kRefuseBad : 0), from, count, to, room});
}
char* convert(u32 fromPage, u32 toPage, const char* from, s32* count, char* to, s32 room) {
    return library<char*>(fn::crt::convertCodePage, {fromPage, toPage, from, count, to, room});     // to 0: it gives a new text
}

// which functions Windows has: tried once with an empty text
enum Way : s32 { kNotTried = 0, kWide = 1, kNarrow = 2 };
template <class F> bool usesWide(s32& way, F tryWide) {
    constexpr u32 kNotImplemented = 120;                           // ERROR_CALL_NOT_IMPLEMENTED
    if (way == kNotTried) {
        if (tryWide()) way = kWide; else if (lastError() == kNotImplemented) way = kNarrow;
    }
    return way == kWide;
}

s32 mapThroughWide(u32 language, u32 flags, const char* from, s32 count, char* to, s32 room, u32 codePage, s32 strict) {
    const s32 length = widen(codePage, strict, from, count, nullptr, 0);
    if (!length) return 0;
    const WideText wide(length);
    if (!wide.text || !widen(codePage, 0, from, count, wide.text, length)) return 0;
    const auto map = [&](void* out, s32 outRoom) { return system<s32>(var::imports::mapStringWide, {language, flags, wide.text, length, out, outRoom}); };
    const s32 mapped = map(nullptr, 0);
    if (!mapped) return 0;
    if (flags & kSortKey) {                                        // bytes, not letters
        if (room && mapped <= room) map(to, room);
        return mapped;
    }
    const WideText result(mapped);
    if (!result.text || !map(result.text, mapped)) return mapped;
    return system<s32>(var::import::kernel32_WideCharToMultiByte, {codePage, 0, result.text, mapped, room ? to : nullptr, room, 0, 0});
}

// Windows without the wide functions (Windows 95, 98): through the code page of the language
s32 mapThroughAnsi(u32 language, u32 flags, const char* from, s32 count, char* to, s32 room, u32 codePage) {
    const auto map = [&](const char* text, char* out, s32 outRoom) { return system<s32>(var::imports::mapStringAnsi, {language, flags, text, count, out, outRoom}); };
    const u32 ansi = library(fn::crt::codePageOfLocale, {language});
    if (ansi == ~0u) return 0;
    if (ansi == codePage) return map(from, to, room);
    char* converted = convert(codePage, ansi, from, &count, nullptr, 0);
    if (!converted) return 0;
    s32 result = 0;
    char* made = nullptr;
    s32 mapped = map(converted, nullptr, 0);
    if (const ShortText<char> letters(mapped); letters.text) {
        std::memset(letters.text, 0, static_cast<u32>(mapped));
        mapped = map(converted, letters.text, mapped);
        if (mapped) {
            made = convert(ansi, codePage, letters.text, &mapped, to, room);
            result = made ? mapped : 0;
        }
    }
    release(converted);
    if (made && made != to) release(made);
    return result;
}

// C03F8F
s32 mapNarrow(const LocaleOfCall& locale, u32 language, u32 flags, const char* from, s32 count, char* to, s32 room, u32 codePage, s32 strict) {
    const bool wide = usesWide(*state::mapStringWay, [] {
        return system<s32>(var::imports::mapStringWide, {0, static_cast<u32>(kToLower), var::crt::textEmptyWide, 1, 0, 0}) != 0;
    });
    if (count > 0) {                                               // up to the terminator, with it
        const char* end = static_cast<const char*>(std::memchr(from, 0, static_cast<size_t>(count)));
        if (end) count = static_cast<s32>(end - from) + 1;
    }
    if (!codePage) codePage = locale.locale->codePage;
    if (wide) return mapThroughWide(language, flags, from, count, to, room, codePage, strict);
    if (!language) language = locale.locale->letters;
    return mapThroughAnsi(language, flags, from, count, to, room, codePage);
}

// C205D5
s32 kindsOfNarrow(const LocaleOfCall& locale, u32 type, const char* from, s32 count, u16* kinds, u32 codePage, u32 language, s32 strict) {
    const bool wide = usesWide(*state::stringTypeWay, [] {
        u16 kind[2];
        return system<s32>(var::imports::getStringTypeWide, {1, var::crt::textEmptyWide, 1, &kind}) != 0;
    });
    if (!codePage) codePage = locale.locale->codePage;
    if (wide) {
        const s32 length = widen(codePage, strict, from, count, nullptr, 0);
        if (!length) return 0;
        const WideText text(length);
        if (!text.text) return 0;
        std::memset(text.text, 0, static_cast<size_t>(length) * 2);
        const s32 letters = widen(codePage, 0, from, count, text.text, length);
        return letters ? system<s32>(var::imports::getStringTypeWide, {type, text.text, letters, kinds}) : 0;
    }
    if (!language) language = locale.locale->letters;
    const u32 ansi = library(fn::crt::codePageOfLocale, {language});
    if (ansi == ~0u) return 0;
    char* converted = nullptr;
    if (ansi != codePage) {
        converted = convert(codePage, ansi, from, &count, nullptr, 0);
        if (!converted) return 0;
        from = converted;
    }
    const s32 result = system<s32>(var::imports::getStringTypeAnsi, {language, type, from, count, kinds});
    if (converted) release(converted);
    return result;
}
// the exe hands the locale of the call over in ecx, the words lie on the stack and the caller takes them away
void mapNarrowEntry(Cpu& c) {
    const u32 entry = c.esp;
    struct Given { u32 back, language, flags, from; s32 count; u32 to; s32 room; u32 codePage; s32 strict; };
    const Given& g = onStack<const Given>(entry);
    c.eax = static_cast<u32>(mapNarrow(*resultOf<LocaleOfCall*>(c.ecx), g.language, g.flags, resultOf<const char*>(g.from), g.count, resultOf<char*>(g.to), g.room, g.codePage, g.strict));
    c.esp = entry + 4;
}
void kindsOfNarrowEntry(Cpu& c) {
    const u32 entry = c.esp;
    struct Given { u32 back, type, from; s32 count; u32 kinds, codePage, language; s32 strict; };
    const Given& g = onStack<const Given>(entry);
    c.eax = static_cast<u32>(kindsOfNarrow(*resultOf<LocaleOfCall*>(c.ecx), g.type, resultOf<const char*>(g.from), g.count, resultOf<u16*>(g.kinds), g.codePage, g.language, g.strict));
    c.esp = entry + 4;
}

// C04331
// __crtLCMapStringA
s32 mapNarrowOf(const void* wanted, u32 language, u32 flags, const char* from, s32 count, char* to, s32 room, u32 codePage, s32 strict) {
    return mapNarrow(WithLocale(wanted), language, flags, from, count, to, room, codePage, strict);
}
// C2078D
// __crtGetStringTypeA
s32 kindsOfNarrowOf(const void* wanted, u32 type, const char* from, s32 count, u16* kinds, u32 codePage, u32 language, s32 strict) {
    return kindsOfNarrow(WithLocale(wanted), type, from, count, kinds, codePage, language, strict);
}

// C0F465
// x_ismbbtype_l: is c of these kinds, by the table of the code page or that of the locale
s32 isKind(const void* wanted, u32 letter, u32 kinds, u32 multibyteKinds) {
    const WithLocale locale(wanted);
    const u32 c = letter & 255;
    return (locale.multibyte->kindOf(c) & multibyteKinds & 255) || (kinds && (locale.locale->kinds[c] & kinds));
}
// C0F623
s32 isLeadByte(u32 letter) { return isKind(nullptr, letter, 0, MultibyteTable::kLeadByte); }
}  // namespace

// C0CF35
s32 useMultibyteCodePage(s32 wanted) {
    ThreadData* data = threadData();
    updateMultibyte();
    const MultibyteTable* old = data->multibyte.get();
    const s32 codePage = realCodePage(wanted);
    if (static_cast<u32>(codePage) == old->codePage) return 0;
    MultibyteTable* fresh = static_cast<MultibyteTable*>(allocateWaiting(sizeof(MultibyteTable)));
    if (!fresh) return -1;
    *fresh = *data->multibyte.get();
    fresh->users = 0;
    const s32 result = fillTable(codePage, fresh);
    if (result == -1) {
        if (!isFirst(fresh)) release(fresh);
        errorNumber() = kInvalid;
    }
    if (result != 0) return result;
    dropTable(data->multibyte);
    setRef(data->multibyte, fresh);
    useTable(data->multibyte);
    if ((data->ownLocale & 2) || (*state::localeStatus & 1)) return 0;
    whileLocked(kLockMultibyte, [fresh] {                          // the table of the program, too
        state::Multibyte& program = *state::multibyteOfProgram;
        program.codePage = fresh->codePage;
        program.isMultibyte = fresh->isMultibyte;
        program.locale = fresh->locale;
        constexpr u32 kKeptRanges = 5;                             // the exe leaves the sixth out
        std::memcpy(program.wideRanges, fresh->wideRanges, kKeptRanges * sizeof(u16));
        std::memcpy(*state::multibyteKinds, fresh->kinds, sizeof fresh->kinds);
        std::memcpy(*state::multibyteOtherCase, fresh->otherCase, sizeof fresh->otherCase);
        Ref<MultibyteTable>& current = *state::multibyte;
        dropTable(current);
        setRef(current, fresh);
        useTable(current);
    });
    return 0;
}

// C0D0CF
s32 startMultibyte() {
    constexpr s32 kAnsiCodePage = -3;
    s32& started = *state::multibyteStarted;
    if (!started) { useMultibyteCodePage(kAnsiCodePage); started = 1; }
    return 0;
}

namespace {
x32::Rep rows[] = {
    {0xBF7E24, "runtime_locale", "takeLocale", GAME_MEMBER(takeLocale)},
    {0xC0CC02, "runtime_locale", "updateMultibyte", GAME_CDECL(updateMultibyte)},
    {0xC0CCA6, "runtime_locale", "realCodePage", realCodePageEntry},
    {0xC0CA78, "runtime_locale", "setCases", setCasesEntry},
    {0xC0CD20, "runtime_locale", "fillTable", GAME_CDECL(fillTable)},
    {0xC0CF35, "runtime_locale", "useMultibyteCodePage", GAME_CDECL(useMultibyteCodePage)},
    {0xC0D0CF, "runtime_locale", "startMultibyte", GAME_CDECL(startMultibyte)},
    {0xC03F8F, "runtime_locale", "mapNarrow", mapNarrowEntry},
    {0xC04331, "runtime_locale", "mapNarrowOf", GAME_CDECL(mapNarrowOf)},
    {0xC205D5, "runtime_locale", "kindsOfNarrow", kindsOfNarrowEntry},
    {0xC2078D, "runtime_locale", "kindsOfNarrowOf", GAME_CDECL(kindsOfNarrowOf)},
    {0xC0F465, "runtime_locale", "isKind", GAME_CDECL(isKind)},
    {0xC0F623, "runtime_locale", "isLeadByte", GAME_CDECL(isLeadByte)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
