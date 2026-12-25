// cases_text_records.cpp - own/text/record_lists.cpp and text_blocks.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/text/library_string.cpp own/text/record_lists.cpp own/text/text_blocks.cpp
// helpers: 408120 408720 4087F0 408B60 A45150 BED290
// lifted: 588640 A44B60 A45510 A45620 A456D0 A45F70 A46010 A46760 BEC7B0 BEC990 BED370 AEE1E0 AF5660 AF56C0 9500A0 9502E0 950320
#include "world_lists.h"
using namespace twin;

static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
static void records() {
    lists(); for (u32 va : {0x408120u, 0x408720u, 0x4087F0u, 0x408B60u, 0xA44B60u, 0xA45150u, 0xA456D0u, 0x588640u, 0xA46010u, 0xBEC7B0u, 0xBED290u}) through(va);
    const auto safe = [](Cpu& c, Answer& r) { const u32 n = argument(c, 3); if (n <= argument(c, 1)) std::memmove(&m8(argument(c, 0)), &m8(argument(c, 2)), n); r.eax = 0; };
    callee(0xBF672C, {"memcpy_s", "x x i i i i", 4, Gives::Eax, safe, Pops::None, false}); callee(0xBF67A7, {"memmove_s", "x x i i i i", 4, Gives::Eax, safe, Pops::None, false});
    callee(0x4089E0, {"grow", "i x i i", 2, Gives::Eax, [](Cpu& c, Answer& r) {                                                                // a fresh string gets its first block; still a function of the game
        const u32 room = argument(c, 0) | 15, block = newBlock(room + 1), kept = argument(c, 1); std::memcpy(&m8(block), &m8(c.ecx + 4), kept); m8(block + kept) = 0;
        m32(c.ecx + 4) = block; m32(c.ecx + 0x18) = room; m32(c.ecx + 0x14) = kept; r.eax = block; }});
}
static u32 putLibraryString(u32 at) {                                     // {allocator, 16 bytes or a block, length, room}
    const char* const text = oneOf<const char*>({"", "Admiral", "fifteen letters", "sixteen letters!", "a name that is too long for the place inside"});
    const u32 n = static_cast<u32>(std::strlen(text)); m32(at + 0x14) = n; m32(at + 0x18) = n < 16 ? 15 : n + number(9);
    const u32 to = n < 16 ? at + 4 : m32(at + 4) = newBlock(m32(at + 0x18) + 1); std::memcpy(&m8(to), text, n + 1); return at;
}
static u32 namedId() { const u32 r = raw(0x28); putLibraryString(r + 8); return r; }
constexpr Function kErase{0xA45620, "eraseNamedId", 3, Pops::All, Gives::Eax}, kEraseCharacter{0xBEC990, "eraseCharacter", 3, Pops::All, Gives::Eax};
static u32 list(u32 count, u32 nodeBytes, bool named) {
    const u32 l = arena(12), head = newBlock(nodeBytes); m32(l) = 0x7E57; m32(l + 4) = head; m32(l + 8) = count; u32 last = head;
    for (u32 i = 0; i < count; ++i) { const u32 node = newBlock(nodeBytes); fill(node + 8, nodeBytes - 8); if (named) putLibraryString(node + 16); m32(last) = node; m32(node + 4) = last; last = node; }
    m32(last) = head; m32(head + 4) = last; return l;
}
static u32 node(u32 l, u32 i) { u32 at = m32(l + 4); for (; i; --i) at = m32(at); return at; }
TWIN(namedIds) {
    records(); const u32 value = namedId(), n = number(4), l = list(n, 0x30, true), it = arena(8);
    both({0xA44B60, "copyNamedId", 0, Pops::All, Gives::Nothing}, chance(0.2f) ? 0 : raw(0x28), value, {});
    both({0xA456D0, "newNamedId", 3, Pops::All, Gives::Eax}, 0, 0, {number(99), number(99), value});
    both({0xA46010, "insertNamedIds", 4, Pops::All, Gives::Nothing}, l, 0, {number(9), node(l, number(n + 1)), number(3), value});
    both({0xA46760, "prependNamedIds", 2, Pops::All, Gives::Nothing}, l, 0, {number(3), value});
    both({0xA45510, "clearNamedIds", 0, Pops::All, Gives::Nothing}, l, 0, {});
    both(kErase, l, 0, {it, l, node(l, number(n + 1))});
    const u32 entry = raw(0x3C); putLibraryString(entry); both({0x588640, "copySessionEntry", 1, Pops::All, Gives::Eax}, raw(0x3C), 0, {entry});
    both({0xA45F70, "newSessionEntry", 3, Pops::All, Gives::Eax}, 0, 0, {number(99), number(99), entry});
}
TWIN(typed) {
    records(); const u32 n = number(4), q = list(n, 12, false), letter = raw(4), it = arena(8);
    both({0xBEC7B0, "newCharacter", 3, Pops::All, Gives::Eax}, 0, 0, {number(99), number(99), letter}); both({0xBED370, "queueCharacter", 1, Pops::All, Gives::Nothing}, q, 0, {letter});
    both(kEraseCharacter, q, 0, {it, q, node(q, number(n + 1))});
    for (u32 l : {0xA4563Eu, 0xBEC9AEu}) unreached(l, "a place without a list: the exe reads the list of nothing behind the complaint, see the call of our side alone");
    const u32 one = list(1, 12, false); oursAlone(kEraseCharacter, one, {it, 0, node(one, 1)}, [=](u32) { expect(m32(one + 8) == 0 && callsOut() == 2, "a place without a list is complained about"); });
}
TWIN(pooled) {
    records(); const u32 a = raw(4), b = raw(4); const auto text = [] { return chance(0.3f) ? 0 : textBlock(someText()); };
    both({0xAEE1E0, "releaseText", 1, Pops::All, Gives::Nothing}, raw(4), 0, {textBlock(someText())});
    both({0xAF5660, "construct", 1, Pops::All, Gives::Eax}, a, 0, {text()}); m32(a) = text(); m32(b) = text();
    both({0xAF56C0, "assign", 1, Pops::All, Gives::Eax}, a, 0, {b});
}
TWIN(chunks) {
    unreached(0x950313, "operator new gives no null"); records(); const u32 l = raw(0x20), n = number(4); u32 length = 0, last = 0; const u32 gone = madeUp({"chunk.delete", "i x i", 1, Gives::Nothing}); m32(l + 0x14) = 0;
    for (u32 i = 0; i < n; ++i) { const u32 c = newBlock(0x80C), used = number(60); m32(c) = table({gone}); fill(c + 4, used); m32(c + 0x804) = used; m32(c + 0x808) = 0; m32(last ? last + 0x808 : l + 0x14) = c; last = c; length += used; }
    m32(l + 0x18) = last; m32(l + 0x1C) = length;
    both({0x9500A0, "joinChunks", 0, Pops::All, Gives::Eax}, l, 0, {}); both({0x950320, "clearChunks", 0, Pops::All, Gives::Nothing}, l, 0, {}); both({0x9502E0, "beginChunks", 0, Pops::All, Gives::Nothing}, l, 0, {});
}
