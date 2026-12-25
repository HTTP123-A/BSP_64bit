// cases_text_library.cpp - own/text/library_string.cpp (std::string and std::wstring of the game's library) against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/text/library_string.cpp
// lifted: 408B60 567EE0 4087F0 56A9B0 408720 67D5A0 408120 56F160 408200 67D6B0 407290 4116A0 4072D0 408230 98E340 569F30 A44700 A44840
#include "world_text.h"
using namespace twin;

// ---- {allocator, 16 bytes of text or the address of a block, length, room}
constexpr u32 kText = 4, kLength = 0x14, kRoom = 0x18, kAll = 0xFFFFFFFF;
struct Kind { u32 size, inside; Function allocate, erase, assign, part, iterator; };
constexpr Kind kBytes{1, 16, {0x408B60, "allocate", 1, Pops::All, Gives::Eax}, {0x4087F0, "erase", 2, Pops::All, Gives::Eax}, {0x408720, "assign", 2, Pops::All, Gives::Eax},
                      {0x408120, "assignPart", 3, Pops::All, Gives::Eax}, {0x98E340, "iterator", 2, Pops::All, Gives::Eax}};
constexpr Kind kWords{2, 8, {0x567EE0, "allocateWide", 0, Pops::All, Gives::Eax}, {0x56A9B0, "eraseWide", 2, Pops::All, Gives::Eax}, {0x67D5A0, "assignWide", 2, Pops::All, Gives::Eax},
                      {0x56F160, "assignPartWide", 3, Pops::All, Gives::Eax}, {0x569F30, "iteratorWide", 2, Pops::All, Gives::Eax}};
static void library() {
    for (u32 l : {0x408803u, 0x56A9C3u, 0x40877Eu, 0x67D606u, 0x408138u, 0x408173u, 0x56F178u, 0x56F1B6u}) unreached(l, "a wrong place or a length of 4 GB throws an exception and does not come back, see the calls of our side alone");
    memory(); for (u32 va : {0x408B60u, 0x567EE0u, 0x4087F0u, 0x56A9B0u, 0x408720u, 0x67D5A0u, 0x408120u, 0x56F160u, 0x98E340u, 0xA44700u}) through(va);
    const auto safe = [](Cpu& c, Answer& r) { const u32 n = argument(c, 3); if (n <= argument(c, 1)) std::memmove(&m8(argument(c, 0)), &m8(argument(c, 2)), n); r.eax = 0; };
    callee(0xBF672C, {"memcpy_s", "x x i i i i", 4, Gives::Eax, safe, Pops::None, false}); callee(0xBF67A7, {"memmove_s", "x x i i i i", 4, Gives::Eax, safe, Pops::None, false});
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing}); callee(0xBF56D4, {"invalidStringPosition", "x x", 0, Gives::Nothing}); callee(0xBF5695, {"stringTooLong", "x x", 0, Gives::Nothing});
}
static u32 text(const Kind& k, u32 s) { return m32(s + kRoom) >= k.inside ? m32(s + kText) : s + kText; }
static void set(const Kind& k, u32 at, u32 v) { if (k.size == 1) m8(at) = static_cast<x32::u8>(v); else m16(at) = static_cast<u16>(v); }
static u32 make(const Kind& k, u32 length, u32 room) {
    const u32 s = arena(0x1C); fill(s, 0x1C); m32(s + kLength) = length; m32(s + kRoom) = room; if (room >= k.inside) m32(s + kText) = newBlock((room + 1) * k.size);
    const u32 at = text(k, s); fill(at, length * k.size); set(k, at + length * k.size, 0); return s;
}
static u32 make(const Kind& k) {                                          // short ones inside, long ones in a block, also a short text in a block it once needed
    const u32 length = oneOf<u32>({0, 1, k.inside - 1, k.inside, number(k.inside), number(80)});
    return make(k, length, length < k.inside && chance(0.6f) ? k.inside - 1 : std::max(length, k.inside) + number(20));
}
static void growing() {                                                   // the game's own two functions (they catch exceptions, the translation cannot be cut out): a larger block with the first characters
    const auto grow = [](const Kind& k) { return [&k](Cpu& c, Answer& r) {
        const u32 s = c.ecx, room = argument(c, 0) + 7, kept = argument(c, 1), block = newBlock((room + 1) * k.size); std::memcpy(&m8(block), &m8(text(k, s)), kept * k.size);
        m32(s + kText) = block; m32(s + kRoom) = room; m32(s + kLength) = kept; set(k, block + kept * k.size, 0); r.eax = block; }; };
    callee(0x4089E0, {"grow", "i x i i", 2, Gives::Eax, grow(kBytes)}); callee(0x56B0F0, {"growWide", "i x i i", 2, Gives::Eax, grow(kWords)});
}
static const Kind& kind() { return chance() ? kBytes : kWords; }

