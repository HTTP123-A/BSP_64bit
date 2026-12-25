// cases_text.cpp - the strings of the game, the font's map of glyphs, words from a stream and the tokens of a scene file against the frozen translation
// modules: own/shared/strings.cpp own/shared/string_array.cpp own/shared/memory.cpp own/text/widen_text.cpp own/text/font_glyphs.cpp own/scene/stream_words.cpp own/scene/scene_tokenizer.cpp
// lifted: 41DD40 4261A0 43C130 469840 41E870 426060 4C53E0 4C5E60 427110 426520 BD1120 BD1510 BD12A0 AD4370 AD3E70 BE4320 8D8900 8D8A50 8D8A70 8D8960
#include "../effects_twin/twin.h"
#include <algorithm>
#include <string>
using namespace twin;
using Act = std::function<void(Cpu&, Answer&)>;

// ---- the pool of small blocks, as own/shared/memory.cpp lays it out. Of its 9 MB only the beginning of the storage, the first places of the ring and the
// tables behind it are there: the parts of all sizes lie one behind the other in those first places. All of it is compared, so every block must be taken
// and given back by the same size and in the same order
constexpr u32 kPool = 0x31000000, kStorage = kPool + 8, kUsed = kPool + 0x6ACFC8, kRing = kPool + 0x6ACFCC;
constexpr u32 kFirst = kRing + 0x200000, kLast = kRing + 0x200258, kCount = kRing + 0x2004B0, kMost = kRing + 0x2004B4, kDepth = kPool + 0x8AD484 + 0x18;
constexpr u32 kSizes = 150, kPlaceMask = 0x7FFFF, kPoolPlace = 0x1090AA8, kGone = 0x1090AA4, kEnter = 0xCE2218, kLeave = 0xCE2210;
constexpr u32 kRoom = 640;                                                // bytes behind every block, so that a text that is too long for its block is seen and hurts nobody

static void silent(u32 va, const char* name, const char* words, int stack, Pops pops, Gives gives, Act act) { callee(va, {name, words, stack, gives, act, pops, false}); }
static void pool() {
    bigArea(kPool, 0x10000); bigArea(kPool + 0x6A0000, 0x20000); bigArea(kPool + 0x8A0000, 0x10000);
    m32(kPoolPlace) = kPool; m32(kUsed) = 16 + number(2000); fill(kStorage, 0x8000);
    const u32 roomy = number(3); u32 at = 1 + number(20), blocks = 0;     // 0: no place free between two parts
    for (u32 size = 0; size < kSizes; ++size) {
        const u32 free = chance(0.4f) ? 0 : 1 + number(2);
        m32(kFirst + 4 * size) = at; m32(kLast + 4 * size) = (at + free - 1) & kPlaceMask;
        for (u32 i = 0; i < free; ++i) { const u32 block = arena(kRoom); fill(block, kRoom); m32(kRing + 4 * (at + i)) = block + 16; }
        at += free + (roomy == 0 ? 0 : roomy == 1 ? number(2) : 3); blocks += free;
    }
    m32(kCount) = blocks; m32(kMost) = blocks + number(3);
    m32(kEnter) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing});
    m32(kLeave) = madeUp({"LeaveCriticalSection", "x x p28", 1, Gives::Nothing});
    through(0xBD1120); through(0xBD1510); through(0xBD12A0);
    silent(0x419CC0, "the pool", "x x", 0, Pops::All, Gives::Eax, [](Cpu&, Answer& a) { a.eax = kPool; });      // making it is tested elsewhere; ours asks for it without a call
    // blocks of 150 bytes and more
    const u32 heap = arena(8 * kRoom), given = arena(4); fill(heap, 8 * kRoom);
    callee(0xBF9F1A, {"malloc", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = heap + 16 + kRoom * (m32(given)++ & 7); }, Pops::None});
    callee(0xBF9DC8, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    // what ours does without a call
    silent(0xBF7680, "memcpy", "x x x x x", 3, Pops::None, Gives::Nothing, [](Cpu& c, Answer&) { memcpy(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); });
    silent(0xBF9280, "strncpy", "x x x x x", 3, Pops::None, Gives::Nothing, [](Cpu& c, Answer&) {
        const u32 to = argument(c, 0), from = argument(c, 1), n = argument(c, 2); u32 i = 0;
        for (; i < n && m8(from + i); ++i) m8(to + i) = m8(from + i);
        for (; i < n; ++i) m8(to + i) = 0;
    });
}
static u32 aLength() { return chance(0.15f) ? 0 : chance(0.85f) ? 1 + number(24) : oneOf<u32>({72, 73, 74, 75, 147, 148, 149, 150, 151, 200}); }
// a text {length, characters}: width 1 or 2 bytes
static void putText(u32 at, u32 length, u32 width = 1) {
    m32(at) = length; m32(at + 4) = 0;
    if (length == 0 && chance(0.9f)) return;                              // now and then an empty text with a block
    const u32 block = arena(kRoom) + 16; m32(at + 4) = block;
    for (u32 i = 0; i < length * width; ++i) m8(block + i) = static_cast<u8>(chance(0.02f) ? 0 : 1 + number(255));      // a 0 inside is rare, but possible
}
static u32 newText(u32 width = 1) { const u32 at = arena(8); putText(at, aLength(), width); return at; }
static u32 rawText() { const u32 at = arena(8); fill(at, 8); return at; }  // memory nobody has set yet
static u32 cString(u32 most) { const u32 n = number(most), at = arena(n + 1); for (u32 i = 0; i < n; ++i) m8(at + i) = static_cast<u8>(1 + number(127)); return at; }

