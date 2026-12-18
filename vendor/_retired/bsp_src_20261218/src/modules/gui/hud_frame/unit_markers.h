// unit_markers.h - markers on the HUD
#pragma once
#include "../gui_common.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- markers on the HUD

struct CommandMarker {                   // five widgets
    uint32_t unknown00;
    Ptr32<GuiWidget> widgets[5];         // +04
};
struct InGameHudMarkers {
    uint8_t unknown00[0x1C];
    Ptr32<Unit> target;                  // +1C: of the controlled unit
    Ptr32<Unit> groupTarget;             // +20
    Ptr32<Unit> ownUnit;                 // +24
    uint8_t hidden;                      // +28
    uint8_t unknown29[0xB];
    Vector<Ptr32<Unit>> markedUnits;     // +34: units that have a marker already in this frame
    Vec2 aim;                            // +44: part of the viewport
    Vector<Ptr32<void>> unitMarkers;     // +4C: pools; the first used... of each are shown in this frame
    Vector<Ptr32<CommandMarker>> commandMarkers;   // +5C
    Vector<Ptr32<LeadMarker>> leadMarkers;         // +6C
    uint32_t usedUnitMarkers;            // +7C
    uint32_t usedCommandMarkers;         // +80
    uint32_t usedLeadMarkers;            // +84
    uint8_t unknown88[8];
    Vector<Ptr32<uint32_t>> objectiveMarkers;      // +90: objects with a virtual destructor
    uint32_t usedObjectiveMarkers;       // +A0
    uint8_t callout[4];                  // +A4
};
static_assert(offsetof(InGameHudMarkers, target) == 0x1C && offsetof(InGameHudMarkers, hidden) == 0x28);
static_assert(offsetof(InGameHudMarkers, markedUnits) == 0x34 && offsetof(InGameHudMarkers, aim) == 0x44);
static_assert(offsetof(InGameHudMarkers, unitMarkers) == 0x4C && offsetof(InGameHudMarkers, commandMarkers) == 0x5C && offsetof(InGameHudMarkers, leadMarkers) == 0x6C);
static_assert(offsetof(InGameHudMarkers, usedUnitMarkers) == 0x7C && offsetof(InGameHudMarkers, objectiveMarkers) == 0x90);
static_assert(offsetof(InGameHudMarkers, usedObjectiveMarkers) == 0xA0);
static_assert(offsetof(InGameHudMarkers, callout) == 0xA4);

// hides the markers this frame did not use, deletes the objective markers left over, starts counting anew
inline void __fastcall resetMarkerPools(InGameHudMarkers* self, int /*edx*/) {
    for (uint32_t i = self->usedUnitMarkers; i < self->unitMarkers.size(); ++i) game::hudMarkerEntryHideAllWidgets(self->unitMarkers.first[i]);
    for (uint32_t i = self->usedCommandMarkers; i < self->commandMarkers.size(); ++i) {
        const CommandMarker* const marker = self->commandMarkers.first[i];
        constexpr int32_t order[5] = {0, 1, 2, 4, 3};
        for (const int32_t k : order) setVisible(marker->widgets[k], 0);
    }
    for (uint32_t i = self->usedLeadMarkers; i < self->leadMarkers.size(); ++i) setVisible(self->leadMarkers.first[i]->widget, 0);
    for (uint32_t i = self->usedObjectiveMarkers; i < self->objectiveMarkers.size(); ++i) {
        Ptr32<uint32_t>* const marker = &self->objectiveMarkers.first[i];
        if (*marker == nullptr) continue;
        vcall<void, 0>(*marker, 1);
        *marker = nullptr;
    }
    game::resizeObjectiveMarkers(&self->objectiveMarkers, self->usedObjectiveMarkers, 0);
    self->usedUnitMarkers = 0;
    self->usedCommandMarkers = 0;
    self->usedLeadMarkers = 0;
}

struct Viewport {
    uint8_t unknown00[0x10];
    int32_t width, height;
};
static_assert(offsetof(Viewport, width) == 0x10);

// the objectives of one player: a ring of nodes (next, prev, value) behind a head; the parts of an objective in the same way
struct RingNode {
    Ptr32<RingNode> next, prev;
    Ptr32<void> value;
};
struct Ring {
    uint32_t proxy;
    Ptr32<RingNode> head;
};
struct Objective {
    uint8_t unknown00[0x20];
    Ring parts;
};
static_assert(offsetof(Objective, parts) == 0x20);
struct ObjectivePart { Ptr32<Unit> unit; };
struct Contact {
    uint32_t unknown00;
    Ptr32<Unit> unit;
};
struct ContactNode {
    uint32_t unknown00;
    Ptr32<ContactNode> next;
    Ptr32<Contact> contact;
};
struct ReconSlot {
    uint8_t unknown000[0xDE8];
    Ptr32<ContactNode> contacts;         // +DE8
};
static_assert(offsetof(ReconSlot, contacts) == 0xDE8);

