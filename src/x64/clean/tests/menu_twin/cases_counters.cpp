// cases_counters.cpp - own/menu/hud/counters.cpp, counter_panel.cpp and counter_messages.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/menu/hud/counters.cpp own/menu/hud/counter_panel.cpp own/menu/hud/counter_messages.cpp
// helpers: 41DD40 41E870 529700 5299D0 529980 5296A0 52AF50
// lifted: 529620 529650 529060 5292E0 529490 5290D0 5293B0 529A30 52AB40 52AB90 52B9B0 52C850 52C990 52CAC0 52CF00 52CDF0 529C70 52AD50 52ADD0 52AE60 52C1B0 52C640 52C0C0 52BB10 52A100 52A860 528B00 52B570 52B620 52B780 52B900
#include "world.h"
#include "../../clean.h"
using namespace twin;

// ---- the screen: +C and +10 the two fixed panels, +14 the scores, +20 the row {block, count, room}
constexpr u32 kShown = 0x20, kScores = 0x14, kCounterBytes = 0xAC;
static u32 counter() {
    const u32 c = arena(kCounterBytes); fill(c, kCounterBytes);
    for (u32 i = 0; i <= 0x2C; i += 4) m32(c + i) = widget();
    floats(c + 0x30, 16, 0); for (u32 at = c + 0x30; at < c + 0x70; at += 4) mf(at) = real(-2, 2);
    for (u32 i = 0; i < 3; ++i) m32(c + 0x70 + 4 * i) = 0;
    putString(c + 0x7C, someText()); mf(c + 0x84) = real(0, 5000); floats(c + 0x84, 1, 0); putString(c + 0x88, someText()); putString(c + 0x90, someText());
    mf(c + 0x98) = real(0, 100); m8(c + 0xA4) = chance(); for (u32 i = 0xA5; i <= 0xA9; ++i) m8(c + i) = chance(0.25f);
    return c;
}
static void list(u32 at, u32 count, u32 room) { m32(at) = room ? newBlock(4 * room) : 0; m32(at + 4) = count; m32(at + 8) = room; for (u32 i = 0; i < count; ++i) m32(m32(at) + 4 * i) = counter(); }
static u32 screen() {
    memory(); widgets();
    const u32 s = arena(0x2C); fill(s, 8); m32(s + 8) = widget(); m32(s + 0xC) = counter(); m32(s + 0x10) = counter();
    const u32 scores = number(4), shown = number(5);
    list(s + kScores, scores, scores + number(2)); list(s + kShown, shown, shown + number(4));
    for (u32 i = 0; i < scores; ++i) if (chance(0.3f)) m32(m32(s + kScores) + 4 * i) = 0;
    for (u32 i = 0; i < shown; ++i) {                                     // some of the row are the known panels
        u32& entry = m32(m32(s + kShown) + 4 * i);
        if (scores && chance(0.4f)) { const u32 known = m32(m32(s + kScores) + 4 * number(scores)); if (known) entry = known; }
        else if (chance(0.2f)) entry = m32(s + (chance() ? 0xC : 0x10));
    }
    const u32 view = arena(0x200), application = arena(16); m32(0xE198C4) = view; m32(0x109CF04) = application; m8(application + 0xD) = chance();
    for (u32 at : {0x54u, 0xC0u}) { const u32 other = arena(8); m8(other + 4) = chance(); m32(view + at) = other; }
    m32(view + 0xBC) = arena(16);
    callee(0x6529E0, {"supportPanelIsOpen", "i x", 0, Gives::Al, [on = chance()](Cpu&, Answer& r) { r.eax = on; }, Pops::All, false});
    callee(0x529810, {"updateOcclusion", "i x", 0, Gives::Nothing});
    return s;
}
constexpr u32 kStays = 0xFFFFFFFF;
static void layOutLater() { callee(0x529A30, {"layOutRow", "i x", 0, Gives::Nothing}); }

