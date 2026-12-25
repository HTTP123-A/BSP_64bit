// cases_strings.cpp - strings.cpp: copies, comparisons, paths, the environment.
#include "common.h"
#include <array>
using namespace crt_twin;
namespace {
constexpr const char* kLetters = "aAbB. :zZ\x81\x9F\xE0\xC0@[`{";
constexpr u32 kAll = ~0u;
u32 anyText(u32 most, const char* from = kLetters) { return text(letters(most, from)); }
u32 filled(u32 bytes) { const u32 at = arena(bytes); std::memset(&m8(at), 0xEE, bytes); return at; }
}
TWIN(copy_text) {
    const u32 room = oneOf<u32>({0, 1, 2, 5, 9, 17}), count = oneOf<u32>({0, 1, 2, 4, 5, 8, 9, 16, 30, kAll, kAll});
    compare({0xBFDF80, "copyText"}, {chance(0.05) ? 0 : filled(32), room, chance(0.05) ? 0 : anyText(17), count});
    compare({0xBFDF80, "copyText"}, {0, 0, anyText(4), 0});
}
TWIN(copy_characters_of_the_thread) {                                                         // two-byte letters by the thread's own locale, which each way out has to give back: every room, count and mark of the thread by turns
    static u32 turn; const u32 t = turn++, room = 1 + t % 6, count = std::array<u32, 3>{kAll, 1, 8}[t / 6 % 3], mark = t / 18 % 2 ? 3 : 1;
    startLibrary(); const u32 pair = locale(932), data = compare({0xC0522E, "threadData"}, {}); word(data + 0x6C) = word(pair); word(data + 0x68) = word(pair + 4); word(data + 0x70) = mark; word(var::crt::localeStatus) = 0xFFFFFFFF;
    for (const char* from : {"abcdefgh", "a\x81\x9F\x81\x9F\x81\x9F", "\x81\x9F\x81\x9F\x81\x9F"}) compare({0xC28559, "copyCharacters"}, {filled(32), room, text(from), count, 0});
}
TWIN(copy_characters) {
    startLibrary(); const u32 l = anyLocale();
    const u32 room = oneOf<u32>({0, 1, 2, 3, 5, 9, 17}), count = oneOf<u32>({0, 1, 2, 3, 4, 5, 8, 9, 16, 30, kAll, kAll});
    for (int i = 0; i < 20; ++i) compare({0xC28559, "copyCharacters"}, {chance(0.05) ? 0 : filled(32), chance(0.7) ? 1 + number(8) : room, chance(0.05) ? 0 : anyText(oneOf<u32>({2, 4, 9}), "a\x81\xE0\x9F"), chance(0.6) ? 1 + number(8) : count, l});
    compare({0xC28559, "copyCharacters"}, {0, 0, anyText(4), 0, l}); compare({0xC0F6BF, "copyCharactersPlain"}, {filled(32), room, anyText(17), count});
}
TWIN(compare_text) {
    startLibrary(); const u32 l = anyLocale();
    for (int i = 0; i < 6; ++i) {
        const std::string a = letters(9, "aAbB\xE0\xC0"); std::string b = a; for (char& x : b) if (chance(0.4)) x ^= 0x20; if (chance(0.4)) b += letters(3, "aA"); if (chance(0.3) && b.size()) b[number(static_cast<u32>(b.size()))] = 'q';
        const u32 x = chance(0.04) ? 0 : text(a), y = chance(0.04) ? 0 : text(b), n = oneOf<u32>({0, 1, 2, 4, static_cast<u32>(a.size()), static_cast<u32>(a.size()) + 1, 0x7FFFFFFF, 0x80000000});
        const u32 m = n > 100 && chance(0.9) ? 5 : n;
        compare({0xBFAD7B, "compareNoCase"}, {x, y, m, l}); stub(fn::crt::compareStrings, "compareStrings", 8, Pops::None, [](Call& k) { return m32(k.word(0)) ? number(4) : 0; });
        compare({0xC2B0FA, "collateBytes"}, {x, y, m, l}); compare({0xC1C377, "collateNoCase"}, {x, y, m, l}); compare({0xC1C463, "collateNoCasePlain"}, {x, y, m});
    }
}
TWIN(length) { compare({0xC03DE0, "lengthOf"}, {text(std::string("abc\x80""defg\x80hi").substr(0, number(12)) + letters(6, "\x80xy"))}); compare({0xC03DE0, "lengthOf"}, {anyText(40) + number(4)}); }
TWIN(upper_wide) {
    startLibrary(); const u32 l = anyLocale();
    for (int i = 0; i < 12; ++i) { if (chance(0.2)) failNext("LCMapStringW"); compare({0xC0386E, "upperWide"}, {oneOf<u32>({'a', 'z', 'b', 'A', '`', '{', 0xE0, 0xF7, 0xFF, 0x100, 0x161, 0xFFFF, 0x1FFFF, 0x10061, number(0x10000)}), l}); }
    compare({0xC0391C, "upperWidePlain"}, {number(300)});
}
TWIN(split_path) {
    startLibrary(); const u32 pair = locale(oneOf<u32>({0, 932})); const u32 data = compare({0xC0522E, "threadData"}, {}); word(data + 0x6C) = word(pair); word(data + 0x68) = word(pair + 4); word(data + 0x70) = 2;
    for (int i = 0; i < 5; ++i) {
        std::string p = chance(0.4) ? oneOf<std::string>({"C:", ":", "x:\\", "c"}) : ""; p += letters(20, "ab..\\/\x81:"); if (chance(0.05)) p += std::string(300, 'n');
        u32 to[8]; for (int k = 0; k < 4; ++k) { to[2 * k + 1] = oneOf<u32>({2, 3, 5, 9, 256, 256, 256}); to[2 * k] = filled(260); if (chance(0.1)) to[2 * k] = to[2 * k + 1] = 0; }
        if (chance(0.1)) to[number(8)] = 0; const u32 path = chance(0.05) ? 0 : text(p);
        compare({0xBF8B45, "splitPathInto"}, {path, to[0], to[1], to[2], to[3], to[4], to[5], to[6], to[7]});
        compare({0xBF8D35, "splitPath"}, {path, chance(0.8) ? filled(8) : 0, chance(0.8) ? filled(260) : 0, chance(0.8) ? filled(260) : 0, chance(0.8) ? filled(260) : 0});
    }
}
TWIN(environment) {
    startLibrary(); const u32 list = arena(32); word(list) = text("PATH=C:\\x"); word(list + 4) = text("Temp=1"); word(list + 8) = text("TempLong=2"); word(list + 12) = text("X");
    word(var::data::data_109FEC8) = chance(0.9); word(var::crt::wideEnvironment) = chance(0.8) ? list : 0; word(var::data::data_109DDA4) = chance(0.7) ? list : 0;
    static u32 made; made = chance(0.7) ? list : 0; stub(fn::crt::makeNarrowEnvironment, "makeNarrowEnvironment", 0, Pops::None, [](Call&) { m32(var::data::data_109DDA4) = made; return chance(0.2) ? 0xFFFFFFFF : 0u; });
    for (int i = 0; i < 4; ++i) {
        const u32 name = chance(0.05) ? 0 : text(oneOf<std::string>({"path", "PATH", "TEMP", "temp", "TempLong", "none", "X", "", "PAT"}));
        compare({0xC00342, "environmentValue"}, {name}); if (chance(0.15)) failNext("memory");
        const u32 out = filled(8); compare({0xC00653, "copyEnvironmentValue"}, {chance(0.05) ? 0 : out, chance(0.7) ? out + 4 : 0, name});
    }
}
