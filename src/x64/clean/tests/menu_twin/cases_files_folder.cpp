// cases_files_folder.cpp - own/files/disk_folder.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/disk_folder.cpp
// lifted: BF3C10 BF3D00 BF3DA0 BF3ED0 BF41C0 BF4240 BB5590 BB5380 BF4D30 BF4C70 BF4DD0 BED950 BF4DF0 BF36D0 BF3A80 BF47E0
// helpers: 531030 41DD40 41E870 BF3880 BDA260 443D00 425850 54AA70 BDABA0 BF3ACC
#include "world_files.h"
#include "world_trees.h"
#include <strings.h>
using namespace twin;

constexpr u32 kReading = 0x38, kFolder = 0x38, kFound = 0x140, kTheFiles = 0x109CEEC;
static u32 g_seen, g_seenEnd;                                             // the texts that Windows was given: compared at the end
static void see(u32 text) { const u32 at = m32(g_seenEnd), n = static_cast<u32>(std::strlen(&reinterpret_cast<const char&>(m8(text)))) + 1; std::memcpy(&m8(g_seen + at), &m8(text), n); m32(g_seenEnd) = at + n; }
static u32 reading(u32 at) { words(at, kReading); putString(at + 0x20, someText()); putString(at + 0x28, someText()); return at; }
static u32 readings(u32 at, u32 least = 0) {                              // Array
    const u32 count = least + number(4), room = std::max(count, number(6)); m32(at) = room ? newBlock(kReading * room) : 0; m32(at + 4) = count; m32(at + 8) = room;
    for (u32 i = 0; i < count; ++i) reading(m32(at) + kReading * i); return at;
}
static const char* const kIndexed[] = {"a.scn", "Maps/b.dds", "maps/C.dds", "z"};
static void index(u32 at) { const u32 first = number(3); treeObject(at, number(5 - first), 0x10, [=](u32 value, u32 i) { putString(value, kIndexed[std::min(first + i, 3u)]); putString(value + 8, someText()); }); }
static u32 folder() {
    const u32 f = arena(kFolder), t = arena(4 * 9); words(f, kFolder); for (u32 i = 0; i < 9; ++i) m32(t + 4 * i) = 0x00DEAD00 + i;
    m32(f) = t; putString(f + 8, someText()); readings(f + 0x14); putString(f + 0x20, someText()); index(f + 0x2C); return f;
}
static u32 name() { return newString(oneOf<const char*>({"", "A.SCN", "maps/b.dds", "maps/c.dds", "MAPS/d.dds", "zz"})); }
static void world() {
    memory(0x20000); for (u32 va : {0x531030u, 0x41DD40u, 0x41E870u, 0xBF3880u, 0xBDA260u, 0x443D00u, 0x425850u, 0x54AA70u, 0xBDABA0u, 0xBF3ACCu, 0xBF3C10u, 0xBF3D00u, 0xBF3DA0u, 0xBF3ED0u, 0xBB5590u, 0xBB5380u, 0xBF4C70u, 0xBF4D30u}) if (x32::find(va)) through(va);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(&reinterpret_cast<const char&>(m8(argument(c, 0))), &reinterpret_cast<const char&>(m8(argument(c, 1))))); }, Pops::None, false});
    callee(0x4254B0, {"log", "x x", 0, Gives::Nothing, {}, Pops::None, false}); callee(0xBF6713, {"complain", "x x", 0, Gives::Nothing}); callee(0xBD30F0, {"counted.end", "i x", 0, Gives::Nothing});
    callee(0xBE0C30, {"names.eraseRange", "i x o8 i i i i", 5, Gives::Eax}); callee(0xBF2FC0, {"folders.giveBack", "i x i", 1, Gives::Nothing});
    g_seen = arena(0x800); g_seenEnd = arena(4); m32(g_seenEnd) = 0;
}
TWIN(reading) {
    unreached(0xBF3E1B, "the new block is never at 0"); unreached(0xBF3F02, "as above"); unreached(0xBF420E, "as above");
    world(); const u32 to = arena(kReading), from = reading(arena(kReading)), given = reading(arena(kReading)), list = readings(arena(12)), some = readings(arena(12), 1); words(to, kReading);
    both({0xBF3C10, "copyReading", 1, Pops::All, Gives::Eax}, to, 0, {from}); both({0xBF3D00, "assignReading", 1, Pops::All, Gives::Eax}, given, 0, {from}); both({0xBF3D00, "assignReading (itself)", 1, Pops::All, Gives::Eax}, given, 0, {given});
    both({0xBF3DA0, "reserveReadings", 1, Pops::All, Gives::Nothing}, list, 0, {number(8)}); both({0xBF41C0, "appendReading", 1, Pops::All, Gives::Nothing}, list, 0, {from}); both({0xBF3ED0, "resizeReadings", 1, Pops::All, Gives::Nothing}, list, 0, {number(8)});
    both({0xBF4240, "removeReading", 1, Pops::All, Gives::Nothing}, some, 0, {number(m32(some + 4))});
}
TWIN(beginning) {
    unreached(0xBED95C, "a factory at address 0: nobody deletes one"); world(); const u32 f = arena(kFolder), old = folder(), systemName = newString(oneOf<const char*>({"", "data\\", "data", "c:\\game\\data\\"})); words(f, kFolder);
    both({0xBB5590, "constructPlace", 1, Pops::All, Gives::Eax}, f, 0, {systemName}); both({0xBB5380, "destroyPlace", 0, Pops::All, Gives::Nothing}, f, 0, {}); both({0xBF4D30, "construct", 2, Pops::All, Gives::Eax}, f, 0, {systemName, number(2)});
    if (number(2)) both({0xBF4C70, "destroy", 0, Pops::All, Gives::Nothing}, old, 0, {}); else both({0xBF4DD0, "deleteFolder", 1, Pops::All, Gives::Eax}, old, 0, {number(4)});
    const u32 factory = arena(8), room = chance(0.8f) ? arena(kFolder) : 0; words(factory, 8); m32(0x109DBE8) = factory; if (room) words(room, kFolder); callee(0xBF34D0, {"folders.take", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = room; }});
    both({0xBF4DF0, "open", 2, Pops::All, Gives::Eax}, factory, 0, {systemName, newString(oneOf<const char*>({"", "Persistent_Data", "disk"}))}); both({0xBED950, "deleteFactory", 1, Pops::All, Gives::Eax}, factory, 0, {number(4)});
}
TWIN(asking) {
    unreached(0xBF36E2, "the tree of a folder is there"); unreached(0xBF36F1, "as above"); world(); const u32 f = folder(), to = arena(0x14), files = arena(0xA0), attributes = arena(0x24), clock = arena(0x10); words(to, 0x14); words(files, 0xA0); m8(files + 0x78) = number(3) == 0; m32(kTheFiles) = files; words(attributes, 0x24); fill(clock, 0x10);
    both({0xBF36D0, "findName", 2, Pops::All, Gives::Eax}, f + 0x2C, 0, {to, name()}); const u32 there = number(3);
    m32(m32(f) + 4 * 6) = madeUp({"folder.containsName", "i x p8", 1, Gives::Eax, [](Cpu& c, Answer&) { if (const u32 text = m32(argument(c, 0) + 4)) m8(text) = 'Q'; }});
    m32(0xCE2118) = madeUp({"GetFileAttributesExA", "x x x i x", 3, Gives::Eax, [=](Cpu& c, Answer& r) { see(argument(c, 0)); r.eax = there; if (there) std::memcpy(&m8(argument(c, 2)), &m8(attributes), 0x24); }});
    m32(0xCE211C) = madeUp({"FileTimeToSystemTime", "x x p8 x", 2, Gives::Eax, [=](Cpu& c, Answer&) { std::memcpy(&m8(argument(c, 1)), &m8(clock), 0x10); }}); m32(0xCE2258) = madeUp({"GetLastError", "x x", 0, Gives::Eax, {}, Pops::All, false});
    both({0xBF3A80, "dateOf", 2, Pops::All, Gives::Eax}, f, 0, {to, name()});
}
TWIN(listing) {
    unreached(0xBF490A, "the pattern has a text: a star at least"); world(); const u32 f = folder(), count = number(6), found = arena(kFound * 6), next = arena(4), to = arena(12), inside = newString(oneOf<const char*>({"data\\", "data\\maps"})), first = newString(oneOf<const char*>({"", "maps", "maps/x"})), ending = newString(oneOf<const char*>({"", ".dds", ".DDS", "t", "X", "dds"}));
    for (u32 i = 0; i < 6; ++i) { const u32 at = found + kFound * i; words(at, 0x2C); m32(at) = (word() & ~0x10u) | (number(3) == 0 ? 0x10 : 0); std::strcpy(&reinterpret_cast<char&>(m8(at + 0x2C)), oneOf<const char*>({".", "..", ".svn", "usn01.dds", "SHIPS.DDS", ".dds", "MidwayDL_Content", "midwaydl_content", "x", "dds"})); }
    m32(next) = 0; const auto give = [=](Cpu& c, u32 word) { const u32 i = m32(next)++; if (i >= count) return false; std::memcpy(&m8(argument(c, word)), &m8(found + kFound * i), kFound); return true; };
    m32(m32(f) + 4 * 7) = madeUp({"folder.nameInside", "i x o8 p8", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0); putString(r.eax, &reinterpret_cast<const char&>(m8(m32(inside + 4)))); }}); m32(m32(f) + 4 * 5) = madeUp({"folder.list", "i x p8 p8 b i", 4, Gives::Nothing});
    m32(0xCE2128) = madeUp({"FindFirstFileA", "x x x x", 2, Gives::Eax, [=](Cpu& c, Answer& r) { see(argument(c, 0)); r.eax = give(c, 1) ? 0x5010 : 0xFFFFFFFF; }}); m32(0xCE212C) = madeUp({"FindNextFileA", "x x i x", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = give(c, 1); }}); m32(0xCE2130) = madeUp({"FindClose", "x x i", 1, Gives::Eax});
    callee(0xBEE520, {"joinPath", "o8 p8 p8", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx; putString(r.eax, &reinterpret_cast<const char&>(m8(m32(argument(c, 0) + 4)))); see(m32(argument(c, 0) + 4)); }}); callee(0x4CDC20, {"names.append", "i x p8", 1, Gives::Nothing, [](Cpu& c, Answer&) { see(m32(argument(c, 0) + 4)); }});
    both({0xBF47E0, "list", 4, Pops::All, Gives::Nothing}, f, 0, {first, ending, number(2), to});
}
