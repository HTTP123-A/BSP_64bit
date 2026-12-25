// cases_text_wide.cpp - own/text/wide_string.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/text/wide_string.cpp
// helpers: 4C53E0
// lifted: 436430 4C5E20 A3A0C0 5CF090 4C8DD0 52E0F0 AB81C0 5CF570 76E7F0 A9EF60 A3A110 A9EBA0 A9EC30
#include "world_text.h"
using namespace twin;

constexpr Function kAssign{0x4C5E20, "assign", 1, Pops::All, Gives::Eax}, kCopy{0x4C8DD0, "constructCopy", 1, Pops::All, Gives::Eax};
static void wide() { memory(); through(0x4C53E0); through(0x4C8DD0); through(0xA3A0C0); }
static u32 some() { return newWide(someText(), strayLength()); }
static bool isNothing(u32 s) { return m32(s) == 0 && m32(s + 4) == 0; }

TWIN(below0) {
    wide(); const u32 s = some(), length = m32(s), other = newWide("Hood"); m32(other) = oneOf<u32>({0xFFFFFFFF, 0x80000000, 0xFFFFFF00});
    oursAlone(kAssign, s, {other}, [=](u32) { expect(isNothing(s) && callsOut() == (length ? 1u : 0u), "a length below 0 leaves an empty string and asks for no memory"); });
}
TWIN(destroy) { wide(); both({0x436430, "destroy", 0, Pops::All, Gives::Nothing}, some(), 0, {}); }
TWIN(assign) {
    wide(); const u32 s = some(), from = chance(0.1f) ? s : some();
    both(kAssign, s, 0, {from});
    const u32 same = newWide("Hood"), other = newWide("Bismarck"); m32(other) = 4;                                      // a text that is longer than its length says
    both({0x4C8DD0, "constructCopy", 1, Pops::All, Gives::Eax}, arena(8), 0, {from});
    oursAlone(kAssign, same, {other}, [=](u32) { expect(m32(same) == 4 && m16(m32(same + 4) + 6) == 'm' && m16(m32(same + 4) + 8) == 0, "not more characters than the length"); });
}
TWIN(constructCopyOfItself) { wide(); const u32 s = some(); both(kCopy, s, 0, {s}); }
TWIN(assignText) {
    wide(); const u32 s = some(), text = wideLiteral(someText());
    both({0xA3A0C0, "assignText", 1, Pops::All, Gives::Eax}, s, 0, {text});
    u32 n = 0; while (m32(s + 4) && m16(m32(s + 4) + 2 * n)) ++n;
    if (n && n == m32(s)) both({0xA3A0C0, "assignText", 1, Pops::All, Gives::Eax}, s, 0, {m32(s + 4)});                   // its own text (a shorter part of it: the exe reads the block it has given back)
    const u32 raw = arena(8); fill(raw, 8); both({0x52E0F0, "constructText", 1, Pops::All, Gives::Eax}, raw, 0, {text});
}
TWIN(append) { wide(); const u32 s = some(); both({0x5CF090, "append", 1, Pops::All, Gives::Nothing}, s, 0, {chance(0.15f) ? s : some()}); }
TWIN(constructCharacter) {
    unreached(0xAB81FC, "the string is made empty first: its length is never 1 or more");
    unreached(0xAB8205, "the string is made empty first: there is no old text"); unreached(0xAB8222, "the string is made empty first: there is no old text");
    wide(); const u32 s = arena(8); fill(s, 8); both({0xAB81C0, "constructCharacter", 1, Pops::All, Gives::Eax}, s, 0, {number(0x10000)});
}
TWIN(concat) { wide(); const u32 out = arena(8), s = some(); fill(out, 8); both({0x5CF570, "concat", 2, Pops::All, Gives::Eax}, s, 0, {out, chance(0.15f) ? s : some()}); }