static void resizeCase(const Function& f, u32 width) {
    pool(); const u32 text = newText(width), length = m32(text);
    u32 wanted = chance(0.1f) ? length : chance(0.1f) ? 0xFFFFFFFF : chance(0.3f) ? length + number(9) - 4 : aLength(); if (static_cast<s32>(wanted) < -1) wanted = 0;
    if (chance(0.04f) && wanted != length) { m32(text) = 0xFFFFFFFF; if (!m32(text + 4)) m32(text + 4) = arena(kRoom) + 16; if (wanted == 0xFFFFFFFF) wanted = 3; }     // it was cut to -1 before
    if (chance(0.03f)) m32(kGone) = 1;                                    // the pool ended before the text
    both(f, text, 0, {wanted, oneOf<u32>({0, 1, 1, 2, 0x80, 0x100, 0xFFFFFF00u, 0xCCCCCC01u})});       // the flag is one byte
}
TWIN(resize) { resizeCase({0x41DD40, "NativeString_Resize", 2, Pops::All, Gives::Nothing}, 1); }
TWIN(resizeWide) { resizeCase({0x4C53E0, "WideString_Resize", 2, Pops::All, Gives::Nothing}, 2); }
TWIN(widen) {
    pool(); through(0x4C53E0); const u32 length = aLength(), from = arena(length + 1);       // plain ASCII: what lies above is decoded on purpose (own/text/utf8_widen.h)
    for (u32 i = 0; i < length; ++i) m8(from + i) = static_cast<u8>(1 + number(127));
    const u32 text = rawText(); if (chance(0.2f)) m32(text) = length;     // what lay there before may look like the right length
    both({0x4C5E60, "WideString_ConstructFromCString", 1, Pops::All, Gives::Eax}, text, 0, {from});
}
TWIN(concat) {
    pool(); through(0x41DD40); const u32 left = newText(), right = chance(0.1f) ? left : newText(), out = chance(0.1f) ? left : chance(0.12f) ? right : rawText();
    both({0x4261A0, "NativeString_Concat", 2, Pops::All, Gives::Eax}, left, 0, {out, right});
}
TWIN(concatPrefix) {
    pool(); for (u32 f : {0x41DD40u, 0x41E870u, 0x4261A0u}) through(f);
    const u32 right = newText(), out = chance(0.1f) ? right : rawText();
    both({0x43C130, "NativeString_ConstructPrefixedHeader", 1, Pops::All, Gives::Eax}, out, cString(chance(0.8f) ? 12 : 200), {right});
}
TWIN(substring) {
    pool(); through(0x41DD40); through(0x426060);
    const u32 text = newText(), length = m32(text), out = chance(0.1f) ? text : rawText();
    s32 at = chance(0.15f) ? -static_cast<s32>(number(6)) : chance(0.4f) ? 0 : static_cast<s32>(number(length + 3)), count = chance(0.2f) ? -1 : chance(0.15f) ? 0x7FFFFFFF : static_cast<s32>(number(length + 4));
    if (chance(0.02f)) at = static_cast<s32>(0x80000000u);
    const u32 first = at < 0 ? 0 : at, taken = static_cast<u32>(count) + (at < 0 ? at : 0);
    if (first < length && first + taken <= length && static_cast<s32>(taken) < 0) count = 1 + number(3), at = static_cast<s32>(first);      // a count below 0 in the middle: the exe fills 4 GB with zeros and ends
    both({0x469840, "NativeString_Substring", 3, Pops::All, Gives::Eax}, text, 0, {out, static_cast<u32>(at), static_cast<u32>(count)});
}
TWIN(resizeStrings) {
    pool(); through(0x41DD40); through(0x426520);
    // ours asks the heap at BF681B where 426520 asks at BF55BE (a jump to it), and does not free an array that has no block: written down here instead
    const u32 heap = arena(256), notes = arena(64); fill(heap, 256); const bool fails = chance(0.03f);
    const auto note = [=](u32 w) { m32(notes + 4 + 4 * (m32(notes)++ & 7)) = w; };
    for (u32 va : {0xBF55BEu, 0xBF681Bu}) silent(va, "new", "x x i", 1, Pops::None, Gives::Eax, [=](Cpu& c, Answer& a) { note(argument(c, 0)); a.eax = fails ? 0 : heap; });
    silent(0xBF6989, "free", "x x i", 1, Pops::None, Gives::Nothing, [=](Cpu& c, Answer&) { if (argument(c, 0)) note(argument(c, 0)); });
    const u32 self = arena(12), count = fails ? number(2) : number(6), capacity = count + (fails ? 0 : number(4)), items = arena(8 * 16);
    fill(items, 8 * 16); for (u32 i = 0; i < count; ++i) putText(items + 8 * i, aLength());
    m32(self) = capacity || chance() ? items : 0; m32(self + 4) = count; m32(self + 8) = capacity;
    u32 wanted = fails ? count : number(count + 7);
    if (fails) { m32(self + 8) = 0; wanted = 1; }                         // no memory: the exe leaves the null place out
    else if (count == 0 && chance(0.1f)) { m32(self + 8) = 0xFFFFFFFF; wanted = 0; }      // room below 0: one place is taken
    both({0x427110, "NativeStringVector_Resize", 1, Pops::All, Gives::Nothing}, self, 0, {wanted});
}

