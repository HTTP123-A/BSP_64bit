// cases_settings_scene.cpp - own/settings/scene_values.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/settings/scene_values.cpp
// helpers: 41DD40 41E870 419CA0 438E10
// lifted: 48D4E0 48E960 8F17E0 8F2B90 8F2C10 4772C0 4773A0 8EF1B0 8F0DF0 8F0E20 8F3370
#include "world_lists.h"
#include <cmath>
using namespace twin;

static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }
static u32 rowOf(u32 text) { u32 sum = 0; for (; text && m8(text); ++text) sum += m8(text) | 0x20; return sum % 3 + 61 * (sum & 1); }   // few rows, so that some hold more than one name; the last row, too
static u32 g_isKnown;                                                     // does the enumeration know the word? The game's side is only right when it does
static void scene() {
    g_isKnown = 1;
    lists(); for (u32 va : {0x419CA0u, 0x438E10u, 0x48D4E0u, 0x8F17E0u}) through(va); m8(0xE186ED) = 0;
    callee(0x489610, {"bucketOf", "x x p8", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = rowOf(m32(argument(c, 0) + 4)); }});
    callee(0x4E7C00, {"allocateNode", "i x", 0, Gives::Eax, [](Cpu&, Answer& r) { r.eax = newBlock(20); }});
    callee(0x438E40, {"duplicate", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx ? textBlock(reinterpret_cast<const char*>(&m8(c.ecx))) : 0; }});
    callee(0x48E840, {"enumeration.valueOf", "i x i", 1, Gives::Eax}); callee(0x48E8D0, {"enumeration.contains", "i x i", 1, Gives::Al, [](Cpu&, Answer& r) { r.eax = 0x5A5A5A00 + g_isKnown; }, Pops::All, false});   // our question: the game does not ask
    callee(0x8F0D80, {"enumeration.nameOf", "i x i", 1, Gives::Eax}); callee(0x8EF7F0, {"elementCount", "i x", 0, Gives::Eax});
    callee(0x8F2260, {"bag.find", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { const u32 at = argument(c, 0); r.eax = at && (m8(at) == 'h' || m8(at) == '!') ? m32(c.ecx) : 0; }});
}
// a table of names: {?, count, 64 rows}; a value is an object that can delete itself
static u32 g_names[4];
static u32 value(u32 deleted) { const u32 v = arena(8); m32(v) = table({deleted}); return v; }
static u32 names(u32 at, u32 deleted) {
    static const char* const kNames[] = {"", "Hood", "Kongo", "Akagi", "DOOH", "kongou", "Bismarck", "Gokon"}; const u32 n = number(9); fill(at, 0x108); std::memset(&m8(at + 8), 0, 0x100); m32(at + 4) = n;
    for (u32 i = 0; i < n; ++i) { const u32 node = newBlock(20); putString(node, kNames[i]); m32(node + 8) = chance(0.2f) ? 0 : value(deleted); const u32 row = at + 8 + 4 * rowOf(m32(node + 4)); m32(node + 12) = m32(row); m32(row) = node; }
    return n;
}
static const char* wanted() { return oneOf<const char*>({"", "hood", "HOOD", "kongo", "Kongou", "akagi", "BISMARCK", "none", "dooh", "gokon", "kogon", "a name that is not there"}); }
TWIN(tables) {
    unreached(0x8F183F, "the pool always gives a node"); scene(); const u32 deleted = madeUp({"value.delete", "i x i", 1, Gives::Eax}), owner = arena(0x10C), t = owner + 4, n = names(t, deleted), out = arena(4);
    both({0x48D4E0, "findNode", 2, Pops::All, Gives::Eax}, t, 0, {newString(wanted()), out}); both({0x8F17E0, "replaceNode", 2, Pops::All, Gives::Eax}, t, 0, {newString(wanted()), chance(0.1f) ? 0 : value(deleted)});
    both({0x8F2B90, "replaceValue", 2, Pops::All, Gives::Nothing}, owner, 0, {literal(wanted()), value(deleted)}); both({0x8F2C10, "contains", 1, Pops::All, Gives::Al}, owner, 0, {literal(wanted())});
    static const char* const kThere[] = {"", "hOOd", "KONGO", "akagi", "dooh", "Kongou", "bismarck", "gokon"}; if (n) both({0x48E960, "valueOf", 1, Pops::All, Gives::Eax}, owner, 0, {literal(kThere[number(n < 8 ? n : 8)])});
    if (chance(0.1f)) oursAlone({0x48E960, "valueOf", 1, Pops::All, Gives::Eax}, owner, {literal(oneOf<const char*>({"Hoo", "a name that is not there", "kogon"}))}, [=](u32 eax) { expect(eax == 0, "a name that is not in the table is taken as 0"); });
}
TWIN(search) {
    scene(); const u32 bag = arena(8); m32(bag) = 1 + number(1000); m8(0xE186A4) = chance() ? '!' : 0; const u32 name = chance(0.15f) ? 0 : literal(oneOf<const char*>({"", "hood", "h", "none", "a longer name of a property in a scene"}));
    for (u32 va : {0x4772C0u, 0x4773A0u}) both({va, "find", 1, Pops::All, Gives::Eax}, bag, 0, {name});
}
static float edge() { return chance(0.7f) ? real(-2000, 2000) : oneOf<float>({0, -0.0f, 1, 3.4e38f, 0.1f, 1e-40f, INFINITY, -INFINITY, NAN}); }
TWIN(properties) {
    for (u32 l : {0x8F0F2Eu, 0x8F0F40u, 0x8F0F4Cu}) unreached(l, "asks a second time for the types 2 and 4, which are the only ones that come here");
    scene(); const u32 p = raw(0x38), type = number(14), comment = literal(oneOf<const char*>({"", "a remark"})); m32(p + 4) = chance(0.05f) ? 0xFFFFFFFE : type; if (type > 1 && type != 7) m32(p + 0xC) = 0xABCDEF00 + number(2) * (1 + number(255)); else for (u32 i = 0; i < 3; ++i) mf(p + 0xC + 4 * i) = edge();
    if (type == 2) m32(p + 0xC) = chance(0.2f) ? 0 : textBlock("the text"); m32(p + 0x1C) = chance(0.3f) ? 0 : comment; m32(p + 0x28) = raw(4); m32(0xE0C97C) = literal("no"); m32(0xE0C980) = literal("yes"); m32(0xF89458) = 0x74736574;
    const auto written = [](Cpu& c, Answer&) { m8(argument(c, 0)) = 'w'; };
    if (type == 1) callee(0x4B7F70, {"formatNumber", "x x i i i i", 4, Gives::Eax, written, Pops::None}); else if (type == 7) callee(0x4B7F70, {"formatVector", "x x i i i i i i i i", 8, Gives::Eax, written, Pops::None}); else callee(0x4B7F70, {"format", "x x i i i", 3, Gives::Eax, written, Pops::None});
    both({0x8F0DF0, "stringValue", 0, Pops::All, Gives::Eax}, p, 0, {}); both({0x8F0E20, "valueText", 0, Pops::All, Gives::Eax}, p, 0, {});
    both({0x8F3370, "setFromWord", 1, Pops::All, Gives::Eax}, p, 0, {literal(someText())});
    if (m32(p + 4) != 2 && chance(0.15f)) {
        const u32 names = arena(0x140), before = m32(p + 0xC); std::strcpy(reinterpret_cast<char*>(&m8(names + 0x11C)), "Formation"); m32(p + 0x28) = chance() ? 0 : names; g_isKnown = 0;
        oursAlone({0x8F3370, "setFromWord", 1, Pops::All, Gives::Eax}, p, {literal("45")}, [=](u32 eax) { expect(eax == p && m32(p + 0xC) == before && callsOut() == 0, "a word the enumeration does not know leaves the property as it is"); });
        m32(p + 0x28) = names; g_isKnown = 1;
    }
    both({0x8EF1B0, "constructText", 1, Pops::All, Gives::Eax}, raw(0x38), 0, {chance(0.1f) ? 0 : literal(someText())});
}
