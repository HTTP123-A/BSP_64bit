// cases_text_lists.cpp - own/text/string_lists.cpp and string_records.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/text/wide_string.cpp own/text/string_lists.cpp own/text/string_records.cpp
// helpers: 7740B0 770FA0 773740 44BCB0 41DD40 426060 4C3020 4D26A0 4CE6F0 4CE780 76E990 7745A0 443D00 498FF0 4954F0 48F400 48DA50 432050 432360 505AD0 44D0C0 432090 42BF40 4C2140 427110
// lifted: 426520 4CDC20 543E50 5EFBA0 5F1930 BF0AC0 B80C70 B80E10 BF0BD0 BF0C60 427AC0 427AE0 4324A0 506C80 4D05E0 774050 4D0A10 4D48A0 7750E0 4D0990 773FD0 557A90 4C7F10 4C95D0 82B170 82B270 646E20 622F90 5FF330 5FF4D0 4D6F70 4D28A0 4D45A0 5FE430 4CC650 A9F460 737CE0 61F630 84FC50
#include "world_lists.h"
using namespace twin;

constexpr u32 kBelow = 0xFFFFFFFF;
constexpr Function kReserve{0x426520, "reserve", 1, Pops::All, Gives::Nothing}, kAppend{0x4CDC20, "append", 1, Pops::All, Gives::Nothing}, kRemove{0x5F1930, "removeAt", 1, Pops::All, Gives::Nothing};
static const char* kNew = "operator new gives no null, a place in a block is never null";

TWIN(array) {
    for (u32 l : {0x4265CDu, 0x4CDCC4u}) unreached(l, kNew);
    lists(); const u32 a = stringArray(arena(12)), room = m32(a + 8), s = newString(someName());
    both(kReserve, a, 0, {oneOf<u32>({0, 1, room, room + 1, room + 5, kBelow})});
    both(kAppend, a, 0, {s});
    both({0x543E50, "copyArray", 1, Pops::All, Gives::Eax}, a, 0, {stringArray(arena(12))});
}
TWIN(appendOwn) {                                                         // a string of the array itself: with room as the exe, else the exe reads the block it has given back
    lists(); const u32 a = stringArray(arena(12), 2, 3); both(kAppend, a, 0, {m32(a) + 8 * number(2)});
    putString(m32(a) + 8, "Yamato"); m32(a + 8) = 2;
    oursAlone(kAppend, a, {m32(a) + 8}, [=](u32) { expect(m32(a + 4) == 3 && m32(m32(a) + 16) == 6 && m8(m32(m32(a) + 20)) == 'Y', "its own string, although the block is a new one"); });
}
TWIN(indexOf) {
    unreached(0x5EFBDDu, "the lengths were just found equal"); lists(); const u32 a = stringArray(arena(12), number(6), 6), s = newString(someName()); if (chance(0.3f)) { m32(s) = 4; m32(s + 4) = literal("hOOd"); }
    both({0x5EFBA0, "indexOf", 1, Pops::All, Gives::Eax}, a, 0, {s});
}
TWIN(removeAt) {
    lists(); const u32 n = 1 + number(5), a = stringArray(arena(12), n, n);
    both(kRemove, a, 0, {chance(0.2f) ? kBelow : number(n)});
    const u32 left = m32(a + 4); oursAlone(kRemove, a, {chance() ? left : 0xFFFFFFFE}, [=](u32) { expect(m32(a + 4) == left && callsOut() == 0, "an index outside the list removes nothing"); });
}
TWIN(cellAt) {
    for (u32 l : {0xBF0B24u, 0xBF0B57u}) unreached(l, "the new string is empty: it has no block");
    lists(); const u32 a = stringArray(arena(12)); both({0xBF0AC0, "cellAt", 1, Pops::All, Gives::Eax}, a, 0, {number(9)});
}
constexpr Function kAppendRow{0xBF0BD0, "appendRow", 1, Pops::All, Gives::Nothing}, kResizeRows{0xB80E10, "resizeRows", 1, Pops::All, Gives::Nothing};
TWIN(table) {
    for (u32 l : {0xB80CFFu, 0xB80E46u, 0xBF0C34u}) unreached(l, kNew);
    lists(); const u32 n = number(4), room = n + number(3), t = stringTable(arena(12), n, room);
    both({0xB80C70, "reserveRows", 1, Pops::All, Gives::Nothing}, t, 0, {oneOf<u32>({0, room, room + 1, room + 3, kBelow})});
    both(kResizeRows, t, 0, {oneOf<u32>({0, n, n + 1, number(7)})});
    both(kAppendRow, t, 0, {stringArray(arena(12))});
    both({0xBF0C60, "rowAt", 1, Pops::All, Gives::Eax}, t, 0, {number(6)});
    oursAlone(kResizeRows, t, {kBelow}, [=](u32) { expect(m32(t + 4) == 0, "a count below 0 is none"); });
}

