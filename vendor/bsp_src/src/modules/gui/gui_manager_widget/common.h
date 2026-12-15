// common.h - the manager's data, the virtual functions of a widget, small calls
#pragma once
#include "../gui_common.h"

namespace gui::gui_manager_widget {

using PageSlot = Ptr32<GuiWidget>;

// ---------------------------------------------------------------- layouts
// the one GUI manager of the program; names from use
struct GuiManager {
    uint8_t unknown00[0x14];
    Vector<PageSlot> pages;          // +14: the loaded pages in drawing order
    uint8_t unknown24[0xC];
    Ptr32<void> loadedScene;         // +30: last scene made from a .mmod file
    uint8_t unknown34[0x14];
    uint8_t pointerEnabled;          // +48
    uint8_t unknown49[7];
    Ptr32<GuiWidget> cursor;         // +50: the widget drawn at the mouse pointer
    uint8_t unknown54[8];
    Vec2 pointer;                    // +5C: in GUI units, 0..1 over a 4:3 screen
    Vec2 pointerStep;                // +64: movement of this frame
    Ptr32<GuiWidget> onlyPage;       // +6C: when set, only this page is hit-tested
    uint8_t withoutPointer;          // +70: 1 during an Update that leaves the pointer alone
    uint8_t unknown71[3];
    Ptr32<GuiWidget> parked74;       // +74, +78: put to (-1, -1) and hidden at the start of every Update (tooltips? a guess)
    Ptr32<GuiWidget> parked78;
};
static_assert(offsetof(GuiManager, pages) == 0x14 && sizeof(Vector<PageSlot>) == 0x10 && offsetof(GuiManager, loadedScene) == 0x30);
static_assert(offsetof(GuiManager, pointerEnabled) == 0x48 && offsetof(GuiManager, cursor) == 0x50 && offsetof(GuiManager, pointer) == 0x5C);
static_assert(offsetof(GuiManager, pointerStep) == 0x64 && offsetof(GuiManager, onlyPage) == 0x6C && offsetof(GuiManager, withoutPointer) == 0x70);
static_assert(offsetof(GuiManager, parked74) == 0x74 && offsetof(GuiManager, parked78) == 0x78);

// a page: a widget context with its own scene; names of the numbers are guesses
struct GuiLayer {
    GuiWidget widget;
    uint8_t unknownE4[0x1C];
    uint32_t value100, value104, value108;
    float nearPlane, farPlane;       // +10C, +110: 0.1 and 1000 (guess)
    float value114;
    uint32_t value118;
    float value11C;
};
static_assert(offsetof(GuiLayer, value100) == 0x100 && offsetof(GuiLayer, nearPlane) == 0x10C && sizeof(GuiLayer) == 0x120);

inline const Display* display() { return global<Ptr32<const Display>>(game::kDisplay); }

// result of the search for the widget under the pointer
struct HitTest {
    Ptr32<GuiWidget> widget;         // nullptr = none
    Vec2 pointer;
    float depth;                     // of that widget; the smaller one wins
};
static_assert(sizeof(HitTest) == 0x10);
inline HitTest& hitTest() { return global<HitTest>(game::kHitTest); }

// the input backend keeps its pointer devices in a vector at +90h; the first one is the mouse
struct PointerDevice {
    uint32_t vtable;
};
struct InputBackend {
    uint8_t unknown00[0x90];
    Vector<Ptr32<PointerDevice>> pointers;
};
static_assert(offsetof(InputBackend, pointers) == 0x90);
inline PointerDevice* mouse() {
    const InputBackend* const input = global<Ptr32<const InputBackend>>(game::kInputManager);
    return input->pointers.size() == 0 ? nullptr : static_cast<PointerDevice*>(input->pointers.first[0]);
}
inline int32_t mouseX(const PointerDevice* device) { return vcall<int32_t, 0x3C>(device); }
inline int32_t mouseY(const PointerDevice* device) { return vcall<int32_t, 0x40>(device); }

// ---------------------------------------------------------------- virtual functions of a widget
inline void deleteWidget(GuiWidget* widget) { vcall<void, 0x04>(widget, 1); }
inline void releaseNodes(GuiWidget* widget) { vcall<void, 0x20>(widget); }

// ---------------------------------------------------------------- game functions
inline void setResolved(GuiWidget* widget, const Vec3* screen) { game::guiWidgetSetResolvedPosition(widget, screen); }
inline int32_t compareNoCase(const char* a, const char* b) { return game::stricmp(a, b); }
inline const NativeString* concat(const NativeString* a, NativeString* out, const NativeString* b) { return game::nativeStringConcat<const NativeString*>(a, out, b); }
inline void copyPages(Vector<PageSlot>* to, const Vector<PageSlot>* from) { game::copyPages<void*>(to, from); }
inline void setNodeParent(SceneNode* node, SceneNode* parent) { game::nodeSetParent(node, parent); }
inline void setNodeRoot(SceneNode* node, uint32_t root) { game::nodePropagateRootRegistration(node, root); }
inline void unlinkChildNode(SceneNode* node, SceneNode* child) { game::nodeUnlinkChild(node, child); }
inline void unlinkAndReleaseNode(SceneNode* node) { game::nodeUnlinkAndRelease(node); }

// same text, case ignored
inline bool sameName(const NativeString* a, const NativeString* b) {
    return a->length == b->length && (a->length == 0 || compareNoCase(a->text, b->text) == 0);
}

}  // namespace gui::gui_manager_widget
