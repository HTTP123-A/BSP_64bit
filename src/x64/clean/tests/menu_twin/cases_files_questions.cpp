// cases_files_questions.cpp - own/files/file_questions.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/file_questions.cpp
// lifted: BD9130 BDD520 BD9E80 BDD340 BDB5D0 BDB5E0 BDD600 BDB670 BDB680 BDD850 BDBE20 BDB6E0 BE1130 BDBEB0 BDD990 BDC100 BDB740 BDC1D0 BDC1E0 BDDA10
// helpers: 41DD40
#include "world_files.h"
using namespace twin;

constexpr u32 kPlaceTable = 0x2C, kDate = 20;
static u32 fileName() { return newString(oneOf<const char*>({"", "maps/usn01.scn", "A\\B.lua", "x"})); }
static u32 place() {                                                      // a folder, an archive ...: what it answers to a question
    const auto slot = [](u32 t, u32 i, Callee f) { m32(t + 4 * i) = madeUp(std::move(f)); };
    const u32 p = arena(0x14), t = arena(kPlaceTable), answers = arena(kDate), names = number(4); const bool elsewhere = chance(0.5f); m32(p) = t; words(answers, kDate); for (u32 i = 0; i < kPlaceTable / 4; ++i) m32(t + 4 * i) = 0x00DEAD00 + i;
    slot(t, 3, {"place.openLater", "i x p8 p8 i i", 4, Gives::Al}); slot(t, 4, {"place.containsFile", "i x p8", 1, Gives::Al});
    slot(t, 5, {"place.list", "i x p8 p8 i p12", 4, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 found = argument(c, 3), items = newBlock(8 * 4); for (u32 i = 0; i < names; ++i) putString(items + 8 * i, i == 1 ? "" : "maps/ijn02.scn"); m32(found) = items; m32(found + 4) = names; m32(found + 8) = 4; }});
    slot(t, 8, {"place.dateOf", "i x o20 p8", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = elsewhere ? answers : argument(c, 0); std::memcpy(&m8(r.eax), &m8(answers), kDate); }});
    return p;
}
static u32 mount() { const u32 m = arena(0x10); putString(m, someText()); m32(m + 8) = place(); m32(m + 0xC) = word(); m8(m + 0xC) = number(2); return m; }
static u32 question(u32 bytes) { const u32 q = arena(bytes); words(q, bytes); return q; }
static u32 g_seen;                                                        // how the question looked when the walk over the mounts began; its fill bytes are not the business of anybody
static void walk(u32 bytes, u32 flagAt, const std::function<void(u32 q)>& answer) {
    const u32 seen = g_seen = arena(bytes);
    callee(0xBDD0A0, {"askAll", "i x p8 x", 2, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 q = argument(c, 1); for (u32 at = 0; at < bytes; at += 4) m32(seen + at) = at == flagAt ? m8(q + at) : m32(q + at); if (answer) answer(q); }});
}
static void world() { memory(); through(0x41DD40); callee(0xBEE690, {"clean", "p8 x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx; if (const u32 text = m32(c.ecx + 4)) m8(text) = 'm'; }}); callee(0x4254B0, {"log", "x x", 0, Gives::Nothing, {}, Pops::None, false}); }
constexpr u32 kNoFlag = ~0u;

TWIN(asking) {
    world(); const u32 m = mount(), name = fileName();
    both({0xBD9130, "askIsThere", 2, Pops::All, Gives::Nothing}, question(8), 0, {m, name}); both({0xBD9E80, "askHowOld", 2, Pops::All, Gives::Nothing}, question(0x18), 0, {m, name});
    const u32 q = question(0x20); putString(q + 4, someText()); putString(q + 0xC, someText()); both({0xBDC1E0, "askOpenLater", 2, Pops::All, Gives::Nothing}, q, 0, {m, name});
    const u32 w = question(0x14); putString(w + 4, someText()); m32(w + 0x10) = arena(12); callee(0x427110, {"names.resize", "p12 x i", 1, Gives::Nothing});
    callee(0xBE0FC0, {"names.append", "i x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { if (const u32 text = argument(c, 1)) std::memset(&m8(text), 0xDD, argument(c, 0)); }}); both({0xBE1130, "askWhichNames", 2, Pops::All, Gives::Nothing}, w, 0, {m, name});
}
TWIN(answers) {
    world(); const u32 q = question(0x20); m8(q + 4) = number(2); m8(q + 0x14) = number(2); both({0xBDB5D0, "nameIsFound", 0, Pops::All, Gives::Al}, q, 0, {}); both({0xBDB670, "deviceIsFound", 0, Pops::All, Gives::Al}, q, 0, {});
    both({0xBDC1D0, "isStarted", 0, Pops::All, Gives::Al}, q, 0, {}); both({0xBDBEB0, "allNamesAreFound", 0, Pops::All, Gives::Al}, q, 0, {});
}
TWIN(life) {
    world(); const u32 a = fileName(), b = fileName(), q = question(0x20), list = arena(12);
    both({0xBDBE20, "beginWhichNames", 4, Pops::All, Gives::Eax}, q, 0, {a, word(), list, word()}); both({0xBDC100, "beginOpenLater", 4, Pops::All, Gives::Eax}, q, 0, {a, b, word(), word()});
    both({0xBDBE20, "beginWhichNames (its own ending)", 4, Pops::All, Gives::Eax}, q, 0, {q + 4, 1, list, 0}); both({0xBDC100, "beginOpenLater (its own names)", 4, Pops::All, Gives::Eax}, q, 0, {q + 4, q + 0xC, 1, 2});
    const auto ends = [&](u32 va, const char* name, std::initializer_list<u32> strings) { const u32 e = question(0x20); for (u32 at : strings) putString(e + at, someText()); both({va, name, 0, Pops::All, Gives::Nothing}, e, 0, {}); };
    ends(0xBDB5E0, "endNameInside", {8}); ends(0xBDB680, "endWhichDevice", {8}); ends(0xBDB6E0, "endWhichNames", {4}); ends(0xBDB740, "endOpenLater", {4, 0xC});
}
TWIN(whole) {
    world(); for (u32 va : {0xBDB5E0u, 0xBDB680u, 0xBDB6E0u, 0xBDB740u, 0xBDBE20u, 0xBDC100u}) through(va);
    const u32 files = arena(0xA0), name = fileName(), to = arena(kDate), date = arena(kDate), found = number(2), device = number(5); words(date, kDate); fill(to, kDate);
    walk(8, 4, [=](u32 q) { m8(q + 4) = found; }); both({0xBDD520, "existsInMarked", 1, Pops::All, Gives::Al}, files, 0, {name});
    walk(0x18, kNoFlag, [=](u32 q) { std::memcpy(&m8(q + 4), &m8(date), kDate); }); both({0xBDD340, "dateOf", 2, Pops::All, Gives::Eax}, files, 0, {to, name});
    const char* const inside = someText(); walk(0x10, 4, [=](u32 q) { m8(q + 4) = found; putString(q + 8, inside); }); both({0xBDD600, "replaceByNameInside", 1, Pops::All, Gives::Al}, files, 0, {name});
    walk(0x14, 4, [=](u32 q) { m8(q + 4) = found; putString(q + 8, inside); m32(q + 0x10) = device; }); both({0xBDD850, "deviceOf", 2, Pops::All, Gives::Eax}, files, 0, {name, word()});
    walk(0x14, 0xC, {}); both({0xBDD990, "list", 4, Pops::All, Gives::Nothing}, files, 0, {name, fileName(), word(), arena(12)});
    walk(0x20, 0x14, [=](u32 q) { m8(q + 0x14) = found; }); both({0xBDDA10, "openLater", 4, Pops::All, Gives::Al}, files, 0, {fileName(), name, word(), word()});
}
