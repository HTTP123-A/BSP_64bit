// assorted.h - the small rest of the model group: collision mesh resources, flags, classes with a model, pools, a few functions that landed here by name.
#pragma once
#include "mesh_types.h"

namespace anim::assorted {

// ------------------------------------------------------------------------------------------------ collision mesh resources (MGeomMesh)
struct CollisionElement {            // see trace.h Element
    uint32_t vtable;
    uint8_t unknown04[0x10];
    Ptr32<uint16_t> order, orderEnd, orderCapacity;
    Ptr32<Vec3> lows, highs;
    uint32_t unknown28;
};
static_assert(offsetof(CollisionElement, order) == 0x14 && offsetof(CollisionElement, lows) == 0x20 && sizeof(CollisionElement) == 0x2C);
struct CollisionResource : RefCounted {
    Vector<CollisionElement> elements;   // +08
    Vector<Vec3> corners;                // +18
    Vector<uint8_t> triangles;           // +28
    Vec3 low, high;                      // +38: the box around everything
};
static_assert(offsetof(CollisionResource, corners) == 0x18 && offsetof(CollisionResource, triangles) == 0x28 && offsetof(CollisionResource, low) == 0x38);
static_assert(sizeof(CollisionResource) == 0x50);

inline void __fastcall destroyElement(CollisionElement* self) {
    self->vtable = game::kCollisionElementVtable;
    if (self->lows) freeArray(self->lows);
    if (self->highs) freeArray(self->highs);
    if (self->order) freeBlock(self->order);
    self->order = self->orderEnd = self->orderCapacity = nullptr;
}

// after loading: the box around all corners, then the tree of every part
inline void __fastcall buildBounds(CollisionResource* self) {
    self->low = {3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f};
    self->high = {-3.4028234663852886e+38f, -3.4028234663852886e+38f, -3.4028234663852886e+38f};
    for (const Vec3* corner = self->corners.first; corner != self->corners.last; ++corner) {
        if (self->low.x > corner->x) self->low.x = corner->x;
        if (self->low.y > corner->y) self->low.y = corner->y;
        if (self->low.z > corner->z) self->low.z = corner->z;
        if (corner->x > self->high.x) self->high.x = corner->x;
        if (corner->y > self->high.y) self->high.y = corner->y;
        if (corner->z > self->high.z) self->high.z = corner->z;
    }
    const Vector<CollisionElement>& elements = self->elements;
    const int32_t count = elements.first ? static_cast<int32_t>(addressOf(elements.last) - addressOf(elements.first)) / static_cast<int32_t>(sizeof(CollisionElement)) : 0;
    for (int32_t i = 0; i < count; ++i) game::geomMeshPartBuildTree(elements.first + i);
}

inline void __fastcall destroyResource(CollisionResource* self) {
    if (self->triangles.first) freeBlock(self->triangles.first);
    self->triangles.first = self->triangles.last = self->triangles.capacityEnd = nullptr;
    if (self->corners.first) freeBlock(self->corners.first);
    self->corners.first = self->corners.last = self->corners.capacityEnd = nullptr;
    game::vectorTidyGeomMeshElement(&self->elements);
    game::resourceItemDestroyReferenceBase(self);
}

// a collision mesh from a node of the model file
inline CollisionResource* __stdcall parseResource(void* node) {
    void* const memory = operatorNewItem(sizeof(CollisionResource));
    CollisionResource* const item = memory ? game::geomMeshResourceItemConstruct(memory) : nullptr;
    game::geomMeshResourceParserParsePayload(item, node);
    return item;
}

// registers the resource type "MGeomMesh"
inline void __cdecl registerResourceType() {
    if (global<uint8_t>(game::kCollisionTypeIsRegistered)) return;
    global<uint8_t>(game::kCollisionTypeIsRegistered) = 1;
    global<uint32_t>(game::kCollisionTypeName) = game::kCollisionResourceName;                        // the text "MGeomMesh"
    game::initializeSceneResource(ptr<void>(game::kSceneResourceType));
    const uint32_t low = global<uint32_t>(game::kSceneResourceType), high = global<uint32_t>(game::kSceneResourceTypeHigh);
    global<uint32_t>(game::kCollisionTypeLow) = low;
    global<uint32_t>(game::kCollisionTypeHigh) = high;
    uint32_t* const counter = game::typeIdGetCounterSingleton();
    const uint32_t id = counter[1];
    counter[1] = id + 1;
    global<uint32_t>(game::kCollisionTypeNumber) = id;
}

// ------------------------------------------------------------------------------------------------ flags on masts
inline Model* __fastcall constructFlag(Model* self, int /*edx*/, const NativeString* name, void* argument) {
    game::generatedModelConstruct<uint32_t>(self, name);
    self->vtable = game::kFlagVtable;
    game::flagParamsInitDefaults(&self->poolChunk);                  // +184: the flag's own values
    game::flagModelSetup(self, argument);
    return self;
}
struct FlagModel : RefCounted {
    uint8_t unknown008[0x184];
    NativeString name;               // of its cloth? not known
};
static_assert(offsetof(FlagModel, name) == 0x18C);
inline void __fastcall destroyFlag(FlagModel* self) {
    self->vtable = game::kFlagVtable;
    freeString(self->name);
    game::modelDestroy(self);
}

// ------------------------------------------------------------------------------------------------ pools
struct PoolBase {
    uint32_t vtable;
    uint32_t next, previous;         // all pools of the game are in one list
    CountedSection lock;             // +0C
    Ptr32<uint32_t> chunks;          // +28: addresses
    uint32_t chunkCount, chunkCapacity;
    int32_t freeChunk;               // +34
};
static_assert(offsetof(PoolBase, lock) == 0xC && offsetof(PoolBase, chunks) == 0x28 && offsetof(PoolBase, freeChunk) == 0x34);

inline void __fastcall destroyGuiModelPool(PoolBase* self) {
    self->vtable = game::kGuiModelPoolVtable;
    for (uint32_t i = 0; i < self->chunkCount; ++i) freeBlock(ptr<void>(self->chunks[i]));
    if (self->chunks) freeArray(self->chunks);
    while (self->lock.depth > 0) self->lock.leave();
    callImported(game::kImportDeleteCriticalSection, &self->lock);                          // DeleteCriticalSection
    const uint32_t next = self->next;
    self->vtable = game::kPoolBaseVtable;
    if (next != 0) ptr<PoolBase>(next)->previous = self->previous;
    else global<uint32_t>(game::kLastPool) = self->previous;
    if (const uint32_t previous = self->previous) ptr<PoolBase>(previous)->next = self->next;
}

// frees chunks whose 8 places are all free
inline void __fastcall trimBushPool(PoolBase* self) {
    constexpr uint32_t kPlaces = 8, kPlaceSize = 0x18C, kChunkNumber = 0x188, kFreeCount = 0xC70;
    const auto freeCount = [](uint32_t chunk) { return global<const uint16_t>(chunk + kFreeCount); };
    for (uint32_t i = 0; i < self->chunkCount;) {
        const uint32_t chunk = self->chunks[i];
        if (freeCount(chunk) != kPlaces) {
            ++i;
            continue;
        }
        freeBlock(ptr<void>(chunk));
        self->chunks[i] = self->chunks[self->chunkCount - 1];     // the last chunk moves here
        --self->chunkCount;
        if (i < self->chunkCount)
            for (uint32_t k = 0; k < kPlaces; ++k) global<uint32_t>(self->chunks[i] + k * kPlaceSize + kChunkNumber) = i;
    }
    self->freeChunk = -1;
    for (uint32_t i = 0; i < self->chunkCount; ++i) {
        if (freeCount(self->chunks[i]) == 0) continue;
        self->freeChunk = static_cast<int32_t>(i);
        break;
    }
}

inline uint32_t __cdecl makeNodePool() {
    game::nativeNodePoolConstruct(ptr<void>(game::kNodePool));
    return game::atExit(ptr<void>(game::kDestroyNodePool));       // atexit
}

// ------------------------------------------------------------------------------------------------ classes and kinds
// the number of a word in a list of the game, -1 = not in it
inline int32_t __fastcall categoryOf(const char* name) {
    const uint32_t* const words = ptr<const uint32_t>(game::kMeshCategoryWords);
    for (int32_t i = 0; words[i] != 0; ++i)
        if (game::cStringCompareInsensitive(name, words[i]) == 0) return i;
    return -1;
}

// one of the type numbers between first and end? (numbers given out at start, so they are in memory)
inline bool inTypeList(uint32_t first, uint32_t end, uint32_t type) {
    for (uint32_t at = first; at != end; at += 4)
        if (global<const uint32_t>(at) == type) return true;
    return false;
}
inline bool __stdcall isGuiCurve(uint32_t type) { return inTypeList(game::kGuiCurveTypes, game::kGuiCurveTypesEnd, type); }
inline bool __stdcall isSceneType(uint32_t type) { return inTypeList(game::kSceneTypes, game::kSceneTypesEnd, type); }

// the same object when it is a bomb platform
inline void* __fastcall asBombPlatform(void* self) { return self != nullptr && vcall<bool, 0x5C>(self, 0x25) ? self : nullptr; }

struct WeaponGroup {
    uint8_t unknown00[0x44];
    uint32_t kind;                   // 0 = anything goes
};
static_assert(offsetof(WeaponGroup, kind) == 0x44);
// does the group hold a weapon for the role it stands for?
inline bool __fastcall holdsRole(const WeaponGroup* self) {
    const auto any = [self](uint32_t role) { return game::hudWeaponGroupAnyEntryHasRole(self, role); };
    switch (self->kind) {
    case 0: return true;
    case 1: return any(2);
    case 2: return any(2) || any(3);
    case 3: return any(4);
    case 4: return any(5);
    case 5: return any(7);
    default: return false;
    }
}

inline void* __fastcall constructAnimClass(uint32_t* self) {
    game::namedClassBaseConstruct(self);
    *self = game::kAnimClassVtable;
    return self;
}
inline void __fastcall closeAnimRegistry(uint32_t* self) {
    global<uint32_t>(game::kAnimClassRegistry) = 0;
    *self = game::kSingletonBaseVtable;
}

struct HardwareInfo {
    uint8_t unknown00[0x28];
    int32_t gpuRow;                  // in the game's table of 12 byte rows, -1 = not known
};
static_assert(offsetof(HardwareInfo, gpuRow) == 0x28);
// the text in a table of 12 byte rows; -1 = the first row
inline uint32_t __fastcall gpuName(const HardwareInfo* self) {
    const int32_t row = self->gpuRow;
    return global<const uint32_t>(game::kGpuNames + (row == -1 ? 0u : static_cast<uint32_t>(row) * 12));
}

inline uint32_t* __fastcall constructPreview(uint32_t* self) {
    const float identity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    self[1] = 1;                     // one reference
    self[0] = game::kPreviewVtable;
    self[2] = self[3] = self[4] = self[5] = 0;
    self[6] = 2;
    game::matrixCopy4x4X87(self + 8, &identity[0]);
    self[7] = 0;
    return self;
}

struct CaptainCamera {
    uint8_t unknown000[0x3AC];
    uint32_t ship;
    uint8_t unknown3B0[0x44];
    uint32_t value3F4;
    float value3F8, value3FC;
};
static_assert(offsetof(CaptainCamera, ship) == 0x3AC && offsetof(CaptainCamera, value3F4) == 0x3F4);
inline void __fastcall copyCaptainCamera(CaptainCamera* self, int /*edx*/, const CaptainCamera* from) {
    if (self->ship != from->ship) return;
    game::shipCameraCopyState(self, from);
    self->value3F4 = from->value3F4;
    self->value3F8 = from->value3F8;
    self->value3FC = from->value3FC;
}

// ------------------------------------------------------------------------------------------------ models and moving pictures in menus
struct GuiModel {
    uint8_t unknown00[0xEC];
    uint32_t model;                  // in the scene (guess)
    Ptr32<RefCounted> scene;
};
static_assert(offsetof(GuiModel, scene) == 0xF0);
inline void __fastcall releaseGuiScene(GuiModel* self) {
    if (RefCounted* const old = self->scene) {
        release(old);
        self->scene = nullptr;
    }
    self->model = 0;
    game::guiWidgetReleaseSceneNodes(self);
}
struct IconPicture { uint8_t unknown00[0x40]; };
struct AnimatedIcon {
    uint8_t unknown000[0xF4];
    Ptr32<IconPicture> first, last;
    uint8_t unknown0FC[0x46];
    uint8_t startsAtFirst;
};
static_assert(offsetof(AnimatedIcon, first) == 0xF4 && offsetof(AnimatedIcon, startsAtFirst) == 0x142);
// starts with the last picture unless the file says otherwise
inline void __fastcall animIconLoaded(AnimatedIcon* self) {
    game::guiIconResetToFirstState(self);
    if (self->startsAtFirst) return;
    const int32_t pictures = self->first ? static_cast<int32_t>(addressOf(self->last) - addressOf(self->first)) / static_cast<int32_t>(sizeof(IconPicture)) : 0;
    vcall<void, 0x88>(self, pictures - 1, 0, 1.0f);
}

}  // namespace anim::assorted
