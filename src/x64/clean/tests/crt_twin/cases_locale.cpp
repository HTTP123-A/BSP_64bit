// cases_locale.cpp - locale.cpp: the tables a call works with, _setmbcp, LCMapString and GetStringType for narrow text.
#include "common.h"
using namespace crt_twin;
namespace {
u32 filled(u32 bytes) { const u32 at = arena(bytes); std::memset(&m8(at), 0xEE, bytes); return at; }
u32 codePage() { return oneOf<u32>({0, 437, 10001, 10001, 1252, 932, 932, 936, 949, 950, 1361, 1361, 65000, 65001, 7, static_cast<u32>(-2), static_cast<u32>(-3), static_cast<u32>(-4), 1250}); }
void fewFailures() {
    if (chance(0.15)) failNext("GetCPInfo", number(3)); if (chance(0.1)) failNext("MultiByteToWideChar", number(4)); if (chance(0.1)) failNext("GetStringTypeW", number(3));
    if (chance(0.1)) failNext("LCMapStringW", number(4)); if (chance(0.1)) failNext("memory", number(4)); if (chance(0.05)) failNext("WideCharToMultiByte", 0);
}
}
TWIN(take_locale) {
    startLibrary(); const u32 pair = anyLocale(), data = compare({0xC0522E, "threadData"}, {}), pair2 = locale(932);
    stub(fn::crt::updateThreadLocale, "updateThreadLocale", 0, Pops::None, [data](Call&) { return m32(data + 0x6C); });
    if (chance(0.5)) { word(var::crt::localeStatus) = oneOf<u32>({0, 1, 0xFFFFFFFF}); word(data + 0x70) = oneOf<u32>({0, 1, 2, 3}); word(data + 0x68) = oneOf<u32>({word(pair2 + 4), var::crt::firstMultibyteTable}); }
    const u32 self = filled(16); m8(self + 13) = 0; m8(self + 14) = 0; m8(self + 15) = 0;
    Registers r; r.ecx = self; compare({0xBF7E24, "takeLocale", Pops::All}, {pair}, r); compare({0xBF7E24, "takeLocale", Pops::All}, {pair2}, r);
}
TWIN(update_multibyte) {
    startLibrary(); const u32 data = compare({0xC0522E, "threadData"}, {}); const u32 block = chance(0.5) ? compare({0xC0481A, "allocateWaiting"}, {544}) : arena(544); word(block) = 1 + number(2);
    word(data + 0x68) = oneOf<u32>({0, block, block, var::crt::firstMultibyteTable}); if (!windows.heap.count(block)) word(block) = 2;
    word(var::crt::localeStatus) = oneOf<u32>({0, 1, 0xFFFFFFFE}); word(data + 0x70) = number(4); if (chance(0.2)) word(data + 0x6C) = 0; if (chance(0.1)) word(var::crt::multibyteTable) = 0;
    if (!word(var::crt::multibyteTable)) { word(data + 0x68) = 0; word(data + 0x70) = 1; word(var::crt::localeStatus) = 0; if (chance(0.7)) { word(data + 0x70) = 1; word(var::crt::localeStatus) = 1; } }
    compare({0xC0CC02, "updateMultibyte"}, {});
}
TWIN(real_code_page) { startLibrary(); Registers r; r.esi = codePage(); compare({0xC0CCA6, "realCodePage"}, {}, r); }
TWIN(set_cases) {
    startLibrary(); const u32 t = filled(544); word(t + 4) = oneOf<u32>({1252, 932, 1361}); word(t + 12) = chance(0.5) ? 1041 : 0; if (chance(0.7)) std::memset(&m8(t + 28), 0, 257); fewFailures();
    // a failed question to Windows leaves the exe with letters from its own stack
    for (const char* f : {"MultiByteToWideChar", "GetStringTypeW", "LCMapStringW", "WideCharToMultiByte", "memory"}) windows.failures.erase(f);
    Registers r; r.esi = t; compare({0xC0CA78, "setCases", Pops::None, Gives::Nothing}, {}, r);
}
TWIN(fill_table) { startLibrary(); if (chance(0.2)) failNext("GetCPInfo", number(2)); if (chance(0.2)) failNext("IsValidCodePage"); windows.ansi = codePage() & 0xFFFF; compare({0xC0CD20, "fillTable"}, {codePage(), filled(544)}); }
TWIN(use_code_page) {
    startLibrary(); windows.ansi = oneOf<u32>({1252, 932, 1361, 0});
    for (int i = 0; i < 4; ++i) {
        if (chance(0.15)) failNext("memory"); if (chance(0.15)) failNext("GetCPInfo");
        if (chance(0.2)) { word(compare({0xC0522E, "threadData"}, {}) + 0x70) = number(4); word(var::crt::localeStatus) = oneOf<u32>({0, 1, 0xFFFFFFFE}); }
        if (chance(0.3)) compare({0xC0D0CF, "startMultibyte"}, {}); else compare({0xC0CF35, "useMultibyteCodePage"}, {codePage()});
    }
}
TWIN(map_narrow) {
    startLibrary(); windows.wideFunctions = chance(0.7); const u32 l = anyLocale(); fewFailures();
    for (int i = 0; i < 5; ++i) {
        const u32 page = oneOf<u32>({0, 1252, 932}), from = text(chance(0.2) ? std::string(1100, 'k') : letters(oneOf<u32>({6, 30, 700}), "abcXYZ \xE0\xC0")), n = oneOf<u32>({0xFFFFFFFF, 0, 1, 4, 20, 600, 1100}), room = oneOf<u32>({0, 3, 30, 1500}), flags = oneOf<u32>({0x100, 0x200, 0x400}), to = room || chance(0.6) ? filled(1600) : 0;
        const u32 language = oneOf<u32>({0, 1033, 1041}), strict = number(2); if (chance(0.1)) failNext("memory", number(3)); if (chance(0.1)) failNext("LCMapStringA", number(2)); if (chance(0.05)) failNext("GetLocaleInfoA");
        if (chance(0.5)) compare({0xC04331, "mapNarrowOf"}, {l, language, flags, from, n, to, room, page, strict});
        else { Registers r; r.ecx = locale(oneOf<u32>({1252, 932})); compare({0xC03F8F, "mapNarrow"}, {language, flags, from, n, to, room, page, strict}, r); }
    }
}
TWIN(kinds_of_narrow) {
    startLibrary(); windows.wideFunctions = chance(0.7); const u32 l = anyLocale(); fewFailures();
    for (int i = 0; i < 5; ++i) {
        const u32 page = oneOf<u32>({0, 1252, 932}), from = text(letters(oneOf<u32>({6, 30, 700}), "abcXYZ 09\xE0\xC0")), n = oneOf<u32>({0, 1, 4, 20, 600}), to = filled(1600), language = oneOf<u32>({0, 1033, 1041}), strict = number(2);
        if (chance(0.1)) failNext("memory", number(2)); if (chance(0.1)) failNext("GetStringTypeA"); if (chance(0.05)) failNext("GetLocaleInfoA");
        if (chance(0.5)) compare({0xC2078D, "kindsOfNarrowOf"}, {l, 1, from, n, to, page, language, strict});
        else { Registers r; r.ecx = locale(oneOf<u32>({1252, 932})); compare({0xC205D5, "kindsOfNarrow"}, {1, from, n, to, page, language, strict}, r); }
    }
}
TWIN(is_kind) {
    startLibrary(); const u32 l = anyLocale(); if (l) for (u32 c = 0; c < 256; ++c) m8(word(l + 4) + 29 + c) = static_cast<u8>(number(256));
    for (int i = 0; i < 10; ++i) compare({0xC0F465, "isKind"}, {l, number(1024), oneOf<u32>({0, 1, 2, 0x107}), oneOf<u32>({0, 4, 8, 0x80, 0x104, 0xFF})});
    compare({0xC0F623, "isLeadByte"}, {number(256)});
}
