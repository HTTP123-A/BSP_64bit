// cases_files_system.cpp - own/files/file_system.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/file_system.cpp
// lifted: BE1DC0 BEDA60 BD9200 BD9210 BD9220 BD9230 BD9E30 BE0980 BDC9B0 BE0A30 BE0AE0 BDCB30 BDC8B0 BD91F0 BDAB20 BE0660 BDB040 BDCFC0 BDCE40 BDEE60 BDEEC0 BE1740 BE1890 BDB120 BDD020 BDB970 BDCBB0 BDCC60 BDCEA0 BDCD10 BDEC00 BDEC70 BDF940 BDF590
// helpers: 41DD40 41E870 7F8390 7FA3A0 BDECE0 BDAF40 BDB850 BD97E0 43EA00 BDA960 BDABF0 BDABA0 BDA980 4C26B0 7F82F0
#include "world_files.h"
#include "world_trees.h"
#include <strings.h>
using namespace twin;

constexpr u32 kFiles = 0xA0, kPair = 0x10, kRanked = 0x14, kTheFiles = 0x109CEEC;
static const char* const kNames[] = {"", "disk", "Filestore", "maps/", "a.mpak"};
static u32 g_names;                                                       // a sum over the names that were cleaned: compared at the end
static u32 someName() { return newString(oneOf<const char*>({"", "disk", "dish", "filestore", "maps/", "A.MPAK", "ab"})); }
static void slot(u32 table, u32 i, Callee f) { m32(table + 4 * i) = madeUp(std::move(f)); }
static u32 object(u32 slots) { const u32 o = arena(8), t = arena(4 * slots); m32(o) = t; for (u32 i = 0; i < slots; ++i) m32(t + 4 * i) = 0x00DEAD00 + i; return o; }
static void ring(u32 list, u32 count, u32 bytes, const FillElement& fillElement) {                                             // std::list {allocator, head, count}
    const u32 head = arena(8 + bytes); u32 last = head; for (u32 i = 0; i < count; ++i) { const u32 node = arena(8 + bytes); m32(last) = node; m32(node + 4) = last; fillElement(node + 8, i); last = node; }
    m32(last) = head; m32(head + 4) = last; m32(list + 4) = head; m32(list + 8) = count;
}
static u32 place() { const u32 p = arena(0x14); words(p, 0x14); putString(p + 8, oneOf<const char*>({kNames[0], kNames[1], kNames[2], kNames[3], kNames[4]})); return p; }
static u32 fileSystem() {
    const u32 f = arena(kFiles), policy = object(4), t = arena(4 * 7); words(f, kFiles); m32(f) = t; m8(f + 0x20) = number(2); m8(f + 0x78) = number(2); m8(f + 0x79) = number(2); m32(f + 0x1C) = number(4) - 1; putString(f + 0xC, someText()); m32(f + 0x88) = policy; m32(kTheFiles) = f;
    slot(m32(policy), 2, {"policy.blockBegins", "i x p8", 1, Gives::Nothing}); slot(m32(policy), 3, {"policy.blockEnds", "i x p8", 1, Gives::Nothing}); m32(f + 0x90) = madeUp({"whenMissing", "x x", 0, Gives::Nothing});
    ring(f + 0x7C, 1 + number(3), 1, [](u32 at, u32) { m8(at) = number(2); });
    treeObject(f + 0x3C, number(5), kRanked, [](u32 at, u32 i) { m32(at) = 100 - i; putString(at + 4, someText()); m32(at + 0xC) = place(); m32(at + 0x10) = 0; });
    const u32 packages = number(5), items = arena(8 * 5); m32(f + 0x48) = items; m32(f + 0x4C) = packages; m32(f + 0x50) = 5; for (u32 i = 0; i < packages; ++i) putString(items + 8 * i, kNames[number(4)]);
    return f;
}
static u32 pairs(u32 at) {                                                // Array of pairs of names
    const u32 count = number(4), room = std::max(count, number(5)); m32(at) = room ? newBlock(kPair * room) : 0; m32(at + 4) = count; m32(at + 8) = room;
    for (u32 i = 0; i < 2 * count; ++i) putString(m32(at) + 8 * i, someText()); return at;
}
static u32 pair() { const u32 p = arena(kPair); putString(p, someText()); putString(p + 8, someText()); return p; }
static u32 mountOf() { const u32 m = arena(0x10); putString(m, someText()); m32(m + 8) = word(); m32(m + 0xC) = number(2); return m; }
static void world() {
    memory(); g_names = arena(4); m32(g_names) = 0; counting(); for (u32 va : {0x41DD40u, 0x41E870u, 0x7F8390u, 0x7FA3A0u, 0xBDECE0u, 0xBDAF40u, 0xBDB850u, 0xBD97E0u, 0x43EA00u, 0xBDA960u, 0xBDABF0u, 0xBDABA0u, 0xBDA980u, 0x4C26B0u, 0x7F82F0u, 0xBDAB20u, 0xBDCFC0u, 0xBDCE40u, 0xBDEEC0u, 0xBDCC60u, 0xBDCD10u, 0xBDEC00u, 0xBDEC70u, 0xBDB970u, 0xBE0660u, 0xBE0980u, 0xBDC9B0u}) through(va);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(&reinterpret_cast<const char&>(m8(argument(c, 0))), &reinterpret_cast<const char&>(m8(argument(c, 1))))); }, Pops::None, false});
    callee(0x4254B0, {"log", "x x", 0, Gives::Nothing, {}, Pops::None, false}); callee(0xBF6713, {"complain", "x x", 0, Gives::Nothing});
    callee(0xBEE390, {"cleanPath", "o8 p8", 0, Gives::Eax, [](Cpu& c, Answer& r) { const u32 n = m32(c.edx), text = m32(c.edx + 4); for (u32 i = 0; i < n; ++i) m32(g_names) = m32(g_names) * 31 + m8(text + i); r.eax = c.ecx; m32(r.eax) = n; m32(r.eax + 4) = n ? textBlock(&reinterpret_cast<const char&>(m8(text))) : 0; }});
    callee(0x584110, {"trimEnd", "p8 x i", 1, Gives::Nothing}); callee(0xBEE690, {"clean", "p8 x", 0, Gives::Nothing, [](Cpu& c, Answer&) { if (const u32 text = m32(c.ecx + 4)) m8(text) = 'm'; }});
}
TWIN(beginning) {
    world(); const u32 f = arena(kFiles), registered = arena(4); words(f, kFiles); for (u32 at : {0xD68464u, 0xD68454u, 0xD68444u, 0xD68438u, 0xD68414u, 0xD68400u}) { m8(at) = 'a' + (at >> 2 & 15); m8(at + 1) = 0; }
    callee(0xBDA6F0, {"publish", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& r) { m32(registered) = r.eax = c.ecx; m32(c.ecx) = 0xD683E4; }}); callee(0xBED990, {"foldersOfDisk", "x x", 0, Gives::Eax, [](Cpu&, Answer& r) { r.eax = 0x5010; }});
    both({0xBE1DC0, "constructEmpty", 0, Pops::All, Gives::Eax}, f, 0, {}); through(0xBE1DC0); both({0xBEDA60, "construct", 0, Pops::All, Gives::Eax}, f, 0, {});
}
TWIN(loading) {
    world(); const u32 f = fileSystem(); both({0xBD9200, "endLoad", 0, Pops::All, Gives::Nothing}, f, 0, {}); both({0xBD9210, "setLoading", 1, Pops::All, Gives::Nothing}, f, 0, {number(2)});
    both({0xBD9220, "countLoads", 0, Pops::All, Gives::Nothing}, f, 0, {}); both({0xBD9230, "setPolicy", 1, Pops::All, Gives::Nothing}, f, 0, {word()}); both({0xBD9E30, "tellMissing", 1, Pops::All, Gives::Nothing}, f, 0, {word()});
}
TWIN(blocks) {
    for (u32 label : {0xBDCA3Au, 0xBDCA3Fu, 0xBDCA44u, 0xBDCA49u, 0xBDCA59u, 0xBDCA5Eu}) unreached(label, "the checked iterator complains about an empty list: every block that ends has begun"); unreached(0xBDC9F5, "a text of length 0 has no characters left"); unreached(0xBDCA06, "as above");
    world(); const u32 f = fileSystem(), name = someName(), block = arena(0x1C); both({0xBE0980, "beginBlock", 2, Pops::All, Gives::Nothing}, f, 0, {name, number(2)}); both({0xBE0980, "beginBlock (its own name)", 2, Pops::All, Gives::Nothing}, f, 0, {f + 0xC, 1});
    both({0xBDC9B0, "endBlock", 1, Pops::All, Gives::Nothing}, f, 0, {name}); callee(0xBDF950, {"prepareName", "p28 x", 0, Gives::Nothing}); callee(0xBD30F0, {"counted.end", "p20 x", 0, Gives::Nothing}); words(block, 0x1C);
    for (u32 va : {0xBE0A30u, 0xBE0AE0u}) both({va, "constructBlock", 2, Pops::All, Gives::Eax}, block, 0, {name, number(2)});
    putString(block + 0x14, someText()); both({0xBDCB30, "destroyBlock", 0, Pops::All, Gives::Nothing}, block, 0, {});
}
TWIN(wholeFile) {
    world(); const u32 f = fileSystem(), bytes = number(64), s = stream(bytes), size = arena(4); m32(s + 4) = 1 + number(2);
    slot(m32(s), 11, {"stream.sizeInWords", "i x p4", 1, Gives::Eax, [=](Cpu& c, Answer& r) { m32(argument(c, 0)) = 0; r.eax = bytes; }}); slot(m32(f), 1, {"files.open", "i x p8 i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = s; }});
    both({0xBDC8B0, "loadWhole", 2, Pops::All, Gives::Eax}, f, 0, {someName(), size}); both({0xBD91F0, "freeWhole", 1, Pops::All, Gives::Nothing}, f, 0, {newBlock(16)});
}
TWIN(making) {
    for (u32 label : {0xBDAB2Eu, 0xBDAB34u, 0xBDAB3Bu, 0xBDAB41u, 0xBDAB48u, 0xBDAB50u}) unreached(label, "operator new gives no null: it throws"); for (u32 label : {0xBDB057u, 0xBDB05Cu, 0xBDB065u, 0xBDB06Au, 0xBDB083u, 0xBDB088u}) unreached(label, "the checked iterator complains about a foreign list or the end: the loop makes neither");
    world(); const u32 f = fileSystem(), given = place(), knows = number(4), factories = number(4); ring(f + 0x30, factories, 4, [=](u32 at, u32 i) {
        const u32 maker = object(2); m32(at) = maker; slot(m32(maker), 1, {"factory.make", "i x p8 p8", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = i == knows ? given : 0; }}); });
    both({0xBDB040, "makePlace", 2, Pops::All, Gives::Eax}, f, 0, {someName(), someName()}); both({0xBE0660, "addFactory", 1, Pops::All, Gives::Nothing}, f, 0, {word()}); const u32 factory = arena(4); m32(factory) = word(); both({0xBDAB20, "makeFactoryNode", 3, Pops::All, Gives::Eax}, 0, 0, {word(), word(), factory});
}
TWIN(mounting) {
    for (u32 label : {0xBDB14Bu, 0xBDB150u, 0xBDB158u, 0xBDB15Du, 0xBDB162u, 0xBDB167u, 0xBDB1C0u, 0xBDB1C5u}) unreached(label, "the checked iterator complains about a foreign tree or the end: the loop makes neither"); for (u32 label : {0xBDB18Au, 0xBDB18Fu, 0xBDD05Du}) unreached(label, "both lengths were equal");
    world(); const u32 f = fileSystem(), m = mountOf(), r = arena(kRanked), from = arena(kRanked), priority = arena(4), given = chance(0.8f) ? place() : 0; m32(priority) = word(); m32(from) = word(); putString(from + 4, someText()); m32(from + 0xC) = word(); m32(from + 0x10) = number(2);
    both({0xBDCFC0, "rank", 2, Pops::All, Gives::Eax}, r, 0, {priority, m}); for (u32 va : {0xBDCE40u, 0xBDEE60u}) { both({va, "copyRanked", 1, Pops::All, Gives::Eax}, r, 0, {from}); both({va, "copyRanked (itself)", 1, Pops::All, Gives::Eax}, from, 0, {from}); }
    both({0xBDEEC0, "rankHandedOver", 4, Pops::All, Gives::Eax}, r, word(), {m32(m), m32(m + 4), m32(m + 8), m32(m + 0xC)});
    callee(0xBE1330, {"mounts.insert", "i x o12 p17", 2, Gives::Eax}); both({0xBE1740, "mount", 4, Pops::All, Gives::Nothing}, f, 0, {word(), someName(), word(), number(2)}); through(0xBE1740);
    slot(m32(f), 6, {"files.makePlace", "i x p8 p8", 2, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = given; }}); both({0xBE1890, "mountSystemName", 5, Pops::All, Gives::Eax}, f, 0, {someName(), someName(), word(), number(2), word()});
    both({0xBDB120, "placeOf", 1, Pops::All, Gives::Eax}, f, 0, {someName()}); both({0xBDD020, "removePackage", 1, Pops::All, Gives::Nothing}, f, 0, {someName()}); both({0xBDB970, "cleanForNothing", 1, Pops::All, Gives::Nothing}, 0, 0, {literal(someText())});
}
TWIN(namePairs) {
    world(); const u32 a = pairs(arena(12)), p = pair(), to = arena(kPair); words(to, kPair); both({0xBDCBB0, "makePair", 2, Pops::All, Gives::Eax}, to, 0, {someName(), someName()}); for (u32 va : {0xBDCC60u, 0xBDCEA0u}) { both({va, "copyPair", 1, Pops::All, Gives::Eax}, to, 0, {p}); both({va, "copyPair (itself)", 1, Pops::All, Gives::Eax}, p, 0, {p}); }
    both({0xBDCD10, "reservePairs", 1, Pops::All, Gives::Nothing}, a, 0, {number(8)}); both({0xBDEC70, "resizePairs", 1, Pops::All, Gives::Nothing}, a, 0, {number(7)}); both({0xBDEC00, "appendPair", 1, Pops::All, Gives::Nothing}, a, 0, {p});
    const u32 f = fileSystem(); pairs(f + 0x94); both({0xBDF940, "clearAliases", 0, Pops::All, Gives::Nothing}, f, 0, {}); both({0xBDF590, "addAlias", 2, Pops::All, Gives::Nothing}, f, 0, {someName(), someName()});
}
