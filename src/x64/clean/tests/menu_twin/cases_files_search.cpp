// cases_files_search.cpp - own/files/search_names.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/search_names.cpp
// lifted: BE10A0 BE13E0 BE1220 BE19E0 BE1D60 BE1AC0 BDC230 BDB1E0 BDB2E0 BE2310 BE1B90 BE25E0 BE2600 BDA2C0 BDC3F0 BE1480 BDDAA0 BDEB40
// helpers: 531030 41DD40 4BCC00 54AA70 BDA260 BD9860 435C40 4C3020 4D48A0 4D26A0 4CE6F0 44BCB0 4CE780 4D05E0 BE1A20 BDED80 4D0990 489D50 BDB7C0 BDCBB0 BDCEA0
#include "world_files.h"
#include "world_trees.h"
#include <strings.h>
using namespace twin;

constexpr u32 kFiles = 0xA0, kPairs = 0x54, kGroups = 0x60, kGroup = 0x20;
static const char* const kGroupNames[] = {"textures", "models", "sounds", ""};
static const char* const kEndings[] = {"", ".dds", ".tga", ".wav"};       // in order
static const char* const kFolders[] = {"/", "textures/", "textures/ships/", "sfx/"};
static u32 g_seen, g_seenEnd;                                             // names at the time of a call: compared at the end
static void see(u32 string) { u32 hash = m32(string); for (u32 i = 0; i < m32(string); ++i) hash = hash * 31 + m8(m32(string + 4) + i); const u32 at = m32(g_seenEnd); m32(g_seen + at) = hash; m32(g_seenEnd) = at + 4; }
static u32 groupName() { return newString(oneOf<const char*>({"Textures", "models", "SOUNDS", "", "other"})); }
static u32 ending() { return newString(oneOf<const char*>({"", ".DDS", ".tga", ".wav", ".png", ".z"})); }
static u32 folder() { return newString(oneOf<const char*>({"", "/", "Textures", "textures\\ships", "textures\\ships/", "SFX/", "new"})); }
static void ring(u32 list, u32 count, u32 bytes, const FillElement& fillElement) {                                             // std::list {allocator, head, count}
    const u32 head = newBlock(8 + bytes); u32 last = head; for (u32 i = 0; i < count; ++i) { const u32 node = newBlock(8 + bytes); m32(last) = node; m32(node + 4) = last; fillElement(node + 8, i); last = node; }
    m32(last) = head; m32(head + 4) = last; m32(list + 4) = head; m32(list + 8) = count;
}
static void names(u32 list, const char* const (&from)[4], u32 most) { const u32 first = number(4); ring(list, number(most + 1), 8, [&](u32 at, u32 i) { putString(at, from[(first + i) % 4]); }); }
static void group(u32 at, u32 i) { putString(at, kGroupNames[i]); names(at + 8, kEndings, 2); names(at + 0x14, kFolders, 2); }
static u32 fileSystem() {
    const u32 f = arena(kFiles); words(f, kFiles); ring(f + kGroups, number(5), kGroup, group);
    std::vector<u32> endings; for (u32 e = 0; e < 4; ++e) for (u32 n = number(3); n > 0; --n) endings.push_back(e);
    treeObject(f + kPairs, static_cast<u32>(endings.size()), 0x10, [&](u32 at, u32 i) { putString(at, kEndings[endings[i]]); putString(at + 8, kFolders[number(4)]); }); return f;
}
static u32 someNode(u32 list) { u32 node = m32(m32(list + 4)); for (u32 n = number(4); n > 0 && m32(node) != m32(list + 4); --n) node = m32(node); return node; }
static void world() {
    memory(0x20000); g_seen = arena(0x100); g_seenEnd = arena(4); m32(g_seenEnd) = 0; for (u32 va : {0x531030u, 0x41DD40u, 0x4BCC00u, 0x54AA70u, 0xBDA260u, 0xBD9860u, 0x435C40u, 0x4C3020u, 0x4D48A0u, 0x4D26A0u, 0x4CE6F0u, 0x44BCB0u, 0x4CE780u, 0x4D05E0u, 0xBE1A20u, 0xBDED80u, 0x4D0990u, 0x489D50u, 0xBDB7C0u, 0xBE10A0u, 0xBE13E0u, 0xBE1220u, 0xBE19E0u, 0xBE1AC0u, 0xBDC230u, 0xBDB2E0u, 0xBE2310u, 0xBDA2C0u, 0xBDC3F0u, 0xBDCBB0u, 0xBDCEA0u}) if (x32::find(va)) through(va);
    callee(0xBF7FBF, {"stricmp", "x x x x", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = static_cast<u32>(strcasecmp(&reinterpret_cast<const char&>(m8(argument(c, 0))), &reinterpret_cast<const char&>(m8(argument(c, 1))))); }, Pops::None, false});
    callee(0xBF6713, {"complain", "x x", 0, Gives::Nothing});
}
TWIN(groups) {
    for (u32 label : {0xBDB1FFu, 0xBDB211u, 0xBDB22Au, 0xBDB236u, 0xBDB244u, 0xBDB266u, 0xBDB289u, 0xBDB29Fu, 0xBDB303u, 0xBDB32Au, 0xBDC2AFu, 0xBDC2C1u, 0xBDC2E1u, 0xBDC301u, 0xBDC503u, 0xBDC523u, 0xBDC53Du, 0xBDC542u, 0xBDC555u, 0xBDC55Au, 0xBDC56Bu, 0xBDC575u, 0xBDDB18u, 0xBE14C8u, 0xBE14CDu, 0xBE1ADEu, 0xBE1AE8u, 0xBE1C7Au, 0xBE1C7Fu, 0xBE1CACu, 0xBE1CB5u, 0xBE1CD9u, 0xBE1CF4u, 0xBE1D02u, 0xBE1D12u, 0xBE23EBu, 0xBE23F0u, 0xBE2575u, 0xBE2599u}) unreached(label, "the checked iterator complains about a foreign list or tree or a step past the end: the loops make neither");
    world(); const u32 g = arena(kGroup), from = arena(kGroup), f = fileSystem(), to = arena(8); words(g, kGroup); group(from, number(4)); both({0xBE10A0, "constructGroup", 1, Pops::All, Gives::Eax}, g, 0, {groupName()});
    both({0xBE13E0, "copyGroup", 1, Pops::All, Gives::Eax}, g, 0, {from}); both({0xBE1220, "destroyGroup", 0, Pops::All, Gives::Nothing}, from, 0, {});
    both({0xBE19E0, "clearGroups", 0, Pops::All, Gives::Nothing}, f + kGroups, 0, {}); both({0xBE1D60, "destroyGroups", 0, Pops::All, Gives::Nothing}, f + kGroups, 0, {});
    const u32 node = someNode(f + kGroups); if (node != m32(f + kGroups + 4)) both({0xBE1AC0, "eraseGroup", 3, Pops::All, Gives::Eax}, f + kGroups, 0, {to, f + kGroups, node});
}
TWIN(finding) {
    world(); const u32 f = fileSystem(), to = arena(8), at = arena(8); both({0xBDC230, "findGroup", 2, Pops::All, Gives::Eax}, f, 0, {to, groupName()}); both({0xBDB1E0, "firstGroupWithEnding", 2, Pops::All, Gives::Eax}, f, 0, {to, ending()});
    m32(at) = f + kGroups; m32(at + 4) = someNode(f + kGroups); both({0xBDB2E0, "namesOf", 2, Pops::All, Gives::Eax}, f, 0, {at, number(3)});
    both({0xBDA2C0, "firstBehind", 1, Pops::All, Gives::Eax}, f + kPairs, 0, {ending()}); both({0xBDC3F0, "findFolderOfEnding", 3, Pops::All, Gives::Eax}, f, 0, {to, ending(), folder()});
}
TWIN(changing) {
    world(); const u32 f = fileSystem(), kind = number(2), name = kind ? folder() : ending(); both({0xBE2310, "addToGroup", 3, Pops::All, Gives::Nothing}, f, 0, {groupName(), name, kind});
    const bool isLast = chance(0.2f) && m32(f + kGroups + 8) != 0;        // the only name of the first group: the group goes with it
    if (isLast) { const u32 one = m32(m32(f + kGroups + 4)) + 8; ring(one + 8, 1 - kind, 8, [](u32 at, u32) { putString(at, ".dds"); }); ring(one + 0x14, kind, 8, [](u32 at, u32) { putString(at, "textures/"); }); }
    both({0xBE1B90, "removeFromGroup", 3, Pops::All, Gives::Nothing}, f, 0, {isLast ? newString("Textures") : groupName(), isLast ? newString(kind ? "Textures" : ".DDS") : name, kind});
    both({0xBE25E0, "addEnding", 2, Pops::All, Gives::Nothing}, f, 0, {groupName(), ending()}); both({0xBE2600, "addFolder", 2, Pops::All, Gives::Nothing}, f, 0, {groupName(), folder()});
    callee(0xBE0B90, {"pairs.insert", "i x o8 p16", 2, Gives::Eax, [](Cpu& c, Answer&) { see(argument(c, 1)); see(argument(c, 1) + 8); }}); both({0xBE1480, "addFolderOfEnding", 2, Pops::All, Gives::Nothing}, f, 0, {ending(), folder()});
}
TWIN(asking) {
    for (u32 label : {0xBDDB36u, 0xBDDAE2u, 0xBDDAFEu, 0xBDDB1Du, 0xBDDB3Bu, 0xBDDB4Eu, 0xBDDB5Cu}) unreached(label, "the checked iterator complains about a missing tree or its end: the loop makes neither");
    world(); const u32 f = fileSystem(), to = newString("old"), hit = number(6), asked = arena(4); m32(asked) = 0;
    callee(0xBDC680, {"files.tryName", "i x p8 p8 p8", 3, Gives::Eax, [=](Cpu& c, Answer& r) { for (u32 i = 0; i < 3; ++i) see(argument(c, i)); r.eax = (r.eax & 0xFFFFFF00) | (m32(asked)++ == hit); }}); both({0xBDDAA0, "tryFoldersOfEnding", 3, Pops::All, Gives::Al}, f, 0, {to, folder(), ending()});
    m32(0x109CEE8) = number(4) ? 1 : 0; m8(f + 0x79) = number(4) ? 1 : 0; const auto same = [](Cpu& c, Answer& r) { r.eax = c.ecx; };
    for (u32 va : {0x426500u, 0xBD1A60u, 0xBD1A20u, 0x425F80u}) callee(va, {va == 0x426500 ? "line.begin" : va == 0x425F80 ? "line.end" : va == 0xBD1A60 ? "line.text" : "line.string", va == 0xBD1A20 ? "x x p8" : va == 0xBD1A60 ? "x x i" : "x x", va == 0xBD1A60 || va == 0xBD1A20 ? 1u : 0u, Gives::Eax, same});
    both({0xBDEB40, "describeFind", 2, Pops::All, Gives::Nothing}, f, 0, {folder(), ending()});
}
