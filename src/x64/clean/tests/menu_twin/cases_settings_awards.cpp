// cases_settings_awards.cpp - own/settings/awards.cpp and own/text/fonts.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/settings/awards.cpp own/text/fonts.cpp
// helpers: 41DD40 443D00 4FBAD0 4870F0 5071B0 505FC0 501FA0 487110 4F6210 AC3400 4857F0 48FC80
// lifted: 5020A0 502110 506270 509830 50A210 50A380 50AE60 50FC30 5097D0 AC3570 AC3610 AC3690 AC36F0
#include "world_lists.h"
#include <functional>
using namespace twin;

static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
static void awards() {
    lists(); for (u32 va : {0x4FBAD0u, 0x4870F0u, 0x5071B0u, 0x505FC0u, 0x501FA0u, 0x487110u, 0x4857F0u, 0x48FC80u, 0x4F6210u, 0xAC3400u, 0x5020A0u, 0x502110u, 0x506270u, 0x509830u, 0x50A210u, 0x50AE60u}) through(va);
    callee(0x43F6A0, {"newWords", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = newBlock(4 * c.ecx); }}); const auto safe = [](Cpu& c, Answer& r) { std::memmove(&m8(argument(c, 0)), &m8(argument(c, 2)), argument(c, 3)); r.eax = 0; };
    callee(0xBF67A7, {"memmove_s", "x x i i i i", 4, Gives::Eax, safe, Pops::None, false});
}
// a record: name 0, a word 8, three texts C 14 1C, a byte 24, {name 28, list 30}, words 3C 40, numbers {?, first, last, limit} 44
static u32 numberList(u32 at) { const u32 n = number(4), head = newBlock(12); m32(at + 4) = head; m32(at + 8) = n; u32 last = head; for (u32 i = 0; i < n; ++i) { const u32 node = newBlock(12); m32(node + 8) = number(99); m32(last) = node; m32(node + 4) = last; last = node; } m32(last) = head; m32(head + 4) = last; return at; }
static u32 record(u32 at) {
    fill(at, 0x54); for (u32 s : {0u, 0xCu, 0x14u, 0x1Cu, 0x28u}) putString(at + s, someText()); numberList(at + 0x30);
    const u32 n = number(5), room = n + number(3), block = room ? newBlock(4 * room) : 0; for (u32 i = 0; i < n; ++i) m32(block + 4 * i) = number(1000); m32(at + 0x48) = block; m32(at + 0x4C) = block + 4 * n; m32(at + 0x50) = block + 4 * room; return at;
}
static void self() { for (u32 l : {0x509885u, 0x50A260u, 0x50A2A7u, 0x50A2E9u, 0x50A32Bu, 0x50A3D5u, 0x50AEB5u}) unreached(l, "never copied from itself"); }
TWIN(records) {
    awards(); const u32 r = record(raw(0x5C) + 8), named = putString(r - 8, someName()), empty = raw(0x5C);
    both({0x502110, "constructNameList", 0, Pops::All, Gives::Eax}, empty, 0, {}); both({0x506270, "constructRecord", 0, Pops::All, Gives::Eax}, empty, 0, {}); both({0x509830, "copyNameList", 1, Pops::All, Gives::Eax}, empty, 0, {r + 0x28});
    both({0x50A210, "copyRecord", 1, Pops::All, Gives::Eax}, empty, 0, {r}); both({0x50A380, "copyNamedRecord", 1, Pops::All, Gives::Eax}, empty, 0, {named});
    both({0x50AE60, "constructNamedRecord", 2, Pops::All, Gives::Eax}, empty, 0, {newString(someName()), r}); both({0x5020A0, "destroyNamedRecord", 0, Pops::All, Gives::Nothing}, named, 0, {});
}
// ---- a map: node {left, parent, right, name, value, black, isEnd}, the names in order without case
static const char* const kInOrder[] = {"", "bismarck", "Hood", "kongo", "Prinz Eugen", "tirpitz", "Yamato"};
static u32 map(u32 at, u32 bytes, const std::function<void(u32)>& fillValue) {
    const u32 n = number(8), head = newBlock(bytes + 16); m32(at) = 0x7E57; m32(at + 4) = head; m32(at + 8) = n; m8(head + 12 + bytes) = m8(head + 13 + bytes) = 1;
    const std::function<u32(u32, u32, u32)> grow = [&](u32 from, u32 to, u32 above) -> u32 {
        if (from >= to) return head;
        const u32 mid = (from + to) / 2, node = newBlock(bytes + 16); putString(node + 12, kInOrder[mid]); fillValue(node + 20); m8(node + 12 + bytes) = 1; m8(node + 13 + bytes) = 0; m32(node + 4) = above;
        const u32 left = grow(from, mid, node), right = grow(mid + 1, to, node); m32(node) = left; m32(node + 8) = right; return node; };
    const u32 root = grow(0, n, head); m32(head + 4) = root; u32 a = root, z = root; while (a != head && m32(a) != head) a = m32(a); while (z != head && m32(z + 8) != head) z = m32(z + 8); m32(head) = a; m32(head + 8) = z; return at;
}
static const char* wanted() { return oneOf<const char*>({"", "HOOD", "hood", "Bismarck", "yamato", "aa", "zz", "kong", "tirpitz", "Prinz Eugen"}); }
TWIN(findAward) {
    awards(); const u32 awardMap = map(arena(12), 0x5C, [](u32 at) { record(at); });
    callee(0x50E1C0, {"insertRecord", "i x o8 i i x", 4, Gives::Eax, [](Cpu& c, Answer& r) {                                                    // a new node with the entry as it came; its plain words are not compared:
        const u32 out = argument(c, 0), entry = argument(c, 3), node = newBlock(0x6C); m32(node) = argument(c, 2); std::memcpy(&m8(node + 12), &m8(entry), 0x5C);  // the exe hands on what lay on its stack
        for (u32 at : {0x10u, 0x2Cu, 0x38u, 0x44u, 0x48u, 0x4Cu}) m32(node + 12 + at) = 0; m32(out) = argument(c, 1); m32(out + 4) = m8(0x108FF20) ? m32(argument(c, 1) + 4) : node; r.eax = out; }});
    m8(0x108FF20) = chance(0.1f);                                         // the place that comes back is the end: a complaint
    unreached(0x50FC68, "there is a table"); unreached(0x50FCE6, "there is a table");
    both({0x50FC30, "findAward", 1, Pops::All, Gives::Eax}, awardMap, 0, {newString(wanted())});
}
TWIN(counters) {
    awards(); const u32 profile = raw(0xAC), other = arena(12), way = number(12); map(profile + 0xA0, 12, [](u32 at) { m32(at) = 1 + number(50); });
    callee(0x4C8B80, {"findCounter", "i x o8 i", 2, Gives::Eax, [=](Cpu& c, Answer& r) {
        const u32 out = argument(c, 0), name = argument(c, 1), head = m32(c.ecx + 4); u32 node = m32(head);                                      // the first one that has this length, else none
        while (node != head && m32(node + 12) != m32(name)) { u32 up = m32(node + 8); if (up != head) while (m32(up) != head) up = m32(up); else { u32 from = node; up = m32(node + 4); while (up != head && m32(up + 8) == from) from = up, up = m32(up + 4); } node = up; }
        m32(out) = way == 0 ? 0 : way == 1 ? other : c.ecx; m32(out + 4) = node; r.eax = out; }});
    const u32 answer = arena(4); m32(answer) = number(100); callee(0x5070C0, {"counterFor", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = answer; }});
    both({0x5097D0, "namedCounter", 1, Pops::All, Gives::Eax}, profile, 0, {newString(wanted())});
}
TWIN(fonts) {
    unreached(0xAC35BF, "both lengths are the same here, and the first is not 0"); for (u32 l : {0xAC358Cu, 0xAC359Au, 0xAC35E2u, 0xAC35F0u, 0xAC362Cu, 0xAC363Au, 0xAC3652u, 0xAC3733u, 0xAC3741u, 0xAC3762u}) unreached(l, "the loop compares its place with itself, or with the end it has just asked for");
    awards(); callee(0xAD53A0, {"font.destroy", "i x", 0, Gives::Nothing}); callee(0xAD51D0, {"font.replacePath", "i x i i", 2, Gives::Nothing});
    const u32 f = arena(16), n = number(5), head = newBlock(12); m32(f) = 5; m32(f + 8) = head; m32(f + 12) = n; u32 last = head; m32(0xF8BF44) = f;
    for (u32 i = 0; i < n; ++i) { const u32 node = newBlock(12), font = newBlock(0x20); putString(font + 12, someName()); m32(node + 8) = font; m32(last) = node; m32(node + 4) = last; last = node; } m32(last) = head; m32(head + 4) = last;
    both({0xAC3570, "find", 1, Pops::All, Gives::Eax}, f, 0, {newString(someName())}); both({0xAC3610, "replacePaths", 2, Pops::All, Gives::Nothing}, f, 0, {literal("a"), literal("b")});
    if (n && chance(0.3f)) m32(m32(head) + 8) = 0;                                                           // a place without a font: only the end asks
    both({0xAC36F0, "destroy", 0, Pops::All, Gives::Nothing}, f, 0, {}); both({0xAC3690, "construct", 0, Pops::All, Gives::Eax}, raw(16), 0, {});
}
