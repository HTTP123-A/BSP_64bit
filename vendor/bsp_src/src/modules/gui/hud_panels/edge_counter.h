// edge_counter.h - a counter at the edge of the screen: bar of hit points, two texts or the time
#pragma once
#include "../gui_common.h"

namespace gui::hud_panels {

// ================================================================ a counter at the edge of the screen: bar of hit points, two texts or the time
struct UnitEntry { uint8_t unknown00[0x14]; Ptr32<Unit> unit; };
static_assert(sizeof(UnitEntry) == 0x18);
struct HudCounter {
    Ptr32<GuiWidget> root, bar, frame, background;      // +00 (names guessed)
    Ptr32<GuiWidget> widget10, widget14, widget18, widget1C, widget20;
    Ptr32<GuiWidget> firstText, secondText;             // +24
    Ptr32<GuiWidget> edge;                              // +2C: stands at the left end of the background
    Vec3 place;                                         // +30; x = the width the counter takes
    Vec3 origin;                                        // +3C
    uint8_t unknown48[0xC];
    float margin;                                       // +54
    uint8_t unknown58[8];
    float fullWidth;                                    // +60
    uint8_t unknown64[0xC];
    Ptr32<UnitEntry> units;                             // +70
    int32_t unitCount;
    uint8_t unknown78[0xC];
    float fullHealth;                                   // +84
    NativeString first, second;                         // +88
    uint32_t unknown98;
    int32_t mode;                                       // +9C
    uint8_t unknownA0[5];
    uint8_t hidden[5];                                  // +A5: why it is hidden at the moment (guess)
};
enum CounterMode : int32_t { kCounterUnits = 0, kCounterTexts = 1, kCounterTime = 2 };
static_assert(offsetof(HudCounter, edge) == 0x2C && offsetof(HudCounter, margin) == 0x54 && offsetof(HudCounter, fullWidth) == 0x60 && offsetof(HudCounter, units) == 0x70);
static_assert(offsetof(HudCounter, fullHealth) == 0x84 && offsetof(HudCounter, first) == 0x88 && offsetof(HudCounter, mode) == 0x9C && offsetof(HudCounter, hidden) == 0xA5);

inline float widerText(const HudCounter* self) {
    const float second = textWidth(self->secondText), first = textWidth(self->firstText);
    return larger(first, second);
}
inline void setTextStart(GuiWidget* text) { static_cast<GuiText*>(text)->flagFC = 0; }
inline void hideBar(const HudCounter* self) {
    setVisible(self->frame, 0);
    setVisible(self->bar, 0);
    setVisible(self->background, 0);
}
inline void placeAll(HudCounter* self) {
    setLocalPosition(self->frame, &self->place);
    setLocalPosition(self->edge, &self->place);
    const Vec2 scale = {(self->place.x - self->origin.x) / self->fullWidth, 1.0f};
    setScale(self->background, &scale);
}
// the edge widget goes to the left of the background, its height stays
inline void moveEdge(const HudCounter* self, double gap) {
    Vec3 edge, scratch;
    resolvedPosition(self->edge, &edge);
    const Vec3 place = {static_cast<float>(resolvedPosition(self->background, &scratch)->x - gap), edge.y, edge.z};
    setResolvedPosition(self->edge, &place);
}

// hit points of the watched units, the texts or the time
inline void __fastcall tickCounter(HudCounter* self, int /*edx*/, float seconds) {
    if (self->mode == kCounterTime) {
        if (isVisible(self->root) || self->hidden[1] != 0 || self->hidden[0] != 0 || self->hidden[3] != 0 || self->hidden[2] != 0 || self->hidden[4] != 0
            || game::networkSessionCountsMissionStart(&theGame()->session)) game::hudCounterFormatTime(self, seconds);
        return;
    }
    if (self->mode == kCounterTexts) {
        if (!isVisible(self->root)) return;
        NativeString second, first;                                                        // copies; the callee gives them back
        game::nativeStringCopyConstruct<void>(&second, static_cast<const NativeString*>(&self->second));
        game::nativeStringCopyConstruct<void>(&first, static_cast<const NativeString*>(&self->first));
        game::hudCounterSetTexts(self, first, second);
        return;
    }
    if (self->mode != kCounterUnits || !isVisible(self->root)) return;
    float shipHealth = 0.0f, otherHealth = 0.0f;
    for (int32_t i = 0; i < self->unitCount;) {
        if (self->units[i].unit == nullptr) {
            game::tmplRec18ArrayRemoveAtSwapLast(&self->units, i);                                     // removes the entry, the last one takes its place
            continue;
        }
        if (isKind(self->units[i].unit, kShip)) {
            const uint8_t* const body = self->units[i].unit->damageControl;
            const float a = game::damageAmountA(body), b = game::damageAmountB(body), c = game::damageCostA(body);
            const float d = game::damageCostB(body);
            shipHealth = d * b + c * a + shipHealth;
        }
        if (isKind(self->units[i].unit, kKind4)) {
            otherHealth = self->units[i].unit->health + otherHealth;
        } else if (isKind(self->units[i].unit, kSquadron)) {
            const Unit* const squadron = self->units[i].unit;
            for (int32_t k = 0; k < squadron->planeCount && k < 5; ++k) otherHealth = squadron->planes[k]->health + otherHealth;
        }
        ++i;
    }
    if (self->unitCount == 0) {
        setVisible(self->root, 0);
        return;
    }
    const float full = self->fullHealth;
    game::hudCounterUpdateBar(self, otherHealth / full, shipHealth / full);
}

// two texts over each other, no bar
inline void __fastcall layoutTimer(HudCounter* self, int /*edx*/, uint32_t firstLength, char* firstText, uint32_t secondLength, char* secondText) {
    const GivenText second(secondLength, secondText), first(firstLength, firstText);
    GuiWidget* const root = self->root;
    self->mode = kCounterTexts;
    game::guiWidgetSetVisibilityRecursive(root, 1);
    setVisible(self->root, 1);
    game::guiWidgetSetVisibilityRecursive(static_cast<GuiWidget*>(self->root), 0);
    setVisible(self->widget18, 0);
    setVisible(self->widget1C, 0);
    setVisible(self->widget20, 0);
    setVisible(self->widget10, 0);
    const auto prepare = [self](Ptr32<GuiWidget>& widget, NativeString* own, const NativeString* given) {
        assignString(own, given);
        game::guiWidgetSetLocalX(static_cast<GuiWidget*>(widget), 0.0f);
        const Vec2 half = {0.5f, 0.5f};
        setSize(widget, &half);
        static_cast<GuiText*>(static_cast<GuiWidget*>(widget))->alignment = 1;
        setTextStart(widget);
        setText(widget, own);
    };
    prepare(self->firstText, &self->first, &first);
    setVisible(self->widget14, 0);
    prepare(self->secondText, &self->second, &second);

    const float width = static_cast<float>(widerText(self) + 0.01f);
    const Vec2 size = {width, 0.5f};
    setSize(self->firstText, &size);
    const Vec2 sameSize = {width, 0.5f};
    setSize(self->secondText, &sameSize);
    self->place.x = width;
    self->margin = 0.0f;
    placeAll(self);
    moveEdge(self, 0.02f);
    const Vec2 edgeSize = {width, widgetSize(self->edge)->y};
    setSize(self->edge, &edgeSize);
    hideBar(self);
}

// new texts; the counter only grows
inline void __fastcall setCounterTexts(HudCounter* self, int /*edx*/, uint32_t firstLength, char* firstText, uint32_t secondLength, char* secondText) {
    const GivenText second(secondLength, secondText), first(firstLength, firstText);
    setText(self->firstText, "");
    setText(self->secondText, "");
    assignString(&self->first, &first);
    assignString(&self->second, &second);
    setTextStart(self->firstText);
    setTextStart(self->secondText);
    setText(self->firstText, static_cast<const NativeString*>(&first));
    setText(self->secondText, static_cast<const NativeString*>(&second));
    const auto widthOfTexts = [self] {
        const float width = widerText(self);
        return width > 0.1f ? width : 0.1f;
    };
    const float needed = self->margin + widthOfTexts();

    Vec3 edge, scratch;
    resolvedPosition(self->edge, &edge);
    const float filled = (self->place.x - self->origin.x) / self->fullWidth;
    const Vec3 place = {static_cast<float>(resolvedPosition(self->background, &scratch)->x - 0.02f), edge.y, edge.z};
    setResolvedPosition(self->edge, &place);
    const float height = widgetSize(self->edge)->y;
    const Vec2 size = {static_cast<float>(widgetSize(self->background)->x * filled + 0.035f), height};
    setSize(self->edge, &size);
    if (!(needed > self->place.x)) return;

    self->place.x = needed;
    placeAll(self);
    Vec3 newEdge;
    resolvedPosition(self->edge, &newEdge);
    const float width = widthOfTexts();
    const Vec3 newPlace = {static_cast<float>(resolvedPosition(self->background, &scratch)->x - 0.019f), newEdge.y, newEdge.z};
    setResolvedPosition(self->edge, &newPlace);
    const float newHeight = widgetSize(self->edge)->y;
    const Vec2 newSize = {static_cast<float>(width + 0.073f), newHeight};
    setSize(self->edge, &newSize);
    hideBar(self);
}

// " |1.5 km" between the own unit and another one, empty without units
inline void __stdcall formatDistance(NativeString* out, const Unit* target) {
    resizeString(out, 0, false);
    if (out->text != nullptr) std::memcpy(out->text, "", out->length);
    float distance = 0.0f;
    if (const Unit* const own = controlledUnit(); own != nullptr && target != nullptr) {
        const Vec3& from = worldPosition(own);
        const Vec3& to = worldPosition(target);
        const Vec3 gap = {to.x - from.x, to.y - from.y, to.z - from.z};
        distance = game::vector3LengthFloatThreshold(&gap);
    }
    CalledString unit;
    if (distance == 0.0f) return;
    const bool miles = global<uint8_t>(game::kMiles) != 0;
    const float tenths = miles ? static_cast<float>(distance / 185.2) : static_cast<float>(distance / 100.0);
    game::nativeStringAssignCString(&unit, miles ? "globals.mile" : "globals.kilometer");
    const int32_t whole = static_cast<int32_t>(tenths);
    int32_t front = whole / 10, rest = whole - front * 10;
    if (static_cast<float>(tenths - whole) > 0.5) ++rest;
    if (rest == 10) {
        ++front;
        rest = 0;
    }
    const CalledString bar(" |"), point(".");
    CalledString restText, frontText, a, b, c, d;
    const NativeString* const restNumber = numberText(&restText, rest);
    const NativeString* text = joined(numberText(&frontText, front), &a, &point);
    text = joined(text, &b, restNumber);
    text = joined(text, &c, &bar);
    text = joined(text, &d, &unit);
    assignString(out, text);
}

}  // namespace gui::hud_panels
