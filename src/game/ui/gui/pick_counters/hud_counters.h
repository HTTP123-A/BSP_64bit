// hud_counters.h - HUD counters
#pragma once
#include "../gui_common.h"
#include "common.h"
#include "unit_pick.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- HUD counters
struct HudCounter {                  // one score or hit point panel, ACh bytes
    Ptr32<GuiWidget> group;          // +00: everything of the panel
    Ptr32<GuiWidget> frameLeft;      // +04
    Ptr32<GuiWidget> frameMiddle;    // +08
    uint8_t unknown0C[0xC];
    Ptr32<GuiWidget> barFrame;       // +18
    Ptr32<GuiWidget> barLight;       // +1C
    Ptr32<GuiWidget> barDark;        // +20
    uint8_t unknown24[0xC];
    float barWidth;                  // +30
    uint8_t unknown34[0x34];
    float barFullWidth;              // +68
    uint8_t unknown6C[0x39];
    // why the panel is hidden, one byte per reason; the panel comes back when its reason ends
    uint8_t hiddenByManager;         // +A5: command manager panel
    uint8_t hiddenByScreen60;        // +A6
    uint8_t hiddenByScreen58;        // +A7
    uint8_t hiddenA8;                // +A8: probably screen 54 (guess)
    uint8_t hiddenAtEdge;            // +A9: right of the picture
    uint8_t unknownAA[2];
};
static_assert(sizeof(HudCounter) == 0xAC && offsetof(HudCounter, barFrame) == 0x18 && offsetof(HudCounter, barWidth) == 0x30);
static_assert(offsetof(HudCounter, barFullWidth) == 0x68 && offsetof(HudCounter, hiddenByManager) == 0xA5 && offsetof(HudCounter, hiddenAtEdge) == 0xA9);

struct HudCountersScreen {
    uint32_t vtable;
    uint8_t changed;                 // +04 (guess)
    uint8_t unknown05[3];
    Ptr32<GuiWidget> page;           // +08
    Ptr32<HudCounter> unitCounter;   // +0C: hit points of units
    Ptr32<HudCounter> otherCounter;  // +10: clone of it
    PtrArray<HudCounter> scores;     // +14
    PtrArray<HudCounter> shown;      // +20: the counters on the screen in their order
};
static_assert(offsetof(HudCountersScreen, unitCounter) == 0xC && offsetof(HudCountersScreen, scores) == 0x14 && offsetof(HudCountersScreen, shown) == 0x20);

// scales the three bar pictures; barDark gets the length fraction, barLight fraction - lost
inline void __fastcall updateBar(HudCounter* self, int /*edx*/, float fraction, float lost) {
    const float width = self->barWidth > 0.1f ? self->barWidth : 0.1f;
    Vec2 full, part;
    full.x = width / self->barFullWidth;
    full.y = 1.0f;
    setScale(self->barFrame, &full);
    part.x = full.x * fraction;
    part.y = full.y;
    setScale(self->barDark, &part);
    float rest = fraction - lost;
    if (rest < 0.0f) rest = 0.0f;
    else if (rest > 1.0f) rest = 1.0f;
    part.x = rest * full.x;
    setScale(self->barLight, &part);
}

// always read anew: the calls in between may change the list
inline HudCounter* shownCounter(const HudCountersScreen* self, int32_t index) { return self->shown.data[index]; }

// the other screens' "open" byte; the question for screen BCh is a function of the game
inline bool isOpen(const Screen* screen) { return screen->active != 0; }
inline bool managerPanelOpen() { return isOpen(inGame()->managerPanel) || game::supportPanelIsOpen(inGame()->support); }

// hides the counters at the left side while the manager panel covers them
inline void __fastcall hideUnderManagerPanel(HudCountersScreen* self, int /*edx*/) {
    for (int32_t i = 0; i < self->shown.size; ++i) {
        if (!isVisible(shownCounter(self, i)->group)) continue;
        const float panelEdge = wideScreen() ? 0.2f : 0.355f;
        Vec3 scratch;
        if (!(resolvedPosition(shownCounter(self, i)->frameLeft, &scratch)->x <= panelEdge)) continue;
        if (!(resolvedPosition(shownCounter(self, i)->frameLeft, &scratch)->x > -900.0f)) continue;   // moved away (see hideRightOf)
        if (!managerPanelOpen()) continue;
        setVisible(shownCounter(self, i)->group, false);
        shownCounter(self, i)->hiddenByManager = 1;
    }
}

// hides the counters that reach beyond an x position and brings those back that do not any more
inline void hideRightOf(HudCountersScreen* self, float edge, uint8_t HudCounter::*reason) {
    for (int32_t i = 0; i < self->shown.size; ++i) {
        Vec3 scratch;
        float x = resolvedPosition(shownCounter(self, i)->frameMiddle, &scratch)->x;
        if (x < -900.0f) x += 1000.0f;                                                     // such a counter was moved away by 1000 (guess)
        if (x >= edge) {
            setVisible(shownCounter(self, i)->group, false);
            shownCounter(self, i)->*reason = 1;
        } else if (shownCounter(self, i)->*reason != 0) {
            setVisible(shownCounter(self, i)->group, true);
            shownCounter(self, i)->*reason = 0;
        }
    }
}