// ---- the glyphs of a font: a search tree {left, parent, right, character, glyph, black, isEnd}, the end node carries first, root and last
static u32 newFont(u32 count, u16* characters) {
    const u32 font = arena(0xC0), head = arena(0x18); fill(font, 0xC0); fill(head, 0x18); m8(head + 0x15) = oneOf<u8>({1, 1, 0x80});
    m32(font + 4) = head; m32(font + 8) = count; m32(head) = m32(head + 4) = m32(head + 8) = head;
    for (u32 i = 0; i < count; ++i) {
        const u16 key = chance(0.8f) ? static_cast<u16>(32 + number(60)) : static_cast<u16>(number(0x10000)); characters[i] = key;
        const u32 node = arena(0x18); fill(node, 0x18); m16(node + 0xC) = key; m8(node + 0x15) = 0; m32(node) = m32(node + 8) = head;
        u32 above = head, place = head + 4;
        while (m32(place) != head) { above = m32(place); place = key < m16(above + 0xC) ? above : above + 8; }
        m32(place) = node; m32(node + 4) = above;
    }
    return font;
}
TWIN(findGlyph) {
    u16 have[40]; const u32 count = chance(0.1f) ? 0 : number(40), font = newFont(count, have), place = arena(8), key = arena(4); fill(place, 8); fill(key, 4);
    m16(key) = count && chance(0.6f) ? have[number(count)] : chance(0.8f) ? static_cast<u16>(30 + number(66)) : oneOf<u16>({0, 0x7FFF, 0x8000, 0xFFFF});
    both({0xAD4370, "STL_Tree_LboundU16", 2, Pops::All, Gives::Eax}, font, 0, {place, chance(0.1f) ? place : key});
}
TWIN(glyphAt) {
    u16 have[8]; const u32 font = newFont(1 + number(8), have), head = m32(font + 4), place = arena(8), root = m32(head + 4), kind = number(4);
    m32(place) = kind == 1 ? 0 : font; m32(place + 4) = kind == 2 ? head : chance() ? root : m32(head);
    // the game ends in it; here it puts the place right, so that both sides can go on
    callee(0xBF6713, {"invalidParameter", "x x", 0, Gives::Nothing, [=](Cpu&, Answer&) { if (!m32(place)) m32(place) = font; else m32(place + 4) = root; }});
    both({0xAD3E70, "the value of a place", 0, Pops::All, Gives::Eax}, place, 0, {});
}

