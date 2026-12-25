// cases_files_paths.cpp - own/files/path_names.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/path_names.cpp
// lifted: BEE390 BEE520 BDF950
// helpers: 426520 41DD40 41E870 41E350 426060 4261A0 469840 531030 54AA70 427110 BD20A0 BF9A50 4CDC20 41DE40 41E3C0
#include "world_files.h"
#include <cstdlib>
#include <cstring>
using namespace twin;

static u32 longName(const std::string& text) { const u32 s = arena(8); putString(s, text.c_str()); return s; }
static std::string path() {                                                // parts, dots and slashes of every kind; now and then longer than 256 characters
    std::string text; const u32 parts = chance(0.1f) ? 60 + number(40) : number(9); if (chance(0.3f)) text += oneOf<const char*>({"/", "\\", "//", "/../", "\\.\\"});
    for (u32 i = 0; i < parts; ++i) { text += oneOf<const char*>({"Maps", "USN01.scn", "..", ".", "a", "...", ".x", "..y", "", "Z@[`{"}); if (i + 1 < parts || chance(0.3f)) text += oneOf<const char*>({"/", "\\", "/", "//", "\\/"}); }
    while (text.rfind("../../..", 0) == 0) text.erase(0, 3); return text;
}
static std::string blockName() {
    std::string text; const u32 parts = 1 + number(chance(0.5f) ? 15 : 5); for (u32 i = 0; i < parts; ++i) { if (i) text += oneOf<const char*>({"_", "_", " ", "/", ".", ":"}); text += oneOf<const char*>({"1942", "Midway", "mission", "0", "07", "Universe\\scenes", "x", "", "9lives", "<=>?;\"*+,|"}); }
    if (chance(0.2f)) text.resize(oneOf({31u, 32u, 33u, 64u, 65u, 130u}), 'q'); return text;
}
static void world() {
    memory(0x20000); for (u32 va : {0x426520u, 0x41DD40u, 0x41E870u, 0x41E350u, 0x426060u, 0x4261A0u, 0x469840u, 0x531030u, 0x54AA70u, 0x427110u, 0xBD20A0u, 0xBF9A50u, 0x4CDC20u, 0x41DE40u, 0x41E3C0u, 0xBEE390u}) if (x32::find(va)) through(va);
    callee(0xBF9611, {"tolower", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { const u32 a = argument(c, 0); r.eax = a >= 'A' && a <= 'Z' ? a + 32 : a; }, Pops::None, false});
    callee(0xBF9280, {"strncpy", "x x x x x", 3, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = argument(c, 0); std::strncpy(&reinterpret_cast<char&>(m8(r.eax)), &reinterpret_cast<const char&>(m8(argument(c, 1))), argument(c, 2)); }, Pops::None, false});
    callee(0xBF8417, {"atoi", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(std::atoi(&reinterpret_cast<const char&>(m8(argument(c, 0))))); }, Pops::None});
}
TWIN(cleaning) { world(); const u32 to = arena(8); words(to, 8); both({0xBEE390, "cleanPath", 0, Pops::All, Gives::Eax}, to, longName(path()), {});
    std::string up; const u32 parts = 86 + number(20); for (u32 i = 0; i < parts; ++i) up += i ? "/.." : ".."; words(to, 8);         // the exe writes the end of the text one byte behind its block
    oursAlone({0xBEE390, "cleanPath", 0, Pops::All, Gives::Eax}, to, {}, [=](u32) { expect(m32(to) == 3 * parts - 1, "a long name of .. parts: it stays in its block"); }, longName(up)); }
TWIN(joining) { world(); const u32 to = arena(8); words(to, 8); both({0xBEE520, "joinPath", 1, Pops::All, Gives::Eax}, to, longName(chance(0.2f) ? "" : path()), {longName(chance(0.2f) ? "" : path())}); }
TWIN(blockNames) {
    unreached(0xBDF997, "the search begins at the first letter or behind the last find: never before the text"); for (u32 label : {0xBDFA35u, 0xBDFC1Du}) unreached(label, "a part of the name has at least one letter, so it has a text");
    unreached(0xBDFD4D, "the last 64 letters: the game cuts them from a name that it has just emptied, so there is never a text to give back");
    world(); const u32 block = arena(0x1C); words(block, 0x1C); putString(block + 0x14, blockName().c_str()); both({0xBDF950, "prepareBlockName", 0, Pops::All, Gives::Nothing}, block, 0, {});
}
