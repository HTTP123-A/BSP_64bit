// markers.h - markers on units and targets
#pragma once
#include "../gui_common.h"

namespace gui::markers_support {

// ---------------------------------------------------------------- the game's objects

// ---------------------------------------------------------------- game functions used more than once
inline bool isBelowAltitudeThird(const Entity* entity) { return game::entityIsBelowAltitudeThird(entity); }
inline bool projectAndClip(const Vec3* world, Vec3* screen) { return game::hudMarkerProjectAndClip(world, screen); }
inline bool isSelectable(const Unit* unit) { return game::unitIsSelectableForControl(unit, static_cast<uint32_t>(theGame()->localPlayer), 1); }
inline bool isFormationFollower(const Unit* unit) { return game::unitIsFormationFollower(unit); }
inline Unit* formationLeader(const Unit* unit) { return game::unitFormationLeader<Unit*>(unit); }
inline void sendRoleTransfer(const Unit* unit, int32_t roles, int32_t take) { game::unitInstanceSendRoleTransfer(unit, roles, take); }
inline void registerObserver(const Unit* unit, void* listener) { game::observerRegisterPair(unit, listener); }
inline void unregisterObserver(const Unit* unit, void* listener) { game::observerUnregisterPair<void>(unit, listener); }

// ---------------------------------------------------------------- markers
// the widgets of one unit marker (84h bytes)
struct UnitMarkerWidgets {
    uint32_t unknown00;
    uint8_t flag04;
};
struct InGameHudMarkers {
    uint8_t unknown00[0x1C];
    Ptr32<Unit> unit1C;                                 // its marker gets the first flag
    Ptr32<Unit> unit20;                                 // its marker gets the third flag
    Ptr32<Unit> ownUnit;                                // +24
    uint8_t unknown28[0xC];
    UnitVector markedUnits;                             // +34
    uint8_t unknown44[8];
    Vector<Ptr32<UnitMarkerWidgets>> widgets;           // +4C: a pool; the first usedWidgets are shown in this frame
    uint8_t unknown5C[0x20];
    uint32_t usedWidgets;                               // +7C
    uint8_t unknown80[0xC];
    uint32_t page;                                      // +8C: given to the constructors of the markers
    Vector<Ptr32<LeadMarker>> leadMarkers;              // +90: the same for lead markers
    uint32_t usedLeadMarkers;                           // +A0
    uint8_t keyedUnits[4];                              // +A4: a set or map of the library
};
static_assert(offsetof(InGameHudMarkers, unit1C) == 0x1C && offsetof(InGameHudMarkers, ownUnit) == 0x24 && offsetof(InGameHudMarkers, markedUnits) == 0x34);
static_assert(offsetof(InGameHudMarkers, widgets) == 0x4C && offsetof(InGameHudMarkers, usedWidgets) == 0x7C && offsetof(InGameHudMarkers, page) == 0x8C);
static_assert(offsetof(InGameHudMarkers, leadMarkers) == 0x90 && offsetof(InGameHudMarkers, usedLeadMarkers) == 0xA0 && offsetof(InGameHudMarkers, keyedUnits) == 0xA4);

// the next free marker of the pool, made when all are used
inline UnitMarkerWidgets* __fastcall acquireMarkerWidgets(InGameHudMarkers* self, int /*edx*/, uint32_t flag) {
    if (self->usedWidgets == self->widgets.size()) {
        void* const memory = allocate(0x84);
        Ptr32<UnitMarkerWidgets> made = nullptr;
        if (memory != nullptr) made = game::hudUnitMarkerWidgetsConstruct(memory, self->page);
        game::markerWidgetsPushBack(&self->widgets, &made);
    }
    UnitMarkerWidgets* const marker = self->widgets.first[self->usedWidgets];
    marker->flag04 = static_cast<uint8_t>(flag);
    self->usedWidgets += 1;
    return marker;
}

// shows where the own gun has to aim to hit an enemy in range; fades out when that point is close to the target
inline void __fastcall updateLeadMarker(InGameHudMarkers* self, int /*edx*/, Unit* target) {
    if (self->ownUnit == nullptr || !isKind(self->ownUnit, 0xF)) return;
    const int32_t slot = self->ownUnit->partySlot;
    if (slot != 8 && !game::partySlotIsAiHeldPlain(slot)) return;
    if (self->ownUnit->side == target->side || target->side == 2) return;
    if (global<uint8_t>(game::kShowLeadMarkers) == 0 || theGame()->viewer == nullptr) return;

    const Vec3* const ownPosition = game::entityPoseGetWorldPositionRefreshed(self->ownUnit);
    Vec3 difference;
    const Vec3* const toTarget = game::vector3fSubtractTo(ownPosition, &difference, game::entityPoseGetWorldPositionRefreshed(target));
    const float distanceSquared = game::vector3fLengthSquared(toTarget);
    const auto ownGun = [self] { return static_cast<const Unit*>(static_cast<const Unit*>(self->ownUnit)); };
    if (distanceSquared > ownGun()->rangeSquared) return;

    Vec3 ownVelocity, aimPoint, aimOnScreen;
    float flightTime;
    const void* const velocity = vcall<const void*, 0x34>(ownGun(), &ownVelocity);
    game::gunBotInterceptSolution(ownPosition, target, ownGun()->shellSpeed, velocity, &aimPoint, &flightTime);
    if (!projectAndClip(&aimPoint, &aimOnScreen)) return;

    if (self->usedLeadMarkers <= game::leadMarkerCount(&self->leadMarkers)) {    // size(); <= as in the game: it makes a new marker every time
        void* const memory = allocate(8);
        Ptr32<LeadMarker> made = nullptr;
        if (memory != nullptr) made = game::hudBefogoMarkerConstruct<LeadMarker*>(memory, self->page);
        game::leadMarkersPushBack(&self->leadMarkers, &made);
    }
    const LeadMarker* const marker = *game::leadMarkerAt<const Ptr32<LeadMarker>*>(&self->leadMarkers, self->usedLeadMarkers);   // operator[]
    self->usedLeadMarkers += 1;
    setLocalXY(marker->widget, aimOnScreen.x, aimOnScreen.y);

    float alpha = 0.0f;
    Vec3 targetOnScreen;
    if (projectAndClip(game::entityPoseGetWorldPositionRefreshed(target), &targetOnScreen)) {
        const Vec3 gap = {aimOnScreen.x - targetOnScreen.x, aimOnScreen.y - targetOnScreen.y, 0.0f};
        const float gapSquared = game::vector3fLengthSquared(&gap);
        const double fullGap = 0.0026041666666666665;          // from this squared distance on the marker is opaque
        alpha = fullGap > gapSquared ? static_cast<float>(gapSquared / fullGap) : 1.0f;
    }
    setAlpha(marker->widget, alpha);
}

// the world position a marker stands at: a unit of kind 8 that is low is marked at the surface while the camera is above the water
template <class CameraHeight> inline Vec3 markedPosition(const Unit* unit, CameraHeight cameraHeight) {
    refreshWorldPose(unit);
    Vec3 position = unit->worldPosition;
    if (isKind(unit, 8) && isBelowAltitudeThird(unit) && cameraHeight() > 0.0f) position.y = 0.0f;
    return position;
}

// a box marker around the projected bounds of a unit
inline void __fastcall addUnitPartMarkers(InGameHudMarkers* self, int /*edx*/, Unit* unit) {
    const Entity* const ancestor = game::entityAncestor<const Entity*>(unit, 1);
    if (ancestor != nullptr && isKind(ancestor, 6) && static_cast<const uint8_t*>(game::unitInstanceGetPartsObject(ancestor))[0x14] == 1) return;
    if (unit == nullptr || !isActive(unit)) return;

    const UnitMarkerWidgets* const marker = game::inGameHudMarkersAcquireMarkerWidgets(self, 0);
    const Vec3 position = markedPosition(unit, [] { return game::entityPoseGetWorldPositionRefreshed(theGame()->viewer)->y; });
    float left, top, right, bottom;
    game::inGameHudMarkersProjectPartBounds(self, position, unit, &left, &top, &right, &bottom);

    NativeString label;
    game::nativeStringAssign<void*>(&label, "");
    const Vec2 corners[4] = {{left, top}, {left, bottom}, {right, bottom}, {right, top}};
    const uint32_t value = vcall<uint32_t, 0x10>(unit);
    game::hudMarkerEmitBoxMarker(marker, &corners[0], 3, 0, 1, value, 0, label, 0.0f, corners[0], corners[1], 0);   // which gives the string back
}

// a marker for every member of a composite unit
inline void __fastcall addSubUnitMarkers(InGameHudMarkers* self, int /*edx*/, Unit* unit, uint32_t isUnit1C, uint32_t ownSide, uint32_t isUnit20, int32_t mode) {
    UnitVector& members = unit->members;
    for (uint32_t i = 0; i < game::memberCount(&members); ++i) {             // size()
        const Unit* const member = members.first[i];
        if (member != nullptr) game::inGameHudMarkersBuildUnitMarker(self, member, isUnit1C, ownSide, isUnit20, static_cast<int32_t>(mode != 0), 2);
    }
}

// remembers the unit as marked and adds the markers its kind needs
inline void __fastcall addUnitMarker(InGameHudMarkers* self, int /*edx*/, Unit* unitArgument, uint32_t option, int32_t arg3, int32_t arg4) {
    const Unit* const unit = unitArgument;
    if (unit == nullptr) return;
    if (isKind(unit, 6) && static_cast<const uint8_t*>(game::unitInstanceGetPartsObject(unit))[0x14] == 1) return;
    if (isKind(unit, 0x46) || isKind(unit, 0x45)) return;
    if (game::inGameHudMarkersContainsMarkedUnit(self, unit)) return;
    Ptr32<Unit> marked = unitArgument;
    game::pointerVectorPushBack(&self->markedUnits, &marked);

    const bool isOption = static_cast<uint8_t>(option) != 0;
    const int32_t isUnit1C = unit == self->unit1C;
    const int32_t isUnit20 = unit == self->unit20;
    int32_t ownSide = unit->side == localSide();
    const bool inGreyArrows = game::szurkeNyilContainsUnit(ptr<void>(theGame()->objectives[theGame()->localPlayer]), unit);
    if (inGreyArrows && !isOption) ownSide = 0;
    if (!game::unitInstanceIsAliveAndVisible(unit)) return;

    // kind 1Bh is one marker only when the object it stands for (slot 140h) is of kind 45h or 46h
    const auto content = [unit] { return vcall<const Entity*, 0x140>(unit); };
    if (isKind(unit, 0x18)) {
        game::inGameHudMarkersAddSquadronMemberMarkers(self, unit, isUnit1C, ownSide, isUnit20, 2);
    } else if (isKind(unit, 0x1A)) {
        game::inGameHudMarkersAddSubUnitMarkers(self, unit, isUnit1C, ownSide, isUnit20, 2);
    } else if (isKind(unit, 0x1B) && (isKind(content(), 0x45) || isKind(content(), 0x46))) {
        game::inGameHudMarkersBuildUnitMarker(self, unit, isUnit1C, ownSide, isUnit20, 1, 2);
    } else if (isKind(unit, 0x1C)) {
        game::inGameHudMarkersAddKind1CMarker(self, unit, isUnit1C, ownSide, static_cast<int32_t>(isUnit20 != 0 || isOption));
    } else if (isKind(unit, 5)) {
        game::inGameHudMarkersBuildUnitMarker(self, unit, isUnit1C, ownSide, isUnit20, arg3, arg4);
    } else if (isKind(unit, 1)) {
        const uint32_t key = addressOf(content());
        struct { uint32_t set, node; uint8_t isNew, unused[3]; } inserted;              // pair<iterator, bool>: the game writes all of it
        game::keyedUnitsInsert(self->keyedUnits, &inserted.set, &key);
    }
    if ((isKind(unit, 0x1E) || isKind(unit, 0x1F)) && localSide() != unit->side) game::inGameHudMarkersAddUnitPartMarkers(self, unit);
}

// marks a unit that is on the screen, detected and not hidden behind something
inline void __fastcall addGroupMemberMarker(InGameHudMarkers* self, int /*edx*/, Unit* unit, int32_t arg3) {
    if (game::inGameHudMarkersContainsMarkedUnit(self, unit)) return;
    const Vec3 position = markedPosition(unit, [] {
        const Entity* const camera = theGame()->viewer;
        refreshWorldPose(camera);
        return camera->worldPosition.y;
    });
    Vec3 onScreen;
    if (!projectAndClip(&position, &onScreen)) return;
    if (!game::unitSensorsDetectUnit(self->ownUnit, unit, 5)) return;
    if (!game::hudUnitPickUnitInLineOfSight(inGame()->unitPick, unit)) return;
    game::inGameHudMarkersAddUnitMarker(self, unit, 0, arg3, 0);
}

}  // namespace gui::markers_support
