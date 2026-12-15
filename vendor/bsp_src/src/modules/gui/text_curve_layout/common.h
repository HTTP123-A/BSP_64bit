// common.h - locks, memory, strings and the widget classes used here
#pragma once
#include "../gui_common.h"

namespace gui::text_curve_layout {

// ---- game texts and constants passed on by address

// ---- Windows functions through the import table of the game (stdcall, one pointer)
inline void initializeLock(void* section) { callImport<void>(game::kInitializeSection, section); }
inline void leaveLock(void* section) { callImport<void>(game::kImportLeaveCriticalSection, section); }
inline void deleteLock(void* section) { callImport<void>(game::kImportDeleteCriticalSection, section); }
inline void enterLock(void* section) { callImport<void>(game::kImportEnterCriticalSection, section); }

// ---- memory of the game's library; free exists at two addresses, the calls are kept as they are
inline void* newMemory(uint32_t bytes) { return game::allocate<void*>(bytes); }
inline void* newArray(uint32_t bytes) { return game::allocateArray<void*>(bytes); }

inline void releaseShared(Counted* object) {
    if (atomicDecrement(&object->references) == 0) vcall<void, 0>(object);
}

// ---- strings
// inlined copy constructor
inline void constructString(NativeString* to, const NativeString* from) {
    to->length = 0;
    to->text = nullptr;
    assignString(to, from);
}
// a NativeString made by a call, given back at the end of the scope
struct NamedString : NativeString {
    explicit NamedString(const char* from) { made = game::nativeStringAssign<NativeString*>(static_cast<const NativeString*>(this), from); }
    ~NamedString() { releaseString(*this); }
    NamedString(const NamedString&) = delete;
    NamedString& operator=(const NamedString&) = delete;
    NativeString* made;                                     // what the constructor answers: this string
};

inline void releaseWide(const WideString& s) {
    if (s.text != nullptr) game::sizedStoragePoolReturnBlock(stringPool(), static_cast<uint16_t*>(s.text), s.length * 2 + 2, 1);
}
inline WideString* wideFromText(WideString* out, const char* text) { return game::wideStringConstructFromCString<WideString*>(out, text); }
inline const char* textOrEmpty(const NativeString* s) { return s->text != nullptr ? static_cast<const char*>(s->text) : ""; }

// ---- widget classes (names of unnamed values: not known)

// growing array of the GUI (data, size, capacity; a negative capacity marks memory that is not its own: guess)
struct RawArray {
    Ptr32<void> data;
    int32_t size, capacity;
};
static_assert(sizeof(RawArray) == 12);

struct GuiCurve : GuiWidget {
    uint8_t unknownE4[8];
    RawArray pairsEC;                                       // 8-byte elements
    RawArray floatsF8;
    NativeString name104;
    RawArray pairs10C;                                      // 8-byte elements
    uint8_t unknown118[0x14];
    Ptr32<Counted> shared12C;
    uint32_t unknown130;
    Ptr32<void> vectorFirst, vectorLast, vectorEnd;         // +134
    uint32_t poolBlock;                                     // +140: number of its block in the pool
};
static_assert(offsetof(GuiCurve, floatsF8) == 0xF8 && offsetof(GuiCurve, pairs10C) == 0x10C && offsetof(GuiCurve, shared12C) == 0x12C);
static_assert(offsetof(GuiCurve, vectorFirst) == 0x134 && offsetof(GuiCurve, poolBlock) == 0x140 && sizeof(GuiCurve) == 0x144);

// widget of four numbers that rebuilds itself when they change (class not known)
struct QuadWidget : GuiWidget {
    uint8_t unknownE4[0x10];
    float firstPair[2];                                     // +F4
    uint32_t unknownFC;
    float secondPair[2];                                    // +100
};
static_assert(offsetof(QuadWidget, firstPair) == 0xF4 && offsetof(QuadWidget, secondPair) == 0x100);

struct GuiLine : GuiWidget {
    uint8_t unknownE4[8];
    Vector<Vec2> newPoints;                                 // +EC: points not yet in the vertex stream
    int32_t drawnCount;                                     // +FC: points in the streams
    int32_t capacity;                                       // +100: points asked for; the streams have twice the room
    uint32_t poolBlock;                                     // +104
};
static_assert(offsetof(GuiLine, newPoints) == 0xEC && offsetof(GuiLine, drawnCount) == 0xFC && offsetof(GuiLine, poolBlock) == 0x104 && sizeof(GuiLine) == 0x108);

struct CameraStore {
    uint8_t unknown00[0x20];
    int32_t users;
};
struct GuiLayer : GuiWidget {
    uint8_t unknownE4[8];
    uint32_t sceneRoot;                                     // +EC: given to the scene node (meaning guessed)
    Ptr32<CameraStore> cameraStore;                         // +F0
    uint8_t unknownF4, sharesCamera;                        // +F5
    uint8_t unknownF6[2];
    float valueF8;
    int32_t priority;                                       // +FC
    NativeString name;                                      // +100
    uint32_t value108;
    float value10C, value110, value114;                     // 0.1, 1000, 1 after construction (near and far plane, scale: guess)
    int32_t currentPriority;                                // +118
    float renderOrder;                                      // +11C
    uint8_t flag120, flag121;
    uint8_t unknown122[2];
    uint32_t poolBlock;                                     // +124
};
static_assert(offsetof(GuiLayer, cameraStore) == 0xF0 && offsetof(GuiLayer, sharesCamera) == 0xF5 && offsetof(GuiLayer, priority) == 0xFC && offsetof(GuiLayer, name) == 0x100);
static_assert(offsetof(GuiLayer, currentPriority) == 0x118 && offsetof(GuiLayer, flag120) == 0x120 && offsetof(GuiLayer, poolBlock) == 0x124 && sizeof(GuiLayer) == 0x128);

struct GuiScrollbar : GuiWidget {
    uint8_t unknownE4[8];
    float value;                                            // +EC
    float minimum, maximum;
    uint32_t unknownF8;
    uint32_t poolBlock;                                     // +FC
};
static_assert(offsetof(GuiScrollbar, value) == 0xEC && offsetof(GuiScrollbar, poolBlock) == 0xFC && sizeof(GuiScrollbar) == 0x100);

struct GridColumn {
    float width;
    Vector<Ptr32<GuiWidget>> cells;
};
static_assert(sizeof(GridColumn) == 0x14);
// the grid is a scroll area with columns; its scroll area part starts at +110
struct GuiGrid : GuiWidget {
    uint8_t unknownE4[8];
    Vector<GridColumn> columns;                             // +EC
    uint32_t unknownFC[2];
    float cellSize[2];                                      // +104
    uint8_t flag10C;
    uint8_t unknown10D[3];
    float offset[2];                                        // +110: 0 or negative
    Ptr32<GuiWidget> visualGroup;                           // +118: the group that is moved
    float contentSize[2];                                   // +11C
};
static_assert(offsetof(GuiGrid, columns) == 0xEC && offsetof(GuiGrid, cellSize) == 0x104 && offsetof(GuiGrid, offset) == 0x110 && offsetof(GuiGrid, visualGroup) == 0x118);
static_assert(offsetof(GuiGrid, contentSize) == 0x11C);

// the fields of the mesh, its streams and its format the line code touches
struct VertexFormat : Counted {
    uint8_t unknown08[0xC4];
    int32_t vertexSize;                                     // +CC
};
static_assert(offsetof(VertexFormat, vertexSize) == 0xCC);

inline MeshElement* firstElement(const MeshObject* mesh) { return static_cast<MeshElement*>(meshElement(mesh, 0)); }
inline void rebuildVertexLayout(MeshElement* element, MeshObject* mesh) { game::drawSectionRebuildVertexLayout(element, mesh); }
inline GuiWidget* findChildBySuffix(const GuiWidget* widget, const NativeString* suffix) { return game::guiWidgetFindChildByNameSuffix(widget, suffix); }

}  // namespace gui::text_curve_layout
