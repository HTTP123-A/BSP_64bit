// cases_files_store.cpp - own/files/file_store.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/game_locks.cpp own/shared/strings.cpp own/files/file_store.cpp
// lifted: BE6090 BE6170 BE6250 BE5CF0 BE5D70 BE6120 BE62E0 BE63E0 BE5A50 BE5E90 BE5F00 BE5C40 BE5C80 BE6040 BE6480 BE7CB0 BE7CC0 BE7130 BE72C0 BE7760 BE7AB0 BE78B0 BE7B20 BE6720 BE7BF0 BE5320 4FC150 BE80B0 BE8120
// helpers: 41DD40 BE54D0 BE5530 443D00 BE4C30
#include "world_files.h"
#include "world_trees.h"
#include <strings.h>
using namespace twin;

constexpr u32 kStoreBytes = 0x2C, kFiles = 0x14, kAwaited = 0x20, kEntry = 0xC, kFactory = 0x109DB68;
static const char* const kNames[] = {"", "a.lua", "a.lua.lua", "a.x", "Movies/intro.bik", "movies/menu.bik", "movies/menu.lua", "z"};             // in the order of the game: without capitals
static u32 nameToAsk() { return newString(oneOf<const char*>({"", "a.lua", "A.LUA", "a.lua.lua", "a.x", "movies\\intro.bik", "MOVIES/MENU.BIK", "movies/menu", "zz", "movies/menu.lua", "0", "z"})); }
static u32 someEntries(u32 at, u32 most, const std::function<u32()>& second) {   // a chance part of the names, each with its second word
    std::vector<const char*> names; for (const char* name : kNames) if (names.size() < most && chance(0.6f)) names.push_back(name);
    return treeObject(at, static_cast<u32>(names.size()), kEntry, [&](u32 value, u32 i) { putString(value, names[i]); m32(value + 8) = second(); });
}
static u32 store() { const u32 s = arena(kStoreBytes); words(s, kFiles); m32(s + kFiles) = m32(s + kAwaited) = 0; someEntries(s + kFiles, 8, [] { return stream(4); }); someEntries(s + kAwaited, 8, [] { return 0x5000 + number(99); }); return s; }
static void world() {
    memory(0x20000); counting(); for (u32 va : {0x41DD40u, 0xBE54D0u, 0xBE5530u, 0x443D00u, 0xBE4C30u, 0xBE5A50u, 0xBE5E90u, 0xBE5F00u, 0xBE6090u, 0xBE6250u, 0xBE5D70u, 0xBE5CF0u}) through(va);
    for (u32 label : {0xBE5A71u, 0xBE5EB1u, 0xBE5F21u}) { unreached(label, "the checked iterator complains when there is no tree: it is a part of the store"); unreached(label - 5, "as above"); }
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(&reinterpret_cast<const char&>(m8(argument(c, 0))), &reinterpret_cast<const char&>(m8(argument(c, 1))))); }, Pops::None, false});
    callee(0x4254B0, {"log", "x x", 0, Gives::Nothing, {}, Pops::None, false});                                                 // one bare ret: ours leaves it out
    callee(0xBEE780, {"cleanName", "o8 p8", 0, Gives::Eax, [](Cpu& c, Answer& r) { const u32 from = c.edx, n = m32(from); r.eax = c.ecx; m32(r.eax) = n; m32(r.eax + 4) = n ? textBlock(&reinterpret_cast<const char&>(m8(m32(from + 4)))) : 0; for (u32 at = m32(r.eax + 4), i = 0; i < n; ++i) if (m8(at + i) == '\\') m8(at + i) = '/'; }});
    const auto erases = [](Cpu& c, Answer& r) {                            // the first one only gets out of the ring of the walk
        const u32 end = m32(c.ecx + 4), node = argument(c, 2); r.eax = argument(c, 0); if (m32(end) == node) { const u32 next = treeNext(node, end); m32(end) = next; if (next != end) m32(next) = end; } --m32(c.ecx + 8); };
    callee(0xBE6760, {"files.erase", "i x o8 i i", 3, Gives::Eax, erases}); callee(0xBE6A20, {"awaited.erase", "i x o8 i i", 3, Gives::Eax, erases});
    callee(0xBF6713, {"complain", "x x", 0, Gives::Nothing});
}
TWIN(entries) {
    world(); const u32 name = nameToAsk(), content = arena(4), a = arena(kEntry), node = arena(0x1C); m32(content) = chance(0.2f) ? 0 : stream(4);
    const auto entry = [&](u32 second) { const u32 e = arena(kEntry); putString(e, someText()); m32(e + 8) = second; return e; };
    both({0xBE6090, "makeKept", 2, Pops::All, Gives::Eax}, a, 0, {name, content});
    for (u32 va : {0xBE6170u, 0xBE6250u}) both({va, "copyKept", 1, Pops::All, Gives::Eax}, a, 0, {entry(chance(0.3f) ? 0 : stream(4))});
    for (u32 va : {0xBE5CF0u, 0xBE5D70u}) both({va, "endKept", 0, Pops::All, Gives::Nothing}, entry(chance(0.3f) ? 0 : stream(4)), 0, {});
    both({0xBE6120, "makeAwaited", 2, Pops::All, Gives::Eax}, a, 0, {name, content}); both({0xBE62E0, "copyAwaited", 1, Pops::All, Gives::Eax}, a, 0, {entry(word())});
    const u32 self = entry(stream(4)); both({0xBE6170, "copyKept (itself)", 1, Pops::All, Gives::Eax}, self, 0, {self}); both({0xBE6250, "copyKept (itself)", 1, Pops::All, Gives::Eax}, self, 0, {self});
    both({0xBE6090, "makeKept (its own name)", 2, Pops::All, Gives::Eax}, self, 0, {self, content}); both({0xBE6120, "makeAwaited (its own name)", 2, Pops::All, Gives::Eax}, self, 0, {self, content}); both({0xBE62E0, "copyAwaited (itself)", 1, Pops::All, Gives::Eax}, self, 0, {self});
    fill(node, 0x1C); both({0xBE63E0, "makeAwaitedNode", 5, Pops::All, Gives::Eax}, node, 0, {word(), word(), word(), entry(word()), number(3)});
    both({0xBE63E0, "makeAwaitedNode (its own entry)", 5, Pops::All, Gives::Eax}, node, 0, {1, 2, 3, node + 0xC, 1});
}
TWIN(finding) {
    world(); const u32 s = store(), name = nameToAsk(), to = arena(20); fill(to, 20);
    both({0xBE5A50, "findKept", 2, Pops::All, Gives::Eax}, s + kFiles, 0, {to, name}); both({0xBE5E90, "findKept", 2, Pops::All, Gives::Eax}, s + kFiles, 0, {to, name}); both({0xBE5F00, "findAwaited", 2, Pops::All, Gives::Eax}, s + kAwaited, 0, {to, name});
    for (u32 label : {0xBE5C68u, 0xBE5C6Du, 0xBE5CC2u, 0xBE5CC7u}) unreached(label, "the checked iterator complains about a place in another store: it was just found in this one");
    both({0xBE5C40, "contains", 1, Pops::All, Gives::Al}, s, 0, {name}); both({0xBE5C80, "dateOf", 2, Pops::All, Gives::Eax}, s, 0, {to, name});
    both({0xBE6040, "nameInside", 2, Pops::All, Gives::Eax}, s, 0, {to, name}); both({0xBE6040, "nameInside (itself)", 2, Pops::All, Gives::Eax}, s, 0, {name, name});
    both({0xBE7CB0, "openLater", 4, Pops::All, Gives::Al}, s, 0, {name, 0, 0, 0}); both({0xBE7CC0, "step", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(listing) {
    for (u32 label : {0xBE64ABu, 0xBE64B0u, 0xBE64C3u, 0xBE64CDu}) unreached(label, "the checked iterator complains about a foreign store or a step past the end: the loop makes neither");
    world(); callee(0x4CDC20, {"names.append", "i x p8", 1, Gives::Nothing}); callee(0xBF9440, {"strstr", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) {
        const char* const text = &reinterpret_cast<const char&>(m8(argument(c, 0))), *const at = std::strstr(text, &reinterpret_cast<const char&>(m8(argument(c, 1)))); r.eax = at ? argument(c, 0) + static_cast<u32>(at - text) : 0; }, Pops::None, false});
    const u32 beginning = newString(oneOf<const char*>({"", "a", "a.", "movies/", "movies/m", "lua", "z"})), ending = newString(oneOf<const char*>({"", ".lua", "lua", ".bik", "a", "z", "zz"}));
    both({0xBE6480, "list", 4, Pops::All, Gives::Nothing}, store(), 0, {beginning, ending, number(9), arena(12)});
}
TWIN(changing) {
    for (u32 label : {0xBE7185u, 0xBE718Au, 0xBE77B6u, 0xBE77BBu, 0xBE72E0u, 0xBE72F5u, 0xBE7305u}) unreached(label, "the checked iterator complains about a foreign store or the end: neither can be here");
    world(); const u32 s = store(), name = nameToAsk(), content = stream(4), how = number(4), keeps = number(2), fileSystem = arena(4), t = arena(8), file = chance(0.9f) ? stream(4) : 0;
    m32(content + 4) = number(3); callee(0xBE7340, {"files.insert", "i x o12 p12", 2, Gives::Eax, [=](Cpu& c, Answer&) { m32(m32(argument(c, 1) + 8) + 4) += keeps; }});                                                          // the new entry holds it, too
    both({0xBE7130, "remove", 1, Pops::All, Gives::Nothing}, s, 0, {name}); constexpr Function add{0xBE7760, "add", 2, Pops::All, Gives::Nothing}; both(add, s, 0, {name, content});
    m32(content + 4) = 1; oursAlone(add, s, {name, 0}, [=](u32) { expect(callsOut() == 0, "a file that was not found is not added"); });
    both({0xBE72C0, "clear", 0, Pops::All, Gives::Nothing}, s, 0, {});
    m32(0x109CEEC) = fileSystem; m32(fileSystem) = t; m32(t) = 0xDEAD; m32(t + 4) = madeUp({"files.open", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = file; }});
    callee(0xBEF750, {"toMemory", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = c.ecx ? content : 0; }}); callee(0xBE7760, {"add", "i x i i", 2, Gives::Nothing}); both({0xBE7AB0, "load", 2, Pops::All, Gives::Nothing}, s, 0, {name, how});
}
TWIN(completing) {
    unreached(0xBE7904, "the checked iterator complains when there is no store"); unreached(0xBE78FF, "as above"); world(); const u32 s = store(), name = nameToAsk(), content = stream(4), result = number(9), factory = arena(12);
    const u32 ready = madeUp({"whenReady", "x x p8 i", 2, Gives::Nothing}); const u32 end = m32(s + kAwaited + 4); m32(end + 0x14) = ready; for (u32 node = m32(end); node != end; node = treeNext(node, end)) m32(node + 0x14) = ready;
    callee(0xBE7760, {"add", "i x p8 i", 2, Gives::Nothing}); both({0xBE78B0, "complete", 3, Pops::All, Gives::Nothing}, s, 0, {name, result, content});
    m32(kFactory) = factory; m32(factory + 8) = s; through(0x4FC150); callee(0xBE78B0, {"complete", "i x i i i", 3, Gives::Nothing}); both({0xBE7B20, "completeInStore", 3, Pops::All, Gives::Nothing}, 0, 0, {content, name, result});
}
TWIN(ending) {
    world(); const u32 s = store(), t = store() + kFiles; through(0xBE6720); both({0xBE6720, "eraseBranch", 1, Pops::All, Gives::Nothing}, t, 0, {m32(m32(t + 4) + 4)});
    callee(0xBE72C0, {"clear", "i x", 0, Gives::Nothing}); callee(0xBE7580, {"awaited.eraseRange", "i x o8 i i i i", 5, Gives::Eax}); callee(0xBE7690, {"files.eraseRange", "i x o8 i i i i", 5, Gives::Eax}); callee(0xBB5380, {"place.end", "i x", 0, Gives::Nothing});
    both({0xBE7BF0, "destroy", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(onlyStore) {
    unreached(0x4FC1CA, "operator new gives no null: it throws"); unreached(0x4FC1E4, "as above"); unreached(0xBE8104, "as above");
    world(); locks(); const u32 registry = arena(0x14), made = arena(12), f = arena(12); words(f, 12); m32(registry + 0x10) = chance(0.2f) ? 0 : arena(0x1C); m32(kFactory) = chance(0.3f) ? made : 0; through(0xBE5320);
    both({0xBE5320, "constructFactory", 0, Pops::All, Gives::Eax}, f, 0, {});
    callee(0x415350, {"singletons", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = registry; }}); callee(0xBD0C30, {"register", "i x i", 1, Gives::Nothing});
    if (m32(registry + 0x10) && chance(0.3f)) m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(kFactory) = made; }});         // another thread made it while this one waited
    both({0x4FC150, "factory", 0, Pops::All, Gives::Eax}, 0, 0, {});
    m32(f + 8) = chance(0.4f) ? made : 0; callee(0xBE7FA0, {"store.construct", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx; }}); both({0xBE80B0, "store", 0, Pops::All, Gives::Eax}, f, 0, {}); through(0xBE80B0);
    callee(0x425850, {"equals", "p8 x i", 1, Gives::Al, [](Cpu& c, Answer& r) { r.eax = (r.eax & ~0xFFu) | (m32(c.ecx) == 9); }}); both({0xBE8120, "open", 2, Pops::All, Gives::Eax}, f, 0, {newString(oneOf<const char*>({"", "filestore", "disk"})), number(5)});
}
