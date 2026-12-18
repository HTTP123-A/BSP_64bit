// tactical_map.h - order arrow, icons and end of the tactical map
#pragma once
#include "../gui_common.h"
#include "mission_map.h"
#include "main_menu.h"

namespace gui::mainmenu_map {

// ---------------------------------------------------------------- order arrow

struct MapArrowWidget {
    uint32_t vtable;
    Ptr32<GuiWidget> curve;          // +4: here a closed line through seven points
    Ptr32<GuiWidget> segments[8];    // +8
};
struct MapView {                     // the tactical map screen, only what places a point on it
    uint8_t unknown000[0x30];
    Vec2 worldPerScreen;             // +30 (guess)
    uint8_t unknown038[0x514];
    Vec2 worldCentre;                // +54C
};
static_assert(offsetof(MapView, worldPerScreen) == 0x30 && offsetof(MapView, worldCentre) == 0x54C);

// a place of the world (x east, z north) as the next point of the curve
inline void addMapPoint(const GuiWidget* curve, const MapView* map, float worldX, float worldZ) {
    const float y = (map->worldCentre.y - worldZ) / map->worldPerScreen.y + global<float>(game::kMapOriginY);
    const float x = (worldX - map->worldCentre.x) / map->worldPerScreen.x + global<float>(game::kMapOriginX);
    game::curveAddPoint(curve, x, y);
}

// draws a straight line of that width with pointed ends
inline void __fastcall setArrowLine(MapArrowWidget* self, int /*edx*/, const MapView* map, const Vec3* from, const Vec3* to, float width) {
    setVisible(self->curve, 0);
    for (const Ptr32<GuiWidget>& segment : self->segments) setVisible(segment, 0);
    vcall<void, 0x7C>(self->curve);                                      // starts a new line (guess)
    const float startX = from->x, startZ = from->z;
    const Vec3 way = {to->x - startX, 0.0f, to->z - startZ};
    const float length = game::vector3fLength(&way);
    const float inverse = length > 0.0f ? 1.0f / length : 0.0f;
    const float directionX = inverse * way.x, directionZ = inverse * way.z;
    const float alongX = directionX * width, alongZ = directionZ * width;
    const float acrossX = directionZ * width, acrossZ = -directionX * width;
    addMapPoint(self->curve, map, startX - alongX, startZ - alongZ);
    addMapPoint(self->curve, map, from->x - acrossX, from->z - acrossZ);
    addMapPoint(self->curve, map, to->x - acrossX, to->z - acrossZ);
    addMapPoint(self->curve, map, to->x + alongX, to->z + alongZ);
    addMapPoint(self->curve, map, to->x + acrossX, to->z + acrossZ);
    addMapPoint(self->curve, map, from->x + acrossX, from->z + acrossZ);
    addMapPoint(self->curve, map, from->x - alongX, from->z - alongZ);
    vcall<void, 0x80>(self->curve);                                      // ends the line (guess)
    const Colour green = {0.0f, 1.0f, 0.0f, 1.0f};
    vcall<void, 0x50>(self->curve, &green);
    setVisible(self->curve, 1);
}

// ---------------------------------------------------------------- icon of the tactical map

using PointerVector = Vector<Ptr32<void>>;
inline int32_t distance(const Ptr32<void>* from, const Ptr32<void>* to) { return static_cast<int32_t>(to - from); }
inline int32_t sizeOf(const PointerVector& v) { return v.first == nullptr ? 0 : distance(v.first, v.last); }
// vector.erase(first, end()): `end` was read before, so nothing is left to move
inline void eraseAll(PointerVector* v) {
    Ptr32<void>* const end = v->last;
    Ptr32<void>* const to = v->first;
    if (to == end) return;
    const int32_t count = distance(end, v->last);
    if (count > 0) game::memmoveS(to, count * 4, end, count * 4);
    v->last = to + count;
}
inline void deleteAll(PointerVector* v) {
    for (int32_t k = 0; k < sizeOf(*v); ++k) {
        Ptr32<void>* const slot = v->first + k;
        if (*slot == nullptr) continue;
        deleteObject(*slot);
        *slot = nullptr;
    }
    eraseAll(v);
}

struct MapIcon {
    uint8_t unknown00[0x78];
    PointerVector widgets78, widgets88, widgets98, widgetsA8, widgetsB8, widgetsC8, widgetsD8, widgetsE8;
    uint8_t unknownF8[0x20];
    uint32_t value118;
};
static_assert(offsetof(MapIcon, widgetsE8) == 0xE8 && offsetof(MapIcon, value118) == 0x118);

// deletes the widgets of an icon; keepFirst = the first one of the last list stays
inline void __fastcall releaseIconWidgets(MapIcon* self, int /*edx*/, uint8_t keepFirst) {
    deleteAll(&self->widgetsC8);
    deleteAll(&self->widgetsD8);
    for (int32_t k = 0; k < sizeOf(self->widgetsE8); ++k) {              // the list keeps its length
        if (keepFirst != 0 && k == 0) continue;
        Ptr32<void>* const slot = self->widgetsE8.first + k;
        if (*slot != nullptr) {
            deleteObject(*slot);
            *slot = nullptr;
        }
        self->widgetsE8.first[k] = nullptr;
    }
    if (keepFirst == 0) self->value118 = 0;
    deleteAll(&self->widgets88);
    deleteAll(&self->widgets78);
    deleteAll(&self->widgetsA8);
    deleteAll(&self->widgets98);
    deleteAll(&self->widgetsB8);
}

// ---------------------------------------------------------------- end of the tactical map

struct TerrainNode {
    uint32_t vtable;
    uint8_t unknown04[0x30];
    Ptr32<TerrainNode> firstChild;   // +34
    uint32_t unknown38;
    Ptr32<TerrainNode> next;         // +3C
};
static_assert(offsetof(TerrainNode, firstChild) == 0x34 && offsetof(TerrainNode, next) == 0x3C);
inline const NativeString* nodeName(const TerrainNode* node) { return game::nodeGetNameHeader(node); }
inline int32_t compareTexts(const char* a, const char* b) { return game::stricmp(a, b); }   // without regard to case
inline bool nodeNamed(const TerrainNode* node, const char* name) {
    const char* const text = nodeName(node)->text;
    return text != nullptr && compareTexts(text, name) == 0;
}
inline bool sameName(const TerrainNode* node, const NativeString& name) {
    const NativeString* const own = nodeName(node);
    if (own->length == 0) return name.length == 0;
    return name.length != 0 && compareTexts(own->text, name.text) == 0;
}
inline bool isPlantGroup(const TerrainNode* node) {
    const TempString bushes("BushGroup");
    if (sameName(node, bushes)) return true;
    const TempString trees("TreeGroup");
    return sameName(node, trees);
}
inline bool contains(const char* text, const char* word) {
    const size_t length = std::strlen(word);
    for (; *text != 0; ++text) {
        size_t same = 0;
        while (same < length && text[same] == word[same]) ++same;        // stops at the end of the text
        if (same == length) return true;
    }
    return false;
}
// a model whose effect has "wavedamp" in its name keeps its visibility
inline bool dampsWaves(const TerrainNode* node) {
    const uint32_t vtable = node->vtable;
    const uint32_t modelType = game::generatedModelGetCurrentType();
    const uint32_t isType = global<uint32_t>(vtable + 0xC);
    if (!icall<bool>(isType, node, modelType)) return false;
    const void* const mesh = game::generatedModelGetGeometry<const void*>(node, 0);
    const void* const element = meshElement(mesh, 0);
    const void* const effect = materialOf(element)->effect;
    const NativeString* const name = game::effectGetName(effect);
    const char* const text = name->text;
    return text != nullptr && contains(text, "wavedamp");
}

struct NodeArray {                   // growing array of nodes
    Ptr32<Ptr32<TerrainNode>> items;
    int32_t count, capacity;
};
inline void addNode(NodeArray* array, TerrainNode* node) {
    if (array->count == array->capacity) {
        const int32_t doubled = array->capacity * 2;
        game::pointerArrayReserve(array, doubled > 1 ? doubled : 1);
    }
    array->items[array->count] = node;
    array->count += 1;
}

struct TrackedIcon {                 // the icon the map keeps for a unit
    uint32_t vtable;
    uint8_t unknown04[0x44];
    uint32_t orders[7];              // +48 (guess)
    uint8_t unknown64[0x10];
    float value74;
};
static_assert(offsetof(TrackedIcon, orders) == 0x48 && offsetof(TrackedIcon, value74) == 0x74);
struct UnitNode {                    // node of std::map<unit, icon>
    Ptr32<UnitNode> left, parent, right;
    uint32_t unit;                   // +C
    Ptr32<TrackedIcon> icon;         // +10
    uint8_t colour, isSentinel;      // +14
};
static_assert(offsetof(UnitNode, isSentinel) == 0x15);
struct UnitMap {
    uint32_t unknown00;
    Ptr32<UnitNode> head;            // head = end()
    uint32_t size;
};
struct UnitIterator {
    Ptr32<UnitMap> map;
    Ptr32<UnitNode> node;
};
inline void clearMap(UnitMap* map) {
    UnitNode* node = map->head->parent;
    while (node->isSentinel == 0) {
        game::freeMarkedUnitsSubtree(map, node->right);                      // frees everything under `right`
        UnitNode* const left = node->left;
        freeMemory(node);
        node = left;
    }
    map->head->parent = map->head;
    map->size = 0;
    map->head->left = map->head;
    map->head->right = map->head;
}

struct TerrainScene { uint32_t unknown00[3]; Ptr32<TerrainNode> firstNode; };
static_assert(offsetof(TerrainScene, firstNode) == 0xC);
struct MapScreen {
    uint8_t unknown000[0xC];
    Ptr32<TerrainScene> scene;       // +00C
    uint8_t unknown010[0x54];
    uint8_t unitObserver[0xA4];      // +064: base class told when a unit is gone
    Ptr32<void> objects108[6];       // +108
    uint8_t unknown120[0x3A8];
    PointerVector nodes4C8;          // +4C8
    uint8_t unknown4D8[4];
    PointerVector nodes4DC;          // +4DC
    uint8_t unknown4EC[4];
    Ptr32<void> node4F0;             // +4F0
    UnitMap icons;                   // +4F4
    uint8_t unknown500[0x3C];
    uint32_t selectedUnit;           // +53C (guess): the last unit that had an order
    float selectedValue;             // +540 (guess)
    uint8_t iconArray[0x28];         // +544
    uint32_t hiddenRoot;             // +56C (guess): where the terrain was registered before the map was opened
    NodeArray terrain;               // +570
};
static_assert(offsetof(MapScreen, objects108) == 0x108 && offsetof(MapScreen, nodes4C8) == 0x4C8 && offsetof(MapScreen, nodes4DC) == 0x4DC && offsetof(MapScreen, icons) == 0x4F4);
static_assert(offsetof(MapScreen, selectedUnit) == 0x53C && offsetof(MapScreen, iconArray) == 0x544 && offsetof(MapScreen, terrain) == 0x570);

inline void unlinkNode(void* node) { game::nodeUnlinkAndRelease(node); }

// the terrain is drawn as before the map was opened
inline void restoreTerrain(MapScreen* self) {
    for (TerrainNode* node = self->scene->firstNode; node != nullptr; node = node->next) {
        if (!nodeNamed(node, "Terrain Visibility Group")) continue;
        for (const TerrainNode* child = node->firstChild; child != nullptr; child = child->next) {
            const bool show = isPlantGroup(child) ? nodeNamed(child, "TreeGroup") : !dampsWaves(child);    // bushes stay as they are
            if (show) game::sceneNodeSetVisibilityFactor(child, 1.0f, 0);
        }
        addNode(&self->terrain, node);
    }
    for (int32_t k = 0; k < self->terrain.count; ++k) game::nodePropagateRootRegistration(self->terrain.items[k], self->hiddenRoot);
    game::pointerArrayResize(&self->terrain, 0);
}

inline bool minimapWanted() {
    const Unit* const unit = controlledUnit();
    if (unit == nullptr || inGame()->map == nullptr || unit->isRemoved != 0 || unit->gone != 0) return false;
    return theGame()->players[theGame()->localPlayer]->flag19 == 0;
}

inline void __fastcall exitMapScreen(MapScreen* self) {
    game::soundManagerPushPopSpeechDuck(global<Ptr32<void>>(game::kSoundManager), 0);
    if (self->hiddenRoot != 0) restoreTerrain(self);
    if (minimapWanted()) game::hudPanelSetVisible3(inGame()->map, 1);
    PointerVector* const lists[2] = {&self->nodes4C8, &self->nodes4DC};
    for (PointerVector* nodes : lists) {
        for (int32_t k = 0; k < sizeOf(*nodes); ++k) unlinkNode(nodes->first[k]);
        eraseAll(nodes);
    }
    self->selectedUnit = 0;
    self->selectedValue = 0.0f;
    game::hudCountersRestoreHiddenA8(inGame()->counters);
    game::hudCountersRestoreHiddenA6(inGame()->counters);
    UnitIterator it;
    it.map = &self->icons;
    it.node = self->icons.head->left;
    while (it.node != self->icons.head) {
        const UnitNode* const node = it.node;
        for (int32_t k = 0; k < 7; ++k) {
            if (node->icon->orders[k] == 0) continue;
            self->selectedUnit = node->unit;
            self->selectedValue = node->icon->value74;
            break;
        }
        if (node->icon != nullptr) vcall<void, 0>(node->icon, 1);                                       // deletes it
        game::observerUnregisterPair<uint32_t>(ptr<void>(node->unit), self->unitObserver);
        game::nextMarkedUnit(&it);
    }
    clearMap(&self->icons);
    game::hudMapScreenDeleteMarkerObjects(self);
    game::hudMapScreenReleaseIconArray(self->iconArray);
    if (self->node4F0 != nullptr) {
        unlinkNode(self->node4F0);
        self->node4F0 = nullptr;
    }
    theGame()->flag19C4 = 0;
    game::sessionClientSendLocalScore(&theGame()->session);
    game::hudHintsScreenDismiss(inGame()->hintIcons);
    for (Ptr32<void>& object : self->objects108) {
        if (object != nullptr) deleteObject(object);
        object = nullptr;
    }
}

}  // namespace gui::mainmenu_map
