// cases_files_structured.cpp - own/files/structured_file.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/structured_file.cpp
// lifted: BF09A0 BEA150 BEA0D0 BE9F00 BF03E0 BEA380 BEA700 BE9A00 BE9A10 BEA010 718F50
// helpers: 41DD40
#include "world_files.h"
using namespace twin;

constexpr u32 kReaderBytes = 0x70, kPartBytes = 0x24, kOpenParts = 0x60, kNames = 0x10;
static u32 reader(u32 open) {
    const u32 r = arena(kReaderBytes); words(r, kReaderBytes); m32(r) = stream(); for (u32 i = 0; i < 10; ++i) putString(r + kNames + 8 * i, someText()); m32(r + kOpenParts) = open; return r;
}
static void readsText() {                                                  // gives a new String and takes its bytes off the count
    const u32 text = newString(someText()), taken = number(60);
    callee(0xBF0510, {"reader.text", "i x o8 p4", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0); m32(r.eax) = m32(text); m32(r.eax + 4) = m32(text + 4); m32(argument(c, 1)) -= taken; }});
}
static void readsNumbers() { for (u32 va : {0xBF0280u, 0xBF02A0u}) callee(va, {va == 0xBF0280 ? "reader.number" : "reader.numberB", "i x p4", 1, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 0)) -= 4; }}); }
TWIN(makeReader) {
    memory(); const u32 r = arena(kReaderBytes); words(r, kReaderBytes); through(0xBF09A0); callee(0xBF0430, {"setStream", "i x i", 1, Gives::Nothing});
    // the C++ library makes the ten names: function 415270 clears both words of each
    callee(0xBF7CD1, {"makeEach", "x x x x x x x", 5, Gives::Nothing, [=](Cpu& c, Answer&) { if (argument(c, 3) == 0x415270 && argument(c, 4) == 0x41DD20) std::memset(&m8(argument(c, 0)), 0, argument(c, 1) * argument(c, 2)); }, Pops::All, false});
    callee(0xBF7C6E, {"endEach", "x x i i i i", 4, Gives::Nothing});
    both({0xBF09A0, "clearHead", 0, Pops::All, Gives::Eax}, r, 0, {}); both({0xBEA150, "constructReader", 0, Pops::All, Gives::Eax}, r, 0, {});
    both({0xBEA0D0, "constructReaderOf", 1, Pops::All, Gives::Eax}, r, 0, {stream()}); both({0xBE9F00, "destroyNames", 0, Pops::All, Gives::Nothing}, r + kNames, 0, {});
    m32(r) = stream(); both({0xBF03E0, "skip", 2, Pops::All, Gives::Nothing}, r, 0, {number(5000), arena(4)});
}
TWIN(outermostPart) {
    unreached(0xBEA75D, "operator new gives no null: it throws");
    memory(); through(0x41DD40); readsText(); readsNumbers(); const u32 r = reader(chance(0.7f) ? 0 : number(10)), p = arena(kPartBytes), to = arena(4); words(p, kPartBytes);
    constexpr Function f{0xBEA380, "constructRoot", 1, Pops::All, Gives::Eax}; both(f, p, 0, {r});
    const u32 full = reader(10 + number(3)), names = m32(full + kNames + 72), open = m32(full + kOpenParts);
    oursAlone(f, p, {full}, [=](u32 eax) { expect(eax == p && m32(full + kOpenParts) == open + 1 && m32(full + kNames + 72) == names, "an eleventh open part is counted, its name is not kept"); });
    callee(0xBEA380, {"constructRoot", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; }}); both({0xBEA700, "openRoot", 1, Pops::All, Gives::Eax}, r, 0, {to});
}
TWIN(values) {
    memory(); readsNumbers(); const u32 h = arena(4), p = arena(kPartBytes), to = arena(0x1C); m32(h) = p; words(p, kPartBytes); m32(p + 8) = arena(kReaderBytes);
    both({0xBE9A00, "readNumber", 0, Pops::All, Gives::Eax}, h, 0, {}); both({0xBE9A10, "readNumberB", 0, Pops::All, Gives::Eax}, h, 0, {});
    callee(0xBE9FE0, {"part.text", "i x i", 1, Gives::Eax}); both({0xBEA010, "readText", 1, Pops::All, Gives::Eax}, h, 0, {to});
    const u32 text = newString(someText()); if (m32(text) && chance(0.2f)) m8(m32(text + 4)) = 0;       // a 0 in the middle ends it
    callee(0xBEA010, {"handle.text", "i x o8", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0); m32(r.eax) = m32(text); m32(r.eax + 4) = m32(text + 4); }});
    callee(0x408720, {"library.assign", "i x x i", 2, Gives::Eax, [=](Cpu& c, Answer&) { std::memcpy(&m8(to), &m8(argument(c, 0)), std::min(argument(c, 1), 0x18u)); }});
    both({0x718F50, "readTextOfLibrary", 0, Pops::All, Gives::Eax}, h, to, {});
}
