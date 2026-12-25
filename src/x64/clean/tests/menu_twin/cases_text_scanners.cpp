// cases_text_scanners.cpp - own/text/scene_tokenizer.cpp and text_scanner.cpp (word_scanner.h) against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/text/scene_tokenizer.cpp own/text/text_scanner.cpp
// helpers: 41DD40 426060 438E10 BEE840 BEE800 8D8900 8D8960 8D8A50 8D8A70
// lifted: 8D8E50 8D8F10 8D8F40 8D8F70 8D9750 8D97A0 8D9930 8D9980 8D99F0 8D9A80 8D9AD0 8D9B40 8D9C30 8D9CF0 8EE670 467CC0 8D4390 BEE8C0 BEE8E0 BEEDB0 BEF020
#include "world_lists.h"
#include <string>
using namespace twin;

static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
constexpr u32 kUnits = 0xF88A50, kUnitCount = 0xF88BC0;
static void scanners() {
    lists(); for (u32 va : {0x8D8900u, 0x8D8960u, 0x8D8A50u, 0x8D8A70u, 0x8D8E50u, 0x8D8F70u, 0x8D97A0u, 0x438E10u, 0xBEE840u, 0xBEE800u, 0xBEE8C0u, 0xBEE8E0u, 0xBEEDB0u}) through(va);
    m32(0xE0C940) = m32(0xE15334) = literal(" \t\r\n,"); m32(0xE0C944) = literal(";");
    const auto parse = [](Cpu& c, Answer& r) {                            // the formats of the exe: its constants are not in the memory of a test
        const char* from = reinterpret_cast<const char*>(&m8(argument(c, 0)));
        r.eax = static_cast<u32>(argument(c, 1) == 0xCE4334 ? std::sscanf(from, "%f", &mf(argument(c, 2))) : std::sscanf(from, "%d", reinterpret_cast<int*>(&m32(argument(c, 2)))));
    };
    callee(0xBF7533, {"sscanf", "x x i i o4", 3, Gives::Eax, parse, Pops::None});
    callee(0xBF86F0, {"strchr", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { u32 at = argument(c, 0); const x32::u8 look = argument(c, 1) & 0xFF; while (m8(at) != look && m8(at)) ++at; r.eax = m8(at) == look ? at : 0; }, Pops::None, false});
    callee(0xBFB7B0, {"strncat", "x x x x x", 3, Gives::Eax, [](Cpu& c, Answer& r) { std::strncat(reinterpret_cast<char*>(&m8(argument(c, 0))), reinterpret_cast<const char*>(&m8(argument(c, 1))), argument(c, 2)); r.eax = argument(c, 0); }, Pops::None, false});
}
static void ahead() {
    for (u32 l : {0x8D8AE2u, 0x8D8B07u, 0xBEE95Fu, 0xBEE970u}) unreached(l, "the character ahead was looked at before the loop and at its end");
    for (u32 l : {0x8D901Au, 0x8D9043u, 0xBEEE5Au, 0xBEEE6Bu}) unreached(l, "only the end of the file has no character ahead here, and it stays the end");
}
static std::string someFile() {
    static const char* const kParts[] = {" ", "\t", "\n", ",", " ", " ", ";", "ship", "Knots", "km", "\"two words\"", "\"\"", "\"open", "// comment\n", "/* star */", "/*/", "/* *\n*/", "/", "0", "1", "-12", "2.5", "\xE9t\xE9", "(", "x\"y", "//", "/* open", " \n ", "\n\n"};
    std::string s; for (u32 n = number(12); n; --n) s += kParts[number(sizeof kParts / sizeof *kParts)]; if (chance(0.3f)) s.insert(number(static_cast<u32>(s.size()) + 1), chance() ? 1 : 2, 0); return s;   // a 0 in the middle, too
}
static const char* someWord() { return oneOf<const char*>({"", "ship", "Knots", "km", "0", "1", "-12", "2.5", "two words", ";", "hood"}); }
// the common part: quoted 0, word 1, token 401, hasWord 801, current 802, next 803, hasNext 804, atEnd 805, wasAtEnd 806, delimiters 814, line 818
static void words(u32 s, u32 content, u32 size, u32& position, bool fresh) {
    std::memset(&m8(s), 0, 0x81C); m32(s + 0x814) = literal(oneOf<const char*>({";", ";(){}", ""})); m32(s + 0x818) = number(100); position = fresh ? 0 : number(size + 1); if (fresh) return;
    m8(s + 0x802) = 'c'; if (position && chance()) m8(s + 0x803) = m8(content + position - 1), m8(s + 0x804) = 1; else if (position == size && chance()) m8(s + 0x805) = 1;
    m8(s + 0x806) = chance(0.2f); if (chance()) { m8(s + 0x801) = 1; m8(s) = chance(0.3f); std::strcpy(reinterpret_cast<char*>(&m8(s + 1)), someWord()); }
}
static u32 tokenizer(bool fresh) {
    const std::string file = someFile(); const u32 t = raw(0x838), size = static_cast<u32>(file.size()), content = newBlock(size + 1); std::memcpy(&m8(content), file.c_str(), size + 1);
    u32 position; words(t + 4, content, size, position, fresh); m32(t) = 0x7AB1E; m32(t + 0x82C) = content; m32(t + 0x830) = size; m32(t + 0x834) = position; return t;
}
static u32 scanner(bool fresh) {                                          // its stream: {table, content, size, position}
    const std::string file = someFile(); const u32 t = raw(0x828), size = static_cast<u32>(file.size()), content = newBlock(size + 1), stream = arena(16); std::memcpy(&m8(content), file.c_str(), size + 1);
    u32 position; words(t, content, size, position, fresh); m32(t + 0x824) = stream; m32(stream + 4) = content; m32(stream + 8) = size; m32(stream + 12) = position;
    const u32 read = madeUp({"stream.read", "i x i i o4", 3, Gives::Nothing, [](Cpu& c, Answer&) {
        const u32 at = m32(c.ecx + 12), got = at < m32(c.ecx + 8); m32(argument(c, 2)) = got; if (got) m8(argument(c, 0)) = m8(m32(c.ecx + 4) + at), m32(c.ecx + 12) = at + 1; }});
    m32(stream) = table({0, 0, 0, 0, 0, 0, 0, 0, 0, read}); return t;
}
constexpr Function kWord{0x8D9980, "readWord", 0, Pops::All, Gives::Eax}, kSkip{0x8D8F70, "skipBlanks", 0, Pops::All, Gives::Nothing};
constexpr Function kPeekScanned{0xBEE8E0, "peekWord", 0, Pops::All, Gives::Eax}, kSkipScanned{0xBEEDB0, "skipBlanks", 0, Pops::All, Gives::Nothing}, kAcceptScanned{0x8D4390, "acceptWord", 1, Pops::All, Gives::Al};
constexpr Function kReadScanned{0xBEF020, "readText", 1, Pops::All, Gives::Eax};

