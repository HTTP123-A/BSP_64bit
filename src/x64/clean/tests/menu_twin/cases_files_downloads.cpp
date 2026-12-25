// cases_files_downloads.cpp - own/files/downloads.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/downloads.cpp
// lifted: 994850 994920 994A00 994A80 994DC0 43EA80 994450 994F40 9955F0 994E10 995150 9954E0 994EB0 994EC0 994ED0 994EE0
// helpers: 44BCB0 41DD40 9946D0 43E9A0 4CE6F0 4CE780 427110
#include "world_files.h"
using namespace twin;

constexpr u32 kPackage = 0x18, kDownloads = 0x844, kFileSystem = 0x109CEEC, kUsers = 0xF8ABE8, kDot = 0xCE3A70;
static u32 g_seen, g_seenEnd;                                             // names at the time of a call: compared at the end
static void see(u32 string) { u32 hash = m32(string); for (u32 i = 0; i < m32(string); ++i) hash = hash * 31 + m8(m32(string + 4) + i); const u32 at = m32(g_seenEnd); m32(g_seen + at) = hash; m32(g_seenEnd) = at + 4; }
static const char* title() { return oneOf<const char*>({"", "Pacific", "Pacific Pack", "Iowa", "iowa", "Montana", "I"}); }
static u32 package(u32 at) { words(at, kPackage); putString(at, title()); putString(at + 8, title()); for (u32 i = 0x10; i < 0x14; ++i) m8(at + i) = number(2); return at; }
static u32 packages(u32 at, u32 most = 5) { const u32 count = number(most), room = std::max(count, number(6)); m32(at) = room ? newBlock(kPackage * room) : 0; m32(at + 4) = count; m32(at + 8) = room; for (u32 i = 0; i < count; ++i) package(m32(at) + kPackage * i); return at; }
static void names(u32 at, u32 count) { m32(at) = count ? newBlock(8 * count) : 0; m32(at + 4) = m32(at + 8) = count; for (u32 i = 0; i < count; ++i) putString(m32(at) + 8 * i, title()); }
static u32 downloads() { const u32 d = arena(kDownloads); words(d, kDownloads); packages(d + 4); packages(d + 0x10); const u32 count = m32(d + 8) + number(2); names(d + 0x20, count); names(d + 0x2C, count); m32(d + 0x838) = number(5); return d; }
static void world() {
    memory(0x20000); for (u32 va : {0x44BCB0u, 0x41DD40u, 0x9946D0u, 0x43E9A0u, 0x4CE6F0u, 0x4CE780u, 0x427110u, 0x994850u, 0x994920u, 0x994A00u, 0x994A80u, 0x994DC0u, 0x994E10u, 0x994450u}) through(va);
    g_seen = arena(0x400); g_seenEnd = arena(4); m32(g_seenEnd) = 0; m32(kFileSystem) = arena(4); m32(kUsers) = arena(4); m8(kDot) = '.'; m8(kDot + 1) = 0; callee(0x4254B0, {"log", "x x", 0, Gives::Nothing, {}, Pops::None, false});
    callee(0x994540, {"base.construct", "i x", 0, Gives::Eax}); callee(0x9945E0, {"base.destroy", "i x", 0, Gives::Nothing}); const u32 noSearch = number(6) == 0 ? word() | 1 : 0, noMore = number(3), found = number(5), later = number(8), search = word();
    callee(0xA4D4AC, {"shop.search", "x x i p56 p4 o4", 4, Gives::Eax, [=](Cpu& c, Answer& r) { m32(argument(c, 3)) = search; r.eax = noSearch; }}); callee(0xA4D4A6, {"shop.close", "x x i", 1, Gives::Eax});
    callee(0xA4D3F8, {"shop.next", "x x i i i i i", 5, Gives::Eax, [=](Cpu& c, Answer& r) { m32(argument(c, 3)) = found; m32(argument(c, 3) + 4) = later; r.eax = noMore == 0 ? 0x80070012 : noMore == 1 ? 0 : 5; }});
}
TWIN(lists) {
    unreached(0x994990, "the new block is never at 0"); unreached(0x994A48, "as above"); unreached(0x994AB2, "as above");
    world(); const u32 to = arena(kPackage), one = package(arena(kPackage)), list = packages(arena(12)), other = packages(arena(12)); words(to, kPackage); both({0x994850, "copyPackage", 1, Pops::All, Gives::Eax}, to, 0, {one}); both({0x994850, "copyPackage (itself)", 1, Pops::All, Gives::Eax}, one, 0, {one});
    both({0x994920, "reservePackages", 1, Pops::All, Gives::Nothing}, list, 0, {number(8)}); both({0x994A00, "appendPackage", 1, Pops::All, Gives::Nothing}, list, 0, {one}); both({0x994A80, "resizePackages", 1, Pops::All, Gives::Nothing}, list, 0, {number(8)}); both({0x994DC0, "assignPackages", 1, Pops::All, Gives::Eax}, list, 0, {other});
    const u32 titles = arena(12); names(titles, number(6)); both({0x43EA80, "keepKnown", 1, Pops::All, Gives::Nothing}, downloads(), 0, {titles});
}
TWIN(shop) {
    world(); const u32 d = downloads(); both({0x994450, "askForOffers", 0, Pops::All, Gives::Nothing}, d, 0, {}); const u32 has = number(8) ? 1 : 0, offered = arena(8 * 5), kind = arena(4 * 5), lengths = arena(4 * 5); callee(0xA3E510, {"users.hasOne", "i x", 0, Gives::Al, [=](Cpu&, Answer& r) { r.eax = has; }});
    for (u32 i = 0; i < 5; ++i) { putString(offered + 8 * i, title()); m32(kind + 4 * i) = number(6); m32(lengths + 4 * i) = oneOf({1u, 20u, 255u, 256u, 257u}); } const u32 offers = d + 0x38;
    callee(0xA4D4B2, {"shop.title", "x x i i x x", 4, Gives::Eax, [=](Cpu& c, Answer& r) { const u32 i = (argument(c, 1) - offers) / 0x20, to = argument(c, 2); if (to) { m16(to) = static_cast<u16>(i + 1); r.eax = 0; } else { m32(argument(c, 3)) = m32(lengths + 4 * i); r.eax = m32(kind + 4 * i) ? 0x8007007A : 0; } }});
    callee(0x436630, {"fromWide", "o8 x p2", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = c.ecx; const u32 from = offered + 8 * (m16(argument(c, 0)) - 1); putString(c.ecx, m32(from) ? &reinterpret_cast<const char&>(m8(m32(from + 4))) : ""); }});
    both({0x994F40, "refresh", 0, Pops::All, Gives::Nothing}, d, 0, {});
}
TWIN(living) {
    world(); const u32 made = arena(kDownloads), d = downloads(), e = downloads(), list = arena(12), head = newBlock(16); words(made, kDownloads); both({0x9955F0, "construct", 0, Pops::All, Gives::Eax}, made, 0, {}); both({0x994E10, "destroyLists", 0, Pops::All, Gives::Nothing}, e, 0, {});
    for (u32 label : {0x99527Au, 0x99541Cu}) unreached(label, "the folder has letters here, so it has a text");
    m32(head) = m32(head + 4) = head; m32(list + 4) = head; m32(list + 8) = 0; both({0x9954E0, "listMounted", 1, Pops::All, Gives::Nothing}, d, 0, {list}); for (u32 va : {0x994EB0u, 0x994EC0u, 0x994ED0u}) both({va, "nothing", 0, Pops::All, Gives::Nothing}, d, 0, {}); both({0x994EE0, "nothingFor", 1, Pops::All, Gives::Nothing}, d, 0, {list});
    callee(0x994770, {"compose", "i x o8 i i", 3, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = argument(c, 0); if (const u32 text = argument(c, 2)) std::memset(&m8(text), 0xDD, argument(c, 1) + 1); putString(r.eax, "folder/whole"); }});
    callee(0xBE0750, {"files.unmount", "i x p8 p8", 2, Gives::Nothing, [](Cpu& c, Answer&) { see(argument(c, 0)); see(argument(c, 1)); }}); callee(0xBDD020, {"files.removePackage", "i x i", 1, Gives::Nothing}); both({0x995150, "destroy", 0, Pops::All, Gives::Nothing}, d, 0, {});
}
