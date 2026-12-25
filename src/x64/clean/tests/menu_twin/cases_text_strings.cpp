// cases_text_strings.cpp - own/text/string_functions.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/text/wide_string.cpp own/text/string_lists.cpp own/text/string_functions.cpp
// helpers: 41DD40 426060 426520 4CDC20 469840 419CA0 AFEB60
// lifted: 41E780 436490 456D10 4C8260 708A90 8E6400 93AC30 96CD90 B2ABB0 B34CC0 439AC0 43BBF0 44BCB0 4FB1F0 531030 54AA70 54AC10 553C80 5F1750 5F1840 8E64A0 AFEF30 BD1E80 BD20A0 BD2390 8D5340 851E90 851EC0 851F50 851FA0 852140
#include "world_lists.h"
using namespace twin;

static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
static void strings() {
    lists(); for (u32 va : {0x469840u, 0x531030u, 0x54AA70u, 0xAFEB60u}) through(va);
    const auto print = [](Cpu& c, Answer& r) {                            // the formats of the exe: its constants are not in the memory of a test
        const u32 format = argument(c, 1); char* to = reinterpret_cast<char*>(&m8(argument(c, 0)));
        r.eax = static_cast<u32>(std::sprintf(to, format == 0xD68230 ? "0x%08X" : format == 0xCE3A34 ? "%d" : "%u", argument(c, 2)));
    };
    callee(0xBF7A6A, {"sprintf", "x x x x x", 3, Gives::Eax, print, Pops::None, false});
    callee(0xBF9010, {"itoa", "x x x x x", 3, Gives::Eax, [](Cpu& c, Answer& r) { std::sprintf(reinterpret_cast<char*>(&m8(argument(c, 1))), "%d", static_cast<int>(argument(c, 0))); r.eax = argument(c, 1); }, Pops::None, false});
    callee(0xBF9280, {"strncpy", "x x x x x", 3, Gives::Eax, [](Cpu& c, Answer& r) { std::strncpy(reinterpret_cast<char*>(&m8(argument(c, 0))), reinterpret_cast<const char*>(&m8(argument(c, 1))), argument(c, 2)); r.eax = argument(c, 0); }, Pops::None, false});
    callee(0xBF87E0, {"memmove", "x x x x x", 3, Gives::Eax, copies, Pops::None, false});
}
static const u32 kNumbers[] = {0, 1, 7, 42, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0xCE3A34};
static u32 anyNumber() { return kNumbers[number(8)]; }