static const char* fewLetters() { return oneOf<const char*>({"", "a", "b", "ab", "abab", "aabbab", "ababa", "abc"}); }
TWIN(hasAt) {
    wide(); const u32 s = newWide(fewLetters(), strayLength()), part = newWide(fewLetters(), strayLength());
    both({0x76E7F0, "hasAt", 2, Pops::All, Gives::Al}, s, 0, {part, oneOf<u32>({0, 0, 1, 2, m32(s), m32(s) + 1, 0xFFFFFFFF})});
}
TWIN(findFirstOf) {
    wide(); const u32 s = newWide(fewLetters(), strayLength()), set = newWide(oneOf<const char*>({"", "b", "cb", "x", "|b"})); if (chance(0.1f)) m32(s) = 0;
    callee(0xC0382C, {"wcscspn", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& r) { const u32 t = argument(c, 0), set = argument(c, 1); u32 n = 0; for (; m16(t + 2 * n); ++n) for (u32 k = set; m16(k); k += 2) if (m16(k) == m16(t + 2 * n)) { r.eax = n; return; } r.eax = n; }, Pops::None, false});
    both({0xA9EF60, "findFirstOf", 2, Pops::All, Gives::Eax}, s, 0, {set, oneOf<u32>({0, 0, 1, 2, m32(s), m32(s) + 1, 0xFFFFFFFF, 0x80000000})});
}
TWIN(padForMessage) {
    wide(); constexpr u32 kShared = 0xE1953C; const u32 old = some(), text = wideLiteral(someText()), n = static_cast<u32>([=] { u32 i = 0; while (m16(text + 2 * i)) ++i; return i; }());
    m32(kShared) = m32(old); m32(kShared + 4) = m32(old + 4);
    both({0xA3A110, "padForMessage", 0, Pops::All, Gives::Nothing}, text, oneOf<u32>({0, 1, n, n + 1, 64, number(30)}), {});
}

// ---- the letters of a language: +4020 the small ones, +4030 the capital ones {unused, first, last, limit}
static u32 letters(u32 at, std::initializer_list<u32> v) { const u32 n = static_cast<u32>(v.size()), block = n ? arena(2 * n) : 0; for (u32 i = 0; i < n; ++i) m16(block + 2 * i) = v.begin()[i]; m32(at + 4) = block; m32(at + 8) = m32(at + 12) = block + 2 * n; return at; }
constexpr Function kCapital{0xA9EBA0, "capitalOf", 1, Pops::All, Gives::Al};
static u32 language() {
    wide(); through(0xA9EBA0); const u32 l = arena(0x4040);
    if (chance(0.8f)) { letters(l + 0x4020, {0xE9, 0x151, 'q', 0xE9}); letters(l + 0x4030, {0xC9, 0x150, '9', 1, 2}); }
    callee(0xC0391C, {"towupper", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { const u32 x = argument(c, 0); r.eax = x >= 'a' && x <= 'z' ? x - 32 : x; }, Pops::None});
    return l;
}
TWIN(capitals) {
    unreached(0xA9EBDA, "the same comparison was made just before"); unreached(0xA9EBDF, "the same"); unreached(0xA9EC0D, "see A9EC08"); unreached(0xA9EC08, "fewer capital than small letters: the exe reads behind the table after its complaint, see the call of our side alone");
    // Latin letters outside a..z that no table of the language has get their capital from own/text/capital_letters.h; the exe leaves them small
    const u32 l = language(), s = some(); const bool hasTable = m32(l + 0x4024) != 0;
    const u32 letter = hasTable ? oneOf<u32>({0xE9, 0x151, 'q', 'a', 'A', 0, 0x451}) : oneOf<u32>({'q', 'a', 'A', 0, 0x451});
    for (u32 i = 0; i < m32(s); ++i) if (chance(0.3f)) m16(m32(s + 4) + 2 * i) = hasTable ? oneOf<u32>({0xE9, 0x151, 'q'}) : 'q';
    both(kCapital, l, 0, {letter});
    both({0xA9EC30, "makeCapitals", 1, Pops::All, Gives::Nothing}, l, 0, {s});                                            // here all 16 bits are compared
    const u32 small = oneOf<u32>({0xE0, 0x111, 0x1B0, 0x1EA1}), capital = small == 0xE0 ? 0xC0 : small == 0x1B0 ? 0x1AF : small - 1;
    oursAlone(kCapital, l, {small}, [=](u32 eax) { expect((eax & 0xFFFF) == capital, "a Vietnamese letter that no table has gets its capital"); });
    letters(l + 0x4020, {0xE9, 0x151}); letters(l + 0x4030, {0xC9}); callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing});
    oursAlone(kCapital, l, {0x151}, [](u32 eax) { expect((eax & 0xFFFF) == 0x151 && callsOut() == 1, "a letter without a capital is a fault of the tables and stays"); });
}
