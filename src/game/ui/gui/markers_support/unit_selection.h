// unit_selection.h - the HUD's root screen: which unit is selected / controlled
#pragma once
#include "../gui_common.h"
#include "markers.h"

namespace gui::markers_support {

// ---------------------------------------------------------------- the HUD's root screen: which unit is selected / controlled
// which unit of the two lists is selected; the game copies it as one 32-bit value
struct Selection {
    uint8_t inFormation;         // 0 = index into units, else into formation
    uint8_t unknown01;
    int16_t index;               // -1 = none
};
static_assert(sizeof(Selection) == 4);

struct InGameHudRootScreen {
    uint8_t unknown00[8];
    uint8_t listener[0x14];      // +08: told about events of the controlled unit
    uint32_t value1C;            // cleared when the controlled unit changes
    uint8_t unknown20[4];
    int32_t gameMode;            // +24
    uint32_t children28, children2C;
    uint8_t unknown30[0xC];
    Ptr32<GuiWidget> widget3C;
    uint8_t unknown40[0x1C];
    Ptr32<GuiWidget> widget5C, widget60;
    uint8_t unknown64[0x28];
    UnitVector units;            // +8C: units the player can take, one per formation
    UnitVector formation;        // +9C: the members of the controlled unit's formation
    uint8_t unknownAC[0x14];
    uint8_t selectionChanged;    // +C0
    uint8_t unknownC1;
    Selection selection;         // +C2
    uint8_t unknownC6[0x22];
    uint8_t previousMember, nextMember, nextUnit, previousUnit;   // +E8 .. +EB: keys pressed in this frame
    uint8_t unknownEC[8];
    uint32_t valueF4;
    uint32_t childrenF8;
};
static_assert(offsetof(InGameHudRootScreen, listener) == 8 && offsetof(InGameHudRootScreen, value1C) == 0x1C && offsetof(InGameHudRootScreen, gameMode) == 0x24);
static_assert(offsetof(InGameHudRootScreen, widget3C) == 0x3C && offsetof(InGameHudRootScreen, widget5C) == 0x5C && offsetof(InGameHudRootScreen, units) == 0x8C);
static_assert(offsetof(InGameHudRootScreen, formation) == 0x9C && offsetof(InGameHudRootScreen, selectionChanged) == 0xC0 && offsetof(InGameHudRootScreen, selection) == 0xC2);
static_assert(offsetof(InGameHudRootScreen, previousMember) == 0xE8 && offsetof(InGameHudRootScreen, valueF4) == 0xF4 && offsetof(InGameHudRootScreen, childrenF8) == 0xF8);

inline void selectNothing(InGameHudRootScreen* self) {
    self->selection.index = -1;
    self->selection.inFormation = 0;
}
inline void selectFirstUnit(InGameHudRootScreen* self) {
    self->selection.index = 0;
    self->selection.inFormation = 0;
}
// an index of -1 is a huge number here, as in the game
inline bool insideList(const UnitVector& list, int16_t index) { return static_cast<uint32_t>(static_cast<int32_t>(index)) < list.size(); }
inline Unit* selectedUnit(const InGameHudRootScreen* self) { return game::inGameHudRootScreenGetSelectedListUnit<Unit*>(self); }
inline Selection findPrimarySelection(const InGameHudRootScreen* self, const Unit* unit) {                          // FindPrimaryUnitSelection: in units
    Selection scratch;
    return *game::inGameHudRootScreenFindPrimaryUnitSelection<const Selection*>(self, &scratch, unit);
}

// gives the player another unit, or none when it cannot be taken
inline void __fastcall setControlledUnit(InGameHudRootScreen* self, int /*edx*/, Unit* unit) {
    if (controlledUnit() != nullptr && isKind(controlledUnit(), 6)) {
        game::unitBroadcastControlledPartFlag(controlledUnit(), 0);
        game::unitAimTurningGunsToRest(controlledUnit());
    }
    self->value1C = 0;
    if (!isSelectable(unit)) unit = nullptr;
    else if (unit != nullptr && isKind(unit, 1) && !vcall<bool, 0x124>(unit)) unit = nullptr;

    if (controlledUnit() == unit) game::gameSetControlledUnit(unit);
    if (controlledUnit() != nullptr) {
        unregisterObserver(controlledUnit(), self->listener);
        if (isKind(controlledUnit(), 5)) game::unitBroadcastControlledAudioFlag(controlledUnit(), 0);
    }
    game::gameSetControlledUnit(unit);
    if (controlledUnit() != nullptr) {
        registerObserver(controlledUnit(), self->listener);
        if (isKind(controlledUnit(), 5)) game::unitBroadcastControlledAudioFlag(controlledUnit(), 1);
    }
}

// keeps the selection inside its list; a unit that cannot be taken is left for the first one
inline void __fastcall clampSelection(InGameHudRootScreen* self) {
    Selection& selection = self->selection;
    if (self->units.size() != 0) {
        if (selection.index == -1) selectFirstUnit(self);
        if (!insideList(selection.inFormation != 0 ? self->formation : self->units, selection.index)) selectFirstUnit(self);
    }
    const Unit* const unit = selectedUnit(self);
    if (unit != nullptr) {
        if (selection.index == -1 || isSelectable(unit)) return;
        if (self->units.size() > 1) return selectFirstUnit(self);
    }
    selectNothing(self);
}

// event 1 of the controlled unit = take `next` instead
inline void __fastcall controlledUnitEvent(void* listener, int /*edx*/, Unit* sender, int32_t event, Unit* next) {
    if (event != 1 || sender != controlledUnit()) return;
    auto* const self = reinterpret_cast<InGameHudRootScreen*>(static_cast<uint8_t*>(listener) - offsetof(InGameHudRootScreen, listener));
    if (isSelectable(next)) game::inGameHudRootSetControlledUnit(self, next);
    else selectNothing(self);
}

// the keys next / previous unit and next / previous member of the formation
inline void __fastcall pollUnitSelection(InGameHudRootScreen* self, int /*edx*/, float /*dt*/) {
    const auto pressed = [](int32_t action) { return game::inputActionWasPressedThisFrame<uint8_t>(theGame(), action); };
    self->previousUnit = pressed(0x8D);
    self->nextUnit = pressed(0x8C);
    self->previousMember = pressed(0x8E);
    self->nextMember = pressed(0x8F);
    if (game::inGameInterfaceIsBaseScreenActive(inGame()) && inGame()->units->shown == 0 && controlledUnit() != nullptr) {
        self->previousMember = 0;
        self->nextMember = 0;
        self->nextUnit = 0;
        self->previousUnit = 0;
    }

    Selection& selection = self->selection;
    const bool canChangeUnit = self->units.size() > 1 || (controlledUnit() != nullptr && !vcall<bool, 0x124>(controlledUnit()));
    if (canChangeUnit && (self->nextUnit != 0 || self->previousUnit != 0)) {
        const bool forward = self->nextUnit != 0;
        if (selection.inFormation != 0) selection = findPrimarySelection(self, selectedUnit(self));
        if (forward) {
            selection.index += 1;
            if (!insideList(self->units, selection.index)) selection.index = 0;
        } else {
            selection.index -= 1;
            if (selection.index == -1) selection.index = static_cast<int16_t>(self->units.size() - 1);
        }
        selection.inFormation = 0;
        self->selectionChanged = 1;
    }

    if (self->formation.size() <= 1 || self->selectionChanged != 0) return;
    if (self->nextMember != 0) {
        if (selection.inFormation == 0) {
            selection.index = 1;
        } else {
            selection.index += 1;
            if (!insideList(self->formation, selection.index)) selection.index = 0;
        }
    } else if (self->previousMember != 0) {
        bool toLast = selection.inFormation == 0;
        if (!toLast) {
            selection.index -= 1;
            toLast = selection.index == -1;
        }
        if (toLast) selection.index = static_cast<int16_t>(game::formationSize(&self->formation) - 1);
    } else {
        return;
    }
    if (selection.index == 0) {                                 // the leader is in the list of units
        selection = findPrimarySelection(self, *game::formationUnitAt<const Ptr32<Unit>*>(&self->formation, 0));     // operator[]
        self->selectionChanged = 1;
        return;
    }
    selection.inFormation = 1;
    self->selectionChanged = 1;
}

inline void __fastcall collectChildren(InGameHudRootScreen* self, int /*edx*/, void* collector) {
    game::collectChildren(collector, &self->children28);
    game::collectChildren(collector, &self->children2C);
    game::collectChildren(collector, &self->childrenF8);
}

// std::vector::erase(begin, end) as the library gets it: two iterators of (vector, element)
inline void eraseAll(UnitVector& list) {
    uint32_t next[2];
    const uint32_t last = addressOf(list.last);
    game::moveUnitListRange(&list, &next[0], &list, addressOf(list.first), &list, last);
}
inline void pushBack(UnitVector& list, const Ptr32<Unit>* unit) { game::unitVectorPushBack(&list, unit); }

// both unit lists from the game's units; the selection follows the controlled unit
inline void __fastcall rebuildUnitLists(InGameHudRootScreen* self) {
    const Unit* const controlled = controlledUnit();
    Selection& selection = self->selection;
    bool followControlled = false;                              // the selection may have to be found again
    if (controlled != nullptr) {
        if (selection.inFormation != 0 && !isFormationFollower(controlled)) followControlled = true;
        else if (selection.inFormation == 0) followControlled = isFormationFollower(controlled) && self->formation.size() > 1;
    }
    eraseAll(self->units);
    eraseAll(self->formation);

    // units: everyone the player can take, but not the followers of a leader he can take
    for (const EntityNode* node = theGame()->units; node != nullptr; node = node->next) {
        const Ptr32<Unit> unit = node->unit;
        if (!isSelectable(unit)) continue;
        if (isFormationFollower(unit) && (formationLeader(unit) == nullptr || isSelectable(formationLeader(unit)))) continue;
        pushBack(self->units, &unit);
    }

    // formation: the leader of the controlled unit, then the other members
    Unit* const leader = controlled != nullptr ? formationLeader(controlled) : nullptr;
    if (leader != nullptr) {
        const int32_t slot = theGame()->localPlayer;
        const auto mayTake = [slot](const Unit* unit) { return unit->ownerSlot == 9 || unit->ownerSlot == slot; };
        const UnitGroup* const group = groupOf(leader);
        Ptr32<Unit> unit = leader;
        if (mayTake(leader)) pushBack(self->formation, &unit);
        const int32_t count = group->memberCount;
        for (int32_t i = 0; i < count; ++i) {
            unit = game::unitGroupMemberAt<Unit*>(group, i);
            if (unit != nullptr && unit != leader && mayTake(unit)) pushBack(self->formation, &unit);
        }
    }

    if (followControlled) {
        const UnitVector& list = selection.inFormation != 0 ? self->formation : self->units;
        const Unit* selected = nullptr;
        if (selection.index != -1 && insideList(list, selection.index)) selected = list.first[selection.index];
        if (controlledUnit() == selected) {
            Selection scratch;
            selection = *game::inGameHudRootScreenFindUnitSelection<const Selection*>(self, &scratch, controlled);   // FindUnitSelection: in both lists
            if (selection.index == -1) selection = findPrimarySelection(self, controlled);
        }
    }
    game::inGameHudRootScreenClampSelection(self);
    if (self->selectionChanged != 0) game::inGameHudRootForceSelectUnit(self);
}

inline void __fastcall enterRootScreen(InGameHudRootScreen* self) {
    setAlpha(self->widget3C, 0.0f);
    setAlpha(self->widget5C, 0.0f);
    setAlpha(self->widget60, 0.0f);
    self->gameMode = game::gameGetEffectiveGameMode<int32_t>(theGame());
    game::inGameHudRootScreenRebuildUnitLists(self);
    self->valueF4 = 0;
}

}  // namespace gui::markers_support