TWIN(ends) {
    struct End { u32 va, at; bool wide; };
    strings(); const End end = oneOf<End>({{0x41E780, 4, false}, {0x456D10, 4, false}, {0x93AC30, 4, false}, {0x436490, 0xC, false}, {0x708A90, 0x54, false}, {0x8E6400, 0x20, false}, {0x96CD90, 4, false}, {0xB2ABB0, 0, false},
                                           {0xB34CC0, 0x14, false}, {0x4C8260, 8, true}});
    const u32 object = raw(0x60); end.wide ? putWide(object + end.at, someText()) : putString(object + end.at, someText());
    both({end.va, "destroy", 0, Pops::All, Gives::Nothing}, object, 0, {});
}
TWIN(make) {
    unreached(0x53106Au, "the string is empty: it was just made"); unreached(0x53108Du, "the string is empty: it was just made");
    unreached(0x5F17FFu, "the temporary string is never the one asked for"); unreached(0x5F18EFu, "the temporary string is never the one asked for");
    strings(); const u32 from = newString(someText()), to = raw(8), itself = newString(someText());
    both({0x44BCB0, "constructCopy", 0, Pops::All, Gives::Nothing}, chance(0.2f) ? 0 : to, from, {});
    both({0x44BCB0, "constructCopy", 0, Pops::All, Gives::Nothing}, itself, itself, {});
    both({0xBD2390, "copyInto", 1, Pops::All, Gives::Eax}, from, 0, {chance(0.2f) ? from : to});
    both({0x531030, "constructCharacter", 1, Pops::All, Gives::Eax}, to, 0, {number(3) ? number(0xFFFFFFFF) : 0xAB00});
    both({chance() ? 0x5F1750u : 0x5F1840u, "constructNumber", 1, Pops::All, Gives::Eax}, to, 0, {anyNumber()});
    const u32 named = raw(0x14); both({0xAFEF30, "constructNamedValue", 3, Pops::All, Gives::Eax}, named, 0, {m32(from), m32(from + 4), bits(real(-9, 9))});
}
TWIN(change) {
    strings(); const u32 s = newString(someText()), n = m32(s), more = newString(someText()), to = raw(8), letters = newString(oneOf<const char*>({"", "azAZ`{@[09 ", "hms hood", "\xE1\xFAz"}));
    both({0x43BBF0, "resizeAndFill", 2, Pops::All, Gives::Nothing}, s, 0, {oneOf<u32>({0, n, n + 1, n / 2, n + number(30)}), number(0xFFFFFFFF)});
    both({0x4FB1F0, "upperCase", 0, Pops::All, Gives::Nothing}, letters, 0, {});
    both({0x54AA70, "appendCharacter", 1, Pops::All, Gives::Nothing}, s, 0, {chance(0.1f) ? 0 : number(0xFFFFFFFF)});
    both({0x54AC10, "concatCharacter", 2, Pops::All, Gives::Eax}, s, 0, {chance(0.1f) ? s : to, number(0xFFFFFFFF)});
    both({0x8E64A0, "insertAt", 2, Pops::All, Gives::Nothing}, s, 0, {more, oneOf<u32>({0, n, n / 2, n + 3, 0xFFFFFFFF, number(n + 1)})});
}
TWIN(read) {
    strings(); const u32 s = newString(oneOf<const char*>({"", "  ship  hood ", "ship", "ship hood", "    ", "sh", "ship  "})), n = m32(s), parts = stringArray(arena(12), number(2), 2);
    both({0x553C80, "hasPrefixAt", 2, Pops::All, Gives::Al}, s, 0, {chance(0.1f) ? 0 : literal(oneOf<const char*>({"", "ship", "sh", "hood", "hip", "shop", "ship hoods"})), oneOf<u32>({0, 1, 2, n, n + 1, 0xFFFFFFFF, number(n + 1)})});
    both({0xBD20A0, "splitAt", 1, Pops::All, Gives::Nothing}, s, 0x5A00 + static_cast<u32>(oneOf<char>({' ', 'h', 'x'})), {parts});
}
static u32 fixedText(u32 used, u32 room) { const u32 t = raw(0x10); m32(t + 4) = newBlock(room + 1); m32(t + 8) = room; m32(t + 12) = used; fill(m32(t + 4), used); m8(m32(t + 4) + used) = 0; return t; }
TWIN(builders) {
    strings(); const u32 b = raw(0x18), from = raw(0x18); for (u32 i = 0; i < 24; i += 8) putString(b + i, someText()), putString(from + i, someText());
    both({0x8D5340, "copyBuilder", 1, Pops::All, Gives::Eax}, raw(0x18), 0, {from});
    both({0xBD1E80, "buildPointer", 1, Pops::All, Gives::Eax}, b, 0, {anyNumber()});
    both({0x851E90, "constructFixed", 1, Pops::All, Gives::Eax}, raw(0x10), 0, {number(40)});
    const char* const text = someText(); const u32 length = static_cast<u32>(std::strlen(text)), used = number(8), t = fixedText(used, used + oneOf<u32>({0, length, length ? length - 1 : 0, number(60)}));
    both({0x851F50, "appendText", 1, Pops::All, Gives::Eax}, t, 0, {literal(text)});
    both({0x852140, "appendString", 1, Pops::All, Gives::Eax}, t, 0, {newString(text)});
    both({0x851FA0, "appendInteger", 1, Pops::All, Gives::Eax}, fixedText(used, used + number(14)), 0, {anyNumber()});
    both({0x851EC0, "destroyFixed", 0, Pops::All, Gives::Nothing}, t, 0, {});
}
TWIN(formatStatic) {
    strings(); const auto print = [](Cpu& c, Answer& r) { std::sprintf(reinterpret_cast<char*>(&m8(argument(c, 0))), "%u %u", m32(argument(c, 3)), m32(argument(c, 3) + 4)); r.eax = 3; };
    callee(0xBF7289, {"printInto", "x x i i p8 p8", 4, Gives::Eax, print, Pops::None});
    both({0x439AC0, "formatStatic", 3, Pops::None, Gives::Eax}, 0, 0, {literal("%u %u"), number(1000), number(1000)});
}