TWIN(removeAt) {
    memory(); widgets(); const u32 l = arena(12), count = 1 + number(6); list(l, 0, count); m32(l + 4) = count; for (u32 i = 0; i < count; ++i) m32(m32(l) + 4 * i) = 0x40000000 + i;
    both({0x529620, "removeAt", 1, Pops::All, Gives::Nothing}, l, 0, {number(count)});
    oursAlone({0x529620, "removeAt", 1, Pops::All, Gives::Nothing}, l, {kStays}, [=](u32) { expect(m32(l + 4) == count && m32(m32(l)) == 0x40000000, "a panel that is not in the row takes nothing out"); });
}
TWIN(indexOf) {
    memory(); const u32 l = arena(12), count = number(6), what = arena(4); m32(l) = count ? newBlock(4 * count) : 0; m32(l + 4) = count; m32(l + 8) = count;
    for (u32 i = 0; i < count; ++i) m32(m32(l) + 4 * i) = 0x40000000 + number(4);
    m32(what) = 0x40000000 + number(5);
    both({0x529650, "indexOf", 1, Pops::All, Gives::Eax}, l, 0, {what});
}
TWIN(showAgain) {
    const u32 s = screen();
    both({0x529060, "managerIsClosed", 0, Pops::All, Gives::Nothing}, s, 0, {});
    both({0x5292E0, "mapIsClosed", 0, Pops::All, Gives::Nothing}, s, 0, {});
    both({0x529490, "unitsAreClosed", 0, Pops::All, Gives::Nothing}, s, 0, {});
    both({0x5290D0, "objectivesAreOpen", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
static void place(u32 s, std::initializer_list<float> xs) {
    for (u32 i = 0; i < m32(s + kShown + 4); ++i) { const u32 c = m32(m32(s + kShown) + 4 * i); mf(m32(c + 8) + 0xC) = oneOf(xs) + real(-0.05f, 0.05f); if (chance(0.3f)) mf(m32(c) + 0xC) = oneOf<float>({-900, -899.9f, -900.1f, -1000}); }
}
TWIN(hideUnderUnits) { const u32 s = screen(); place(s, {0.71f, 0.89f, 0.3f}); if (chance(0.2f) && m32(s + kShown + 4)) mf(m32(m32(m32(s + kShown)) + 8) + 0xC) = oneOf({0.71f, 0.89f}); both({0x5293B0, "hideUnderUnits", 0, Pops::All, Gives::Nothing}, s, 0, {}); }
TWIN(layOutRow) { const u32 s = screen(); through(0x529620); place(s, {0.1f, 0.9f}); both({0x529A30, "layOutRow", 0, Pops::All, Gives::Nothing}, s, 0, {}); }
// a panel that a screen covers: the exe leaves it in the row when the script takes it away, and puts a countdown there twice
static bool seen(u32 c) { return m8(m32(c) + 0x16C) != 0; }
static void noReason(u32 c) { for (u32 i = 0xA5; i <= 0xA9; ++i) m8(c + i) = 0; }
static void cover(u32 c, bool covered) { m8(m32(c) + 0x16C) = 0; noReason(c); if (covered) m8(c + 0xA5 + number(5)) = 1; }
static u32 inRow(u32 s, u32 c) { u32 n = 0; for (u32 i = 0; i < m32(s + kShown + 4); ++i) n += m32(m32(s + kShown) + 4 * i) == c; return n; }
static void rowWithout(u32 s, u32 c) { u32& n = m32(s + kShown + 4); u32 to = 0; for (u32 i = 0; i < n; ++i) if (const u32 e = m32(m32(s + kShown) + 4 * i); e != c) m32(m32(s + kShown) + 4 * to++) = e; n = to; }
TWIN(hide) {
    const u32 s = screen(); through(0x529620); through(0x529650); layOutLater();
    for (u32 at : {0xCu, 0x10u}) { u32& last = m32(s + kShown + 4); if (last < m32(s + kShown + 8)) m32(m32(s + kShown) + 4 * last++) = m32(s + at); else m8(m32(m32(s + at)) + 0x16C) = 0; }
    if (chance(0.3f)) m8(m32(m32(s + 0x10)) + 0x16C) = 0;
    noReason(m32(s + 0xC)); noReason(m32(s + 0x10));
    both({0x52AB40, "hideUnitCounter", 0, Pops::All, Gives::Nothing}, s, 0, {});
    both({0x52AB90, "cancelCountdown", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(hideCovered) {
    const u32 s = screen(); through(0x529620); through(0x529650); layOutLater();
    for (u32 at : {0xCu, 0x10u}) {
        const u32 c = m32(s + at); rowWithout(s, c); if (m32(s + kShown + 4) == m32(s + kShown + 8)) return;
        m32(m32(s + kShown) + 4 * m32(s + kShown + 4)++) = c; cover(c, true);
        oursAlone({at == 0xC ? 0x52AB40u : 0x52AB90u, "hide", 0, Pops::All, Gives::Nothing}, s, {}, [=](u32) { bool left = false; for (u32 i = 0xA5; i <= 0xA9; ++i) left |= m8(c + i) != 0; expect(!inRow(s, c) && !left, "a covered panel goes, too, and does not come back"); });
    }
}
TWIN(showCountdown) {
    const u32 s = screen(), text = newString(someText()); layOutLater();
    callee(0x52A860, {"layOutCountdown", "i x i i f", 3, Gives::Nothing});
    const u32 c = m32(s + 0x10); if (!seen(c)) rowWithout(s, c);
    both({0x52B9B0, "showCountdown", 3, Pops::All, Gives::Nothing}, s, 0, {m32(text), m32(text + 4), bits(real(0, 9000))});
    if (m32(s + kShown + 4) == m32(s + kShown + 8)) return;
    rowWithout(s, c); m32(m32(s + kShown) + 4 * m32(s + kShown + 4)++) = c; cover(c, chance());        // covered, or its time is just up: it waits for the next layout in the row
    oursAlone({0x52B9B0, "showCountdown", 3, Pops::All, Gives::Nothing}, s, {m32(text), m32(text + 4), bits(5.0f)}, [=](u32) { expect(inRow(s, c) == 1, "a countdown stands in the row once"); });
}
static void clones() { callee(0x52C640, {"constructClone", "i x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = c.ecx; }}); }
TWIN(scorePanel) {
    unreached(0x52C904, "operator new gives no null: it throws");
    const u32 s = screen(); clones(); through(0x52C640);
    u32 clone = widget(); callee(0xAAB4C0, {"widget.clone", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = clone; }});
    callee(0xAA7E00, {"widget.findChild", "i x p8 i", 2, Gives::Eax});
    both({0x52C850, "scorePanel", 1, Pops::All, Gives::Eax}, s, 0, {number(6)});
    oursAlone({0x52C850, "scorePanel", 1, Pops::All, Gives::Eax}, s, {oneOf<u32>({0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 1000})}, [=](u32 eax) { expect(eax == 0 && callsOut() == 0, "a number that no score has gives no panel"); });
}
static void texts() {
    callee(0x529D70, {"layOutTexts", "i x i i i i", 4, Gives::Nothing}); callee(0x52A100, {"layOutValues", "i x i i i i i i", 6, Gives::Nothing});
}
TWIN(showScore) {
    const u32 s = screen(), a = newString(someText()), b = newString(someText()), panel = counter(); layOutLater(); texts();
    callee(0x52C850, {"scorePanel", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = panel; }});
    both({0x52C990, "showScore", 5, Pops::All, Gives::Nothing}, s, 0, {number(9), m32(a), m32(a + 4), m32(b), m32(b + 4)});
    both({0x52CAC0, "showScoreWithValues", 7, Pops::All, Gives::Nothing}, s, 0, {number(9), m32(a), m32(a + 4), m32(b), m32(b + 4), number(100), bits(real(-5, 5))});
    callee(0x52C850, {"scorePanel", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = 0; }});
    oursAlone({0x52C990, "showScore", 5, Pops::All, Gives::Nothing}, s, {kStays, m32(a), m32(a + 4), m32(b), m32(b + 4)}, [=](u32) { expect(callsOut() == 2u + 3 * (m32(a) != 0) + 3 * (m32(b) != 0), "without a panel both copies are given back, too"); });
}
TWIN(removeScore) {
    const u32 s = screen(); through(0x529620); through(0x529650); layOutLater(); callee(0x52C0C0, {"destroyCounter", "i x", 0, Gives::Nothing});
    const u32 count = m32(s + kScores + 4), which = number(count + 2);
    if (which < count && m32(m32(s + kScores) + 4 * which)) {             // a score with a panel is in the row
        const u32 row = m32(s + kShown + 4); if (!row) m32(m32(s + kScores) + 4 * which) = 0; else m32(m32(s + kShown) + 4 * number(row)) = m32(m32(s + kScores) + 4 * which);
    }
    both({0x52CF00, "removeScore", 1, Pops::All, Gives::Nothing}, s, 0, {which});
    oursAlone({0x52CF00, "removeScore", 1, Pops::All, Gives::Nothing}, s, {kStays}, [=](u32) { expect(callsOut() == 1, "a number below 0 removes nothing"); });
}
TWIN(destroyScreen) {
    const u32 s = screen(); callee(0x52C0C0, {"destroyCounter", "i x", 0, Gives::Nothing}); callee(0x4F71A0, {"endScreen", "i x", 0, Gives::Nothing});
    if (chance(0.2f)) m32(s + 0xC) = 0; if (chance(0.2f)) m32(s + 0x10) = 0;
    both({0x52CDF0, "destroyScreen", 0, Pops::All, Gives::Nothing}, s, 0, {});
}

// ---- the units a panel looks at: entries of 24 bytes {table, 3 links, 1, unit}
constexpr u32 kEntry = 0x18, kWatcherB = 0xCE75CC;
static void watching() {
    callee(0x694A60, {"watch", "i p4", 0, Gives::Nothing}); callee(0x6952A0, {"watchEnds", "i p4", 0, Gives::Nothing}); callee(0x695870, {"observerEnd", "p4 x", 0, Gives::Nothing});
    callee(0x523480, {"copyEntry", "i x p17", 1, Gives::Eax, [](Cpu& c, Answer& r) { std::memcpy(&m8(c.ecx), &m8(argument(c, 0)), 24); m32(c.ecx) = 0xCE74FC; m32(c.ecx + 0x10) &= 0xFF; r.eax = c.ecx; }});      // the three bytes behind the flag are never set
}
static u32 units(u32 l, u32 count, u32 room) {                            // the table in the image: its function 0 ends an entry
    watching(); const u32 end = madeUp({"entry.end", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0x14) = 0xDDDDDDDD; }});
    m32(l) = room ? newBlock(kEntry * room) : 0; m32(l + 4) = count; m32(l + 8) = room;
    m32(0xCE75CC) = end;                                                  // the class table itself: below .data, so it is set anew in every round
    for (u32 i = 0; i < count; ++i) { const u32 e = m32(l) + kEntry * i; fill(e, kEntry); m32(e) = kWatcherB; m32(e + 0x14) = chance(0.2f) ? 0 : 0x41000000 + number(3); }
    return l;
}
TWIN(unitList) {
    memory(); const u32 l = arena(12), count = number(5), entry = arena(kEntry); units(l, count, count + number(3)); fill(entry, kEntry); through(0x529C70);
    both({0x529C70, "reserveUnits", 1, Pops::All, Gives::Nothing}, l, 0, {oneOf<u32>({0, 1, count, count + 1, count + 5, 0xFFFFFFFF})});
    both({0x52AE60, "resizeUnits", 1, Pops::All, Gives::Nothing}, l, 0, {number(9)});
    both({0x52AD50, "addUnit", 1, Pops::All, Gives::Nothing}, l, 0, {entry});
    if (count) both({0x52ADD0, "removeUnit", 1, Pops::All, Gives::Nothing}, l, 0, {chance(0.2f) ? kStays : number(count)});
    else both({0x52ADD0, "removeUnit", 1, Pops::All, Gives::Nothing}, l, 0, {kStays});
}

// ---- making and ending a panel
TWIN(construct) {
    memory(); widgets(); through(0x41E870); const u32 c = arena(kCounterBytes), names = arena(48), page = widget(); fill(c, kCounterBytes);
    static const char* kNames[12] = {"New_Group", "Keret_L_Icon", "Keret_M_Icon", "Keret_R_Icon", "flag_A_Icon", "flag_B_Icon", "Text_A_Text", "Text_B_Text", "hp_alap_Icon", "Hp_light_Icon", "Hp_dark_Icon", "BG_FrameBox"};
    u32 found[12]; for (u32 i = 0; i < 12; ++i) { m32(names + 4 * i) = literal(chance(0.05f) ? "" : kNames[i]); found[i] = widget(); }
    const u32 next = arena(4), list = arena(48); for (u32 i = 0; i < 12; ++i) m32(list + 4 * i) = found[i];
    callee(0xAA7E00, {"widget.findChild", "i x x i", 2, Gives::Eax, [=](Cpu& a, Answer& r) {      // the String lies on the stack: its text goes into the log through the pool, its length and first letters here
        r.eax = m32(list + 4 * (m32(next)++ % 12)); const u32 text = argument(a, 0); m32(next + 4) = m32(next + 4) * 31 + m32(text); for (u32 i = 0; i < m32(text); ++i) m32(next + 4) = m32(next + 4) * 31 + m8(m32(text + 4) + i); }});
    floats(c + 0x30, 16, 0);
    both({0x52C1B0, "construct", 2, Pops::All, Gives::Eax}, c, 0, {page, names});
}
TWIN(constructClone) {
    memory(); widgets(); const u32 c = arena(kCounterBytes), from = counter(), clone = widget(); fill(c, kCounterBytes); floats(c + 0x30, 16, 0);
    callee(0xAAB4C0, {"widget.clone", "i x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = clone; }});
    callee(0xAA7E00, {"widget.findChild", "i x p8 i", 2, Gives::Eax});
    both({0x52C640, "constructClone", 1, Pops::All, Gives::Eax}, c, 0, {from});
}
TWIN(destruct) {
    memory(); widgets(); const u32 c = counter(), count = number(4); units(c + 0x70, count, count + number(2)); through(0x52AE60); if (chance(0.2f)) m32(c) = 0;
    both({0x52C0C0, "destruct", 0, Pops::All, Gives::Nothing}, c, 0, {});
}

// ---- the layout for units
static u32 unit() {
    const u32 u = arena(0x3F0), kind = oneOf<u32>({4, 4, 24, 24, 15, 0});      // 0: says yes to 4 and to 24, as a squadron can: the game then asks for 4 only
    m32(u + 0x58) = number(6); mf(u + 0x36C) = real(0, 9000); mf(u + 0x370) = real(0, 9000); m32(u + 0x3CC) = number(8);
    for (u32 i = 0; i < 5; ++i) if (chance(0.8f)) { const u32 plane = arena(0x3E4); mf(plane + 0x370) = real(0, 300); m32(u + 0x3D0 + 4 * i) = plane; }
    for (u32 i = 5; i < 7; ++i) m32(u + 0x3D0 + 4 * i) = u;                // no planes any more: a count above five must not reach them
    const u32 t = arena(24 * 4); m32(u) = t;
    m32(t + 5 * 4) = madeUp({"unit.name", "i x", 0, Gives::Eax});
    m32(t + 23 * 4) = madeUp({"unit.isKind", "i x i", 1, Gives::Al, [=](Cpu& c, Answer& r) { r.eax = kind ? argument(c, 0) == kind : 1; }});
    return u;
}
TWIN(layOutUnits) {
    memory(); widgets(); const u32 c = counter(), had = number(3), count = 1 + number(4), given = arena(12), text = newString(someText()); units(c + 0x70, had, had + number(2)); through(0x52AE60); through(0x52AD50); through(0x529C70);
    m32(given) = newBlock(4 * count + 4); m32(given + 4) = count; m32(given + 8) = count; for (u32 i = 0; i < count; ++i) m32(m32(given) + 4 * i) = unit();
    if (count > 1 && chance(0.2f)) m32(m32(given) + 4 * (count - 1)) = 0; // the last one is gone (one in the middle: the exe then reads the entry behind the last)
    floats(c + 0x84, 1, 0); floats(c + 0x54, 1, 0); if (chance(0.2f)) mf(m32(c + 0x24) + 0x114) = oneOf({96.0f, 96.00001f, 95.99999f, 0.0f, -5.0f});
    constexpr Function f{0x52BB10, "layOutUnits", 3, Pops::All, Gives::Nothing};
    both(f, c, 0, {given, m32(text), m32(text + 4)});
    m32(given + 4) = 0; oursAlone(f, c, {given, m32(text), m32(text + 4)}, [=](u32) { expect(m32(c + 0x74) == 0 && mf(c + 0x84) == 0, "no unit: a panel without a flag"); });
    m32(given + 4) = 3; const u32 three = newBlock(12), a = unit(), b = unit(); m32(three) = a; m32(three + 4) = 0; m32(three + 8) = b; m32(given) = three;
    oursAlone(f, c, {given, m32(text), m32(text + 4)}, [=](u32) { expect(m32(c + 0x74) == 2 && m32(m32(c + 0x70) + 0x14) == a && m32(m32(c + 0x70) + kEntry + 0x14) == b, "a unit that is gone in the middle is left out"); });
}

TWIN(layOutScore) {
    memory(); widgets(); const u32 c = counter(), a = newString(someText()), b = newString(someText()); floats(c + 0x54, 1, 0);
    for (u32 at : {0x24u, 0x28u}) if (chance(0.3f)) mf(m32(c + at) + 0x114) = oneOf({96.0f, 96.00001f, 95.99999f, 0.0f, 500.0f, -5.0f});
    both({0x52A100, "layOutScore", 6, Pops::All, Gives::Nothing}, c, 0, {m32(a), m32(a + 4), m32(b), m32(b + 4), number(6), number(6)});
}
static float someSeconds() { return chance(0.4f) ? oneOf({0.0f, 59.99f, 60.0f, 3599.9f, 3600.0f, 3600.1f, -1.0f, 0.5f, 1e9f}) : real(0, 9000); }
TWIN(layOutCountdown) {
    memory(); widgets(); const u32 c = counter(), a = newString(someText()); floats(c + 0x54, 1, 0);
    if (chance(0.3f)) mf(m32(c + 0x24) + 0x114) = oneOf({38.4f, 38.40001f, 38.39999f, 0.0f, -5.0f});
    both({0x52A860, "layOutCountdown", 3, Pops::All, Gives::Nothing}, c, 0, {m32(a), m32(a + 4), bits(someSeconds())});
}
TWIN(runClock) {
    memory(); widgets(); const u32 c = counter(), shown = arena(64); mf(c + 0x98) = someSeconds(); m32(c + 0xA0) = number(3);
    callee(0xBF7A6A, {"sprintf", "x x x x x x x", 5, Gives::Eax, [](Cpu& a, Answer& r) { r.eax = std::snprintf(reinterpret_cast<char*>(&m8(argument(a, 0))), 128, reinterpret_cast<const char*>(&m8(argument(a, 1))), argument(a, 2), argument(a, 3), argument(a, 4)); }, Pops::None, false});
    callee(0xABBE50, {"text.setText", "i x x b", 2, Gives::Nothing, [=](Cpu& a, Answer&) { std::strcpy(reinterpret_cast<char*>(&m8(shown)), reinterpret_cast<const char*>(&m8(argument(a, 0)))); }});
    both({0x528B00, "runClock", 1, Pops::All, Gives::Nothing}, c, 0, {bits(chance(0.3f) ? mf(c + 0x98) : real(0, 2))});
    mf(c + 0x98) = 7.5f; m32(c + 0xA0) = 3; oursAlone({0x528B00, "runClock", 1, Pops::All, Gives::Nothing}, c, {bits(0.4f)}, [=](u32) { expect(!std::strcmp(reinterpret_cast<const char*>(&m8(shown)), "07"), "an unknown time format shows seconds"); });
}

// ---- the messages. The exe leaves the values and two bytes as they lay on its stack when the message has none: only what is said is compared
TWIN(messages) {
    memory(); through(0x52AF50); const u32 game = arena(0x2000), sent = arena(0x60), a = newString(someText()), b = newString(someText()); m32(0xE188A8) = game;
    callee(0x75B430, {"message.construct", "o84 x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { m32(c.ecx) = 0xCE4974; for (u32 i = 4; i < 0x18; i += 4) m32(c.ecx + i) = 0x5000 + i; r.eax = c.ecx; }});
    callee(0x772330, {"session.send", "i x o84", 1, Gives::Nothing, [=](Cpu& c, Answer&) {
        const u32 m = argument(c, 0); std::memcpy(&m8(sent), &m8(m), 0x54); m8(sent + 0x26) = m8(sent + 0x27) = 0; if (!m8(m + 0x25)) m32(sent + 0x38) = m32(sent + 0x3C) = 0; if (m32(m + 0x20) == 0) m32(sent + 0x18) = 0; }});
    const u32 score = number(10), player = number(8);
    both({0x52B570, "sendHideUnits", 1, Pops::All, Gives::Nothing}, 0, 0, {player});
    both({0x52B900, "sendHideScore", 2, Pops::All, Gives::Nothing}, 0, 0, {score, player});
    both({0x52B620, "sendScore", 6, Pops::All, Gives::Nothing}, 0, 0, {score, player, m32(a), m32(a + 4), m32(b), m32(b + 4)});
    both({0x52B780, "sendScoreWithValues", 8, Pops::All, Gives::Nothing}, 0, 0, {score, player, m32(a), m32(a + 4), m32(b), m32(b + 4), number(1000), number(1000)});
}
