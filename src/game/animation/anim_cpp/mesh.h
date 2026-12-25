// mesh.h - meshes: their memory pool, making, copying and giving them back, and reading them from the structured model file.
#pragma once
#include "slot_pool.h"

namespace anim::mesh {

// ------------------------------------------------------------------------------------------------ pool
using MeshChunk = SlotChunk<Mesh>;
using MeshPool = SlotPool<Mesh>;
static_assert(sizeof(MeshChunk) == 0x1844 && offsetof(MeshPool, chunks) == 0x28 && offsetof(MeshPool, freeChunk) == 0x34);
inline MeshPool* meshPool() { return ptr<MeshPool>(game::kMeshPool); }

inline Mesh* __fastcall allocateSlot(MeshPool* self) {
    return takeSlot(self, [](void* memory, uint32_t number) { return game::meshObjectPoolConstructChunk(memory, number); });
}

// the operator new of a mesh
inline Mesh* __cdecl allocate() { return game::meshObjectPoolAllocateSlot<Mesh*>(meshPool()); }

inline void __fastcall returnSlot(MeshPool* self, int /*edx*/, Mesh* slot) { giveSlotBack(self, slot); }

// an empty mesh with one reference
inline Mesh* __fastcall construct(Mesh* self) {
    self->vtable = game::kMeshVtable;
    self->references = 1;
    self->unknown08 = 0;
    for (LodPhase& phase : self->lodPhases) phase.from = -1.0e10f, phase.to = 1.0e10f;
    self->lodPhaseCount = 0;
    self->sections.data = nullptr;
    self->sections.size = self->sections.capacity = 0;
    self->indexStream = nullptr;
    self->vertexStreamCount = 0;
    self->weightMapNames.data = nullptr;
    self->weightMapNames.size = self->weightMapNames.capacity = 0;
    self->hasSphere = 0;
    self->sphere = {};
    self->lodValue = 1.0f;
    self->hasBox = 0;
    return self;
}

// drops the streams, the sections and the names
inline void __fastcall destroy(Mesh* self) {
    self->vtable = game::kMeshVtable;
    if (IndexStream* const stream = self->indexStream) {
        release(stream);
        self->indexStream = nullptr;
    }
    Ptr32<VertexStream>* const end = &self->vertexStreams[0] + self->vertexStreamCount;
    for (Ptr32<VertexStream>* stream = &self->vertexStreams[0]; stream != end; ++stream)
        if (VertexStream* const old = *stream) release(old);
    game::meshObjectClearDrawSectionOwners(self);                                   // the sections
    game::nativeStringVectorResize(&self->weightMapNames, 0);
    freeArray(self->weightMapNames.data);
    game::pointerVectorResizeZeroed(&self->sections, 0);
    freeArray(self->sections.data);
    self->vtable = game::kRefCountedVtable;
    game::refCountedDestroyBase(self);
}

inline Mesh* __fastcall deletingDestructor(Mesh* self, int /*edx*/, uint32_t flags) {
    game::meshObjectDestroy(self);
    if (flags & 1) game::meshObjectPoolReturnSlot(meshPool(), self);
    return self;
}

// room for at least `wanted` sections, never less than 4
inline void __fastcall reserveSections(Array<Ptr32<DrawSection>>* self, int /*edx*/, int32_t wanted) {
    if (wanted < 4) wanted = 4;
    if (self->capacity >= wanted) return;
    auto* const grown = static_cast<Ptr32<DrawSection>*>(operatorNew(static_cast<uint32_t>(wanted) * 4));
    for (int32_t i = 0; i < self->size; ++i) grown[i] = self->data[i];
    freeArray(self->data);
    self->data = grown;
    self->capacity = wanted;
}

// section number `index`, not checked
inline DrawSection* __fastcall section(const Mesh* self, int /*edx*/, int32_t index) { return self->sections.data[index]; }

// the sphere around a section
inline void __fastcall setSectionBounds(DrawSection* self, int /*edx*/, const Sphere* bounds) {
    const Sphere copy = *bounds;
    self->bounds = copy;
}

// ------------------------------------------------------------------------------------------------ copies
enum CloneFlags : uint32_t { kCloneObject = 2, kCloneMaterials = 6, kCloneIndices = 8, kCloneVertices = 0x10 };

// without memory the part is missing in the copy
inline void copySection(Array<Ptr32<DrawSection>>& sections, const DrawSection* from, bool ownMaterial) {
    void* const memory = game::drawSectionPoolAllocateStaticSlot();
    if (memory == nullptr) return;
    DrawSection* const copy = game::drawSectionCopyConstruct(memory, from);
    if (ownMaterial) {
        Material* const own = cloneMaterial(copy->material);
        setSectionMaterial(copy, own);
        release(own);
    }
    if (sections.size == sections.capacity) {
        const int32_t doubled = sections.capacity * 2;
        game::meshSectionPointersReserve(&sections, doubled > 4 ? doubled : 4);
    }
    sections.data[sections.size] = copy;
    ++sections.size;
    addReference(copy);
    release(copy);
}
// fills a fresh mesh from this one. Sections are always copied, streams and materials only when a flag asks for it, else shared
inline void __fastcall copyState(const Mesh* self, int /*edx*/, Mesh* clone, uint32_t flags) {
    clone->lodValue = self->lodValue;
    game::meshCopyLodPhaseArray(static_cast<LodPhase*>(clone->lodPhases), static_cast<const LodPhase*>(self->lodPhases));   // copies the four phases and their count

    if (flags & kCloneIndices) {
        if (IndexStream* const from = self->indexStream) {
            IndexStream* const copy = game::d3D9LogicalIndexStreamClone(from);
            setIndexStream(clone, copy);
            release(copy);
        } else if (IndexStream* const old = clone->indexStream) {
            clone->indexStream = nullptr;
            release(old);
        }
    } else {
        IndexStream* const old = clone->indexStream;
        IndexStream* const shared = self->indexStream;
        if (old != shared) {
            clone->indexStream = shared;
            if (shared) addReference(shared);
            if (old) release(old);
        }
    }

    for (int32_t i = 0; i < self->vertexStreamCount; ++i) {
        VertexStream* const stream = self->vertexStreams[i];
        if (flags & kCloneVertices) {
            VertexStream* const copy = game::d3D9LogicalVertexStreamClone(stream);
            setVertexStream(clone, i, copy);
            release(copy);
        } else {
            setVertexStream(clone, i, stream);
        }
    }

    for (int32_t i = 0; i < self->sections.size; ++i) copySection(clone->sections, self->sections.data[i], (flags & kCloneMaterials) != 0);

    clone->hasSphere = self->hasSphere;
    if (self->hasSphere) clone->sphere = self->sphere;
    clone->hasBox = self->hasBox;
    if (self->hasBox)
        for (int i = 0; i < 6; ++i) clone->box[i] = self->box[i];

    Array<NativeString>& names = clone->weightMapNames;
    game::nativeStringVectorResize(&names, 0);
    game::nativeStringVectorReserve(&names, self->weightMapNames.size);
    for (int32_t i = 0; i < self->weightMapNames.size; ++i) game::nativeStringVectorAppend(&names, &self->weightMapNames.data[i]);
}

// a copy, or the same mesh with one more reference
inline Mesh* __fastcall clone(Mesh* self, int /*edx*/, uint32_t flags, uint32_t /*unused*/) {
    if (!(flags & kCloneObject)) {
        addReference(self);
        return self;
    }
    void* const memory = game::meshObjectPoolAllocateSlot<void*>(meshPool());
    Mesh* const copy = memory ? constructMesh(memory) : nullptr;
    game::meshCopyCloneState(self, copy, flags);
    return copy;
}

// ------------------------------------------------------------------------------------------------ reading from the model file
struct FileNode {                // a node of the structured file: a name and fields
    uint8_t unknown00[0x10];
    NativeString name;
    uint8_t unknown18[8];
    uint32_t bytesLeft;
};
static_assert(offsetof(FileNode, name) == 0x10 && offsetof(FileNode, bytesLeft) == 0x20);
using NodeHandle = Ptr32<FileNode>;

inline uint32_t readNumber(NodeHandle* node) { return game::structuredNodeReadDwordSlot38(node); }
inline float readFloat(NodeHandle* node) { return game::structuredNodeReadFloat(node); }
inline bool hasMore(NodeHandle* node) { return game::structuredNodeHasRemaining(node); }
inline void nextField(NodeHandle* node, NodeHandle* field) { game::structuredNodeCreateChild(node, field); }
inline void skipField(NodeHandle* field) { game::structuredNodeSkipAndDetach(field); }
inline void closeField(NodeHandle* field) { game::structuredNodeHandleRelease(field); }
inline const NativeString* readString(NodeHandle* node, NativeString* to) { return game::structuredNodeHandleReadString(node, to); }
inline int32_t compareNoCase(const char* a, const char* b) { return game::stricmp(a, b); }
// two ways the game compares a field's name: an inlined one that skips a field without a name, and a function
inline bool named(const FileNode* node, const char* name) { return node->name.text != nullptr && compareNoCase(node->name.text, name) == 0; }
inline bool nameIs(const FileNode* node, const char* name) { return game::nativeStringEqualsCStringInsensitive(&node->name, name); }

// the number this kind of resource was given
inline uint32_t __cdecl resourceType() { return global<const uint32_t>(game::kMeshResourceType); }

// count, format (65h = 16 bit, 66h = 32 bit), the indices
inline void __stdcall readIndices(Mesh* mesh, NodeHandle* node) {
    const uint32_t count = readNumber(node);
    const uint32_t format = readNumber(node);
    IndexStream* const stream = createIndexStream(count, 1, format);
    const uint32_t indexSize = format == 0x65 ? 2 : format == 0x66 ? 4 : 0;
    void* const to = vcall<void*, 0xC>(stream, count, 0, 0);             // lock
    if (to) {                                                            // memreview: the card has no room, or the file asks for a buffer that there is not
        game::structuredNodeReadRawBytes(node, to, indexSize * count);
        vcall<void, 0x10>(stream);                                       // unlock
    } else {
        x32::glog("model: no index buffer for %u indices of format %u", count, format);
        skipField(node);
    }
    vcall<void, 0x2C>(stream);
    setIndexStream(mesh, stream);
    release(stream);
}

// names until the field is empty
inline void __stdcall readWeightMapNames(Mesh* mesh, NodeHandle* node) {
    while ((*node)->bytesLeft != 0) {
        NativeString name;
        game::meshAppendWeightMapName(mesh, readString(node, &name));
        freeString(name);
    }
}

// one section: primitive type, four numbers, effect name, then its own fields
inline void __stdcall readSubset(Mesh* mesh, NodeHandle* node) {
    DrawSection* const section = newSection();
    uint32_t primitive = 1;                                              // D3DPT_POINTLIST
    switch (readNumber(node)) {
    case 1: primitive = 3; break;                                        // line strip
    case 2: primitive = 2; break;                                        // line list
    case 3: primitive = 5; break;                                        // triangle strip
    case 4: primitive = 6; break;                                        // triangle fan
    case 5: primitive = 4; break;                                        // triangle list
    default: break;
    }
    section->primitiveType = primitive;
    section->value0C = readNumber(node);
    section->value10 = readNumber(node);
    section->value14 = readNumber(node);
    section->value18 = readNumber(node);

    NativeString effect;
    readString(node, &effect);
    if (effect.text != nullptr && compareNoCase(effect.text, "soldiers.mshd") == 0) {   // "soldiers.mshd" is called "soldier.mshd" now
        resizeString(&effect, 12, 0);
        if (effect.text != nullptr) copyMemory(effect.text, "soldier.mshd", effect.length);
    }
    Material* const material = materialForEffect(&effect);
    setSectionMaterial(section, material);
    release(material);
    game::drawSectionClearVertexStreams(section);                                   // no vertex streams yet

    while (hasMore(node)) {
        NodeHandle field;
        nextField(node, &field);
        if (named(field, "Texture")) {
            game::materialReadTextureField(material, &field);
        } else if (named(field, "LightingSettings")) {
            game::materialReadLightingSettingsField(material, &field);
        } else if (named(field, "BoundingSphere")) {   // read and dropped
            for (int i = 0; i < 4; ++i) readFloat(&field);
        } else if (named(field, "VertexStreamIndex")) {
            const int32_t slot = static_cast<int32_t>(readNumber(&field));
            appendSectionStream(section, vertexStream(mesh, slot));
        } else {
            skipField(&field);
        }
        closeField(&field);
    }

    if (section->vertexStreamCount == 0) appendSectionStream(section, vertexStream(mesh, 0));
    rebuildVertexLayout(section, mesh);
    appendSection(mesh, section);
    game::finalizeNativeMeshSectionGenerator(section, static_cast<IndexStream*>(mesh->indexStream));
    release(section);
    freeString(effect);
}

struct MeshHandle {
    Ptr32<Mesh> mesh;
    uint32_t value04;   // the first number of the mesh's node; meaning not known
};

// every field of a mesh by its name; unknown ones are skipped
inline void __fastcall readFields(MeshHandle* self, int /*edx*/, NodeHandle* node) {
    self->value04 = readNumber(node);
    while (hasMore(node)) {
        NodeHandle field;
        nextField(node, &field);
        if (named(field, "LODValue")) {
            Mesh* const mesh = self->mesh;
            game::meshSetLodValue(mesh, readFloat(&field));
        } else if (named(field, "LODPhases")) {
            game::meshReadLodPhasesField(static_cast<Mesh*>(self->mesh), &field);
        } else if (named(field, "Subset")) {
            game::meshReadSubsetField(static_cast<Mesh*>(self->mesh), &field);
        } else if (named(field, "Indices")) {
            game::meshReadIndices(static_cast<Mesh*>(self->mesh), &field);
        } else if (nameIs(field, "VertexStream")) {
            game::meshReadVertexStream(static_cast<Mesh*>(self->mesh), &field);
        } else if (nameIs(field, "CompressedVertexFormatData")) {
            game::meshReadCompressedVertexFormatData(static_cast<Mesh*>(self->mesh), &field);
        } else if (nameIs(field, "BoundingSphere")) {
            game::meshConsumeBoundingSphereField(static_cast<Mesh*>(self->mesh), &field);
        } else if (nameIs(field, "BoundingBox")) {
            game::meshConsumeBoundingBoxField(static_cast<Mesh*>(self->mesh), &field);
        } else if (nameIs(field, "WeightMapNames")) {
            game::meshReadWeightMapNamesField(static_cast<Mesh*>(self->mesh), &field);
        } else {
            skipField(&field);
        }
        closeField(&field);
    }
}

// a new mesh read from the node
inline Mesh* __fastcall readMesh(MeshHandle* self, int /*edx*/, NodeHandle* node) {
    self->mesh = newMesh();
    game::meshHandleReadStructuredFields(self, node);
    for (uint32_t i = 0; i < meshSectionCount(self->mesh);) ++i;         // an emptied loop of the game; the count is all it asks for
    return self->mesh;
}

// a mesh as an item of a resource file
struct MeshResource : RefCounted {
    Ptr32<Mesh> mesh;
    uint32_t value0C;   // MeshHandle::value04
};
static_assert(sizeof(MeshResource) == 0x10);

// reads a mesh node into a new resource item
inline MeshResource* __stdcall parseMesh(NodeHandle* node) {
    MeshHandle handle;
    game::meshHandleConstructFromStructuredNode(&handle, node);
    auto* const item = static_cast<MeshResource*>(operatorNewItem(sizeof(MeshResource)));
    Mesh* const mesh = handle.mesh;
    if (item != nullptr) {
        game::resourceItemConstructReferenceBase(item);
        item->vtable = game::kModelResourceVtable;
        item->mesh = mesh;
        item->value0C = handle.value04;
        addReference(mesh);
    }
    if (mesh != nullptr) release(mesh);
    return item;
}

// hangs the mesh into the scene, on `parent` itself when that is a model, else on a new node "Object" below it
inline uint32_t __fastcall dispatch(MeshResource* self, int /*edx*/, void* visitor, uint32_t argument, Model* parent, uint32_t cloneFlags) {
    game::fallbackResourceDispatchToVisitor(self, visitor, argument, parent, cloneFlags);
    if (parent != nullptr) {
        const uint32_t isKind = *ptr<const uint32_t>(parent->vtable + 0xC);   // read before the type is asked for
        if (icall<bool>(isKind, parent, game::generatedModelGetCurrentType())) {
            Mesh* const mesh = vcall<Mesh*, 0x10>(self->mesh, cloneFlags, 0);
            setModelMesh(parent, self->value0C, mesh, -1.0f, -1.0f);
            return releaseAnswer(mesh);
        }
    }
    NativeString name;
    assignString(&name, "Object");
    Model* const node = vcall<Model*, 0x20>(self, &name);
    freeString(name);
    setNodeParent(node, parent);
    Mesh* const mesh = vcall<Mesh*, 0x10>(self->mesh, cloneFlags, 0);
    setModelMesh(node, self->value0C, mesh, -1.0f, -1.0f);
    release(mesh);
    return releaseAnswer(node);
}

}  // namespace anim::mesh