TWIN(vector) {
    lists(); const u32 n = number(5), room = n + number(3), v = stringVector(arena(16), n, room), m = number(6), from = chance(0.1f) ? v : stringVector(arena(16), m, m + number(2));
    unreached(0x506CEC, "a list that is not empty has a block"); unreached(0x506D00, "a list that is not empty has a block"); unreached(0x506D8B, "a list that is not empty has a block"); unreached(0x506D8F, "a list that is not empty has a block");
    unreached(0x506D30, "a list with enough room has a block"); unreached(0x506D36, "a list with enough room has a block"); unreached(0x506DB9, "the library asks for at least one string here");
    both({0x427AC0, "sizeOf", 0, Pops::All, Gives::Eax}, v, 0, {});
    both({0x427AE0, "bindingAt", 1, Pops::All, Gives::Eax}, v, 0, {oneOf<u32>({0, n, n ? n - 1 : 0, number(6), kBelow})});
    both({0x506C80, "assignVector", 1, Pops::All, Gives::Eax}, v, 0, {from});
    both({0x4324A0, "destroyVector", 0, Pops::All, Gives::Nothing}, v, 0, {});
    const u32 none = arena(16); fill(none, 16); m32(none + 4) = 0; both({0x4324A0, "destroyVector", 0, Pops::All, Gives::Nothing}, none, 0, {});
}

TWIN(list) {
    lists(); const bool network = chance(); const u32 n = number(5), l = stringList(arena(12), n, network ? 2 : 0), to = arena(12), it = arena(8); fill(to, 12); fill(it, 8);
    const auto node = [=](u32 i) { u32 at = m32(l + 4); for (; i; --i) at = m32(at); return at; };
    both({network ? 0x7750E0u : 0x4D48A0u, "constructCopy", 1, Pops::All, Gives::Eax}, to, 0, {l});
    both({network ? 0x773FD0u : 0x4D0990u, "erase", 3, Pops::All, Gives::Eax}, l, 0, {it, l, node(number(n + 1))});
    both({network ? 0x774050u : 0x4D05E0u, "clearList", 0, Pops::All, Gives::Nothing}, l, 0, {});
    if (!network) both({0x4D0A10, "destroyList", 0, Pops::All, Gives::Nothing}, l, 0, {});
}
TWIN(eraseWithoutList) { for (u32 l : {0x4D09AEu, 0x773FEEu}) unreached(l, "a place without a list: the exe reads the list of nothing behind the complaint, see the call of our side alone"); lists(); const bool network = chance(); const u32 l = stringList(arena(12), 1, network ? 2 : 0), it = arena(8), node = m32(m32(l + 4)), other = stringList(arena(12), 0); const u32 of = chance() ? other : l;
    both({network ? 0x773FD0u : 0x4D0990u, "erase", 3, Pops::All, Gives::Eax}, l, 0, {it, of, node});
    const u32 last = stringList(arena(12), 1); oursAlone({0x4D0990, "erase", 3, Pops::All, Gives::Eax}, last, {it, 0, m32(m32(last + 4))}, [=](u32) { expect(m32(last + 8) == 0 && callsOut() >= 2, "a place without a list is complained about"); }); }
TWIN(takeFirst) {
    unreached(0x557AC1, "an empty list"); unreached(0x557AC6, "an empty list: the exe copies a string out of the head of the ring, see the call of our side alone"); unreached(0x557AF9, "the string goes to another place");
    lists(); const u32 l = stringList(arena(12), 1 + number(3)), out = arena(8), nothing = stringList(arena(12), 0); fill(out, 8); putString(m32(nothing + 4) + 8, "no string");
    constexpr Function f{0x557A90, "takeFirst", 1, Pops::All, Gives::Eax};
    both(f, l, 0, {out}); oursAlone(f, nothing, {out}, [=](u32) { expect(m32(out) == 0 && m32(out + 4) == 0 && callsOut() == 1 && m32(nothing + 8) == 0, "nothing to take is a complaint and an empty string"); });
}