TWIN(readWord) {
    const u32 stream = arena(8), vtable = arena(4 * 32), no = madeUp({"a slot not to be called", "x x"}), told = chance(0.3f) ? 0 : arena(4), value = number(0x10000), bytes = number(3);
    for (u32 i = 0; i < 32; ++i) m32(vtable + 4 * i) = no;
    m32(stream) = vtable; if (told) m32(told) = number(100);
    m32(vtable + 4 * 9) = madeUp({"read", "i x o2 i i", 3, Gives::Eax, [=](Cpu& c, Answer& a) {
        for (u32 i = 0; i < bytes; ++i) m8(argument(c, 0) + i) = static_cast<u8>(value >> 8 * i);
        if (argument(c, 2)) m32(argument(c, 2)) = bytes;
        a.eax &= 0xFFFF;                                                  // the exe leaves the upper half of it in eax; its readers (AA010C, AA050D, AA051F, AD4F38 ...) take ax only
    }});
    both({0xBE4320, "Stream_ReadWord", 1, Pops::All, Gives::Eax}, stream, 0, {told});
}

// ---- the tokens of a scene file
constexpr Function kPeekByte{0x8D8900, "SceneTokenizer_PeekByte", 0, Pops::All, Gives::Al};
constexpr Function kPeekToken{0x8D8A70, "SceneTokenizer_PeekToken", 0, Pops::All, Gives::Eax};
constexpr Function kConsume{0x8D8960, "SceneTokenizer_ConsumeToken", 0, Pops::All, Gives::Nothing};
static std::string sceneText() {
    std::string s; const u32 pieces = number(14);
    for (u32 i = 0; i < pieces; ++i) {
        switch (number(12)) {
            case 0: s += oneOf({" ", "\t", "\r\n", "\n\n", ",", " , ", "\n"}); break;
            case 1: s += oneOf({"//", "// a \"note\" { 1 }", "//x/*", "///"}); if (chance(0.7f)) s += "\n"; break;
            case 2: s += oneOf({"/* a\n b */", "/**/", "/*/", "/* **/", "/* open", "/*\"*/"}); break;
            case 3: s += oneOf({"\"a name\"", "\"\"", "\"two\nlines, {x}\"", "\"// no comment\"", "\"open"}); break;
            case 4: case 5: s += oneOf({"{", "}", "=", "(", ";", "{}", "/", "*", "/ /", "a/b", "a//b", "=="}); break;
            case 6: s += std::to_string(number(2000)) + oneOf({"", ".5", "e3", "m"}); break;
            case 7: if (chance(0.2f)) s += std::string(1, '\0'); break;
            case 8: s += static_cast<char>(128 + number(128)); break;
            default: for (u32 n = 1 + number(9); n--;) s += static_cast<char>('a' + number(26)); if (chance()) s += ' ';
        }
    }
    return s;
}
static u32 newTokenizer(const std::string& s, const char* delimiters) {
    const u32 self = arena(0x838), text = arena(static_cast<u32>(s.size()) + 1), set = arena(40);
    fill(self, 0x838); memcpy(&m8(text), s.data(), s.size()); strcpy(&reinterpret_cast<char&>(m8(set)), delimiters);
    m8(self + 0x805) = m8(self + 0x808) = m8(self + 0x809) = 0; m32(self + 0x818) = set; m32(self + 0x81C) = number(100);
    m32(self + 0x82C) = text; m32(self + 0x830) = static_cast<u32>(s.size()); m32(self + 0x834) = 0;
    through(0x8D8900); through(0x8D8A50);
    unreached(0x8D8AE2, "before a blank the next byte is always there: the caller has read it, and after a comment the end was asked for"); unreached(0x8D8B07, "the same");
    silent(0xBF86F0, "strchr", "x x x x", 2, Pops::None, Gives::Eax, [](Cpu& c, Answer& a) {
        for (u32 at = argument(c, 0);; ++at) { if (m8(at) == (argument(c, 1) & 0xFF)) { a.eax = at; return; } if (!m8(at)) { a.eax = 0; return; } }
    });
    silent(0xBFB7B0, "strncat", "x x x x x", 3, Pops::None, Gives::Nothing, [](Cpu& c, Answer&) {
        u32 to = argument(c, 0); const u8 byte = m8(argument(c, 1)); while (m8(to)) ++to;
        if (byte) { m8(to) = byte; m8(to + 1) = 0; }
    });
    return self;
}
static const char* aSet() { return oneOf({"", "{}=();", "{}", "\"{}", "/*", "a\n "}); }
TWIN(tokens) {                                                            // a whole file, token by token, as the readers do it
    const std::string s = sceneText(); const u32 self = newTokenizer(s, aSet()), steps = 6 + number(30), again = number(4);
    bothInTurn("tokens of a file", [&](const Step& step) {
        for (u32 i = 0; i < steps; ++i) { step(kPeekToken, self, {}); if (i % 4 == again) step(kPeekToken, self, {}); step(kConsume, self, {}); }
    });
}
TWIN(tokenFromAnywhere) {                                                 // one call from any state
    const std::string s = sceneText(); const u32 self = newTokenizer(s, aSet()), size = static_cast<u32>(s.size());
    const u32 at = number(size + 1); m32(self + 0x834) = at;
    if (chance() && at) { m8(self + 0x808) = oneOf<u8>({1, 1, 0x80}); m8(self + 0x807) = m8(m32(self + 0x82C) + at - 1); }
    if (chance(0.1f)) m8(self + 0x809) = 1;
    if (chance(0.1f)) m8(self + 0x805) = oneOf<u8>({1, 0x40});
    const u32 length = number(30); m8(self + 5 + length) = 0; for (u32 i = 0; i < length; ++i) m8(self + 5 + i) |= 1;
    both(kPeekByte, self, 0, {});
    both({0x8D8A50, "SceneTokenizer_AdvanceByte", 0, Pops::All, Gives::Al}, self, 0, {});
    both(kPeekToken, self, 0, {});
    both(kConsume, self, 0, {});
}
TWIN(longToken) {                                                         // up to the 1023 letters that have a place, the closing quote is one of them. A longer one is cut by ours (memreview; tests/mem_review/scene_tokens_test.cpp), the exe goes on over lastToken
    const bool closed = chance(); const u32 most = closed ? 1022 : 1023, n = chance(0.5f) ? 900 + number(most - 899) : most; std::string s = chance() ? "\"" : "";
    for (u32 i = 0; i < n; ++i) s += static_cast<char>('a' + number(26));
    if (closed) s += "\" b";
    both(kPeekToken, newTokenizer(s, "{}"), 0, {});
}
