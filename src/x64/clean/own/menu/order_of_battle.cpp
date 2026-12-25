// order_of_battle.cpp - the unit selection page before a mission (TacticalLibraryScreen page 5), branch unitsel 23.12. Module "order_of_battle".
// Called by TacticalLibraryScreen_Enter (generated_menu/h511f40_01.cpp, by hand) and, plan(), by 506660 (generated_menu/xmenu506660e_01.cpp)
// right after the game's own steps:
//   offers()  after 50EF80 OpenEntryAsOrderOfBattle: every changeable row's list of upgrades keeps only what order_of_battle_rules.h allows
//             (carrier-capable planes for a carrier-capable plane, the Allied side without Soviet classes). The game built the list from
//             VehicleClass (Unlock = true) + unitlib.lua; the mission's allunitsid is NOT where offers come from (it only lists the rows).
//   plan()    after 506660 BuildOrderOfBattleList: where each row goes so the list stands between the panel's top border and the help
//             line (closer rows when there are many; a list still too long scrolls). The rows keep their size and text.
// and by the page's update (generated_menu/h5162b0_01.cpp, view 5, by hand) every frame:
//   beforeArrows()  the rows to their places (the scroll follows the selected row), rows outside the band hidden, the section titles
//                   (Designated / Upgradeable / Bonus) above their first row as 506660 places them, or hidden when that row is
//                   and, when the page changed, the "order_of_battle layout" line: every rectangle as drawn + the verdict of oob::layoutFault
//   afterArrows()   the arrows (5162B0 puts them beside every row from the rows' places) of hidden rows hidden too
// The rules and the numbers: order_of_battle_rules.h (offline test: tests/order_of_battle/run.py --plant).
#include "own/shared/mission_end.h"
#include "menu.h"
#include "order_of_battle_rules.h"
#include "../planes/airgroup.h"
#include <cstdio>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); }