inline void __fastcall hideUnderScreen58(HudCountersScreen* self, int /*edx*/) {
    hideRightOf(self, wideScreen() ? 0.877f : 0.76f, &HudCounter::hiddenByScreen58);
}

inline void __fastcall restoreHiddenByScreen60(HudCountersScreen* self, int /*edx*/) {
    for (int32_t i = 0; i < self->shown.size; ++i) {
        if (isVisible(shownCounter(self, i)->group) || shownCounter(self, i)->hiddenByScreen60 == 0) continue;
        setVisible(shownCounter(self, i)->group, true);
        shownCounter(self, i)->hiddenByScreen60 = 0;
    }
}

// hides the counters that other HUD screens cover
inline void __fastcall updateOcclusion(HudCountersScreen* self, int /*edx*/) {
    if (isOpen(inGame()->map)) game::hudCountersHideUnderScreen58(self);
    else game::hudCountersRestoreHiddenA7(self);
    if (managerPanelOpen()) game::hudCountersHideUnderManagerPanel(self);
    const CoveringScreen* const screen60 = inGame()->screen60;
    if (screen60->shown != 0 && screen60->coversCounters != 0) game::hudCountersHideAllA6(self);
    else game::hudCountersRestoreHiddenA6(self);
    if (isOpen(inGame()->units)) game::hudCountersHideUnderScreen54(self);
    if (isOpen(inGame()->map)) {
        game::hudCountersHideUnderScreen58(self);
        return;
    }
    game::hudCountersRestoreHiddenA7(self);
    hideRightOf(self, wideScreen() ? 1.052f : 0.936f, &HudCounter::hiddenAtEdge);
}

// session message 23h: a counter for one player of a network game
struct HandleArray {
    Ptr32<uint16_t> data;
    int32_t size, capacity;
};
struct CounterMessage {
    uint32_t vtable;
    uint32_t value04;
    uint8_t unknown08[0x10];
    int32_t counterId;               // +18
    int32_t playerSlot;              // +1C
    int32_t kind;                    // +20: KIND_UNIT_HP, KIND_SCORE
    uint8_t remove;                  // +24
    uint8_t twoValues;               // +25
    uint8_t unknown26[2];
    NativeString textA, textB;       // +28, +30
    uint32_t valueA, valueB;         // +38, +3C
    HandleArray units;               // +40
    NativeString label;              // +4C
};
static_assert(offsetof(CounterMessage, counterId) == 0x18 && offsetof(CounterMessage, kind) == 0x20 && offsetof(CounterMessage, textA) == 0x28);
static_assert(offsetof(CounterMessage, units) == 0x40 && offsetof(CounterMessage, label) == 0x4C && sizeof(CounterMessage) == 0x54);
constexpr int32_t KIND_UNIT_HP = 0, KIND_SCORE = 1;

// the capacity the game's growing arrays ask for when they are full
inline int32_t grownCapacity(int32_t capacity) { return capacity * 2 > 1 ? capacity * 2 : 1; }

// tells a player to show the hit points of some units; frees the label it was given
inline void __stdcall sendDisplayUnitHp(int32_t playerSlot, PtrArray<void>* units, uint32_t labelLength, char* labelText) {
    const NativeString none{};
    CounterMessage message;
    game::sessionMessageConstructBase(&message, 0x23);
    message.value04 = 1;
    message.vtable = game::kHudCountersSendDisplayUnitHPVtable;
    message.textA = none;
    message.textB = none;
    message.units.data = nullptr;
    message.units.size = 0;
    message.units.capacity = 0;
    message.label = none;
    message.twoValues = 0;
    message.remove = 0;
    message.kind = KIND_UNIT_HP;
    message.playerSlot = playerSlot;
    resizeString(&message.label, labelLength, true);
    if (labelLength != 0) std::memcpy(message.label.text, labelText, message.label.length);
    HandleArray& handles = message.units;
    for (int32_t i = 0; i < units->size; ++i) {
        const uint16_t handle = static_cast<Ptr32<Unit>*>(static_cast<void*>(units->data))[i]->id;
        if (handles.size == handles.capacity) game::wordArrayReserve(&handles, grownCapacity(handles.capacity));
        uint16_t* const slot = static_cast<uint16_t*>(handles.data) + handles.size;
        if (slot != nullptr) *slot = handle;
        ++handles.size;
    }
    game::sessionSendToPlayerSlot(&theGame()->session, &message);
    game::sessionMessage35Destroy(&message);
    releaseString(NativeString{labelLength, labelText});
}

inline void tickCounter(HudCounter* counter, float seconds) { game::hudCounterTick(counter, seconds); }

