// cases_widgets_lists.cpp - own/menu/widgets/list_rows.cpp and list_choice.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/widgets/list_rows.cpp own/menu/widgets/list_choice.cpp
// helpers: 41DD40 41E870 425E50 425630 A9B790 A9D480 A9D6C0 A9AF90 A9BD50 BD5680 BF7FBF 450540 450180 44F410 44C770 44D850 44BC50 44F170 44D0C0 44BCB0 44DB60 44CE20 432050 42BF40 431F70 4954F0 48DA50
// lifted: A9BA90 A9BB70 A9BEC0 A9C0A0 A9C220 A9C860 A9CA60 A9CF30 A9D360 A9D750 A9D870 A9DA60 A9E400 A9E428 A9B7F0 AA5B40 696470
#include "world_widgets.h"
using namespace twin;

// ---- a list box: rows at FC, chosen row at 108/10C, listener at 114, all rows of a list with pages at 14C
constexpr u32 kRows = 0xFC, kChosenIn = 0x108, kChosen = 0x10C, kAnnounced = 0x110, kListener = 0x114, kAllRows = 0x14C, kPageSize = 0x158, kBack = 0x15C, kOn = 0x160, kFirst = 0x164, kWait = 0x168, kNames = 0x16C;
static u32 g_boxTable, g_seen;
static u32 text() { const u32 t = arena(0x200), w = widget(); std::memcpy(&m8(t), &m8(w), 0x180); fill(t + 0xEC, 0x80); fill(t + 0x174, 0x80); m32(t + 0x60) = 3; m32(t + 0x100) = number(3); mf(t + 0x114) = real(0, 900); return t; }
static u32 icon() { const u32 w = widget(); m32(w + 0x60) = oneOf<u32>({6, 6, 4, 1}); return w; }
static u32 rowOfList() {                                                  // a text, an icon or a group of parts
    if (chance(0.5f)) { const u32 t = text(); m8(t + 0x77) = chance(0.35f); m32(t + 0xD8) = number(6); return t; }
    const u32 w = widget(); m32(w + 0x60) = chance(0.8f) ? 2 : 6; std::vector<u32> parts; for (u32 i = number(4); i; --i) parts.push_back(chance() ? icon() : text());
    putList(w + 0x64, parts); m8(w + 0x77) = chance(0.35f); m32(w + 0xD8) = number(6); return w;
}
static u32 choose(u32 b, u32 index) { m32(b + kChosenIn) = b + kRows; m32(b + kChosen) = index < m32(b + kRows + 8) ? nodeOf(b + kRows, index) : m32(b + kRows + 4); return b; }
static bool usable(u32 b) { for (u32 n = nodeOf(b + kRows, 0); n != m32(b + kRows + 4); n = m32(n)) if (!m8(m32(n + 8) + 0x77)) return true; return false; }
static u32 box(u32 rows, bool pages = false) {
    memory(0x8000); exactWidgets(); for (u32 va : {0x425E50u, 0xA9B790u, 0xA9D480u, 0xA9D6C0u, 0xA9AF90u}) through(va);
    g_seen = arena(16); g_boxTable = arena(4 * 48); for (u32 i = 0; i < 48; ++i) m32(g_boxTable + 4 * i) = m32(g_widgetTable + 4 * i);
    const u32 b = arena(0x190), w = widget(); std::memcpy(&m8(b), &m8(w), 0x100); fill(b + 0xEC, 0x90); m32(b) = g_boxTable;
    std::vector<u32> all, shown; for (u32 i = 0; i < rows; ++i) all.push_back(rowOfList());
    m8(b + 0x148) = pages; const u32 size = pages ? 1 + number(rows + 1) : number(rows + 2), first = pages && size < rows ? number(rows - size + 1) : 0;
    if (pages) shown.assign(all.begin() + first, all.begin() + std::min(rows, first + size)); else shown = all;
    putList(b + kRows, shown); if (chance(0.2f)) all.push_back(rowOfList()); putList(b + kAllRows, all); m32(b + kPageSize) = size; m32(b + kFirst) = first; m32(b + kBack) = icon(); m32(b + kOn) = icon();
    for (u32 at : {0xF0u, 0xF4u, 0xF8u, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u, 0x13Cu}) mf(b + at) = real(-2, 2); mf(b + kWait) = oneOf({0.0f, -0.01f, 0.05f, 0.1f});
    for (u32 at : {0x11Cu, 0x11Du, 0x11Eu, 0x11Fu, 0x120u, 0x121u, 0x138u, 0x140u, 0x141u, 0x149u, 0x14Au}) m8(b + at) = chance() ? 1 + number(3) : 0;
    m32(b + 0xEC) = number(4); m32(b + 0x118) = oneOf<u32>({1, 2, 0xFFFFFFFF});
    choose(b, number(static_cast<u32>(shown.size()) + 1)); m32(b + kAnnounced) = 0; if (chance(0.7f) && m32(b + kChosen) != m32(b + kRows + 4)) m32(b + kAnnounced) = chance(0.8f) ? m32(m32(b + kChosen) + 8) : 0x41000000;
    const u32 listener = arena(4), t = arena(8 * 4); m32(listener) = t; for (u32 i = 0; i < 8; ++i) m32(t + 4 * i) = 0xDEAD00 + i;
    m32(t + 4) = madeUp({"listener.taken", "i x i i", 2, Gives::Nothing}); m32(t + 8) = madeUp({"listener.chosen", "i x i i", 2, Gives::Nothing});
    m32(t + 12) = madeUp({"listener.endReached", "i x i i i", 3, Gives::Nothing}); m32(t + 16) = madeUp({"listener.secondButton", "i x i i", 2, Gives::Nothing}); m32(b + kListener) = chance(0.75f) ? listener : 0;
    const auto own = [](u32 i, Callee f) { m32(g_boxTable + 4 * i) = madeUp(std::move(f)); };
    own(31, {"list.placeRows", "i x", 0, Gives::Nothing}); own(33, {"list.move", "i x b", 1, Gives::Nothing}); own(34, {"list.moveNoRound", "i x i", 1, Gives::Nothing});
    own(32, {"list.redraw", "i x i", 1, Gives::Nothing, [b](Cpu&, Answer&) { m32(g_seen) = m32(g_seen) * 31 + m32(b + kChosen) + m32(b + kAnnounced) + (m32(b + kListener) != 0); }});     // what it finds is written down
    own(35, {"list.hasUsableRow", "i x", 0, Gives::Al, [b](Cpu&, Answer& r) { r.eax = usable(b); }});
    const u32 highlight = widget(); callee(0xAA0F50, {"gui.highlight", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0) == 1 || argument(c, 0) == 2 ? highlight : 0; }});
    callee(0xAC0820, {"fitHighlight", "i i i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.edx + 0x20) = m32(c.ecx + 0x20); }});
    m32(0xF8BC0C) = madeUp({"sound", "b b", 0, Gives::Nothing}); m32(0xF8BC84) = madeUp({"mouseTakes", "o1 x", 0, Gives::Nothing, [on = chance()](Cpu& c, Answer&) { m8(c.ecx) = on; }});
    return b;
}
static u32 someRow(u32 b) { const u32 n = m32(b + kRows + 8); return n && chance(0.8f) ? m32(nodeOf(b + kRows, number(n)) + 8) : 0; }

TWIN(looks) {
    soundLists({0xA9BAA7, 0xA9BAB5, 0xA9BADF, 0xA9BAED, 0xA9BB05, 0xA9BC1C, 0xA9BC2E, 0xA9BC49});
    const u32 b = box(1 + number(4)), row = number(m32(b + kRows + 8)); callee(0xA9B340, {"list.partAs", "i x i i", 2, Gives::Nothing});
    both({0xA9BA90, "showRowAs", 3, Pops::All, Gives::Nothing}, b, 0, {b + kRows, nodeOf(b + kRows, row), number(4)});
    if (chance(0.4f)) mf(b + 0x124) = oneOf({0.0f, -0.0f, 1e-30f});
    const u32 group = widget(); m32(group + 0x60) = 2; std::vector<u32> parts; for (u32 i = number(4); i; --i) parts.push_back(chance(0.7f) ? icon() : text()); putList(group + 0x64, parts);
    both({0xA9BB70, "makeRowAsWide", 2, Pops::All, Gives::Al}, b, 0, {chance() ? group : text(), number(2)});
}
TWIN(widths) {
    soundLists({0xA9CF82, 0xA9CF87, 0xA9CF96, 0xA9CFA0, 0xA9CFE4});
    const u32 b = box(number(5)); if (m32(b + 0x118) == 0xFFFFFFFF) m32(b + 0x118) = 1; callee(0xA9CEB0, {"list.setRowWidth", "i x i b", 2, Gives::Nothing});
    both({0xA9CF30, "makeRowsAsWide", 2, Pops::All, Gives::Nothing}, b, 0, {number(4) ? 1u : 0u, number(2)});
    m32(b + 0x118) = 0xFFFFFFFF; oursAlone({0xA9CF30, "makeRowsAsWide", 2, Pops::All, Gives::Nothing}, b, {1, 1}, [=](u32) { expect(mf(b + 0x124) == 0 && callsOut() == 2, "a list without a highlight: the rows keep their own width"); });
}
TWIN(placeRows) {
    soundLists({0xA9C0DC, 0xA9C0F7, 0xA9C119, 0xA9C142, 0xA9C164, 0xA9C187, 0xA9C1BC, 0xA9C1CA, 0xA9C1E4, 0xA9C207});
    const u32 b = box(number(6)); if (chance(0.7f)) m8(b + 0x11C) = 0; both({0xA9C0A0, "placeRows", 0, Pops::All, Gives::Nothing}, b, 0, {});
}
TWIN(openGap) {
    soundLists({0xA9D3B6, 0xA9D3ED, 0xA9D3F2, 0xA9D3FF, 0xA9D409, 0xA9D45D}); const u32 count = 1 + number(5), b = box(count); callee(0xA9CC50, {"list.moveUp", "i x i", 1, Gives::Nothing});
    const Function f{0xA9D360, "openGap", 3, Pops::All, Gives::Nothing};
    both(f, b, 0, {number(count + 3) - 1, bits(oneOf({0.0f, 0.001f, 0.0010001f, -1.0f, 0.03f, real(0, 1)})), number(2)});
    putList(b + kRows, {}); oursAlone(f, b, {0, 0, 1}, [](u32) { expect(callsOut() == 0, "a list without rows has nothing to move"); });
}
static void attaching() { const u32 at = arena(16); callee(0xAAA5A0, {"widget.attach", "i x i x", 2, Gives::Nothing, [at](Cpu& c, Answer&) { const u32 p = argument(c, 1); m32(at) = p ? m32(p) : 1; m32(at + 4) = p ? m32(p + 4) : 1; }}); }
TWIN(insertRow) {
    soundLists({0xA9D7CD, 0xA9D7DB, 0xA9D82A}); const u32 count = number(4), b = box(count), place = arena(8), row = rowOfList(); attaching(); const bool behind = count && chance();
    m32(place) = b + kRows; m32(place + 4) = behind ? nodeOf(b + kRows, number(count)) : nodeOf(b + kRows, number(count + 1));
    both({0xA9D750, "insertRow", 3, Pops::All, Gives::Nothing}, b, 0, {row, chance(0.6f) ? place : 0, behind});
}
TWIN(deleteRows) {
    soundLists({0xA9BEFC, 0xA9BF0A, 0xA9BF24}); const u32 count = number(5), b = box(count); if (count && chance(0.3f)) m32(nodeOf(b + kRows, number(count)) + 8) = 0;
    slot(1, {"widget.delete", "i x i", 1, Gives::Eax, [b](Cpu&, Answer&) { m32(g_seen) = m32(g_seen) * 31 + 1 + (m32(b + kListener) != 0); }});                 // no listener meanwhile
    both({0xA9BEC0, "deleteRows", 0, Pops::All, Gives::Nothing}, b, 0, {});
}
TWIN(rebuildPage) {
    soundLists({0xA9D8B0, 0xA9D91E, 0xA9D945, 0xA9D955, 0xA9D96E}); const u32 count = number(6), b = box(count, true);
    const u32 came = arena(4); callee(0xA9D750, {"list.insertRow", "i x i i i", 3, Gives::Nothing, [came](Cpu&, Answer&) { ++m32(came); }}); callee(0xA9C740, {"list.chooseRow", "i x i", 1, Gives::Nothing}); through(0xA9BD50);
    if (chance(0.2f)) m32(b + kPageSize) = oneOf<u32>({0, 0xFFFFFFFF, 100});
    const Function f{0xA9D870, "rebuildPage", 0, Pops::All, Gives::Nothing}; both(f, b, 0, {});
    m32(b + kFirst) = 100; m32(came) = 0; oursAlone(f, b, {}, [=](u32) { expect(m32(b + kRows + 8) == 0 && m32(came) == 0, "a page behind the last row is empty"); });
}

// ---- the choice
TWIN(announce) {
    soundLists({0xA9C268, 0xA9C26D, 0xA9C283, 0xA9C299, 0xA9C2E4, 0xA9C2E9}); const u32 b = box(number(4)); m8(b + 0x148) = chance(0.3f);
    both({0xA9C220, "announceChoice", 1, Pops::All, Gives::Nothing}, b, 0, {number(3) ? 0u : 1u});
}
TWIN(chooseByData) { soundLists({0xA9C88F, 0xA9C89D, 0xA9C8B6, 0xA9C8C4}); const u32 b = box(number(6)); both({0xA9C860, "chooseByData", 1, Pops::All, Gives::Nothing}, b, 0, {number(7)}); }
TWIN(moveChoice) {
    soundLists({0xA9DAEB, 0xA9DAF0, 0xA9DB0A, 0xA9DB19, 0xA9DB2E, 0xA9DB33, 0xA9DB99, 0xA9DBBA, 0xA9DBC4, 0xA9DBD3, 0xA9DC2A, 0xA9DC39, 0xA9DC60, 0xA9DC93, 0xA9DC98, 0xA9DCF8, 0xA9DD0E, 0xA9DD3B, 0xA9DD5A, 0xA9DD68, 0xA9DD7E, 0xA9DDCE, 0xA9DE0A});
    for (u32 l : {0xA9DC20u, 0xA9DDE4u, 0xA9DE20u}) unreached(l, "no row of a page can be chosen: the exe complains and reads the end of the list as a row, ours chooses none (tested alone)");
    const u32 count = 1 + number(5), b = box(count, chance(0.6f)); if (chance(0.85f)) m8(b + 0x149) = 1; if (chance(0.7f)) m8(b + 0x121) = 0;
    callee(0xA9D870, {"list.rebuildPage", "i x", 0, Gives::Nothing, [b](Cpu&, Answer&) {        // the rows of the page change places by one, so another row stands where the choice goes
        const u32 head = m32(b + kRows + 4), first = m32(head), last = m32(head + 4); if (first == last) return; const u32 v = m32(first + 8); for (u32 n = first; n != last; n = m32(n)) m32(n + 8) = m32(m32(n) + 8); m32(last + 8) = v; }});
    const Function f{0xA9DA60, "moveChoice", 1, Pops::All, Gives::Nothing};
    for (u32 down : {0u, 1u, 0x100u}) both(f, b, 0, {down});
    if (!m8(b + 0x148)) return;
    m8(b + 0x149) = 1; m8(b + 0x121) = 0; m32(b + kFirst) = 100; for (u32 n = nodeOf(b + kRows, 0); n != m32(b + kRows + 4); n = m32(n)) m8(m32(n + 8) + 0x77) = 1;
    m32(g_boxTable + 4 * 35) = madeUp({"list.hasUsableRow", "i x", 0, Gives::Al, [](Cpu&, Answer& r) { r.eax = 1; }}); choose(b, 0);
    oursAlone(f, b, {1}, [=](u32) { expect(m32(b + kChosen) == m32(b + kRows + 4), "no row of the page can be chosen: none is"); });
    m32(b + kFirst) = 0; oursAlone(f, b, {0}, [=](u32) { expect(m32(b + kChosen) == m32(b + kRows + 4), "no row of the page can be chosen: none is"); });
}
TWIN(mouse) {
    const u32 b = box(1 + number(4), chance()), t = arena(4 * 20), mouse = arena(16); if (chance(0.8f)) m8(b + 0x14A) = 1; if (chance(0.8f)) m8(b + 0x77) = 0; m32(mouse) = t; m32(0xF8BBF4) = arena(16);
    m32(t + 4 * 9) = madeUp({"mouse.value", "i x i", 1, Gives::Float, [v = chance(0.8f) ? 0.0f : real(-1, 1)](Cpu&, Answer& r) { r.st0 = v; }}); m32(t + 4 * 8) = madeUp({"mouse.isDown", "i x i", 1, Gives::Al, [on = chance(0.7f)](Cpu&, Answer& r) { r.eax = on; }});
    const u32 asked = arena(4); const bool gone = chance(0.2f); callee(0x4BA6D0, {"input.device", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = m32(asked)++ && gone ? 0 : mouse; }});
    callee(0x67C170, {"mouse.pressed", "i x i", 1, Gives::Al}); callee(0xA9C740, {"list.chooseRow", "i x i", 1, Gives::Nothing, [=](Cpu& c, Answer&) { for (u32 n = nodeOf(b + kRows, 0); n != m32(b + kRows + 4); n = m32(n)) if (m32(n + 8) == argument(c, 0)) m32(b + kChosen) = n; }});
    u32 row = someRow(b); if (m8(b + 0x148) && chance(0.4f)) row = m32(b + (chance() ? kBack : kOn)); if (row) m8(row + 0x85) = chance(0.6f);
    if (!row && chance(0.2f)) m32(b + kBack) = 0;
    const Function f{0xA9CA60, "pointerOverRow", 1, Pops::All, Gives::Nothing}; both(f, b, 0, {row});
    callee(0x4BA6D0, {"input.device", "i x i i", 2, Gives::Eax, [](Cpu&, Answer& r) { r.eax = 0; }}); m8(b + 0x14A) = 1; m8(b + 0x77) = m8(b + 0x138) = 0;
    oursAlone(f, b, {row}, [](u32) { expect(callsOut() == 1, "without a mouse nothing is under it"); });
}
TWIN(usualInput) {
    m32(0xE188A8) = arena(16); const u32 at = arena(16), wishes = number(8); callee(0x4D92B0, {"actionRepeats", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& r) { r.eax = wishes >> (argument(c, 0) == 74 ? 2 : argument(c, 0) - 70) & 1; }});
    both({0x696470, "usualInput", 1, Pops::All, Gives::Nothing}, at, at + 4, {at + 8});
}