TWIN(steps) {
    ahead(); scanners(); const u32 t = tokenizer(false), ok = arena(4);
    both(kSkip, t, 0, {});
    both({0x8D8F10, "isInteger", 0, Pops::All, Gives::Eax}, t, 0, {}); both({0x8D8F40, "isFloat", 0, Pops::All, Gives::Eax}, t, 0, {});
    both({0x8D8E50, "peekBool", 1, Pops::All, Gives::Eax}, t, 0, {ok});
    const u32 s = scanner(false); both({0xBEE8C0, "nextCharacter", 0, Pops::All, Gives::Al}, s, 0, {}); both(kPeekScanned, s, 0, {}); both(kSkipScanned, s, 0, {});
}
TWIN(reading) {
    scanners(); const u32 t = tokenizer(chance()), s = scanner(chance()), ok = arena(4); m32(ok) = 0x77777777;
    const u32 word = m8(t + 4 + 0x801) && chance() ? literal(reinterpret_cast<const char*>(&m8(t + 5))) : chance(0.1f) ? 0 : literal(oneOf<const char*>({"SHIP", "knots", ";", ""}));
    both({0x467CC0, "acceptWord", 1, Pops::All, Gives::Al}, t, 0, {word}); both({0x8D9930, "expectWord", 1, Pops::All, Gives::Al}, t, 0, {word});
    both(kWord, t, 0, {}); both({0x8D99F0, "readText", 1, Pops::All, Gives::Eax}, t, 0, {ok}); both({0x8D9A80, "readBool", 1, Pops::All, Gives::Al}, t, 0, {ok});
    both({0x8D9AD0, "readInteger", 1, Pops::All, Gives::Eax}, t, 0, {ok}); both({0x8D9B40, "readFloat", 1, Pops::All, Gives::Float}, t, 0, {ok});
    both(kAcceptScanned, s, 0, {word}); both(kReadScanned, s, 0, {ok});
}
TWIN(wholeFile) {
    scanners(); const u32 t = tokenizer(true), s = scanner(true);
    bothInTurn("a file from memory", [&](const Step& step) { for (int i = 0; i < 14; ++i) step(kWord, t, {}); });
    bothInTurn("a file from a stream", [&](const Step& step) { const u32 ok = s + 0x81C; for (int i = 0; i < 14; ++i) step(kReadScanned, s, {ok}); });
}
TWIN(units) {
    scanners(); const u32 n = number(4), t = tokenizer(false); static const char* const kNames[] = {"km", "mile", "Knots", "ship", "m", "kmh"}; m32(kUnitCount) = n;
    for (u32 i = 0; i < 4; ++i) { const u32 p = kUnits + 16 * i; m32(p) = literal(kNames[number(6)]); m32(p + 4) = literal(kNames[number(6)]); mf(p + 8) = real(0.1f, 9); m32(p + 12) = 0xABCDEF00 + number(2); }
    if (chance(0.8f)) { m8(t + 0x805) = 1; std::strcpy(reinterpret_cast<char*>(&m8(t + 5)), chance(0.9f) ? kNames[number(6)] : ""); m8(t + 4) = chance(); m8(t + 0x80A) = 0; }
    u32 wanted = literal(kNames[number(6)]);
    if (n && chance()) {                                                  // the words of a pair that stands in the table, one way or the other: by chance alone 300 cases can miss a way
        const u32 p = kUnits + 16 * number(n), way = 4 * number(2); m8(t + 0x805) = 1; m8(t + 0x80A) = 0; std::strcpy(reinterpret_cast<char*>(&m8(t + 5)), reinterpret_cast<const char*>(&m8(m32(p + way)))); wanted = m32(p + 4 - way);
    }
    both({0x8D9750, "inUnit", 2, Pops::All, Gives::Float}, t, 0, {bits(real(-50, 50)), wanted});
}
TWIN(escapes) {
    scanners(); constexpr Function f{0x8EE670, "decodeEscapes", 0, Pops::All, Gives::Eax}; static const char* const kParts[] = {"a", "hood ", "\\n", "\\\\", "\\q", "\\x", "\""};
    std::string s; for (u32 i = number(8); i; --i) s += kParts[number(7)]; both(f, chance(0.1f) ? 0 : literal(s.c_str()), 0, {});
    fill(0xF88C50, 8); const u32 open = arena(8); m32(open) = 0x5C6F68; m32(open + 4) = 0x7A7A7A; oursAlone(f, open, {}, [](u32 eax) { expect(eax == 0xF88C50 && m32(eax) << 8 == 0x6F6800, "a backslash at the end ends the text"); });
}
TWIN(life) {
    scanners(); m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false});
    const std::string content = someFile(); const u32 size = static_cast<u32>(content.size()), from = literal(content.c_str()), file = arena(8), system = arena(4); m32(file + 4) = 1 + number(2); const bool found = chance(0.8f);
    const u32 gone = madeUp({"file.delete", "i x", 0, Gives::Nothing}), ask = madeUp({"file.size", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = size; }});
    const u32 read = madeUp({"file.read", "i x i i i", 3, Gives::Nothing, [=](Cpu& c, Answer&) { std::memcpy(&m8(argument(c, 0)), &m8(from), argument(c, 1)); }});
    const u32 open = madeUp({"files.open", "i x p8 i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = found ? file : 0; }}); m32(file) = table({gone, 0, 0, 0, 0, 0, 0, 0, 0, read, 0, 0, ask}); m32(system) = table({0, open}); m32(0x109CEEC) = system;
    const u32 t = raw(0x838), name = newString(someText()), more = chance(0.3f) ? 0 : literal(oneOf<const char*>({"", "(){}", "="})); const Function construct{0x8D9CF0, "construct", 3, Pops::All, Gives::Eax};
    if (found) both(construct, t, 0, {m32(name), m32(name + 4), more});
    else oursAlone(construct, t, {m32(name), m32(name + 4), more}, [=](u32) { expect(!m32(t + 0x82C) && !m32(t + 0x830) && !m32(t + 0x834) && m32(t + 0x818), "a file that is missing is an empty text"); });
    const u32 d = tokenizer(false); putString(d + 0x820, someText()); m32(d + 0x828) = found ? file : 0; m32(d + 0x818) = chance() ? m32(0xE0C944) : newBlock(8); both({0x8D9C30, "destroy", 0, Pops::All, Gives::Nothing}, d, 0, {});
}
