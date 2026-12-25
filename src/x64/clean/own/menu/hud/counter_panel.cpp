// counter_panel.cpp - one panel of the HUD's counters: finding its widgets, copying it, the units it looks at, its layouts and the clock of a countdown.
#include "counters.h"
#include <cstdio>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/working_precision.h"

// ---- an entry of the list of units is known to the game by its address: it is made and ended by the game's own functions, never moved as bytes
namespace game {
template <> struct Element<menu::counters::WatchedUnit> {
    using Watched = menu::counters::WatchedUnit;
    static void begin(Watched& entry) { entry.table = exe::vtable::EntityWatcherB; entry.links[0] = entry.links[1] = entry.links[2] = 0; entry.isWatching = 1; entry.unit.address = 0; }
    static void copy(Watched& to, const Watched& from) {
        call(exe::fn::other::BSP_ObserverHandle_Construct_00523480, &to, {&from});
        to.table = exe::vtable::EntityWatcherB;
    }
    static void end(Watched& entry) { callVirtual(&entry, 0, {0}); }      // 0: the memory stays
};
}  // namespace game

namespace menu::counters {
namespace {
constexpr char kModule[] = "menu_hud_counter_panel";
constexpr s32 kMostPlanes = 5;
constexpr s32 kBuildingOrShip = 4, kSquadron = 24;                        // kinds of a unit: one body with hit points; planes that each have their own
constexpr float kLayoutWidth = 960.0f;                                    // the pages are drawn for this width in pixels
constexpr float kLeastTextWidth = 0.1f, kLeastClockWidth = 0.04f;         // share of the picture
constexpr double kFrameLeft = 0.02f, kFrameUp = 0.002f, kFrameWider = 0.07f; // how far the background reaches out around the text
constexpr double kClockFrameRight = 0.013f, kNarrowFrameWider = 0.035f;     // the same for a countdown and for scores
constexpr float kSecondsAnHour = 3600, kSecondsAMinute = 60;

struct Unit {                                                             // of the game, as far as a panel reads it
    u32 table; GAP(04, 58);
    s32 nation; GAP(5C, 36C);
    float fullHealth, health; GAP(374, 3CC);
    s32 planeCount;
    Ref<Unit> planes[kMostPlanes];                                        // of a squadron
};
AT_OFFSET(Unit, nation, 0x58); AT_OFFSET(Unit, fullHealth, 0x36C); AT_OFFSET(Unit, planeCount, 0x3CC); AT_OFFSET(Unit, planes, 0x3D0);
bool isKind(const Unit* unit, s32 kind) { return callVirtual<bool>(unit, 23, {kind}); }
u32 nameOf(const Unit* unit) { return callVirtual<u32>(unit, 5); }

// ---- the units a panel looks at
void reserveUnits(Array<WatchedUnit>* units, s32 room) { units->reserve(room); }
void resizeUnits(Array<WatchedUnit>* units, s32 count) { units->resize(count); }
void addUnit(Array<WatchedUnit>* units, const WatchedUnit* unit) { units->append(*unit); }
void removeUnit(Array<WatchedUnit>* units, s32 index) {                   // the last one takes its place; -1 = not in the list
    if (index == -1) return;
    WatchedUnit& last = *units->place(units->count - 1);
    if (index != units->count - 1) {
        WatchedUnit& entry = *units->place(index);
        const Ref<void> unit = last.unit;
        if (entry.unit.address != unit.address) {
            if (entry.unit) callRegisters(exe::fn::entity::watchEnds, entry.unit.get(), &entry);
            entry.unit = unit;
            if (unit) callRegisters(exe::fn::entity::watch, unit.get(), &entry);
        }
    }
    Element<WatchedUnit>::end(last);
    --units->count;
}
void watchToo(Array<WatchedUnit>* units, Unit* unit) {
    WatchedUnit entry;                                                    // only for the call: the list makes a copy that the game knows
    Element<WatchedUnit>::begin(entry);
    entry.table = exe::vtable::EntityWatcher;
    entry.unit.address = addressOf(unit);
    if (unit) callRegisters(exe::fn::entity::watch, unit, &entry);
    entry.table = exe::vtable::EntityWatcherB;
    call(exe::fn::other::TMPL_Rec18Array_PushBack_0052ad50, units, {&entry});
    entry.table = exe::vtable::EntityWatcher;
    if (entry.unit) callRegisters(exe::fn::entity::watchEnds, entry.unit.get(), &entry);
    call(exe::fn::observer::end, &entry);
}

// ---- making and ending
Widget* findChild(Widget* in, const char* name) {
    String text;
    text.construct();
    call(exe::fn::other::BSP_NativeString_Assign, &text, {name});
    auto* child = call<Widget*>(exe::fn::widget::findChild, in, {&text, 1});
    text.destroy();
    return child;
}
Widget* sameChild(Widget* in, Widget* other) { return call<Widget*>(exe::fn::widget::findChild, in, {callVirtual<Word>(other, 10), 1}); }   // the child with the name of the other
Vec3 localPlaceOf(const Widget* w) { return *call<const Vec3*>(exe::fn::hud::BSP_GuiWidget_GetLocalPosition, w); }
Vec2 sizeOf(const Widget* w) { return *call<const Vec2*>(exe::fn::hud::BSP_GuiWidget_GetSize, w); }

void startEmpty(Counter* counter, bool ownsGroup) {
    counter->units = {};
    counter->label.construct();
    counter->scoreA.construct();
    counter->scoreB.construct();
    counter->shows = kNothing;
    counter->ownsGroup = ownsGroup;
    counter->hiddenByManager = counter->hiddenByObjectives = counter->hiddenByUnits = 0;
}
// the names of the widgets in the order in which the screen of the counters gives them
struct WidgetNames { Ref<const char> group, frameLeft, frameMiddle, frameRight, flagA, flagB, textA, textB, bar, barLight, barDark, background; };
Counter* construct(Counter* counter, Widget* page, const WidgetNames* names) {
    startEmpty(counter, false);
    counter->hiddenByMap = counter->hiddenAtEdge = 0;
    setRef(counter->group, findChild(page, names->group.get()));
    const auto find = [&](auto& to, const Ref<const char>& name) { to.address = addressOf(findChild(counter->group.get(), name.get())); };
    find(counter->frameLeft, names->frameLeft);
    find(counter->frameRight, names->frameRight);
    find(counter->frameMiddle, names->frameMiddle);
    find(counter->flagA, names->flagA);
    find(counter->flagB, names->flagB);
    find(counter->bar, names->bar);
    find(counter->barDark, names->barDark);
    find(counter->barLight, names->barLight);
    find(counter->background, names->background);
    find(counter->textA, names->textA);
    find(counter->textB, names->textB);
    counter->leftPlace = localPlaceOf(counter->frameLeft.get());
    counter->rightPlace = localPlaceOf(counter->frameRight.get());
    counter->middleSize = sizeOf(counter->frameMiddle.get());
    counter->barSize = sizeOf(counter->bar.get());
    counter->barPlace = localPlaceOf(counter->bar.get());
    counter->textPlace = localPlaceOf(counter->textA.get());
    show(counter->group, false);
    return counter;
}
void destruct(Counter* counter) {
    if (counter->ownsGroup && counter->group) deleteWidget(counter->group.get());
    counter->scoreB.destroy();
    counter->scoreA.destroy();
    counter->label.destroy();
    call(exe::fn::other::TMPL_Rec18Array_Resize_0052ae60, &counter->units, {0});
    release(counter->units.items.get());
}

// ---- the hit points of units: flag and name of the first unit, a frame that fits the name. The bar follows with the first tick (updateBar)
void addFullHealth(float* sum, const Unit* unit) {
    if (isKind(unit, kBuildingOrShip)) {
        *sum += unit->fullHealth;
        return;
    }
    if (!isKind(unit, kSquadron)) return;
    for (s32 i = 0; i < std::min(unit->planeCount, kMostPlanes); ++i) if (const Unit* plane = unit->planes[i].get()) *sum += plane->health;
}
void setSize(Widget* w, Vec2 size) { callVirtual(w, 22, {&size}); }
void moveTo(Widget* w, const Vec3* place) { call(exe::fn::widget::setLocalPlace, w, {place}); }
void setTextOf(TextWidget* w, const String* text) { call(exe::fn::widget::setTextSource, w, {text, 1}); }

void openGroup(Counter* counter) {
    counter->group->visible75 = 1;                                        // the wish of the widget itself: show() works through the tree with it, it is off again for the next time
    show(counter->group, true);
    counter->group->visible75 = 0;
}
void hideBar(Counter* counter) {
    show(counter->bar, false);
    show(counter->barDark, false);
    show(counter->barLight, false);
}
void fitToText(TextWidget* text) {                                        // the text takes the width of its letters, from the left
    setSize(text, {0.5f, 0.5f});
    text->alignment = 0;
}
float widthOf(const TextWidget* text) { return text->textWidth / kLayoutWidth; }
float atLeast(float least, float width) { return width > least ? width : least; }
// the frame reaches to x; gives how much its middle part is stretched
float stretchTo(Counter* counter, float x, bool showBackground = false) {
    counter->rightPlace.x = x;
    moveTo(counter->frameRight.get(), &counter->rightPlace);
    moveTo(counter->background.get(), &counter->rightPlace);
    if (showBackground) show(counter->background, true);
    const WorkingPrecision kept;
    const float stretch = static_cast<float>(kept(static_cast<double>(counter->rightPlace.x) - counter->leftPlace.x) / counter->middleSize.x);
    setScale(counter->frameMiddle.get(), {stretch, 1.0f});
    return stretch;
}
// the plain background is laid around the text, this far from the left edge of the middle part. Only it is seen: the three parts of the frame are hidden
void moveBackground(Counter* counter, double right, double down) {
    const Vec3 at = placeOf(counter->background.get());
    alignas(16) Vec3 corner{static_cast<float>(placeOf(counter->frameMiddle.get()).x + right), static_cast<float>(at.y + down), at.z};
    call(exe::fn::widget::setPlace, counter->background.get(), {&corner});
}
void widenBackground(Counter* counter, double width) { setSize(counter->background.get(), {static_cast<float>(width), sizeOf(counter->background.get()).y}); }
void hideFrame(Counter* counter) {
    show(counter->frameRight, false);
    show(counter->frameLeft, false);
    show(counter->frameMiddle, false);
}

void layOutUnits(Counter* counter, const Array<Ref<Unit>>* units, String label) {
    counter->shows = kUnitHealth;
    openGroup(counter);
    show(counter->flagB, false);
    show(counter->textB, false);
    fitToText(counter->textA.get());
    call(exe::fn::other::TMPL_Rec18Array_Resize_0052ae60, &counter->units, {0});
    counter->fullHealth = 0;
    const Unit* first = nullptr;
    for (s32 i = 0; i < units->count; ++i) {
        Unit* unit = (*units)[i].get();
        if (!unit) continue;                                              // gone while the message was on its way
        if (!first) first = unit;
        watchToo(&counter->units, unit);
        addFullHealth(&counter->fullHealth, unit);
    }

    show(counter->flagA, true);
    if (first) setFrame(counter->flagA.get(), first->nation);
    if (!label.isEmpty()) setTextOf(counter->textA.get(), &label);
    else if (first) call(exe::fn::widget::setText, counter->textA.get(), {nameOf(first), 1});

    const float width = atLeast(kLeastTextWidth, widthOf(counter->textA.get()));
    stretchTo(counter, counter->textPlace.x + width);
    moveBackground(counter, -kFrameLeft, -kFrameUp);
    widenBackground(counter, width + kFrameWider);
    hideFrame(counter);
    label.destroy();
}

// ---- a score: the flags of both sides, a text beside each
void layOutScore(Counter* counter, String textA, String textB, s32 flagA, s32 flagB) {
    counter->shows = kScore;
    openGroup(counter);
    hideBar(counter);
    const auto setSide = [](String& kept, const String& text, Widget* flag, s32 side, TextWidget* widget) {
        kept.assign(text);
        setFrame(flag, side);
        fitToText(widget);
        widget->unknownFC = 0;
        setTextOf(widget, &kept);
    };
    setSide(counter->scoreA, textA, counter->flagA.get(), flagA, counter->textA.get());
    setSide(counter->scoreB, textB, counter->flagB.get(), flagB, counter->textB.get());
    const float width = atLeast(kLeastTextWidth, atLeast(widthOf(counter->textB.get()), widthOf(counter->textA.get())));       // of the wider text
    const float stretch = stretchTo(counter, counter->textPlace.x + width);
    moveBackground(counter, -kFrameLeft, 0);
    const WorkingPrecision kept;
    widenBackground(counter, kept(static_cast<double>(sizeOf(counter->frameMiddle.get()).x) * stretch) + kNarrowFrameWider);
    hideFrame(counter);
    textA.destroy();
    textB.destroy();
}

// ---- a countdown: a label and the time behind it
void layOutCountdown(Counter* counter, String label, float seconds) {
    openGroup(counter);
    counter->shows = kCountdown;
    hideBar(counter);
    show(counter->flagA, false);
    show(counter->flagB, false);
    fitToText(counter->textA.get());
    setTextOf(counter->textA.get(), &label);
    const float width = atLeast(kLeastClockWidth, widthOf(counter->textA.get()));
    counter->textB->alignment = 0;
    setSize(counter->textB.get(), {width, sizeOf(counter->textB.get()).y});
    const double from = counter->textPlace.x;
    const WorkingPrecision kept;
    stretchTo(counter, static_cast<float>(kept(from - counter->leftPlace.x) + kept(from + width)), true);
    moveBackground(counter, kClockFrameRight, 0);
    widenBackground(counter, width + kNarrowFrameWider);
    hideFrame(counter);
    counter->secondsLeft = seconds;
    counter->timeFormat = seconds >= kSecondsAnHour ? kHours : seconds >= kSecondsAMinute ? kMinutes : kSeconds;
    label.destroy();
}
void runClock(Counter* counter, float seconds) {                          // the panel goes when the time is up
    const float left = counter->secondsLeft - seconds;
    counter->secondsLeft = left;
    if (left <= 0) {
        show(counter->group, false);
        return;
    }
    const s32 whole = static_cast<s32>(left), minutes = whole / 60;
    char text[40];
    if (counter->timeFormat == kHours) std::snprintf(text, sizeof text, "%02d:%02d:%02d", minutes / 60, minutes % 60, whole % 60);
    else if (counter->timeFormat == kMinutes) std::snprintf(text, sizeof text, "%02d:%02d", minutes, whole % 60);
    else std::snprintf(text, sizeof text, "%02d", whole);
    call(exe::fn::widget::setText, counter->textB.get(), {text, 1});
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::TMPL_Rec18Array_Reserve_00529c70, reserveUnits),
    MENU_ROW(exe::fn::other::TMPL_Rec18Array_PushBack_0052ad50, addUnit),
    MENU_ROW(exe::fn::menu::TMPL_Rec18Array_RemoveAtSwapLast, removeUnit),
    MENU_ROW(exe::fn::other::TMPL_Rec18Array_Resize_0052ae60, resizeUnits),
    MENU_ROW(exe::fn::menu::HudCounterEntry_Construct, construct),
    MENU_ROW(exe::fn::hud::BSP_HudCounterEntry_ConstructClone, constructClone),
    MENU_ROW(exe::fn::hud::BSP_HudCounterEntry_Destruct, destruct),
    MENU_ROW(exe::fn::menu::HudCounter_LayoutScore, layOutUnits),
    MENU_ROW(exe::fn::hud::BSP_HudCounter_LayoutValue, layOutScore),
    MENU_ROW(exe::fn::hud::BSP_HudCounter_LayoutCountdown, layOutCountdown),
    MENU_ROW(exe::fn::hud::BSP_HudCounter_FormatTime, runClock),
};
const bool installed = install(rows);
}  // namespace