// ---- the layout file: a reader and a writer. What they are given is written down: the kinds, the text of a name, the value without the bytes that are not part of it
static u32 g_said;
static void say(u32 v) { m32(g_said) = m32(g_said) * 0x01000193 + v; }
static void sayPart(u32 type, u32 word) { say(type); if (type == 0) for (u32 at = word; m8(at); ++at) say(m8(at)); else say(type == 3 ? word & 0xFF : word); }
TWIN(readList) {
    soundLists({0xA9E56C, 0xA9E581, 0xA9E789, 0xA9E78E});
    const u32 b = box(number(3)), reader = arena(4), t = arena(8 * 4), items = number(4); g_said = arena(4); through(0xA9E428); for (u32 va : {0x450540u, 0x450180u, 0x44F410u, 0x44C770u, 0x44D850u, 0x44BC50u, 0x44F170u, 0x44D0C0u, 0x44BCB0u, 0x44DB60u, 0x44CE20u, 0x432050u, 0x42BF40u, 0x431F70u, 0x4954F0u, 0x48DA50u}) through(va); m32(reader) = t;        // the names: std::vector of the library
    const u32 names = number(3); m32(b + kNames + 4) = names ? newBlock(8 * (names + 1)) : 0; m32(b + kNames + 8) = m32(b + kNames + 4) + 8 * names; m32(b + kNames + 12) = names ? m32(b + kNames + 8) + 8 : 0; for (u32 i = 0; i < names; ++i) putString(m32(b + kNames + 4) + 8 * i, someText());
    const u32 has = number(8);
    callee(0xAAA710, {"widget.read", "i x i", 1, Gives::Nothing}); callee(0xA9D750, {"list.insertRow", "i x i i i", 3, Gives::Nothing}); const u32 found = number(4) * 0x100; callee(0xAA7E00, {"widget.findChild", "i x p8 i", 2, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = found + argument(c, 0) % 0x100; }});
    m32(t + 4) = madeUp({"reader.open", "i x i x", 2, Gives::Nothing, [](Cpu& c, Answer&) { sayPart(argument(c, 0), argument(c, 1)); }}); m32(t + 8) = madeUp({"reader.close", "i x", 0, Gives::Nothing});
    m32(t + 12) = madeUp({"reader.read", "i x i x i i i x", 6, Gives::Nothing, [](Cpu& c, Answer&) { sayPart(argument(c, 0), argument(c, 1)); sayPart(argument(c, 4), argument(c, 5)); if (argument(c, 2) == 3) m8(argument(c, 3)) = m32(g_said) & 1; else m32(argument(c, 3)) = m32(g_said); }});
    m32(t + 16) = madeUp({"reader.readItem", "i x i i i x", 4, Gives::Nothing, [](Cpu& c, Answer&) { putString(argument(c, 3), argument(c, 1) == 2 ? "" : argument(c, 1) == 1 ? "First_Text" : "Another_Group"); }});
    m32(t + 20) = madeUp({"reader.has", "i x i x", 2, Gives::Al, [=](Cpu& c, Answer& r) { sayPart(argument(c, 0), argument(c, 1)); r.eax = argument(c, 0) == 1 ? argument(c, 1) <= items : has >> (m8(argument(c, 1)) == 'L' ? 0 : m8(argument(c, 1)) == 'H' ? 1 : 2) & 1; }});
    both({0xA9E400, "readList", 1, Pops::All, Gives::Nothing}, b, 0, {reader});
}
TWIN(writeList) {
    soundLists({0xA9B9DD, 0xA9B9E2}); const u32 b = box(number(3)), writer = arena(4), t = arena(4 * 4), names = number(4); g_said = arena(4); through(0xBD5680); m32(writer) = t; if (chance(0.3f)) mf(b + 0x13C) = oneOf({0.0f, -0.0f}); if (chance(0.3f)) mf(b + 0x128) = 0;
    m32(b + kNames + 4) = names || chance() ? newBlock(8 * names + 8) : 0; m32(b + kNames + 8) = m32(b + kNames + 4) + 8 * names; for (u32 i = 0; i < names; ++i) putString(m32(b + kNames + 4) + 8 * i, someText());
    callee(0xAAAED0, {"widget.write", "i x i", 1, Gives::Nothing}); m32(t + 4) = madeUp({"writer.open", "i x i x", 2, Gives::Nothing, [](Cpu& c, Answer&) { sayPart(argument(c, 0), argument(c, 1)); }}); m32(t + 8) = madeUp({"writer.close", "i x", 0, Gives::Nothing});
    m32(t + 12) = madeUp({"writer.write", "i x i x i x", 4, Gives::Nothing, [](Cpu& c, Answer&) { sayPart(argument(c, 0), argument(c, 1)); sayPart(argument(c, 2), argument(c, 3)); }});
    both({0xA9B7F0, "writeList", 1, Pops::All, Gives::Nothing}, b, 0, {writer});
}
TWIN(copy) {
    const u32 from = box(number(3)), to = arena(0x190); fill(to, 0x17C);
    callee(0xAA9520, {"widget.copy", "i x i", 1, Gives::Eax}); callee(0xAA57C0, {"list.copy", "i x i", 1, Gives::Eax}); callee(0x557BC0, {"names.copy", "i x i", 1, Gives::Eax});
    both({0xAA5B40, "constructCopy", 1, Pops::All, Gives::Eax}, to, 0, {from});
}
