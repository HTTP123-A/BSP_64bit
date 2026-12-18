// mesh_types.h - the mesh of a model and what it is drawn with, shared by the packages of modules/anim_cpp.
#pragma once
#include "anim_types.h"

namespace anim {

struct Material : RefCounted {};

struct VertexStream : RefCounted {
    // while locked: vertex k starts at vertices + k * stride; the others are byte offsets inside a vertex, -1 = the format has no such field
    Ptr32<uint8_t> vertices;
    int32_t stride;
    int32_t positionOffset;
    uint8_t unknown14[0x20];
    int32_t colourOffset;            // one packed dword, or (when negative) four floats at colourFloatOffsets
    int32_t colourFloatOffsets[4];
    uint8_t unknown48[0xC];
    uint32_t value54;                // 80000000h for the stream of the copies of an instanced model; meaning not known
};
static_assert(offsetof(VertexStream, vertices) == 8 && offsetof(VertexStream, positionOffset) == 0x10 && offsetof(VertexStream, colourOffset) == 0x34);
static_assert(offsetof(VertexStream, colourFloatOffsets) == 0x38 && offsetof(VertexStream, value54) == 0x54);

struct IndexStream : RefCounted {};

// one part of a mesh, drawn with one material ("Subset" in the file)
struct DrawSection : RefCounted {
    uint32_t primitiveType;          // D3DPRIMITIVETYPE
    uint32_t value0C, value10, value14, value18;   // the four numbers behind it in the file; value18 = 0: not drawn
    uint8_t unknown1C[4];
    Ptr32<Material> material;
    Sphere bounds;
    float depthOffset;
    Ptr32<DrawSection> next;
    Ptr32<VertexStream> firstStream;
    uint8_t unknown40[0xC];
    int32_t vertexStreamCount;
};
static_assert(offsetof(DrawSection, primitiveType) == 8 && offsetof(DrawSection, value18) == 0x18 && offsetof(DrawSection, material) == 0x20);
static_assert(offsetof(DrawSection, bounds) == 0x24);
static_assert(offsetof(DrawSection, next) == 0x38 && offsetof(DrawSection, firstStream) == 0x3C && offsetof(DrawSection, vertexStreamCount) == 0x4C);

struct LodPhase {                    // the sections first..last are drawn while from <= distance value <= to
    float from, to;
    int32_t firstSection, lastSection;
};

struct Mesh : RefCounted {
    uint32_t unknown08;
    float lodValue;
    LodPhase lodPhases[4];
    int32_t lodPhaseCount;
    Array<Ptr32<DrawSection>> sections;
    Ptr32<IndexStream> indexStream;
    Ptr32<VertexStream> vertexStreams[6];
    int32_t vertexStreamCount;
    uint8_t hasSphere, unknown81[3];
    Sphere sphere;
    uint8_t hasBox, unknown95[3];
    float box[6];
    Array<NativeString> weightMapNames;
    uint32_t poolChunk;              // behind the object, in its pool slot
};
static_assert(offsetof(Mesh, lodPhases) == 0x10 && offsetof(Mesh, sections) == 0x54 && offsetof(Mesh, indexStream) == 0x60 && offsetof(Mesh, vertexStreamCount) == 0x7C);
static_assert(offsetof(Mesh, sphere) == 0x84 && offsetof(Mesh, box) == 0x98 && offsetof(Mesh, weightMapNames) == 0xB0 && sizeof(Mesh) == 0xC0);

// a node of the scene; a model is a node with a mesh (everything before boundsFlags belongs to the node)
struct Model : RefCounted {
    Sphere localSphere;              // +08: bounds in the model's own space
    Vec3 boxLow, boxHigh;            // +18 (names guessed: constructed as -0 and +0)
    uint8_t unknown30[4];
    Ptr32<Model> firstChild;         // +34
    uint8_t unknown38[4];
    Ptr32<Model> nextSibling;        // +3C
    uint8_t unknown40[0x1C];
    uint8_t flags5C;                 // bit 1: worldMatrix is up to date
    uint8_t unknown5D[0x4F];
    float visibility;                // +AC: 0..1
    uint8_t unknownB0[0x40];
    float worldMatrix[12];           // +F0
    uint8_t unknown120[0x10];
    Ptr32<RefCounted> animator;      // +130
    uint8_t animatesChildren;        // +134
    uint8_t unknown135[3];
    uint32_t boundsFlags;            // +138: 30h = worldSphere is up to date; 0Bh is set with new bounds
    Sphere worldSphere;              // +13C
    uint8_t unknown14C[0x28];
    uint32_t value174;
    float visibleFrom, visibleTo;    // +178: distance range it is drawn in
    Ptr32<Mesh> mesh;                // +180
    uint32_t poolChunk;              // +184: behind a plain model, in its pool slot (a derived model has its own fields here)
};
static_assert(offsetof(Model, localSphere) == 8 && offsetof(Model, boxLow) == 0x18 && offsetof(Model, firstChild) == 0x34 && offsetof(Model, nextSibling) == 0x3C);
static_assert(offsetof(Model, flags5C) == 0x5C && offsetof(Model, visibility) == 0xAC && offsetof(Model, worldMatrix) == 0xF0);
static_assert(offsetof(Model, animator) == 0x130 && offsetof(Model, animatesChildren) == 0x134);
static_assert(offsetof(Model, boundsFlags) == 0x138 && offsetof(Model, worldSphere) == 0x13C && offsetof(Model, value174) == 0x174);
static_assert(offsetof(Model, mesh) == 0x180 && sizeof(Model) == 0x188);

struct SkinModel {                   // a model with bones: a Model up to +184
    uint8_t unknown000[0x184];
    Ptr32<uint32_t> boneNodes;
    uint32_t boneCount;
    uint8_t unknown18C[4];
    uint32_t boneMatrices;           // +190: address of the frame that is shown, 0 = none
};
static_assert(offsetof(SkinModel, boneNodes) == 0x184 && offsetof(SkinModel, boneMatrices) == 0x190);

// ------------------------------------------------------------------------------------------------ game functions
inline void* allocateModel() { return game::nativeModelPoolAllocateCanonicalSlot(); }                                          // pool slot, nullptr = none
inline Model* constructModel(void* memory, const NativeString* name) { return game::generatedModelConstruct<Model*>(memory, name); }
inline void setModelMesh(Model* model, uint32_t value, Mesh* mesh, float from, float to) { game::generatedModelSetGeometry(model, value, mesh, from, to); }   // takes a reference; -1 = leave the distance
inline void setNodeParent(Model* node, void* parent) { game::nodeSetParent(node, parent); }
inline Mesh* modelMesh(const void* model, int32_t index) { return game::generatedModelGetGeometry(model, index); }
inline DrawSection* meshSection(const Mesh* mesh, int32_t index) { return game::meshObjectGetElement(mesh, index); }
inline uint32_t meshSectionCount(const Mesh* mesh) { return game::meshObjectGetCount58(mesh); }
inline void* allocateMesh() { return game::meshObjectAllocationContextEntry(); }
inline Mesh* constructMesh(void* memory) { return game::meshObjectConstruct(memory); }
inline Mesh* newMesh() { void* const memory = allocateMesh(); return memory ? constructMesh(memory) : nullptr; }
inline void setIndexStream(Mesh* mesh, IndexStream* stream) { game::geometrySetIndexStream(mesh, stream); }     // these three take a reference
inline void setVertexStream(Mesh* mesh, int32_t slot, VertexStream* stream) { game::geometrySetVertexStream(mesh, slot, stream); }
inline void appendSection(Mesh* mesh, DrawSection* section) { game::geometryAppendDrawSection(mesh, section); }
inline VertexStream* vertexStream(Mesh* mesh, int32_t slot) { return game::geometryGetVertexStream(mesh, slot); }
inline DrawSection* newSection() { return game::drawSectionCreate(); }
inline void setSectionMaterial(DrawSection* section, Material* material) { game::drawSectionSetMaterial(section, material); }
inline void appendSectionStream(DrawSection* section, VertexStream* stream) { game::drawSectionAppendVertexStream(section, stream); }
inline void rebuildVertexLayout(DrawSection* section, Mesh* mesh) { game::drawSectionRebuildVertexLayout(section, mesh); }
inline void* allocateMaterial() { return game::materialAllocateRawSlot(); }
inline Material* cloneMaterial(const Material* from) { void* const memory = allocateMaterial(); return memory ? game::materialCloneConstruct(memory, from) : nullptr; }
inline Material* materialForEffect(const NativeString* effect) { return game::materialCreateForEffectName(effect); }
inline Colour4* materialDiffuse(const void* material, int32_t index) { return game::materialGetDiffuseColor(material, index); }

// the render device: creates declarations and streams, each with one reference
inline void* renderDevice() { return global<Ptr32<void>>(game::kRenderDevice); }
inline RefCounted* vertexDeclaration(const NativeString* fileName) { return vcall<RefCounted*, 0x38>(renderDevice(), fileName); }
inline VertexStream* createVertexStream(uint32_t count, uint32_t flags, RefCounted* declaration) { return vcall<VertexStream*, 0x5C>(renderDevice(), count, flags, declaration); }
inline IndexStream* createIndexStream(uint32_t count, uint32_t flags, uint32_t format) { return vcall<IndexStream*, 0x60>(renderDevice(), count, flags, format); }

}  // namespace anim
