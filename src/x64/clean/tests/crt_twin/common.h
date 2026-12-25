// common.h - the state the library is in after its start, for the cases: thread slots, data per thread, locks, locales, file numbers, streams.
#pragma once
#include "world.h"
#include "own/exe/addresses.h"
namespace crt_twin {
namespace fn = ::game::exe::fn; namespace var = ::game::exe::var;
inline u32& word(u32 at) { return m32(at); }
inline const Function kStartThreads{0xC053DC, "startThreads"};
inline void startLibrary(bool startsAlways = true) {                                          // _mtinit, by both sides, too
    windows.fibers = chance(0.7); windows.encodes = chance(0.3); word(var::crt::processHeap) = 0x4EA9;
    if (startsAlways) compare(kStartThreads, {});
}
// a _locale_t: page 0 the "C" locale, 1252 one with letters, 932 with characters of two bytes. Gives the place of the pair of tables
inline u32 locale(u32 page) {
    const u32 table = arena(0xD8), multibyte = arena(544), pair = arena(8), lower = arena(256), upper = arena(256), kinds = arena(520);
    std::memcpy(&m8(table), &m8(var::crt::firstLocaleTable), 0xD8); std::memcpy(&m8(multibyte), &m8(var::crt::firstMultibyteTable), 544);
    if (page) {
        for (u32 c = 0; c < 256; ++c) {
            const bool big = (c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE), small = (c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE);
            m8(lower + c) = static_cast<u8>(big ? c + 32 : c); m8(upper + c) = static_cast<u8>(small ? c - 32 : c); m16(kinds + 2 + 2 * c) = static_cast<u16>((big ? 0x101 : 0) | (small ? 0x102 : 0) | (c == ' ' ? 8 : 0) | (page == 932 && c >= 0x81 && c <= 0x9F ? 0x8000 : 0));
        }
        word(table + 4) = page; word(table + 8) = page; word(table + 0x10) = page == 932 ? 1041 : 1033; word(table + 0x14) = page == 932 ? 1041 : 1033; word(table + 0xAC) = page == 932 ? 2 : 1;
        word(table + 0xC8) = kinds + 2; word(table + 0xCC) = lower; word(table + 0xD0) = upper;
    }
    word(multibyte) = 9; word(multibyte + 4) = page;
    if (page == 932) {
        word(multibyte + 8) = 1; word(multibyte + 12) = 1041;
        for (u32 c = 0; c < 256; ++c) m8(multibyte + 29 + c) = static_cast<u8>((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC) ? 4 : 0);
    }
    word(pair) = table; word(pair + 4) = multibyte; return pair;
}
// what a call gets for its locale: 0 (the thread, which has that one or the first) or the pair
inline u32 anyLocale() {
    const u32 pair = locale(oneOf<u32>({0, 1252, 932})); if (chance(0.5)) return pair;
    const u32 data = compare({0xC0522E, "threadData"}, {});
    if (chance(0.8)) { word(data + 0x6C) = word(pair); word(data + 0x68) = word(pair + 4); word(data + 0x70) = oneOf<u32>({2, 3, 0xFFFFFFFF, 1}); word(var::crt::localeStatus) = 0xFFFFFFFF; }
    return 0;
}
inline std::string letters(u32 most, const char* from) { std::string s; const u32 n = number(most + 1), all = static_cast<u32>(std::strlen(from)); for (u32 i = 0; i < n; ++i) s += from[number(all)]; return s; }
}  // namespace crt_twin
