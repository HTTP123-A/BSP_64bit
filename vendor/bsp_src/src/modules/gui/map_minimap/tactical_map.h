// tactical_map.h - tactical map
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::map_minimap {

// ================================================================ tactical map

// health fraction for the HUD; kind 18h shows its owner, kind 45h is an air field
inline float __stdcall hudHealth(Unit* unit) {
    if (isKind(unit, 0x18)) unit = unit->leader();
    else if (isKind(unit, 0x45)) return game::airFieldHealthFraction(unit);
    return unit == nullptr ? 0.0f : game::unitInstanceGetHealth(unit);
}

struct MapIcon {
    uint8_t unknown00[0xE8];
    Vector<Ptr32<GuiWidget>> widgets;    // +E8
    float width, height;                 // +F8: in pixels of a 960 x 720 screen
    uint8_t unknown100[0x20];
    int32_t offscreenEdge;               // +120: 0..3, side of the map area the icon left
};
static_assert(offsetof(MapIcon, widgets) == 0xE8 && offsetof(MapIcon, width) == 0xF8 && offsetof(MapIcon, offscreenEdge) == 0x120);

// the in-game interface / tactical map screen; numbers in the names = offsets, where the meaning is not known
struct InGameMapScreen {
    uint32_t vtable;
    uint8_t unknown04[4];
    uint32_t sceneVtable;                // +08: a Simple3dScene
    uint8_t unknown0C[0x58];
    uint32_t observerVtable;             // +64: told when a unit is gone (see MapUnitObserver)
    uint32_t value68, value6C, value70;
    uint8_t flag74;
    uint8_t unknown75[3];
    Tree<void*> tree78;
    uint8_t unknown84[0x50];
    Vector<uint32_t> vectorD4;
    uint8_t unknownE4[0xC];
    Vector<uint32_t> vectorF0;
    uint8_t unknown100[8];
    uint32_t values108[6];
    uint8_t unknown120[0x378];
    Tree<void*> list498;
    uint8_t unknown4A4[0x10];
    Vector<uint32_t> vector4B4;
    uint8_t unknown4C4[4];
    Vector<uint32_t> vector4C8;
    uint8_t unknown4D8[4];
    Vector<uint32_t> vector4DC;
    uint8_t unknown4EC[4];
    uint32_t value4F0;
    IconTree icons;                      // +4F4: icon of every unit
    Vector<uint32_t> vector500, vector510;
    uint32_t value520, value524;
    uint8_t flag528;
    uint8_t unknown529[3];
    uint32_t value52C, value530, value534, value538, value53C;
    float value540;
    PointerArray arrows;                 // +544: pool of order arrows
    int32_t lastArrow;                   // +548: index of the arrow given out last, -1 = none
    uint8_t mapArea[0x20];               // +54C
    Vector<uint32_t> vector56C, vector57C;
    uint8_t unknown58C[0x50];
    float value5DC;
    uint8_t unknown5E0[4];
    float value5E4;
    uint8_t unknown5E8[8];
    uint8_t flag5F0;
    uint8_t unknown5F1[0xF];
    Tree<void*> tree600;
};
static_assert(offsetof(InGameMapScreen, observerVtable) == 0x64 && offsetof(InGameMapScreen, tree78) == 0x78 && offsetof(InGameMapScreen, vectorD4) == 0xD4);
static_assert(offsetof(InGameMapScreen, vectorF0) == 0xF0 && offsetof(InGameMapScreen, values108) == 0x108 && offsetof(InGameMapScreen, list498) == 0x498);
static_assert(offsetof(InGameMapScreen, vector4B4) == 0x4B4 && offsetof(InGameMapScreen, vector4C8) == 0x4C8 && offsetof(InGameMapScreen, vector4DC) == 0x4DC);
static_assert(offsetof(InGameMapScreen, value4F0) == 0x4F0 && offsetof(InGameMapScreen, vector500) == 0x500 && offsetof(InGameMapScreen, value520) == 0x520);
static_assert(offsetof(InGameMapScreen, value52C) == 0x52C && offsetof(InGameMapScreen, arrows) == 0x544 && offsetof(InGameMapScreen, mapArea) == 0x54C);
static_assert(offsetof(InGameMapScreen, vector56C) == 0x56C && offsetof(InGameMapScreen, value5DC) == 0x5DC && offsetof(InGameMapScreen, value5E4) == 0x5E4);
static_assert(offsetof(InGameMapScreen, flag5F0) == 0x5F0 && offsetof(InGameMapScreen, tree600) == 0x600);

// a fresh sentinel: marks it, links it to itself, size 0
template <uint32_t SENTINEL_MARK> inline void initTree(void* tree, uint32_t head) {
    struct Links { uint32_t left, parent, right; };
    Tree<Links>* const t = static_cast<Tree<Links>*>(tree);
    t->head = ptr<Links>(head);
    global<uint8_t>(head + SENTINEL_MARK) = 1;
    t->head->parent = head;
    t->head->left = head;
    t->head->right = head;
    t->size = 0;
}

inline InGameMapScreen* __fastcall constructInGameInterfaceScreen(InGameMapScreen* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    game::simple3dSceneConstruct(&self->sceneVtable);
    self->value68 = self->value6C = self->value70 = 0;
    self->flag74 = 0;
    self->sceneVtable = game::kMapSceneVtable;
    self->vtable = game::kInGameInterfaceScreenVtable;
    self->observerVtable = game::kMapObserverVtable;
    initTree<0x11>(&self->tree78, game::warningTree20AllocateBlankNode(&self->tree78));
    clearVector(self->vectorD4);
    clearVector(self->vectorF0);
    self->list498.head = game::makeMapListHead(&self->list498);
    self->list498.size = 0;
    clearVector(self->vector4B4);
    clearVector(self->vector4C8);
    clearVector(self->vector4DC);
    initTree<0x15>(&self->icons, game::makeIconTreeHead(&self->icons));
    clearVector(self->vector500);
    clearVector(self->vector510);
    self->arrows.block = nullptr;
    clearVector(self->vector56C);
    clearVector(self->vector57C);
    initTree<0x15>(&self->tree600, game::makeMapTree600Head(&self->tree600));
    self->value520 = self->value524 = 0;
    self->flag528 = 0;
    self->value52C = self->value530 = self->value534 = self->value538 = self->value53C = 0;
    self->value540 = 0.0f;
    self->value4F0 = 0;
    self->flag5F0 = 0;
    self->lastArrow = -1;
    for (uint32_t& value : self->values108) value = 0;
    self->value5DC = 2.0f;
    self->value5E4 = 0.001f;
    return self;
}

// true when the icon lies inside the map area; else the edge it left is noted
inline bool __fastcall updateOffscreenEdge(InGameMapScreen* self, int /*edx*/, MapIcon* icon) {
    Vec3 corner;
    resolvedPosition(icon->widgets.first[0], &corner);
    const float width = (icon->width + 60.0f) / 960.0f, height = (icon->height + 60.0f) / 720.0f;
    const Vec3 opposite = {corner.x + width, height + corner.y, corner.z + 0.0f};
    if (game::hudMapIsPointInsideMapArea(&corner) && game::hudMapIsPointInsideMapArea(&opposite)) {
        icon->offscreenEdge = 0;
        return true;
    }
    icon->offscreenEdge = game::hudMapClassifyOffscreenEdge(icon, static_cast<uint8_t*>(self->mapArea));
    return false;
}

inline void __fastcall resizeIconArray(PointerArray* self, int /*edx*/, int32_t count) {
    if (count == self->size()) return;
    reserveArray(self, count);
    self->block->size = count;
}

inline void clearArray(PointerArray* array) {
    if (array->size() == 0) return;
    reserveArray(array, 0);
    array->block->size = 0;
}

// empties the array, the icons stay
inline void __fastcall clearIconArray(PointerArray* self, int /*edx*/) { clearArray(self); }

// deletes the icons and empties the array
inline void __fastcall releaseIconArray(PointerArray* self, int /*edx*/) {
    const PointerBlock* const block = self->block;
    if (block != nullptr) {
        Ptr32<void>* const end = block->data + block->size;
        for (Ptr32<void>* icon = block->data; icon != end; ++icon)
            if (*icon != nullptr) deleteObject(*icon);
    }
    clearArray(self);
}

struct MapArrowWidget {
    uint32_t vtable;
    Ptr32<GuiWidget> root;
    Ptr32<GuiWidget> segments[8];
};
static_assert(sizeof(MapArrowWidget) == 0x28);

// a nameless hidden widget of a type (4 = plain widget, 0Dh = curve; guesses) at depth 0
inline void createHiddenWidget(Ptr32<GuiWidget>* slot, uint32_t type) {
    {
        const TempString name("");
        *slot = game::guiWidgetCreateWithSceneNode(ptr<void>(type), &name, 0);
    }
    game::guiWidgetSetLocalZAndBounds(*slot, 0.0f);
    setVisible(*slot, false);
}

// an order arrow: a root widget and eight curves with the arrow picture, all hidden
inline MapArrowWidget* __fastcall constructArrowWidget(MapArrowWidget* self, int /*edx*/, uint32_t /*mapScreen, unused*/) {
    self->vtable = game::kHudMapArrowWidgetVtable;
    createHiddenWidget(&self->root, 4);
    attachChild(interfaceManager()->mapScreen->arrowLayer, self->root);
    for (Ptr32<GuiWidget>& segment : self->segments) {
        createHiddenWidget(&segment, 0xD);
        {
            const TempString picture(global<Ptr32<char>>(game::kSessionPictures));                     // "gui\map\arrow_ai.tga"
            game::guiCurveSetTexture(segment, &picture);
        }
        attachChild(interfaceManager()->mapScreen->arrowLayer, segment);
    }
    return self;
}

// the next free arrow of the pool, a new one when all are in use
inline void* __fastcall acquireArrowWidget(InGameMapScreen* self, int /*edx*/) {
    self->lastArrow += 1;
    const int32_t index = self->lastArrow;
    if (index < self->arrows.size()) return self->arrows.block->data[index];
    void* arrow = allocate(sizeof(MapArrowWidget));
    if (arrow != nullptr) arrow = game::hudMapArrowWidgetConstruct(arrow, self);
    Ptr32<void> added = arrow;
    game::tmplPointerArrayPushBack(&self->arrows, &added);
    return arrow;
}

// the observer part of a map screen: the functions below get its address, not the screen's
struct MapUnitObserver {                 // at +64h of InGameMapScreen
    uint8_t unknown00[0x490];
    IconTree icons;                      // = InGameMapScreen::icons
    uint8_t unknown49C[0x98];
    uint8_t iconsChanged;                // +534 (guess)
};
static_assert(offsetof(MapUnitObserver, icons) == 0x490 && offsetof(MapUnitObserver, iconsChanged) == 0x534);

// a unit is gone: its icon is deleted and taken out of the map
inline void __fastcall onMapUnitReleased(MapUnitObserver* self, int /*edx*/, uint32_t unit) {
    IconTree* const icons = &self->icons;
    IconIterator found, next;
    game::findIcon(icons, &found, &unit);
    if (found.node != icons->head) {
        IconNode* const node = found.node;
        if (node->icon != nullptr) {
            deleteObject(node->icon);
            node->icon = nullptr;
        }
        game::eraseIcon(icons, &next, static_cast<IconTree*>(found.tree), node);
    }
    self->iconsChanged = 1;
}

}  // namespace gui::map_minimap