Counter* constructClone(Counter* counter, const Counter* from) {          // the caller has filled the memory with 0
    startEmpty(counter, true);
    setRef(counter->group, call<Widget*>(exe::fn::widget::clone, from->group.get(), {0}));
    const auto find = [&](auto& to, const auto& of) { to.address = addressOf(sameChild(counter->group.get(), of.get())); };
    find(counter->frameLeft, from->frameLeft);
    find(counter->frameRight, from->frameRight);
    find(counter->frameMiddle, from->frameMiddle);
    find(counter->background, from->background);
    find(counter->flagA, from->flagA);
    find(counter->flagB, from->flagB);
    find(counter->bar, from->bar);
    find(counter->barDark, from->barDark);
    find(counter->barLight, from->barLight);
    find(counter->textA, from->textA);
    find(counter->textB, from->textB);
    counter->leftPlace = from->leftPlace;
    counter->rightPlace = from->rightPlace;
    counter->middleSize = from->middleSize;
    counter->barSize = from->barSize;
    counter->barPlace = from->barPlace;
    counter->textPlace = from->textPlace;
    show(counter->group, false);
    return counter;
}
}  // namespace menu::counters
extern "C" const x32::Fn k3a_00529C70 = game::entryOf<x32::CC_THISCALL, &::menu::counters::reserveUnits>(); extern "C" void k3_00529C70(x32::Cpu& c) { k3a_00529C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AD50 = game::entryOf<x32::CC_THISCALL, &::menu::counters::addUnit>(); extern "C" void k3_0052AD50(x32::Cpu& c) { k3a_0052AD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052AE60 = game::entryOf<x32::CC_THISCALL, &::menu::counters::resizeUnits>(); extern "C" void k3_0052AE60(x32::Cpu& c) { k3a_0052AE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052C640 = game::entryOf<x32::CC_THISCALL, &::menu::counters::constructClone>(); extern "C" void k3_0052C640(x32::Cpu& c) { k3a_0052C640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052A100 = game::entryOf<x32::CC_THISCALL, &::menu::counters::layOutScore>(); extern "C" void k3_0052A100(x32::Cpu& c) { k3a_0052A100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052A860 = game::entryOf<x32::CC_THISCALL, &::menu::counters::layOutCountdown>(); extern "C" void k3_0052A860(x32::Cpu& c) { k3a_0052A860(c); }   // K3 direct target
