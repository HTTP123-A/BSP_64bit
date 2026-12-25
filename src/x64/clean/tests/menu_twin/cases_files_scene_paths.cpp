// cases_files_scene_paths.cpp - own/files/scene_paths.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/units/unit_common.cpp own/files/scene_paths.cpp
// lifted: 7AF740 7AF800 7B0900 4808F0 480960 7B2250 7B1030 7B10A0 7B10C0 7B1100 7B1170 7B11F0 7B34F0 47B660 47B700 7B38D0 7B0B40 80D690 80D700 7B3920 7B3200 7B32B0 7B32C0 7B32D0 7B32E0 7B3940 7B3370 7B33A0 7B3960
// helpers: B62D10 7B28C0 415870 4425C0
#include "world_files.h"
#include <cmath>
using namespace twin;

constexpr u32 kEntity = 0x334;                                            // the longest thing with a path
static u32 g_seen, g_seenEnd;                                             // what callees found on the stack: compared at the end
static void see(u32 word) { const u32 at = m32(g_seenEnd); m32(g_seen + at) = word; m32(g_seenEnd) = at + 4; }
static void reals(u32 at, u32 count) { for (u32 i = 0; i < count; ++i) mf(at + 4 * i) = real(-50.0f, 50.0f); }
static u32 point() { const u32 p = arena(12); reals(p, 3); return p; }
static void matrix(u32 at) { reals(at, 16); if (number(2)) for (u32 i = 0; i < 4; ++i) mf(at + 0xC + 0x10 * i) = i == 3 ? 1.0f : 0.0f; }
static void slot(u32 table, u32 i, Callee f) { m32(table + 4 * i) = madeUp(std::move(f)); }
static u32 table(u32 slots) { const u32 t = arena(4 * slots); for (u32 i = 0; i < slots; ++i) m32(t + 4 * i) = 0x00DEAD00 + i; return t; }
static u32 entity() { const u32 e = arena(kEntity); words(e, kEntity); m32(e + 0xC0) = 0; m8(e + 0xC8) = number(2); m8(e + 0x10C) = number(2); matrix(e + 0x74); matrix(e + 0xCC); matrix(e + 0x110); return e; }
static u32 pathAt(u32 p, u32 owner, u32 least = 1) {                      // room for 16 points
    const u32 count = least + number(5), items = arena(4 * 16); words(p, 0x24); m32(p) = table(13); m32(p + 8) = count || number(2) ? items : 0; m32(p + 0xC) = m32(p + 8) + 4 * count; m32(p + 0x10) = m32(p + 8) ? items + 64 : 0; for (u32 i = 0; i < count; ++i) m32(items + 4 * i) = point();
    m32(p + 0x14) = owner; m8(p + 0x18) = number(2); return p;
}
static u32 path(u32 least = 1) { return pathAt(arena(0x24), entity(), least); }
static u32 source(u32 p) { const u32 s = arena(12); m32(s) = table(11); m32(s + 4) = 1 + number(3); m32(s + 8) = p; return s; }
static u32 property(u32 kind, u32 value) { const u32 p = arena(0x18); words(p, 0x18); m32(p + 4) = kind; m32(p + 0xC) = value; return p; }
static void world() {
    memory(); for (u32 va : {0xB62D10u, 0x7B28C0u, 0x415870u, 0x4425C0u}) through(va); g_seen = arena(0x400); g_seenEnd = arena(4); m32(g_seenEnd) = 0; callee(0xBF6713, {"complain", "x x", 0, Gives::Nothing});
    const u32 fresh = arena(0x40), inverse = arena(0x40); matrix(fresh); matrix(inverse);
    callee(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx + 0xCC), &m8(fresh), 0x40); m8(c.ecx + 0xC8) = 1; }});
    callee(0xB63D50, {"invert", "i p64", 0, Gives::Nothing, [=](Cpu& c, Answer&) { std::memcpy(&m8(c.ecx), &m8(inverse), 0x40); }}); callee(0x7AED10, {"nearest", "i x p12 i", 2, Gives::Eax});
}
TWIN(places) {
    for (u32 label : {0x7AF765u, 0x7AF76Au, 0x7AF838u, 0x7AF83Du}) unreached(label, "a number that is no point: the library ends the game");
    world(); const u32 p = path(), to = arena(12), i = number((m32(p + 0xC) - m32(p + 8)) / 4); both({0x7AF740, "pointBesideOwner", 2, Pops::All, Gives::Eax}, p, 0, {to, i}); both({0x7AF800, "pointInWorld", 2, Pops::All, Gives::Eax}, p, 0, {to, i});
    both({0x7B0900, "nearestPoint", 2, Pops::All, Gives::Eax}, p, 0, {point(), word()}); m16(m32(p + 0x14) + 0x174) = number(65536);
    both({0x480960, "numberOfOwner", 0, Pops::All, Gives::Al}, p, 0, {}); oursAlone({0x480960, "numberOfOwner", 0, Pops::All, Gives::Eax}, p, {}, [=](u32 eax) { expect((eax & 0xFFFF) == m16(m32(p + 0x14) + 0x174), "both bytes of the number"); });
    unreached(0x480929, "operator new gives no null: it throws"); both({0x4808F0, "makeKnot", 0, Pops::All, Gives::Eax}, 0, 0, {});
}
TWIN(sources) {
    unreached(0x7B228B, "operator new gives no null: it throws"); world(); const u32 to = arena(12), p = path(0), s = source(p), archive = arena(4), at = point(); both({0x7B2250, "makeSource", 0, Pops::All, Gives::Eax}, to, p, {}); m32(archive) = table(8);
    slot(m32(archive), 3, {"archive.write", "i x i i i i", 4, Gives::Nothing}); if (number(4) == 0) m32(s + 8) = 0; both({0x7B1170, "saveSource", 1, Pops::All, Gives::Nothing}, s, 0, {archive}); m32(s + 8) = p; both({0x7B1030, "countPoints", 0, Pops::All, Gives::Eax}, s, 0, {});
    callee(0x7AF800, {"path.point", "i x o12 i", 2, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = argument(c, 0); }}); callee(0x7B0900, {"path.nearest", "i x p12 i", 2, Gives::Eax});
    both({0x7B10A0, "pointOf", 2, Pops::All, Gives::Eax}, s, 0, {to, word()}); both({0x7B10C0, "lastPointOf", 1, Pops::All, Gives::Eax}, s, 0, {to}); both({0x7B1100, "nearestPointOf", 1, Pops::All, Gives::Eax}, s, 0, {at});
}
TWIN(starting) {
    world(); const u32 s = source(0), points = arena(12 * 6), count = number(6), nearest = count == 1 && number(2) ? 1 : count ? number(count) : 0; reals(points, 18); if (count > 1 && number(8) == 0) for (u32 i = 1; i < 6; ++i) std::memcpy(&m8(points + 12 * i), &m8(points), 12);
    slot(m32(s), 2, {"source.point", "i x o12 i", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0); std::memcpy(&m8(r.eax), &m8(points + 12 * argument(c, 1)), 12); }});
    slot(m32(s), 3, {"source.count", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = count; }}); slot(m32(s), 5, {"source.nearest", "i x p12", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = nearest; }});
    callee(0x419260, {"reciprocalLength", "p8 x", 0, Gives::Float, [](Cpu& c, Answer& r) { const float x = mf(c.ecx), z = mf(c.ecx + 4), length = std::sqrt(x * x + z * z); r.st0 = length > 0.0f ? 1.0f / length : 0.0f; }});
    const u32 place = point(), forward = number(2);
    if (const u32 next = forward ? nearest + 1 : nearest - 1; count > 1 && next < count && number(2)) {      // beside the nearest point, square to the way: the two products cancel out, and only what each lost by rounding decides
        const u32 from = points + 12 * nearest, to = points + 12 * next; const float times = real(-3, 3); mf(place) = mf(from) - (mf(to + 8) - mf(from + 8)) * times; mf(place + 8) = mf(from + 8) + (mf(to) - mf(from)) * times;
    }
    both({0x7B11F0, "startFrom", 3, Pops::All, Gives::Eax}, s, 0, {place, word(), forward});
}
static u32 g_party;                                                       // the property of the mission file
static u32 origin(u32 kind) {                                             // what loadPoints reads: 1 a mission file, 2 ready points, 3 a saved game
    const u32 s = arena(12), bag = arena(4), points = arena(4), count = number(5), group = number(2) ? property(1, word()) : 0, list = property(6, points); m32(s) = word(); m32(s + 4) = kind; m32(s + 8) = bag; g_party = property(1, number(3));
    const u32 each = arena(4 * 5), where = arena(4 * 5), places = arena(4 * 5); for (u32 i = 0; i < 5; ++i) { m32(where + 4 * i) = arena(4); m32(each + 4 * i) = property(number(12) ? 6 : 1, m32(where + 4 * i)); m32(places + 4 * i) = property(7, 0); reals(m32(places + 4 * i) + 0xC, 3); }
    const u32 party = g_party; callee(0x8F2260, {"properties.find", "i x x", 1, Gives::Eax, [=](Cpu& c, Answer& r) {
        const std::string name = &reinterpret_cast<const char&>(m8(argument(c, 0))); u32 hash = 0; for (char l : name) hash = hash * 31 + static_cast<u8>(l); see(hash); r.eax = 0;
        if (c.ecx == bag) r.eax = name == "Group" ? group : name == "PathPoints" ? list : name == "Party" ? party : 0;
        else if (c.ecx == points) { const u32 i = static_cast<u32>(std::atoi(name.c_str() + 5)) % 100; r.eax = i < count ? m32(each + 4 * i) : 0; } else for (u32 i = 0; i < 5; ++i) if (c.ecx == m32(where + 4 * i) && name == "Pos") r.eax = m32(places + 4 * i); }});
    if (kind == 2) { const u32 ready = arena(0x120), items = arena(12 * 5); words(ready, 0x120); reals(items, 15); m32(ready + 0x114) = count || number(2) ? items : 0; m32(ready + 0x118) = m32(ready + 0x114) + 12 * count; m32(s + 8) = ready; }
    return s;
}
static void loading(u32 p) {
    const u32 room = arena(4 * 16);
    slot(m32(p), 2, {"path.append", "i x p12", 1, Gives::Nothing, [=](Cpu& c, Answer&) { if (!m32(c.ecx + 8)) m32(c.ecx + 8) = m32(c.ecx + 0xC) = room; m32(c.ecx + 0xC) += 4; }}); slot(m32(p), 6, {"path.load", "i x x", 1, Gives::Nothing}); callee(0x7AF150, {"makeCurve", "i x", 0, Gives::Nothing});
    callee(0x4F9A80, {"format", "x x x i i", 3, Gives::Eax, [](Cpu& c, Answer&) { std::snprintf(&reinterpret_cast<char&>(m8(argument(c, 0))), 128, "Point%02i", static_cast<int>(argument(c, 2))); }, Pops::None}); const u32 saved = arena(20); words(saved, 20);
    callee(0x9238A0, {"savedData", "i x o20", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0); std::memcpy(&m8(r.eax), &m8(saved), 20); }}); callee(0x442220, {"tables.append", "x x p20", 1, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 at : {4u, 8u, 12u}) see(m32(c.ecx + at)); }});
    callee(0xB67700, {"lua.end", "p20 x", 0, Gives::Nothing}); callee(0xBD8E20, {"reader.enterKey", "x x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { see(m32(c.ecx)); }}); callee(0xBD7A20, {"reader.leaveKey", "x x", 0, Gives::Nothing}); callee(0x441A20, {"reader.end", "x x", 0, Gives::Nothing});
}
static void strings() { const auto text = [](u32 at, const char* t) { std::strcpy(&reinterpret_cast<char&>(m8(at)), t); }; text(0xD05680, "Group"); text(0xD05674, "PathPoints"); text(0xCF168C, "Pos"); text(0xCE5804, "Party"); }
TWIN(loadingPoints) {
    for (u32 label : {0x7B3674u, 0x7B3679u}) unreached(label, "the loop asks for points that are there"); world(); strings(); const u32 p = path(0), kind = number(5); loading(p); both({0x7B34F0, "loadPoints", 1, Pops::All, Gives::Nothing}, p, 0, {kind ? origin(kind) : 0});
}
TWIN(paths) {
    world(); strings(); through(0x7B34F0); const u32 made = arena(kEntity), e = entity(), archive = arena(4); words(made, kEntity); callee(0x928630, {"entity.construct", "i x i i", 2, Gives::Eax}); callee(0x925CE0, {"node.construct", "i x", 0, Gives::Eax}); callee(0x77EED0, {"unitOwner.construct", "i x i", 1, Gives::Eax});
    both({0x47B660, "constructPath", 1, Pops::All, Gives::Eax}, made, 0, {word()}); both({0x80D690, "constructEntityPath", 0, Pops::All, Gives::Eax}, made, 0, {}); both({0x7B3200, "constructNetPath", 1, Pops::All, Gives::Eax}, made, 0, {word()});
    callee(0x7B1BD0, {"points.end", "i x", 0, Gives::Nothing}); callee(0x9287B0, {"entity.end", "i x", 0, Gives::Nothing}); callee(0x925780, {"node.end", "i x", 0, Gives::Nothing}); both({0x47B700, "destroyPath", 0, Pops::All, Gives::Nothing}, made, 0, {}); both({0x80D700, "destroyEntityPath", 0, Pops::All, Gives::Nothing}, made, 0, {});
    m32(archive) = table(8); slot(m32(archive), 1, {"archive.open", "i x i i", 2, Gives::Nothing}); slot(m32(archive), 2, {"archive.close", "i x", 0, Gives::Nothing}); callee(0x928450, {"entity.save", "i x i", 1, Gives::Nothing}); callee(0x7AF090, {"points.save", "i x i", 1, Gives::Nothing}); both({0x7B0B40, "savePath", 1, Pops::All, Gives::Nothing}, e, 0, {archive});
    for (u32 va : {0x9277E0u, 0x923840u, 0x77F0E0u}) callee(va, {"entity.begin", "i x", 0, Gives::Nothing}); const u32 kind = number(4); m32(e + 0xC0) = kind ? origin(kind) : 0; const u32 which = number(3), p = pathAt(e + (which == 0 ? 0x1E4 : which == 1 ? 0x170 : 0x310), e, 0); loading(p);
    both({which == 0 ? 0x7B38D0u : which == 1 ? 0x7B3920u : 0x7B3940u, "beginPath", 0, Pops::All, Gives::Nothing}, e, 0, {});
}
static void list(u32 at, u32 entity) {                                    // {count, first, last}, a node {previous, next, thing}
    const u32 count = number(4), mine = number(5); u32 last = 0; m32(at) = count; m32(at + 4) = 0; for (u32 i = 0; i < count; ++i) { const u32 node = arena(12); m32(node) = last; m32(node + 8) = i == mine ? entity : word(); m32(last ? last + 4 : at + 4) = node; last = node; } m32(at + 8) = last;
}
TWIN(session) {
    world(); const u32 e = entity(), w = arena(0x390); words(w, 0x390); m32(e + 0x30) = w; list(w + 0x30, e); list(w + 0x384, e); for (u32 va : {0x928560u, 0x928570u}) callee(va, {va == 0x928560 ? "enterWorld" : "leaveWorld", "i x", 0, Gives::Nothing}); callee(0x484540, {"list.append", "i x i", 1, Gives::Nothing}); callee(0x4837D0, {"list.erase", "i x i", 1, Gives::Nothing});
    both({0x7B3370, "enterWorld", 0, Pops::All, Gives::Nothing}, e, 0, {}); both({0x7B33A0, "leaveWorld", 0, Pops::All, Gives::Nothing}, e, 0, {}); both({0x7B32B0, "nameOfClass", 0, Pops::All, Gives::Eax}, e, 0, {}); both({0x7B32C0, "kindOfMessages", 0, Pops::All, Gives::Eax}, e, 0, {});
    both({0x7B32D0, "ignore", 1, Pops::All, Gives::Nothing}, e, 0, {word()}); both({0x7B32E0, "ignore", 1, Pops::All, Gives::Nothing}, e, 0, {word()}); const u32 image = arena(0x120); words(image, 0x120); m32(image + 0x114) = number(3) ? newBlock(24) : 0;
    callee(0x7B2950, {"message.construct", "o288 x i", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = c.ecx; std::memcpy(&m8(c.ecx), &m8(image), 0x120); }}); callee(0x779FC0, {"entity.send", "i x i p288", 2, Gives::Nothing}); callee(0x7668E0, {"message.end", "p288 x", 0, Gives::Nothing});
    both({0x7B3960, "sendPath", 1, Pops::All, Gives::Nothing}, e, 0, {word()});
}
