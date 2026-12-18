// common.h - objects and calls the maps share
#pragma once
#include "../gui_common.h"

namespace gui::map_minimap {

// ---- objects of the game seen from here (fields found by use; names marked "guess" are not proven)

struct HudIcon;                      // an icon object with a deleting destructor in the first vtable slot; opaque here
struct IconNode {                    // std::map<unit address, icon>
    Ptr32<IconNode> left, parent, right;
    uint32_t key;
    Ptr32<HudIcon> icon;
    uint8_t colour;
    uint8_t isSentinel;
};
static_assert(offsetof(IconNode, key) == 0xC && offsetof(IconNode, icon) == 0x10 && offsetof(IconNode, isSentinel) == 0x15);
using IconTree = Tree<IconNode>;
using IconIterator = TreeIterator<IconNode>;

struct TextNode {                    // std::map<NativeString, bool>; the notice queue has the same key at the same place
    Ptr32<TextNode> left, parent, right;
    NativeString key;
    uint8_t value;
};
static_assert(offsetof(TextNode, key) == 0xC && offsetof(TextNode, value) == 0x14);
using TextTree = Tree<TextNode>;
using TextIterator = TreeIterator<TextNode>;

struct PointerBlock {                // what a growing pointer array points to
    Ptr32<Ptr32<void>> data;
    int32_t size;
};
struct PointerArray {
    Ptr32<PointerBlock> block;       // nullptr = empty
    int32_t size() const { return block == nullptr ? 0 : block->size; }
};

struct MinimapScreen {
    uint8_t unknown00[0x6C];
    Ptr32<GuiWidget> templateKind6, templateKind15, templateKind8, templateOther, templateNoUnit;   // +6C: widgets cloned for a marker
    Colour colourSide1;              // +80
    Colour colourSide0;              // +90
    uint8_t unknownA0[0x20];
    Colour colourSide2;              // +C0
    uint8_t unknownD0[0x20];
    Ptr32<GuiWidget> iconLayer;      // +F0: parent of the markers
};
static_assert(offsetof(MinimapScreen, templateKind6) == 0x6C && offsetof(MinimapScreen, templateNoUnit) == 0x7C && offsetof(MinimapScreen, colourSide1) == 0x80);
static_assert(offsetof(MinimapScreen, colourSide0) == 0x90 && offsetof(MinimapScreen, colourSide2) == 0xC0 && offsetof(MinimapScreen, iconLayer) == 0xF0);

struct MapScreen {
    uint8_t unknown00[0x94];
    Ptr32<GuiWidget> arrowLayer;     // +94
};
static_assert(offsetof(MapScreen, arrowLayer) == 0x94);

struct NarrativeLayout {
    uint8_t unknown00[0x78];
    float margin, lineHeight, baseHeight;    // +78 (guess)
};
static_assert(offsetof(NarrativeLayout, margin) == 0x78);

struct InGameInterfaceManager {
    uint8_t unknown00[0x40];
    uint32_t inGameInterface;        // +40
    uint8_t unknown44[0x10];
    Ptr32<MapScreen> mapScreen;      // +54
    Ptr32<MinimapScreen> minimap;    // +58
    uint8_t unknown5C[0x48];
    Ptr32<NarrativeLayout> narrativeLayout;   // +A4
};
static_assert(offsetof(InGameInterfaceManager, inGameInterface) == 0x40 && offsetof(InGameInterfaceManager, mapScreen) == 0x54);
static_assert(offsetof(InGameInterfaceManager, minimap) == 0x58 && offsetof(InGameInterfaceManager, narrativeLayout) == 0xA4);

// ---- globals
inline InGameInterfaceManager* interfaceManager() { return global<Ptr32<InGameInterfaceManager>>(game::kInGameManagers); }

// ---- calls used several times
inline void deleteObject(const void* object) { vcall<void, 0>(object, 1); }            // deleting destructor
inline void attachChild(const GuiWidget* parent, GuiWidget* child) { game::guiWidgetAttachChild(parent, child, 0); }
inline void pushInterfaceRequest(const void* manager, int32_t screen, uint32_t argument) { game::frontEndManagerPushInterfaceRequest(manager, screen, argument); }
inline void reserveArray(PointerArray* array, int32_t count) { game::hudMapIconArrayReserve(array, count); }
inline float plus(float a, double constant) { return static_cast<float>(a + constant); }       // the constant is a double in the game

// inlined operator += ; nothing happens for an empty text
inline void appendString(NativeString* to, const NativeString* tail) {
    const uint32_t tailLength = tail->length;
    if (tailLength == 0) return;
    const uint32_t oldLength = to->length;
    resizeString(to, oldLength + tailLength, true);
    std::memcpy(to->text + oldLength, tail->text, tailLength);
}

}  // namespace gui::map_minimap
