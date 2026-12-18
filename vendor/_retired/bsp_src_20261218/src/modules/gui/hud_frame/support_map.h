// support_map.h - markers on the map of the support screen
#pragma once
#include "../gui_common.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- the game's objects

inline void* powerUpManager() { return global<Ptr32<void>>(game::kPowerUpManager); }

// ---------------------------------------------------------------- game functions used more than once
inline void setFilled(const GuiWidget* bar, float part) { const Vec2 filled{part, 1.0f}; vcall<void, 0x48>(bar, &filled); }
inline void setPosition(const GuiWidget* widget, const Vec3* position) { game::guiWidgetSetResolvedPosition(widget, position); }
inline void removeTimedEntry(const GuiWidget* widget) { game::guiWidgetDeleteTimedEntry(widget, 0); }
inline float healthOf(const Unit* unit) { return game::unitInstanceGetHealth(unit); }

// ---------------------------------------------------------------- the map of the support screen
struct UnitRefNode {                     // std::list<Unit*>
    Ptr32<UnitRefNode> next, prev;
    Ptr32<Unit> unit;
};
struct UnitRefList {
    uint32_t proxy;
    Ptr32<UnitRefNode> head;
    uint32_t size;
};
struct MarkerNode {                      // std::map<Unit*, GuiWidget*>
    Ptr32<MarkerNode> left, parent, right;
    Ptr32<Unit> unit;
    Ptr32<GuiWidget> marker;
    uint8_t black, isHead;
};
static_assert(offsetof(MarkerNode, unit) == 0xC && offsetof(MarkerNode, isHead) == 0x15);
struct MarkerMap {
    uint32_t proxy;
    Ptr32<MarkerNode> head;
    uint32_t size;
};
struct MarkerIterator {
    Ptr32<MarkerMap> map;
    Ptr32<MarkerNode> node;
    explicit MarkerIterator(MarkerMap* m) : map(m), node(m->head->left) {}
    void next() { game::nextUnitNode(this); }
};
static_assert(sizeof(MarkerIterator) == 8);

struct HudSupportManagerScreen {
    uint8_t unknown000[0x1EC];
    UnitRefList newUnits;                // +1EC: units that may give support but are not in knownUnits
    UnitRefList knownUnits;              // +1F8
    uint8_t unknown204[0xFC];
    Ptr32<UnitRefList> selectedList;     // +300: iterator of the chosen unit
    Ptr32<UnitRefNode> selectedNode;
    uint8_t unknown308[0xF4];
    MarkerMap markers;                   // +3FC
};
static_assert(offsetof(HudSupportManagerScreen, newUnits) == 0x1EC && offsetof(HudSupportManagerScreen, knownUnits) == 0x1F8);
static_assert(offsetof(HudSupportManagerScreen, selectedNode) == 0x304 && offsetof(HudSupportManagerScreen, markers) == 0x3FC);

inline bool offersSupport(const Unit* unit) {
    if (isKind(unit, kKind46)) return unit->stock.size() != 0;
    return isKind(unit, kAirfield) ? unit->stock.first != nullptr : unit->carrierOffers != 0;
}

// all markers and the list of new units are thrown away
inline void clearMarkers(HudSupportManagerScreen* self) {
    UnitRefNode* node = self->newUnits.head->next;
    self->newUnits.head->next = self->newUnits.head;
    self->newUnits.head->prev = self->newUnits.head;
    self->newUnits.size = 0;
    while (node != self->newUnits.head) {
        UnitRefNode* const next = node->next;
        freeMemory(node);
        node = next;
    }
    MarkerMap* const map = &self->markers;
    for (MarkerIterator it(map); it.node != map->head; it.next())
        if (it.node->marker != nullptr) vcall<void, 4>(it.node->marker, 1);
    for (MarkerNode* branch = map->head->parent; branch->isHead == 0;) {
        game::freeMarkerMapSubtree(map, branch->right);                         // frees a subtree
        MarkerNode* const left = branch->left;
        freeMemory(branch);
        branch = left;
    }
    map->head->parent = map->head;
    map->size = 0;
    map->head->left = map->head;
    map->head->right = map->head;
}

// one unit of the world: gets a marker, and a place in the list of new units, when it belongs to the local side and offers support
inline void considerUnit(HudSupportManagerScreen* self, Unit* unit) {
    if (unit->side != localSide() || unit->gone != 0) return;
    if (!isKind(unit, kKind46) && !isKind(unit, kKind9) && !isKind(unit, kAirfield)) return;
    if (!offersSupport(unit)) return;
    UnitRefNode* known = self->knownUnits.head->next;
    while (known != self->knownUnits.head && known->unit != unit) known = known->next;
    if (known == self->knownUnits.head) {
        UnitRefNode* const head = self->newUnits.head;
        UnitRefNode* const added = game::makeNewUnitNode(&self->newUnits, head, head->prev, &unit);
        game::newUnitsGrow(&self->newUnits, 1);                         // size + 1
        head->prev = added;
        added->prev->next = added;
    }
    MarkerMap* const map = &self->markers;
    for (MarkerIterator it(map); it.node != map->head; it.next())
        if (it.node->unit == unit) return;
    GuiWidget* const marker = cloneWidget(inGame()->support->unitIcon);
    *game::markerOfUnit(map, &unit) = marker;              // map[unit]
}

// the world matrix of an entity, made when it is out of date (inlined by the game)
inline const Vec3* freshWorldPosition(Entity* entity) {
    if (entity->poseIsFresh == 0) {
        if (entity->parent != nullptr) game::entityPoseRefreshWorld(entity->parent);
        Matrix4 product;
        const Matrix4* pose = &entity->localPose;
        if (entity->parent != nullptr) pose = game::matrixMultiply4x4<const Matrix4*>(&entity->localPose, &product, &entity->parent->world());
        entity->world() = *pose;
        entity->poseIsFresh = 1;
        entity->flag10C = 0;
    }
    return &entity->worldPosition;
}

// markers of vanished units go, the others are put at their units' places
inline void placeMarkers(HudSupportManagerScreen* self) {
    MarkerMap* const map = &self->markers;
    for (MarkerIterator it(map); it.node != map->head; it.next()) {
        if (it.node->unit->gone == 0) continue;
        // the game steps behind the erased marker and then once more, so the next one is not looked at; harmless: all markers were made just now from units without gone
        MarkerIterator behind = it;
        behind.next();
        uint32_t unused[2];
        game::eraseUnitMarker(map, &unused[0], it.map, it.node);
        it = behind;
    }
    game::hudSupportManagerSyncCursorIterators(self);
    for (MarkerIterator it(map); it.node != map->head; it.next()) {
        MarkerNode* const node = it.node;
        setState(node->marker, node->unit == self->selectedNode->unit ? 0 : 1);
        setVisible(node->marker, 1);
        const Vec3* const place = freshWorldPosition(node->unit);
        Vec2 onMap;
        game::hudSupportManagerScreenWorldToMap(self, &onMap, place->x, place->y, place->z);
        game::guiWidgetSetLocalXYAndBounds(node->marker, onMap.x, onMap.y);
    }
}

// makes the map markers of all units that offer support anew; walks over every entity of the world
inline void __fastcall rebuildUnitMarkers(HudSupportManagerScreen* self, int /*edx*/) {
    clearMarkers(self);
    for (const EntityNode* node = theGame()->world->everything; node != nullptr; node = node->next) considerUnit(self, node->unit);
    placeMarkers(self);
}

}  // namespace gui::hud_frame
