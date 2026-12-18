// minimap.h - minimap
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::map_minimap {

// ================================================================ minimap

struct MinimapMarker {
    uint32_t vtable;
    Ptr32<GuiWidget> widget;
};
static_assert(sizeof(MinimapMarker) == 8);

struct MinimapIcon {
    uint32_t vtable;
    Ptr32<Unit> entity;
    Ptr32<GuiWidget> widget;
};
static_assert(offsetof(MinimapIcon, widget) == 8);

// the widget an entity is drawn with: kinds 8, 6 and 0Fh have their own (the order of the questions is the game's)
inline GuiWidget* markerTemplate(const Unit* entity) {
    if (isKind(entity, 8)) return interfaceManager()->minimap->templateKind8;
    if (isKind(entity, 6)) return interfaceManager()->minimap->templateKind6;
    if (isKind(entity, 0xF)) return interfaceManager()->minimap->templateKind15;
    return interfaceManager()->minimap->templateOther;
}

// a marker for an entity, or for none
inline MinimapMarker* __fastcall constructMinimapMarker(MinimapMarker* self, int /*edx*/, const Unit* entity) {
    self->vtable = game::kHudMinimapMarkerVtable;
    self->widget = cloneWidget(entity == nullptr ? static_cast<GuiWidget*>(interfaceManager()->minimap->templateNoUnit) : markerTemplate(entity));
    attachChild(interfaceManager()->minimap->iconLayer, self->widget);
    setVisible(self->widget, true);
    return self;
}

inline void __fastcall destructMinimapMarker(MinimapMarker* self, int /*edx*/) {
    self->vtable = game::kHudMinimapMarkerVtable;
    if (self->widget == nullptr) return;
    vcall<void, 4>(self->widget, 1);
    self->widget = nullptr;
}

// the icon of an entity in the colour of its side
inline MinimapIcon* __fastcall constructMinimapIcon(MinimapIcon* self, int /*edx*/, Unit* entity) {
    self->vtable = game::kHudMinimapIconEntryVtable;
    self->entity = entity;
    self->widget = cloneWidget(markerTemplate(entity));
    const int32_t side = entity->side;
    const MinimapScreen* const screen = interfaceManager()->minimap;
    if (side == 0) setColour(self->widget, &screen->colourSide0);
    else if (side == 1) setColour(self->widget, &screen->colourSide1);
    else if (side == 2) setColour(self->widget, &screen->colourSide2);
    attachChild(interfaceManager()->minimap->iconLayer, self->widget);
    setVisible(self->widget, true);
    return self;
}

struct MinimapIconMap {
    uint8_t unknown00[0xF0];
    IconTree icons;                      // +F0 (+F4 = its head)
};

// the HUD minimap: pools of markers by kind, with the index given out last for each
struct HudMinimap {
    uint8_t unknown00[0xF4];
    Ptr32<Unit> nearbyCapturePoint; // +F4
    uint8_t unknownF8[0xC];
    Vector<Ptr32<MinimapMarker>> pools[5];   // +104: no unit, kind 8, kind 6, kind 0Fh, all others
    uint32_t lastUsed[5];                // +154: -1 = none
};
static_assert(offsetof(HudMinimap, nearbyCapturePoint) == 0xF4 && offsetof(HudMinimap, pools) == 0x104 && offsetof(HudMinimap, lastUsed) == 0x154);

// the first capture point of side 2 in whose circle the steered unit (kind 6) is
inline void __fastcall selectNearbyCapturePoint(HudMinimap* self, int /*edx*/) {
    self->nearbyCapturePoint = nullptr;
    if (controlledUnit() == nullptr || !isKind(controlledUnit(), 6)) return;
    for (const EntityNode* node = theGame()->world->rangeMarkedUnits; node != nullptr; node = node->next) {
        const Unit* const point = node->unit;
        refreshWorldPose(point);
        const Unit* const unit = controlledUnit();
        refreshWorldPose(unit);
        const float dx = unit->worldPosition.x - point->worldPosition.x;
        const float dy = unit->worldPosition.y - point->worldPosition.y;
        const float dz = unit->worldPosition.z - point->worldPosition.z;
        const float radius = static_cast<float>(point->markerRange);
        const float distanceSquared = dx * dx + dy * dy + dz * dz;
        if (!(distanceSquared > radius * radius) && point->side == 2) {
            self->nearbyCapturePoint = node->unit;
            return;
        }
    }
}

// std::map::find by the address of the unit; end() when it has no icon
inline IconIterator* __fastcall findMinimapIcon(IconTree* self, int /*edx*/, IconIterator* out, const uint32_t* key) {
    IconNode* found = self->head;
    for (IconNode* node = self->head->parent; node->isSentinel == 0;) {
        if (node->key < *key) {
            node = node->right;
        } else {
            found = node;
            node = node->left;
        }
    }
    if (found != self->head && *key < found->key) found = self->head;
    out->tree = self;
    out->node = found;
    return out;
}

// a unit is gone: its icon is deleted and taken out of the map
inline void __fastcall onMinimapUnitReleased(MinimapIconMap* self, int /*edx*/, uint32_t unit) {
    IconTree* const icons = &self->icons;
    IconIterator found;
    game::hudMinimapIconMapFind(icons, &found, &unit);
    IconNode* const node = found.node;
    if (node == icons->head) return;
    if (node->icon != nullptr) deleteObject(node->icon);
    game::eraseMinimapIcon(icons, &found, static_cast<IconTree*>(found.tree), node);
}

// the next free marker of the pool for this entity, a new one when all are in use
inline MinimapMarker* __fastcall acquireMinimapMarker(HudMinimap* self, int /*edx*/, const Unit* entity) {
    int32_t kind = 0;
    if (entity != nullptr) kind = isKind(entity, 8) ? 1 : isKind(entity, 6) ? 2 : isKind(entity, 0xF) ? 3 : 4;
    Vector<Ptr32<MinimapMarker>>* const pool = &self->pools[kind];
    self->lastUsed[kind] += 1;
    const uint32_t index = self->lastUsed[kind];
    if (index < pool->size()) {
        if (entity == nullptr) return pool->first[index];
        return *game::minimapMarkerAt(pool, index);            // operator[]
    }
    void* memory = allocate(sizeof(MinimapMarker));
    MinimapMarker* const marker = memory == nullptr ? nullptr : game::hudMinimapMarkerConstruct(memory, entity);
    Ptr32<MinimapMarker> added = marker;
    game::minimapMarkersPushBack(pool, &added);
    return marker;
}

// deletes the markers behind the one given out last, in every pool
inline void __fastcall releaseUnusedMarkers(HudMinimap* self, int /*edx*/) {
    for (int32_t kind = 0; kind < 5; ++kind) {
        Vector<Ptr32<MinimapMarker>>* const pool = &self->pools[kind];
        for (uint32_t index = self->lastUsed[kind] + 1; index < pool->size(); ++index) {
            Ptr32<MinimapMarker>* const slot = pool->first + index;
            if (*slot == nullptr) continue;
            deleteObject(*slot);
            *slot = nullptr;
        }
        game::resizeMinimapMarkers(pool, self->lastUsed[kind] + 1, 0);
    }
}

}  // namespace gui::map_minimap