inline bool detectsUnit(const Unit* observer, const Unit* seen) { return game::unitSensorsDetectUnit(observer, seen, 5); }
inline bool inLineOfSight(const Unit* unit) { return game::hudUnitPickUnitInLineOfSight(inGame()->unitPick, unit); }
inline void addUnitMarker(InGameHudMarkers* self, const Unit* unit, int32_t picked, int32_t argument2, int32_t style) {
    game::inGameHudMarkersAddUnitMarker(self, unit, picked, argument2, style);
}
inline void addGroupMarker(InGameHudMarkers* self, const Unit* unit, int32_t member) { game::inGameHudMarkersAddGroupMemberMarker(self, unit, member); }
inline void remember(InGameHudMarkers* self, Unit* unit) { game::pointerVectorPushBack(&self->markedUnits, &unit); }

// edges of the marker area around the middle of the screen (0.4925 of the visible extent to each side), kept twice
inline void updateMarkerArea() {
    Vec2 extent;
    game::guiGetAspectExtent(&extent);
    const float x = static_cast<float>(extent.x * 0.4925f), y = static_cast<float>(extent.y * 0.4925f);
    global<float>(game::kLeftEdgeX) = global<float>(game::kLeftLimitX) = static_cast<float>(0.5 - x);
    global<float>(game::kRightEdgeX) = global<float>(game::kRightLimitX) = static_cast<float>(x + 0.5);
    global<float>(game::kLowestY) = static_cast<float>(0.5 - y);
    global<float>(game::kHighestY) = static_cast<float>(0.5 + y);
}

// units of a special list whose range reaches the controlled unit
inline void markUnitsInRange(InGameHudMarkers* self) {
    if (controlledUnit() == nullptr) return;
    for (const EntityNode* node = theGame()->world->rangeMarkedUnits; node != nullptr; node = node->next) {
        Unit* const unit = node->unit;
        refreshWorldPose(unit);
        const Unit* const own = controlledUnit();
        refreshWorldPose(own);
        const Vec3 *const a = &own->worldPosition, *const b = &unit->worldPosition;
        const float dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z, range = static_cast<float>(unit->markerRange);
        if (range * range > dx * dx + dy * dy + dz * dz) {
            addUnitMarker(self, unit, 0, 0, 2);
            remember(self, unit);
        }
    }
}

// the point of the sea under the aim, for the rest of the interface
inline void updateAimedPoint(const InGameHudMarkers* self) {
    const Viewport* const view = game::cameraGetViewport(theGame()->cameraNode);
    const int32_t width = view->width, height = view->height;
    Vec3 point;
    float unused[3];
    const uint8_t hit = game::cameraPickWorldPointOnHorizontalPlane(theGame()->cameraNode, &point, static_cast<float>(static_cast<double>(self->aim.x) * width),
        static_cast<float>(static_cast<double>(self->aim.y) * height), 0.0f, &unused[0]);
    if (hit != 0) inGame()->aimedPoint = point;
    inGame()->aimedPointValid = hit != 0 ? 1 : 0;
}

inline const Ring* localObjectives() { return game::localObjectives(ptr<void>(theGame()->objectives[theGame()->localPlayer])); }

// a marker for every shown part of the active objectives, but not for units of the player
inline void markObjectives(InGameHudMarkers* self) {
    for (const RingNode* node = localObjectives()->head->next; node != localObjectives()->head; node = node->next) {
        Objective* const objective = static_cast<Objective*>(static_cast<void*>(node->value));
        if (!game::objectiveIsShownInHud(objective) || !game::objectiveIsActive(objective)) continue;
        for (const RingNode* at = objective->parts.head->next; at != objective->parts.head; at = at->next) {
            const ObjectivePart* const part = static_cast<const ObjectivePart*>(static_cast<void*>(at->value));
            if (!game::objectiveEntryIsRevealedToLocalSide(part)) continue;
            if (part->unit != nullptr) {
                const uint32_t id = vcall<uint32_t, 0x140>(part->unit);
                if (game::unitIsLocalPlayerUnit(inGame()->screen40, id)) continue;
            }
            Vec3 place;
            game::objectiveEntryGetPosition(part, &place);
            game::inGameHudMarkersAddObjectiveMarker(self, place.x, place.y, place.z, objective, part);
            remember(self, part->unit);
        }
    }
}

