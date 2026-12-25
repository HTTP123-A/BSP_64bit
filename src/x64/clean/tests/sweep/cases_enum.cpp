// cases_enum.cpp - a scene property of the kind "word of an enum": 8F3370 sets it from the word in the .scn, 48E840 looks the word up (48E960, the table of all enums: tests/menu_twin, group settings_scene).
// modules: own/generated_scene/xscene48a650e_01.cpp own/settings/scene_values.cpp
// lifted: 8F3370 48E840
// run: off
// unresolved: yes
// forward: yes
// A word of the enum: as the exe. Another word ("PlaneCount : 45", CHG06): the exe reads +8 of a null node; the property must keep what its library declares.
#include "../effects_twin/twin.cpp"
#include "ours.h"
#include "own/shared/strings.h"
namespace game { void poolRelease(void*, u32) {} }
namespace {
u32 word, names, node, symbols; bool isKnown;
void world(bool known) {
    isKnown = known; word = arena(16); memcpy(&m8(word), known ? "Six" : "45", 4); symbols = arena(0x140); memcpy(&m8(symbols + 0x11C), "PlaneCount", 11); names = arena(16); node = arena(16); m32(node + 8) = number(100000);
    m32(node) = chance() ? 3 : 0; m32(node + 4) = word; m32(symbols + 0xC + 4 * 3) = known ? node : 0;               // our row searches itself: bucket 3 holds the word
    callee(0x41E870, {"assign text", "x x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx) = m32(node); m32(c.ecx + 4) = m32(node) ? word : 0; if (argument(c, 0) != word) fault("another text is looked up"); }});
    const auto find = [](Cpu&, Answer& a) { a.eax = isKnown ? node : 0; g_log.pop_back(); };
    callee(0x4895B0, {"bucket", "x x x", 1, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 3; g_log.pop_back(); }}); callee(0x419CA0, {"text of", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = word; g_log.pop_back(); }});
    callee(0x419CC0, {"pool", "x x", 0, Gives::Eax, quiet}); callee(0xBD1510, {"give back", "x x x x x", 3, Gives::Nothing, quiet});       // the copy of the text ends: the exe asks the pool, ours calls poolRelease
    callee(0x438E10, {"compare", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 0; g_log.pop_back(); }});
    callee(0x48D480, {"find word", "i x x x", 2, Gives::Eax, find}); callee(0x48D4E0, {"find enum", "i x x x", 2, Gives::Eax, find});
    callee(0x48E8D0, {"is it a word", "x x x", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = isKnown; if (c.ecx != symbols || argument(c, 0) != word) fault("another word is asked for"); g_log.pop_back(); }});   // our question; the exe does not ask
    callee(0x48E840, {"read word", "i x i", 1, Gives::Eax, [](Cpu&, Answer& a) { if (!isKnown) fault("a word that is not in the enum is read"); a.eax = m32(node + 8); }});
    callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None}); callee(0x438E40, {"copy text", "i x", 0, Gives::Eax});
}
constexpr Function kSet{0x8F3370, "SetValueFromToken", 1, Pops::All, Gives::Nothing}, kWord{0x48E840, "EnumSymbol_ReadWord", 1, Pops::All, Gives::Eax};
u32 property(u32 type) { const u32 p = arena(0x38); fill(p, 0x38); m32(p + 4) = type; m32(p + 0x28) = symbols; return p; }
}
TWIN(known) { world(true); both(kWord, symbols, 0, {word}); both(kSet, property(oneOf({0u, 4u})), 0, {word}); }
TWIN(text) { world(true); const u32 p = property(2); if (chance()) m32(p + 0xC) = 0; both(kSet, p, 0, {word}); }
TWIN(unknown) {
    world(false); const u32 p = property(4), was = m32(p + 0xC) = 1 + number(9); std::vector<u8> all(&m8(p), &m8(p) + 0x38);
    ours(kSet, p, 0, {word});
    if (m32(p + 0xC) != was) fault("the property is %u, declared %u", m32(p + 0xC), was);
    if (memcmp(all.data(), &m8(p), 0x38)) fault("something else in the property changed");
    if (const u32 v = ours(kWord, symbols, 0, {word})) fault("an unknown word counts as %u", v);
    m32(p + 0x28) = 0; ours(kSet, p, 0, {word}); if (m32(p + 0xC) != was) fault("a property without an enum changed");
    if (const u32 v = ours(kWord, 0, 0, {word})) fault("a word of no enum counts as %u", v);
}