TWIN(allocate) {
    unreached(0x408B7C, "one byte each: 4 GB hold any count"); unreached(0x408B6D, "see 408B7C"); unreached(0x567EE9, "more than 2 GB of characters: the exe throws bad_alloc, see the call of our side alone");
    library(); growing(); const u32 n = oneOf<u32>({0, 1, 16, 300});
    both(kBytes.allocate, 0, 0, {n}); both(kWords.allocate, n, 0, {});
    const u32 asked = arena(4); callee(0xBF55BE, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer&) { m32(asked) = argument(c, 0); }, Pops::None}); oursAlone(kWords.allocate, 0x80000000, {}, [=](u32) { expect(m32(asked) == kAll, "operator new is asked for all memory and throws"); });
}
TWIN(erase) {
    library(); growing(); const Kind& k = kind(); const u32 s = make(k), n = m32(s + kLength);
    both(k.erase, s, 0, {number(n + 1), oneOf<u32>({0, 1, n, kAll, number(20)})});
    oursAlone(k.erase, s, {m32(s + kLength) + 1, 1}, [=](u32) { expect(callsOut() == 1, "a place behind the end is only complained about"); });
}
TWIN(assign) {
    library(); growing(); const Kind& k = kind(); const u32 s = make(k), other = make(k), n = m32(other + kLength), own = m32(s + kLength);
    if (own && chance(0.4f)) { const u32 at = number(own); both(k.assign, s, 0, {text(k, s) + k.size * at, number(own - at + 3)}); }
    else both(k.assign, s, 0, {chance(0.1f) ? text(k, s) - k.size * 4 : text(k, other), number(n + 1)});
}
TWIN(assignEnd) { library(); growing(); const Kind& k = kind(); const u32 s = make(k, 5, k.inside - 1); both(k.assign, s, 0, {text(k, s) + k.size * oneOf<u32>({0, 4, 5}), 1}); }             // right behind its text is not a part of it
TWIN(assignPart) {
    library(); growing(); const Kind& k = kind(); const u32 s = make(k), from = chance(0.25f) ? s : make(k), n = m32(from + kLength);
    both(k.part, s, 0, {from, number(n + 1), oneOf<u32>({0, 1, n, kAll, number(40)})});
    oursAlone(k.part, s, {from, m32(from + kLength) + 1, kAll}, [=](u32) { expect(callsOut() == 1, "a place behind the end is only complained about"); });
}
TWIN(texts) {
    library(); growing(); const u32 s = make(kBytes), w = make(kWords), t = literal(someText()), raw = arena(0x1C); fill(raw, 0x1C);
    both({0x408200, "assignText", 1, Pops::All, Gives::Nothing}, s, 0, {t}); both({0x67D6B0, "assignWideText", 1, Pops::All, Gives::Nothing}, w, 0, {wideLiteral(someText())});
    both({0x407290, "constructText", 1, Pops::All, Gives::Eax}, raw, 0, {t}); fill(raw, 0x1C); both({0x4116A0, "constructCopy", 1, Pops::All, Gives::Eax}, raw, 0, {make(kBytes)});
    both({0x4072D0, "destroy", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(leaveBlock) {
    library(); growing(); const u32 s = make(kBytes); constexpr Function f{0x408230, "leaveBlock", 2, Pops::All, Gives::Nothing};
    both(f, s, 0, {chance(0.8f), number(std::min(m32(s + kLength), 15u) + 1)});
    const u32 big = make(kBytes, 40, 40); oursAlone(f, big, {1, 40}, [=](u32) { expect(m32(big + kLength) == 15 && m8(big + 0x13) == 0, "no more than fits inside"); });
}
TWIN(iterator) {
    library(); growing(); const Kind& k = kind(); const u32 s = make(k), it = arena(8), n = m32(s + kLength); fill(it, 8);
    both(k.iterator, it, 0, {chance(0.1f) ? 0 : text(k, s) + k.size * oneOf<u32>({0, n, n + 1, kAll, number(n + 1)}), s});
    oursAlone(k.iterator, it, {text(k, s), 0}, [=](u32) { expect(callsOut() == 1, "an iterator without a string is complained about"); });
}
TWIN(eraseRange) {
    for (u32 l : {0xA4473Fu, 0xA44744u, 0xA44884u, 0xA44889u, 0xA448BAu, 0xA448BFu}) unreached(l, "the start and the end of a string always lie in it");
    library(); growing(); const u32 s = make(kBytes), n = m32(s + kLength), at = number(n + 1), to = at + number(n - at + 1), out = arena(8), t = text(kBytes, s);
    const u32 owner = oneOf<u32>({s, s, s, 0xFFFFFFFE, 0, arena(4)}), last = chance(0.8f) ? owner : oneOf<u32>({s, 0xFFFFFFFE, 0, arena(4)});
    const bool noStart = chance(0.1f), noEnd = chance(0.1f);
    if (!noStart) both({0xA44700, "eraseRange", 5, Pops::All, Gives::Eax}, s, 0, {out, owner, t + at, last, noEnd ? 0 : t + to});
    else both({0xA44700, "eraseRange", 5, Pops::All, Gives::Eax}, s, 0, {out, owner, 0, last, 0});
}
TWIN(clear) { library(); both({0xA44840, "clear", 0, Pops::All, Gives::Nothing}, make(kBytes), 0, {}); }
