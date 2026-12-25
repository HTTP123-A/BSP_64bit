// counters.cpp - the row of counter panels at the top left of the HUD: which are shown, where they stand, what covers them.
// The bar and the clocks of a panel, the covering by the map and the edge of the picture: src/game/ui/gui/pick_counters/hud_counters.h.
#include "counters.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu::counters {
namespace {
constexpr char kModule[] = "menu_hud_counters";
constexpr float kFirstX = 0.07f, kFirstXWide = -0.07f;                    // left edge of the row, share of the picture; a wide picture reaches to the left of 0
constexpr float kFirstXBesidePanel = 0.385f, kFirstXBesidePanelWide = 0.23f;                           // the same while the panel of the support or the powerups is open
constexpr float kUnitsEdge = 0.71f, kUnitsEdgeWide = 0.89f;               // what lies right of it is covered by the screen of the units
constexpr float kGap = 0.0305f;                                           // between two panels
constexpr s32 kMostScores = 256;                                          // of a mission. They stand side by side, so a handful fills the picture
constexpr float kAside = 1000.0f, kIsAsideX = -900.0f;                    // a hidden HUD stands this far to the left, its widgets stay visible

struct OpenView : Screen {};
struct InGameView {                                                       // the screens of a running game
    GAP(00, 54);
    Ref<OpenView> units;
    GAP(58, BC);
    Ref<void> support;
    Ref<OpenView> powerups;
};
AT_OFFSET(InGameView, units, 0x54); AT_OFFSET(InGameView, support, 0xBC); AT_OFFSET(InGameView, powerups, 0xC0);
struct Application { GAP(00, 0D); u8 isWide; };
AT_OFFSET(Application, isWide, 0xD);

InGameView* view() { return owners::view<hot::Ref<InGameView>>().get(); }
bool isWide() { return owners::application<hot::Ref<Application>>()->isWide != 0; }
bool managerPanelIsOpen() { return view()->powerups->isWanted || call<bool>(exe::fn::shared::fn_6529E0, view()->support.get()); }

// ---- the list of shown panels; the calls between two looks may change it, so nothing of it is kept
void removeAt(Array<Ref<Counter>>* list, s32 index) {
    if (index < 0) return;                                                // not in the list. The game moved all one place to the front, over the word before the block
    for (; index < list->count - 1; ++index) *list->place(index) = *list->place(index + 1);
    --list->count;
}
s32 indexOf(const Array<Ref<Counter>>* list, const Ref<Counter>* counter) {
    for (s32 i = 0; i < list->reach(); ++i) if ((*list)[i].address == counter->address) return i;
    return -1;
}

// ---- panels go while a screen covers them and come back after it
void showAgain(CountersScreen* s, u8 Counter::*reason, bool notUnderObjectives) {
    for (s32 i = 0; i < s->shown.count; ++i) {
        if (isVisible(s->shown[i]->group.get())) continue;
        const Counter* counter = s->shown[i].get();
        if (!(counter->*reason) || (notUnderObjectives && counter->hiddenByObjectives)) continue;
        show(counter->group, true);
        s->shown[i].get()->*reason = 0;
    }
}
void managerIsClosed(CountersScreen* s) { showAgain(s, &Counter::hiddenByManager, true); }
void mapIsClosed(CountersScreen* s) { showAgain(s, &Counter::hiddenByMap, true); }
void unitsAreClosed(CountersScreen* s) { showAgain(s, &Counter::hiddenByUnits, false); }
void objectivesAreOpen(CountersScreen* s) {
    for (s32 i = 0; i < s->shown.count; ++i) {
        if (!isVisible(s->shown[i]->group.get())) continue;
        show(s->shown[i]->group, false);
        s->shown[i]->hiddenByObjectives = 1;
    }
}
void hideUnderUnits(CountersScreen* s) {
    const float edge = isWide() ? kUnitsEdgeWide : kUnitsEdge;
    for (s32 i = 0; i < s->shown.count; ++i) {
        if (placeOf(s->shown[i]->frameRight.get()).x >= edge && view()->units->isWanted) {
            show(s->shown[i]->group, false);
            s->shown[i]->hiddenByUnits = 1;
        } else if (s->shown[i]->hiddenByUnits) {
            show(s->shown[i]->group, true);
            s->shown[i]->hiddenByUnits = 0;
        }
    }
}

// ---- the row
bool belongsToRow(const Counter* counter) { return isVisible(counter->group.get()) || counter->isCovered(); }
void setPlace(Widget* w, const Vec3& place) { alignas(16) Vec3 copy = place; call(exe::fn::widget::setPlace, w, {&copy}); }
float widthOf(const Widget* w) { return call<const Vec2*>(exe::fn::hud::BSP_GuiWidget_GetSize, w)->x; }

void layOutRow(CountersScreen* s) {
    for (s32 i = 0; i < s->shown.count;) {
        if (belongsToRow(s->shown[i].get())) ++i;
        else call(exe::fn::other::TMPL_PtrArray_EraseAt_00529620, &s->shown, {i});
    }
    const bool isAside = s->shown.count != 0 && placeOf(s->shown[0]->group.get()).x < kIsAsideX;
    float x = managerPanelIsOpen() ? (isWide() ? kFirstXBesidePanelWide : kFirstXBesidePanel) : (isWide() ? kFirstXWide : kFirstX);
    const WorkingPrecision kept;
    for (s32 i = 0; i < s->shown.count; ++i) {
        if (!belongsToRow(s->shown[i].get())) continue;
        Vec3 place = placeOf(s->shown[i]->group.get());
        place.x = x;
        setPlace(s->shown[i]->group.get(), place);
        x = static_cast<float>(kept(static_cast<double>(widthOf(s->shown[i]->background.get())) + kGap) + x);
        if (!isAside) continue;
        place.x -= kAside;
        setPlace(s->shown[i]->group.get(), place);
    }
    call(exe::fn::hud::BSP_HudCounters_UpdateOcclusion, s);
}
void layOut(CountersScreen* s) { call(exe::fn::hud::BSP_HudCounters_Relayout, s); }
void takeOut(CountersScreen* s, const Ref<Counter>* counter) {
    call(exe::fn::other::TMPL_PtrArray_EraseAt_00529620, &s->shown, {call<s32>(exe::fn::other::TMPL_PtrArray_IndexOf_00529650, &s->shown, {counter})});
}

// ---- what the script and the messages ask for
void hide(CountersScreen* s, const Ref<Counter>* counter) {
    Counter* const panel = counter->get();
    if (!belongsToRow(panel)) return;                                     // covered counts, too: the game left such a panel in the row and it came back when the screen over it closed
    panel->hiddenByManager = panel->hiddenByObjectives = panel->hiddenByMap = panel->hiddenByUnits = panel->hiddenAtEdge = 0;
    show(panel->group, false);
    takeOut(s, counter);
    layOut(s);
}
void hideUnitCounter(CountersScreen* s) { hide(s, &s->unitCounter); }
void cancelCountdown(CountersScreen* s) { hide(s, &s->countdown); }

void showCountdown(CountersScreen* s, String label, float seconds) {
    s->isWanted = 1;
    if (!isVisible(s->countdown->group.get()) && indexOf(&s->shown, &s->countdown) < 0) s->shown.append(s->countdown);      // one that is covered, or whose time is just up, still is in the row
    String copy;                                                          // the layout destroys the string it gets
    copy.construct(label);
    call(exe::fn::hud::BSP_HudCounter_LayoutCountdown, s->countdown.get(), {copy.length, copy.characters, seconds});
    layOut(s);
    label.destroy();
}
Counter* scorePanel(CountersScreen* s, s32 number) {                      // made when the number is used first; null for a number that no mission can mean
    if (number < 0 || number >= kMostScores) return nullptr;              // the game read before the list or asked for all memory
    while (s->scores.count < number + 1) s->scores.append({});
    if (Counter* known = s->scores[number].get()) return known;
    auto* counter = static_cast<Counter*>(allocate(sizeof(Counter)));
    std::memset(static_cast<void*>(counter), 0, sizeof(Counter));
    setRef(s->scores[number], constructClone(counter, s->unitCounter.get()));
    s->shown.append(s->scores[number]);
    return s->scores[number].get();
}
// both texts are given to the game's layout as copies: it destroys the strings it gets
struct Copies {
    String a, b;
    Copies(const String& textA, const String& textB) { b.construct(textB); a.construct(textA); }                               // in the order of the game
    void drop() { a.destroy(); b.destroy(); }
};
Counter* panelFor(CountersScreen* s, s32 number) { return call<Counter*>(exe::fn::hud::BSP_HudCountersScreen_EnsureEntry, s, {number}); }
void showScore(CountersScreen* s, s32 number, String textA, String textB) {
    s->isWanted = 1;
    Copies copies(textA, textB);
    if (Counter* panel = panelFor(s, number)) call(exe::fn::hud::BSP_HudCounter_LayoutTimer, panel, {copies.a.length, copies.a.characters, copies.b.length, copies.b.characters});
    else copies.drop();
    layOut(s);
    textA.destroy();
    textB.destroy();
}
void showScoreWithValues(CountersScreen* s, s32 number, String textA, String textB, s32 valueA, s32 valueB) {
    s->isWanted = 1;
    Copies copies(textA, textB);
    if (Counter* panel = panelFor(s, number)) call(exe::fn::hud::BSP_HudCounter_LayoutValue, panel, {copies.a.length, copies.a.characters, copies.b.length, copies.b.characters, valueA, valueB});
    else copies.drop();
    layOut(s);
    textA.destroy();
    textB.destroy();
}
void deleteCounter(Counter* counter) {
    call(exe::fn::hud::BSP_HudCounterEntry_Destruct, counter);
    release(counter);
}
void removeScore(CountersScreen* s, s32 number) {
    if (number >= 0 && number < s->scores.count && s->scores[number]) {
        takeOut(s, &s->scores[number]);
        if (s->scores[number]) {
            deleteCounter(s->scores[number].get());
            s->scores[number].address = 0;
        }
    }
    layOut(s);
}
void destroyScreenOfCounters(CountersScreen* s) {
    s->table = exe::var::rdata::rdata_CED0AC;
    s->shown.resize(0);
    if (s->unitCounter) deleteCounter(s->unitCounter.get());
    for (s32 i = 0; i < s->scores.count; ++i) {
        if (!s->scores[i]) continue;
        deleteCounter(s->scores[i].get());
        s->scores[i].address = 0;
    }
    if (s->countdown) deleteCounter(s->countdown.get());
    removePage(s->page.get());
    s->shown.destroy();
    s->scores.destroy();
    call(exe::fn::weaponGroups::endScreen, s);
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::TMPL_PtrArray_EraseAt_00529620, removeAt),
    MENU_ROW(exe::fn::other::TMPL_PtrArray_IndexOf_00529650, indexOf),
    MENU_ROW(exe::fn::hud::BSP_HudCounters_RestoreHiddenA5, managerIsClosed),
    MENU_ROW(exe::fn::menu::HudCounters_RestoreHiddenA7, mapIsClosed),
    MENU_ROW(exe::fn::menu::HudCounters_RestoreHiddenA8, unitsAreClosed),
    MENU_ROW(exe::fn::hud::BSP_HudCounters_HideAllA6, objectivesAreOpen),
    MENU_ROW(exe::fn::hud::BSP_HudCounters_HideUnderScreen54, hideUnderUnits),
    MENU_ROW(exe::fn::hud::BSP_HudCounters_Relayout, layOutRow),
    MENU_ROW(exe::fn::menu::HudCounters_RemoveCounterA, hideUnitCounter),
    MENU_ROW(exe::fn::hudCounters::cancelCountdown, cancelCountdown),
    MENU_ROW(exe::fn::hudCounters::showCountdown, showCountdown),
    MENU_ROW(exe::fn::hud::BSP_HudCountersScreen_EnsureEntry, scorePanel),
    MENU_ROW(exe::fn::menu::HudCounters_ShowScore, showScore),
    MENU_ROW(exe::fn::menu::HudCounters_ShowScorePair, showScoreWithValues),
    MENU_ROW(exe::fn::menu::HudCountersScreen_RemoveEntryWidget, removeScore),
    MENU_ROW(exe::fn::hud::BSP_HudCountersScreen_Destruct, destroyScreenOfCounters),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::counters
extern "C" const x32::Fn k3a_00529620 = game::entryOf<x32::CC_THISCALL, &::menu::counters::removeAt>(); extern "C" void k3_00529620(x32::Cpu& c) { k3a_00529620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529650 = game::entryOf<x32::CC_THISCALL, &::menu::counters::indexOf>(); extern "C" void k3_00529650(x32::Cpu& c) { k3a_00529650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529060 = game::entryOf<x32::CC_THISCALL, &::menu::counters::managerIsClosed>(); extern "C" void k3_00529060(x32::Cpu& c) { k3a_00529060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005290D0 = game::entryOf<x32::CC_THISCALL, &::menu::counters::objectivesAreOpen>(); extern "C" void k3_005290D0(x32::Cpu& c) { k3a_005290D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005293B0 = game::entryOf<x32::CC_THISCALL, &::menu::counters::hideUnderUnits>(); extern "C" void k3_005293B0(x32::Cpu& c) { k3a_005293B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529A30 = game::entryOf<x32::CC_THISCALL, &::menu::counters::layOutRow>(); extern "C" void k3_00529A30(x32::Cpu& c) { k3a_00529A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AB90 = game::entryOf<x32::CC_THISCALL, &::menu::counters::cancelCountdown>(); extern "C" void k3_0052AB90(x32::Cpu& c) { k3a_0052AB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052B9B0 = game::entryOf<x32::CC_THISCALL, &::menu::counters::showCountdown>(); extern "C" void k3_0052B9B0(x32::Cpu& c) { k3a_0052B9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052C850 = game::entryOf<x32::CC_THISCALL, &::menu::counters::scorePanel>(); extern "C" void k3_0052C850(x32::Cpu& c) { k3a_0052C850(c); }   // K3 direct target