// multiplayer: should another player's unit get a name marker?
inline bool isOtherPlayersVisibleUnit(const InGameHudMarkers* self, const Unit* unit) {
    if (!isActive(unit)) return false;
    if (isKind(unit, kSubmarine)) {
        refreshWorldPose(unit);
        if (-4.0f > unit->worldPosition.y) return false;
    }
    if (unit->helmSlot == 8 || game::partySlotIsAiHeld(unit, unit->helmSlot)) return false;
    const int32_t slot = theGame()->localPlayer;
    if (slot >= 0 && slot <= 7 && unit->helmSlot == slot) return false;
    if (isKind(unit, kPlane) && static_cast<const Unit*>(unit)->squadron->planes[0] != unit) return false;
    return detectsUnit(self->ownUnit, unit) && inLineOfSight(unit);
}

// the group (squadron) under the aim: its other planes and the one that was hit
inline void markGroupTarget(InGameHudMarkers* self) {
    uint32_t unused;
    self->groupTarget = game::hudUnitPickScreenFindMemberTarget<Unit*>(inGame()->unitPick, &unused);
    if (self->groupTarget == nullptr) return;
    if (isKind(self->groupTarget, kPlane)) {
        const Unit* const plane = self->groupTarget;
        const Unit* const squadron = plane->squadron;
        for (int32_t i = 0; i < squadron->planeCount; ++i) {
            Unit* const member = squadron->plane(i);
            if (member == plane) continue;
            addGroupMarker(self, member, 1);
            remember(self, member);
        }
    }
    addGroupMarker(self, self->groupTarget, 0);
    remember(self, self->groupTarget);
}

// everything the own side's reconnaissance knows
inline void markContacts(InGameHudMarkers* self) {
    const ReconSlot* const slot = game::reconEnsureSlot(ptr<void>(static_cast<uint32_t>(controlledUnit()->side)));
    for (const ContactNode* node = slot->contacts; node != nullptr; node = node->next) {
        const Unit* const unit = node->contact->unit;
        if (isKind(unit, kSquadron)) {
            const Unit* const squadron = static_cast<const Unit*>(unit);
            for (int32_t i = 0; i < squadron->planeCount; ++i) addGroupMarker(self, squadron->plane(i), 0);
        } else {
            addGroupMarker(self, unit, 0);
        }
    }
}

// decides in every frame which units and objectives get a marker
inline void __fastcall updateMarkersScreen(InGameHudMarkers* self, int /*edx*/, float /*seconds*/) {
    if (theGame()->localPlayer < 0 || theGame()->localPlayer > 7 || theGame()->hudOff != 0 || theGame()->hudOff620 != 0) return;
    updateMarkerArea();
    self->usedObjectiveMarkers = 0;
    self->ownUnit = game::gameGetControlledVehicle<Unit*>();
    game::inGameHudMarkersResetMarkerPools(self);
    game::clearMarkedUnits(&self->markedUnits);
    self->target = controlledUnit() != nullptr ? game::controlledTarget<Unit*>(controlledUnit()) : nullptr;
    game::inGameHudMarkersScreenUpdateScreenHeading(self);
    game::updateCallout(&self->callout[0]);
    if (self->hidden != 0) return;

    addUnitMarker(self, self->target, 0, 0, 2);
    remember(self, self->target);
    Unit* const picked = inGame()->unitPick->pickedUnit;
    bool pickedIsMarked = false;
    if (self->ownUnit != nullptr && picked != nullptr && picked != self->target && picked->side == localSide() && detectsUnit(self->ownUnit, picked) && inLineOfSight(picked)) {
        addUnitMarker(self, picked, 1, 0, 0);
        remember(self, picked);
        pickedIsMarked = true;
    }
    markUnitsInRange(self);
    updateAimedPoint(self);
    markObjectives(self);
    if (theGame()->session.role != 0 && self->ownUnit != nullptr)
        for (const EntityNode* node = theGame()->world->commandUnits; node != nullptr; node = node->next) {
            const Unit* const unit = node->unit;
            if (isOtherPlayersVisibleUnit(self, unit)) game::inGameHudMarkersAddCommandUnitMarker(self, unit);
        }
    self->groupTarget = nullptr;
    if (controlledUnit() != nullptr && !pickedIsMarked) markGroupTarget(self);
    game::inGameHudMarkersUpdateTargetSectionCallout(self);
    if (self->ownUnit != nullptr && global<float>(game::kAlpha) > 0.03f) markContacts(self);
    game::inGameHudMarkersResetMarkerPools(self);
    if (self->markedUnits.first != self->markedUnits.last) self->markedUnits.last = self->markedUnits.first;
}

}  // namespace gui::hud_frame