inline void __fastcall updateCounters(HudCountersScreen* self, int /*edx*/, float seconds) {
    tickCounter(self->unitCounter, seconds);
    for (int32_t i = 0; i < self->scores.size; ++i) {
        HudCounter* const counter = static_cast<Ptr32<HudCounter>*>(self->scores.data)[i];
        if (counter != nullptr) tickCounter(counter, seconds);
    }
    tickCounter(self->otherCounter, seconds);
    game::hudCountersUpdateOcclusion(self);
}

// shows the hit points of a list of units; frees the label it was given
inline void __fastcall showUnitHp(HudCountersScreen* self, int /*edx*/, PtrArray<void>* units, uint32_t labelLength, char* labelText) {
    self->changed = 1;
    if (!isVisible(self->unitCounter->group)) {
        const HudCounter* const counter = self->unitCounter;
        const bool onlyCovered = counter->hiddenByScreen60 != 0 || counter->hiddenByManager != 0 || counter->hiddenA8 != 0
            || counter->hiddenByScreen58 != 0 || counter->hiddenAtEdge != 0;
        if (!onlyCovered) game::tmplPtrArrayPushBack(&self->shown, &self->unitCounter);
    }
    NativeString label{};                                                                  // the callee frees it
    resizeString(&label, labelLength, true);
    if (labelLength != 0) std::memcpy(label.text, labelText, label.length);
    game::hudCounterLayoutScore(self->unitCounter, units, label.length, static_cast<char*>(label.text));
    game::hudCountersRelayout(self);
    releaseString(NativeString{labelLength, labelText});
}

// memory for a counter, filled with 0 (the game's operator new never answers 0)
inline HudCounter* newCounter() {
    HudCounter* const counter = game::allocateArray<HudCounter*>(static_cast<uint32_t>(sizeof(HudCounter)));
    std::memset(static_cast<void*>(counter), 0, sizeof(HudCounter));
    return counter;
}

// loads the page "GUI_counters" and makes the two fixed counters
inline void __fastcall registerCounters(HudCountersScreen* self, int /*edx*/) {
    game::frontEndScreenRegister(self);
    {
        const TempString name("GUI_counters");
        self->page = loadPage(guiManager(), &name);
    }
    // in the order of the widgets at the start of HudCounter
    const Ptr32<const char> widgetNames[12] = {
        "New_Group",
        "Keret_L_Icon",
        "Keret_M_Icon",
        "Keret_R_Icon",
        "flag_A_Icon",
        "flag_B_Icon",
        "Text_A_Text",
        "Text_B_Text",
        "hp_alap_Icon",
        "Hp_light_Icon",
        "Hp_dark_Icon",
        "BG_FrameBox",
    };
    HudCounter* const unitCounter = newCounter();
    self->unitCounter = game::hudCounterEntryConstruct<HudCounter*>(unitCounter, static_cast<GuiWidget*>(self->page), &widgetNames[0]);
    HudCounter* const clone = newCounter();
    self->otherCounter = game::hudCounterEntryConstructClone<HudCounter*>(clone, static_cast<HudCounter*>(self->unitCounter));
}

// carries out a received counter message
inline void __fastcall applyCounterMessage(HudCountersScreen* self, int /*edx*/, const CounterMessage* message) {
    if (message->kind == KIND_SCORE) {
        if (message->remove != 0) {
            game::hudCountersScreenRemoveEntryWidget(self, message->counterId);
            return;
        }
        const bool twoValues = message->twoValues != 0;
        const uint32_t valueA = message->valueA, valueB = message->valueB;
        NativeString textA, textB;                                                         // copies; the callee frees them
        game::nativeStringCopyConstruct<void>(&textB, &message->textB);
        game::nativeStringCopyConstruct<void>(&textA, &message->textA);
        if (twoValues) game::hudCountersShowScorePair(self, message->counterId, textA, textB, valueA, valueB);
        else game::hudCountersShowScore(self, message->counterId, textA, textB);
        return;
    }
    if (message->kind != KIND_UNIT_HP) return;
    if (message->remove != 0) {
        game::hudCountersRemoveCounterA(self);
        return;
    }
    PtrArray<void> units;
    units.data = nullptr;
    units.size = 0;
    units.capacity = 0;
    for (int32_t i = 0; i < message->units.size; ++i) {
        void* const unit = entityOfHandle(static_cast<uint16_t*>(message->units.data)[i]);
        if (unit == nullptr) continue;                                                     // dead since the message was made
        if (units.size == units.capacity) game::tmplPtrArrayReserve(&units, grownCapacity(units.capacity));
        Ptr32<void>* const slot = static_cast<Ptr32<void>*>(units.data) + units.size;
        if (slot != nullptr) *slot = unit;
        ++units.size;
    }
    if (units.size == 0) { game::freeArray(static_cast<Ptr32<void>*>(units.data)); return; }   // the counter takes the name and the picture of the first one
    NativeString label{};                                                                  // the callee frees it
    assignString(&label, &message->label);
    game::hudCountersShowUnitHP(self, &units, label);
    game::tmplPtrArrayResize(&units, 0);
    game::freeArray(static_cast<Ptr32<void>*>(units.data));
}

}  // namespace gui::pick_counters