namespace menu::order_of_battle {
namespace {
// ---- the screen (src/game/ui/gui/tactical_library/screens.h, 506660, 50EF80)
constexpr u32 kSide = 160;                                // the player's side of the mission: 1 = Japanese, 0 = Allied (50EF80 argument 2) (hex 0xA0)
constexpr u32 kListbox = 184;   // hex 0xB8
constexpr u32 kTitles = 296;                             // Fixed_Text, Changeable_Text, Bonus_Text (506660 guiWidget_128 / 12C / 130) (hex 0x128)
constexpr u32 kRowsFirst = 1120, kRowsLast = 1124;       // battleSides: one 44-byte record per row (hex 0x460 0x464)
constexpr u32 kUnlocksFirst = 1136;                         // unlockGroups, the same kind of record (hex 0x470)
constexpr u32 kMostRecords = 40;                          // the screen has orderState[40] and two arrows for each of 40 records (138, 1D8)
constexpr u32 kRecordSize = 44, kRecordClass = 0, kOffersFirst = 28, kOffersLast = 32, kRecordKind = 40;   // hex 0x2C 0x00 0x1C 0x20 0x28
constexpr s32 kKindBonus = 1, kKindFixed = 2, kKindChange = 3;   // 50EF80: 1 = a locked unit (allunitslockid), 2 = "fixed", 3 = "change"
// the listbox: rows in a list {allocator, head, size} at +FC; node {next, previous, widget}
constexpr u32 kListHead = 256;   // hex 0x100
// where the list may stand, in drawn places (order_of_battle_rules.h): under the panel's top border (its lower edge at 0.175 on the pictures at
// 1024x768, 1280x720 and 1920x1080) and above the help text. The help text is a text of the menu's command bar that is aligned to its lower
// edge: how high it reaches depends on its lines, so on the text, the language and the font. It is measured (helpTop), never a constant:
// the constant of 23.12 (0.835, taken for the help line's upper row) put the last two rows under the text (train 3, Linux flight US_SIX).
// bsp_ultra.ini [oob] band_top / band_bottom in thousandths; band_bottom=0 = measured. A number there is for the plant of the layout judge.
constexpr float kPanelTop = 0.175f;
float bandTop() { static const float v = ultra::IniInt("oob", "band_top", 183) / 1000.0f; return v; }
float forcedBottom() { static const float v = ultra::IniInt("oob", "band_bottom", 0) / 1000.0f; return v; }
constexpr float kNoHelp = 0.815f;                          // no help text on the page: the panel's lower border
constexpr float kTitleX = 0.03f;                           // 506660: title = MenuItem_Text of the first row - (0.03, 0.055)

const int kRaceRows[][2] = {
#define OOB_CLASS(n, race) {n, race},
#include "order_of_battle_data.inc"
#undef OOB_CLASS
};
int raceOf(int cls) { for (const auto& r : kRaceRows) if (r[0] == cls) return r[1]; return -1; }
oob::ClassFacts facts(int cls) { return {raceOf(cls), airgroup::plane(cls) != nullptr, airgroup::carrierCapable(cls)}; }

bool plausible(u32 a) { return a >= 0x10000u && a < 0xFFFF0000u && (a & 3u) == 0; }

// memreview: a mission with more kinds of units (allunitsid, allunitslockid) than the screen has arrows for: 5162B0 went on behind them
void keepShown(u32 firstField) {
    const u32 first = global<u32>(firstField), last = global<u32>(firstField + 4);
    if (!plausible(first) || last < first || (last - first) / kRecordSize <= kMostRecords) return;
    u32 out[2] = {};
    call(exe::fn::menu::fn_50A110, firstField - 4, {out, firstField - 4, first + kMostRecords * kRecordSize, firstField - 4, last});   // erase
    x32::glog("order_of_battle: %u kinds of units, the page has room for %u, the rest is left out", (last - first) / kRecordSize, kMostRecords);
}

// ---- offers
void offers(u32 screen) {
    const u32 first = global<u32>(screen + kRowsFirst), last = global<u32>(screen + kRowsLast);
    if (!plausible(first) || last < first || (last - first) % kRecordSize != 0) return;
    const int side = global<s32>(screen + kSide) == oob::kSideJapanese ? oob::kSideJapanese : oob::kSideAllied;
    int rows = 0, dropped = 0;
    for (u32 r = first; r < last; r += kRecordSize) {
        if (global<s32>(r + kRecordKind) != kKindChange) continue;
        const u32 a = global<u32>(r + kOffersFirst), b = global<u32>(r + kOffersLast);
        if (!plausible(a) || b < a || (b - a) % 4 != 0) continue;
        const oob::ClassFacts own = facts(global<s32>(r + kRecordClass));
        u32 keep = a;
        for (u32 p = a; p < b; p += 4) {
            const s32 cls = global<s32>(p);
            if (!oob::optionAllowed(own, facts(cls), side)) { ++dropped; continue; }
            global<s32>(keep) = cls; keep += 4;
        }
        global<u32>(r + kOffersLast) = keep;               // the vector shrinks in place (no new block): its end of storage stays
        ++rows;
    }
    x32::glog("order_of_battle: %d changeable rows, %d offers left out (side %d)", rows, dropped, side);
}

// ---- the list
constexpr u32 kArrows = 472;                             // orderWidgets[2][40]: the left and the right arrow of each battleSides record (hex 0x1D8)
constexpr int kMost = 64;
struct Plan {
    u32 screen = 0, list = 0;
    int n = 0;
    float bottom = 0.0f;                                   // the band's lower end this plan was made for
    Widget* rows[kMost] = {};
    float game[kMost] = {};                                // the rows as the game laid them out (drawn middles)
    float shift[kMost] = {};                               // place of the row's widget - drawn middle of its letters
    float to[kMost] = {};
    oob::Fit fit{};
    float offset = 0.0f;
    int titleRow[3] = {-1, -1, -1};                        // the first row of each section (fixed, changeable, bonus), -1 = no section
};
Plan g_plan;
const ::game::mission_end::Registered kPlanEnd("order of battle", nullptr, +[] { g_plan = {}; });

Widget* rowWidget(u32 node) { return object<Widget>(node + 8); }
float localY(Widget* w) { return call<const Vec3*>(exe::fn::hud::BSP_GuiWidget_GetLocalPosition, w)->y; }
void setLocalY(Widget* w, float y) { call(exe::fn::hud::BSP_GuiWidget_SetLocalY, w, {y}); }
void moveTo(Widget* w, float y) { const float now = placeOf(w).y; if (now != y) setLocalY(w, localY(w) + (y - now)); }
Widget* child(Widget* w, const char* name) { const OwnedString text(name); return call<Widget*>(exe::fn::widget::findChild, w, {&text, 1}); }
Widget* title(u32 screen, int s) { return object<Widget>(screen + kTitles + 4 * s); }

// the rows of the listbox, top to bottom; 0 when it is not the list 506660 builds
int rowsOf(u32 list, Widget** rows) {
    const u32 head = global<u32>(list + kListHead);
    if (!plausible(head)) return 0;
    int n = 0;
    for (u32 node = global<u32>(head); node != head; node = global<u32>(node)) {
        if (!plausible(node) || n >= kMost) return 0;
        Widget* w = rowWidget(node);
        if (!w) return 0;
        rows[n++] = w;
    }
    return n;
}

// ---- what is drawn: a text widget's letters start at its place - pivot x size; a text of several lines aligned to the middle / the lower edge
// starts further down (text_lines.cpp writeLines). Offsets of the text's fields: text_lines.cpp WrittenText.
struct Drawn { float top = 0.0f, bottom = 0.0f; bool ok = false; float middle() const { return (top + bottom) * 0.5f; } };
constexpr u32 kTextLength = 236, kTextSeveralLines = 252, kTextAlignHeight = 260, kTextFont = 264, kTextHeight = 376, kFontHeight = 20;   // hex 0xEC 0xFC 0x104 0x108 0x178 0x14
constexpr float kLinesOfPicture = 720.0f;
Drawn drawnText(Widget* w) {
    Drawn d;
    if (!w || kindOf(w) != kText || field<s32>(w, kTextLength) <= 0) return d;
    const Ref<void> font = field<Ref<void>>(w, kTextFont);
    if (!font) return d;
    const bool several = field<u8>(w, kTextSeveralLines) != 0;
    const float height = (several ? field<float>(w, kTextHeight) : static_cast<float>(field<s16>(font.get(), kFontHeight))) / kLinesOfPicture;
    const s32 align = field<s32>(w, kTextAlignHeight);
    float down = several && (align == 1 || align == 2) ? w->size.y - height : 0.0f;
    if (align == 1) down *= 0.5f;
    d.top = placeOf(w).y + (down - w->pivot.y * w->size.y) * w->scale.y;
    d.bottom = d.top + height * w->scale.y;
    d.ok = height > 0.0f;
    return d;
}
Widget* rowText(Widget* row) { return child(row, "MenuItem_Text"); }

// ---- the help text (MainMenuCommandBar: which of its two help lines is used, the two lines)
constexpr u32 kHelpBelow = 32, kHelpLines = 44;            // hex 0x20 0x2C
Drawn helpText() {
    void* bar = owners::helpBar<hot::Ref<void>>().get();
    return bar ? drawnText(field<Ref<Widget>>(bar, kHelpLines + 4 * (field<u8>(bar, kHelpBelow) ? 1 : 0)).get()) : Drawn{};
}
void setHelp(const Word& text) { call(exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, owners::helpBar<hot::Ref<void>>().get(), {text}); }
// the highest first line of the page's help texts: the one there now and the two 511BF0 shows for a fixed / a changeable row, so the list does
// not move when the selection goes from one section to the next. Leaves the text of the selected row, as 511BF0 does.
float helpTop(int selectedKind) {
    if (!owners::helpBar<hot::Ref<void>>()) return kNoHelp;
    float top = kNoHelp;
    const auto take = [&] { const Drawn d = helpText(); if (d.ok && d.top < top) top = d.top; };
    take();
    const OwnedString fixed("FE.oob_fixed_help"), change("FE.oob_changeable_help");
    const bool changeLast = selectedKind == kKindChange;
    setHelp(changeLast ? &fixed : &change); take();
    setHelp(changeLast ? &change : &fixed); take();
    return top;
}

void plan(u32 screen) {
    g_plan = Plan{};
    const u32 list = global<u32>(screen + kListbox);
    if (!plausible(list)) return;
    Plan p; p.screen = screen; p.list = list;
    p.n = rowsOf(list, p.rows);
    if (p.n == 0) return;
    for (int i = 0; i < p.n; ++i) {
        const Drawn d = drawnText(rowText(p.rows[i]));
        const float y = placeOf(p.rows[i]).y;
        p.game[i] = d.ok ? d.middle() : y;
        p.shift[i] = y - p.game[i];
        if (i > 0 && !(p.game[i] > p.game[i - 1])) return;                    // not a vertical list: leave it
    }
    // the sections: fixed rows first, then the changeable ones, then the bonus ones (506660)
    int count[4] = {};
    const u32 first = global<u32>(screen + kRowsFirst), last = global<u32>(screen + kRowsLast);
    if (plausible(first) && last >= first)
        for (u32 r = first; r < last; r += kRecordSize) { const s32 k = global<s32>(r + kRecordKind); if (k >= 1 && k <= 3) ++count[k]; }
    const int start[3] = {0, count[kKindFixed], count[kKindFixed] + count[kKindChange]};
    const int size[3] = {count[kKindFixed], count[kKindChange], count[kKindBonus]};
    for (int s = 0; s < 3; ++s) p.titleRow[s] = size[s] > 0 && start[s] < p.n ? start[s] : -1;
    s32 selected = selectedRow(object<Widget>(screen + kListbox));
    if (selected < 0) selected = 0;
    const int kind = selected < count[kKindFixed] ? kKindFixed : kKindChange;
    p.bottom = forcedBottom() > 0.0f ? forcedBottom() : helpTop(kind) - oob::kHelpGap;
    p.fit = oob::fitRows(p.game, p.n, bandTop(), p.bottom, p.to);
    g_plan = p;
    x32::glog("order_of_battle: %d rows (%d fixed, %d changeable, %d bonus), top %.3f -> %.3f, bottom %.3f -> %.3f, row step %.4f%s",
              p.n, size[0], size[1], size[2], p.game[0], p.to[0], p.game[p.n - 1], p.to[p.n - 1], p.fit.pitch, p.fit.scroll ? ", scrolls" : "");
}

bool current(u32 screen) {
    if (g_plan.screen != screen || g_plan.n == 0 || global<u32>(screen + kListbox) != g_plan.list) return false;
    Widget* rows[kMost];
    if (rowsOf(g_plan.list, rows) != g_plan.n) return false;                  // the list was built again: plan again (next build)
    for (int i = 0; i < g_plan.n; ++i) if (rows[i] != g_plan.rows[i]) return false;
    return true;
}

// the page as it stands now, from the widgets, once per change: guest64.log + the verdict of oob::layoutFault
struct Reported { u32 screen = 0; int n = 0; float offset = -1.0f, help = -1.0f; } g_reported;
void report(u32 screen) {
    const Plan& p = g_plan;
    const Drawn help = helpText();
    const float helpAt = help.ok ? help.top : kNoHelp;
    if (g_reported.screen == screen && g_reported.n == p.n && g_reported.offset == p.offset && g_reported.help == helpAt) return;
    g_reported = {screen, p.n, p.offset, helpAt};
    oob::Span rows[kMost] = {}, titles[3] = {};
    char text[1900]; int at = 0;
    const auto add = [&](const char* format, auto... a) { if (at < static_cast<int>(sizeof text) - 1) at += std::snprintf(text + at, sizeof text - at, format, a...); };
    for (int s = 0; s < 3; ++s) {
        Widget* t = title(screen, s);
        const Drawn d = drawnText(t);
        if (!t || !d.ok) continue;
        titles[s] = {d.middle() - oob::kTitleHalf, d.middle() + oob::kTitleHalf, isVisible(t) && p.titleRow[s] >= 0};
        if (titles[s].shown) add(" T%d:%.4f-%.4f", s, titles[s].top, titles[s].bottom);
    }
    for (int i = 0; i < p.n; ++i) {
        const Drawn d = drawnText(rowText(p.rows[i]));
        const float middle = d.ok ? d.middle() : placeOf(p.rows[i]).y - p.shift[i];
        rows[i] = {middle - oob::kRowHalf, middle + oob::kRowHalf, isVisible(p.rows[i])};
        if (rows[i].shown) add(" %d:%.4f-%.4f", i, rows[i].top, rows[i].bottom);
    }
    const oob::Page page{kPanelTop, helpAt, rows, p.n, titles, p.titleRow, p.offset <= 0.0f};
    const char* fault = oob::layoutFault(page);
    x32::glog("order_of_battle layout %s%s | panel %.4f help %.4f-%.4f offset %.4f rows %d first %d %d %d |%s", fault ? "FAULT: " : "OK", fault ? fault : "",
              kPanelTop, helpAt, help.bottom, p.offset, p.n, p.titleRow[0], p.titleRow[1], p.titleRow[2], text);
}

void place(u32 screen) {
    if (!current(screen)) return;
    Plan& p = g_plan;
    if (forcedBottom() <= 0.0f) {                                             // a help text that reaches higher than those measured in plan()
        const Drawn help = helpText();
        if (help.ok && help.top - oob::kHelpGap < p.bottom - 1e-4f) {
            p.bottom = help.top - oob::kHelpGap;
            p.fit = oob::fitRows(p.game, p.n, bandTop(), p.bottom, p.to);
        }
    }
    const float top = bandTop(), bottom = p.bottom;
    if (p.fit.scroll) {
        const s32 selected = selectedRow(object<Widget>(screen + kListbox));
        p.offset = oob::window(p.to, p.n, selected, p.fit.pitch, top, bottom, p.fit.overflow, p.offset);
    } else p.offset = 0.0f;
    for (int i = 0; i < p.n; ++i) {
        const float y = p.to[i] - p.offset;
        moveTo(p.rows[i], y + p.shift[i]);
        const bool on = !p.fit.scroll || oob::rowShown(y, top, bottom);
        if (isVisible(p.rows[i]) != on) show(p.rows[i], on);
    }
    for (int s = 0; s < 3; ++s) {
        const int r = p.titleRow[s];
        Widget* t = title(screen, s);
        if (r < 0 || !t) continue;
        const float y = p.to[r] - p.offset - oob::kTitleAbove;                // the drawn middle of the title
        Widget* text = rowText(p.rows[r]);
        Vec3 at = placeOf(text ? text : p.rows[r]);
        const Drawn d = drawnText(t);
        at.x -= kTitleX; at.y = y + (d.ok ? placeOf(t).y - d.middle() : 0.0f);
        call(exe::fn::widget::setPlace, t, {&at});
        const bool on = !p.fit.scroll || oob::titleShown(y, top, bottom);
        if (isVisible(t) != on) show(t, on);
    }
    report(screen);
}

void hideArrows(u32 screen) {
    if (!current(screen) || !g_plan.fit.scroll) return;
    const float top = bandTop(), bottom = g_plan.bottom;
    for (int k = 0; k < 80; ++k) {
        Widget* arrow = object<Widget>(screen + kArrows + 4 * k);
        if (!arrow || !isVisible(arrow)) continue;
        const float y = placeOf(arrow).y + 0.018f - g_plan.shift[0];          // 5162B0: arrow = the row's place - 0.018
        if (!oob::rowShown(y, top, bottom)) show(arrow, false);
    }
}
}  // namespace

void afterOpen(std::uint32_t screen) { if (plausible(screen)) { keepShown(screen + kRowsFirst); offers(screen); } }
void afterUnlocks(std::uint32_t screen) { if (plausible(screen)) keepShown(screen + kUnlocksFirst); }
void afterBuild(std::uint32_t screen) { if (plausible(screen)) { plan(screen); place(screen); } }
void beforeArrows(std::uint32_t screen) { if (plausible(screen)) place(screen); }
void afterArrows(std::uint32_t screen) { if (plausible(screen)) hideArrows(screen); }
}  // namespace menu::order_of_battle