// ---- a set of names: node {left, parent, right, name, black, isEnd}
TWIN(find) {
    unreached(0x4C7F31u, "there is a set"); lists(); static const char* kNames[7] = {"", "bismarck", "Hood", "kongo", "Prinz Eugen", "tirpitz", "Yamato"};
    const u32 set = arena(12), head = newBlock(24), n = number(8), out = arena(8); m32(set + 4) = head; m32(set + 8) = n; m8(head + 0x14) = m8(head + 0x15) = 1;
    const std::function<u32(u32, u32, u32)> grow = [&](u32 from, u32 to, u32 above) -> u32 {
        if (from >= to) return head;
        const u32 mid = (from + to) / 2, node = newBlock(24); putString(node + 12, kNames[mid]); m16(node + 0x14) = 1; m32(node + 4) = above; const u32 left = grow(from, mid, node), right = grow(mid + 1, to, node); m32(node) = left; m32(node + 8) = right; return node; };
    const u32 root = grow(0, n, head); m32(head + 4) = root; u32 a = root, z = root; while (a != head && m32(a) != head) a = m32(a); while (z != head && m32(z + 8) != head) z = m32(z + 8); m32(head) = a; m32(head + 8) = z;
    both({0x4C7F10, "find", 2, Pops::All, Gives::Eax}, set, 0, {out, newString(oneOf<const char*>({"", "HOOD", "hood", "Bismarck", "yamato", "aa", "zz", "kong", "tirpitz"}))});
}

// ---- records
static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
static u32 pair() { const u32 p = raw(0x14); putString(p, someText()); putString(p + 8, someText()); return p; }
static void self() { for (u32 l : {0x82B1C6u, 0x82B20Au, 0x82B2C6u, 0x82B309u, 0x646E76u, 0x646EB9u, 0x622FE6u, 0x62302Au, 0x5FF385u, 0x5FF525u, 0x4D6FC5u, 0x5FE485u, 0xA9F49Bu, 0x4C9627u, 0x84FCA7u, 0x557AF9u}) unreached(l, "never copied from itself"); }
TWIN(pairs) {
    lists(); const u32 a = newString(someText()), p = pair();
    both({0x82B170, "constructPair", 2, Pops::All, Gives::Eax}, raw(16), 0, {a, chance(0.2f) ? a : newString(someText())});
    both({chance() ? 0x82B270u : 0x646E20u, "copyPair", 1, Pops::All, Gives::Eax}, raw(16), 0, {p});
    const u32 value = raw(12); putString(value, someText()); both({0x622F90, "constructNumbered", 2, Pops::All, Gives::Eax}, raw(0x14), 0, {a, value});
    const u32 itself = pair(); both({chance() ? 0x82B270u : 0x646E20u, "copyPair", 1, Pops::All, Gives::Eax}, itself, 0, {itself}); both({0x82B170, "constructPair", 2, Pops::All, Gives::Eax}, itself, 0, {itself, itself + 8});
}
TWIN(namedLists) {
    lists(); const u32 n = raw(0x2C); putString(n, someText()); stringList(n + 8, number(4)); const u32 to = raw(0x2C), other = raw(0x2C);
    both({0x5FF330, "constructNamedList", 2, Pops::All, Gives::Eax}, raw(0x14), 0, {newString(someText()), n + 8});
    both({0x5FF4D0, "copyNamedList", 1, Pops::All, Gives::Eax}, to, 0, {n});
    both({0x4D6F70, "copyAlias", 1, Pops::All, Gives::Eax}, other, 0, {n});
    both({chance() ? 0x4D28A0u : 0x4D45A0u, "destroyNamedList", 0, Pops::All, Gives::Nothing}, n, 0, {});
}
TWIN(namedHint) {
    lists(); const u32 n = raw(0x20); putString(n, someText()); callee(0x5FE010, {"copyHint", "i x i", 1, Gives::Eax}); callee(0x4C8F00, {"destroyHint", "i x", 0, Gives::Nothing});
    both({0x5FE430, "copyNamedHint", 1, Pops::All, Gives::Eax}, raw(0x20), 0, {n}); both({0x4CC650, "destroyNamedHint", 0, Pops::All, Gives::Nothing}, n, 0, {});
}
TWIN(entries) {
    lists(); const u32 e = raw(16), three = raw(24), name = newString(someText()), value = raw(12); putString(value, someText());
    both({0xA9F460, "constructEntry", 1, Pops::All, Gives::Eax}, e, 0, {name});
    putString(e, someText()); putWide(e + 8, someText()); both({0x737CE0, "destroyEntry", 0, Pops::All, Gives::Nothing}, e, 0, {});
    for (u32 i = 0; i < 3; ++i) putString(three + 8 * i, someText()); both({0x61F630, "destroyThree", 0, Pops::All, Gives::Nothing}, three, 0, {});
    const u32 a = 0x5000 + number(9), b = 0x6000 + number(9), d = 0x7000 + number(9), black = number(2);
    both({0x4C95D0, "constructNode", 5, Pops::All, Gives::Eax}, raw(0x18), 0, {a, b, d, name, black});
    both({0x84FC50, "constructNumberNode", 5, Pops::All, Gives::Eax}, raw(0x1C), 0, {a, b, d, value, black});
}
