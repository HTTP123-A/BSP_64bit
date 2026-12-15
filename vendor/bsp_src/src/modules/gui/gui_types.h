// gui_types.h - the widget tree of the game's menus and HUD, shared by every package of modules/gui.
// Layouts proven by use; names of fields marked "not proven" are guesses from use.
// Packages may add classes of their own in their header; a field found here later: name it here, never change an offset.
#pragma once
#include <bit>
#include "game_calls.h"

namespace gui {

struct Colour { float r, g, b, a; };
static_assert(sizeof(Colour) == 16);

// node of the 3D scene the GUI is drawn with; opaque here
struct SceneNode {
    uint32_t vtable;
    uint8_t unknown04[0x58];
    uint8_t flags5C;                 // bit 1: the world matrix is up to date
    uint8_t unknown5D[0x43];
    uint32_t notificationContext;    // +A0
    uint8_t unknownA4[0x6C];
    Vec3 forward;                    // +110: third row of the world matrix
    float unknown11C;
    Vec3 worldPosition;              // +120
    uint8_t unknown12C[0xC];
    uint32_t flags138;
};
static_assert(offsetof(SceneNode, flags5C) == 0x5C && offsetof(SceneNode, notificationContext) == 0xA0 && offsetof(SceneNode, forward) == 0x110);
static_assert(offsetof(SceneNode, worldPosition) == 0x120 && offsetof(SceneNode, flags138) == 0x138);

// std::list<GuiWidget*> of the game's library: a ring of nodes through a sentinel (head); head->next = first child, head = end()
struct GuiWidget;
struct WidgetListNode {
    Ptr32<WidgetListNode> next, prev;
    Ptr32<GuiWidget> widget;
};
static_assert(sizeof(WidgetListNode) == 12);
struct WidgetList {
    uint32_t unknown00;
    Ptr32<WidgetListNode> head;
    uint32_t size;
};
static_assert(sizeof(WidgetList) == 12);

// a std::vector of the game's library as the functions see it (first word = allocator / proxy)
template <class T> struct Vector {
    uint32_t unknown00;
    Ptr32<T> first, last, capacityEnd;
    // MSVC's size(): 0 without memory
    // 32-bit arithmetic in x64 too
    uint32_t size() const {
        if (static_cast<T*>(first) == nullptr) return 0;
        const int32_t bytes = static_cast<int32_t>(addressOf(last) - addressOf(first));      // 32-bit arithmetic in x64 too
        if constexpr (std::has_single_bit(sizeof(T))) {
            constexpr int shift = std::countr_zero(sizeof(T));
            return static_cast<uint32_t>(bytes >> shift);
        } else {
            return static_cast<uint32_t>(bytes / static_cast<int32_t>(sizeof(T)));
        }
    }
};

// what is deleted when its last user lets go
struct Counted {
    uint32_t vtable;
    int32_t references;
};

// growing pointer array of the GUI (data, size, capacity)
template <class T> struct PtrArray {
    Ptr32<Ptr32<T>> data;
    int32_t size, capacity;
};

struct TimedEntry {                  // an animation or a fade on its way
    uint32_t vtable;
    float value04;
    uint32_t parameter;
    float value0C, value10;
};
struct GuiWidget {
    uint32_t vtable;
    uint32_t value04;                // 1 after CopyConstruct (a reference count? not proven)
    float layoutX;                   // +08: x before the wide-screen shift
    Vec3 position;                   // +0C: relative to the parent's top-left corner; z = depth
    float pivot[2];                  // +18: fractions of the size
    float size[2];                   // +20
    float scale[2];                  // +28
    float hitOffset[2];              // +30
    float hitClip[4];                // +38: left, right, top, bottom limits of the hit test, 0 = none
    float value48;                   // +48
    Ptr32<SceneNode> sceneNode;      // +4C: draws the widget; its name is the widget's name
    Colour colour;                   // +50: diffuse colour; alpha = +5C
    uint32_t cloneFlagsIndex;        // +60
    WidgetList children;             // +64
    Ptr32<GuiWidget> parent;         // +70
    uint8_t flag74, flag75, flag76;
    uint8_t flag77;                  // +77: nonzero = left out of the hit test
    uint8_t handlesInput;            // +78
    uint8_t doubleClickMode;         // +79
    uint8_t unknown7A[2];
    float pressTime;                 // +7C
    float clock;                     // +80
    uint8_t flag84;
    uint8_t flag85;                  // is drawn (guess)
    uint8_t unknown86[2];
    PtrArray<TimedEntry> timedEntries;   // +88: animations and fades running on the widget; empty places are nullptr
    float value94;
    uint8_t unknown98[0xC];
    uint32_t valueA4[8];
    float valueC4;
    uint8_t unknownC8[0xC];
    uint8_t hovered;                 // +D4
    uint8_t unknownD5[3];
    uint32_t valueD8;
    uint32_t handler;                // +DC: object told about the pointer
    int32_t wideScreenAnchor;        // +E0
};
static_assert(offsetof(GuiWidget, layoutX) == 8 && offsetof(GuiWidget, position) == 0xC && offsetof(GuiWidget, pivot) == 0x18 && offsetof(GuiWidget, size) == 0x20);
static_assert(offsetof(GuiWidget, scale) == 0x28 && offsetof(GuiWidget, hitOffset) == 0x30 && offsetof(GuiWidget, hitClip) == 0x38 && offsetof(GuiWidget, value48) == 0x48);
static_assert(offsetof(GuiWidget, sceneNode) == 0x4C && offsetof(GuiWidget, colour) == 0x50);
static_assert(offsetof(GuiWidget, cloneFlagsIndex) == 0x60 && offsetof(GuiWidget, children) == 0x64);
static_assert(offsetof(GuiWidget, parent) == 0x70 && offsetof(GuiWidget, flag74) == 0x74 && offsetof(GuiWidget, handlesInput) == 0x78 && offsetof(GuiWidget, pressTime) == 0x7C);
static_assert(offsetof(GuiWidget, clock) == 0x80 && offsetof(GuiWidget, timedEntries) == 0x88 && offsetof(GuiWidget, value94) == 0x94 && offsetof(GuiWidget, valueA4) == 0xA4);
static_assert(offsetof(GuiWidget, valueC4) == 0xC4 && offsetof(GuiWidget, hovered) == 0xD4 && offsetof(GuiWidget, handler) == 0xDC && sizeof(GuiWidget) == 0xE4);

// ---- game functions many packages call (typed once here)
inline uint32_t hasGeometry(const SceneNode* node) { return game::generatedModelHasGeometry(node); }
inline void* geometry(const SceneNode* node, int32_t index) { return game::generatedModelGetGeometry<void*>(node, index); }        // (a MeshObject)
inline uint32_t meshElementCount(const void* mesh) { return game::meshObjectGetCount58(mesh); }
inline void* meshElement(const void* mesh, int32_t index) { return game::meshObjectGetElement(mesh, index); }          // material at +20h
struct Material {
    uint8_t unknown00[0x7C];
    Ptr32<void> effect;              // +7C
};
struct MeshElement {
    uint8_t unknown00[0x10];
    int32_t vertexCount;             // +10
    uint32_t unknown14;
    int32_t primitiveCount;          // +18
    uint32_t unknown1C;
    Ptr32<Material> material;        // +20
};
static_assert(offsetof(Material, effect) == 0x7C && offsetof(MeshElement, material) == 0x20);
struct MeshObject {
    uint8_t unknown00[0x60];
    Ptr32<Counted> indexStream;      // +60
};
static_assert(offsetof(MeshObject, indexStream) == 0x60);
inline Material* materialOf(const void* element) { return static_cast<const MeshElement*>(element)->material; }
inline Colour* materialDiffuse(const void* material, int32_t index) { return game::materialGetDiffuseColor(material, index); }
inline GuiWidget* findChild(const GuiWidget* widget, const NativeString* name) { return game::guiWidgetFindChildByName(widget, name, 1); }
inline const Vec3* resolvedPosition(const GuiWidget* widget, Vec3* scratch) { return game::guiWidgetGetResolvedPosition(widget, scratch); }
inline void recomposeLocalTransform(GuiWidget* widget) { game::guiWidgetRecomposeLocalTransform(widget); }
inline void refreshLocalBounds(GuiWidget* widget) { game::guiWidgetRefreshLocalBounds(widget); }
inline void invalidParameter() { game::unmatched(); }                                                       // library: bad iterator / index; ends the program

// ---- strings made for one call: the game makes a NativeString on the stack from a text, passes it and gives the memory back
inline void* stringPool() { return game::sizedStoragePoolGetSingleton(); }
inline void releaseString(const NativeString& s) {                                                                      // the game's inlined destructor
    if (s.text != nullptr) game::sizedStoragePoolReturnBlock(stringPool(), static_cast<char*>(s.text), s.length + 1, 1);
}
inline void resizeString(NativeString* s, uint32_t length, bool keep) { game::nativeStringResize(s, length, static_cast<uint32_t>(keep)); }
struct TempString : NativeString {
    TempString() { length = 0; text = nullptr; }
    // inlined constructor from a text: Resize(length, 1), then the bytes with the closing 0 are copied into the new memory
    explicit TempString(const char* from) : TempString() {
        resizeString(this, static_cast<uint32_t>(std::strlen(from)), true);
        if (text != nullptr) std::memcpy(text, from, length + 1);
    }
    ~TempString() { releaseString(*this); }
    TempString(const TempString&) = delete;
    TempString& operator=(const TempString&) = delete;
};

}  // namespace gui
