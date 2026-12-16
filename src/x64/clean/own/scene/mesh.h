// mesh.h - a mesh and its sections. The LOD levels have their own header, shared/mesh_levels.h.
#pragma once
#include "nodes.h"
#include "../shared/mesh_streams.h"

namespace game {
struct Section {                                                          // a run of triangles with one material
    u32 table;
    s32 users;
    union {
        struct { u32 kind; s32 firstIndex, vertices, firstVertex, triangles, copies; };
        u32 numbers[6];
    };
    Counted<CountedObject> material;
    Sphere sphere;
    float distance;                                                       // from the camera, or a shift for sorting
    Counted<CountedObject> next;                                          // drawn behind this one, at the same place
    Counted<CountedObject> streams[4];
    s32 streamCount;
    Counted<CountedObject> layout;
    u32 unknown54;
    u8 isVisible;
    u8 a[3];
    Counted<CountedObject> generator;
};
static_assert(offsetof(Section, next) == 0x38 && offsetof(Section, streamCount) == 0x4C && offsetof(Section, isVisible) == 0x58 && sizeof(Section) == 0x60);
struct Stream : CountedObject {};
struct Mesh : CountedObject {
    u32 unknown08;
    float lodValue;
    u8 levels[0x44];
    Array<Ref<Section>> sections;
    Counted<Stream> indices, vertices[limits::kInlineVertexStreams];      // the first streams; read and change them all through mesh_streams
    s32 vertexStreams;                                                    // all of them, limits::kMaxVertexStreams at most
    u8 sphereKnown;
    u8 a[3];
    Sphere sphere;
    u8 boxKnown;
    u8 b[3];
    Box box;
    Array<String> weightMaps;                                             // names of the bones
};
static_assert(offsetof(Mesh, sections) == 0x54 && offsetof(Mesh, vertexStreams) == 0x7C && offsetof(Mesh, box) == 0x98 && sizeof(Mesh) == 0xBC);
static_assert(offsetof(Mesh, vertices) == offsetof(mesh_streams::Slots, inside) && offsetof(Mesh, vertexStreams) == offsetof(mesh_streams::Slots, count));
static_assert(offsetof(Mesh, sphereKnown) == 0x80 && offsetof(Mesh, sphere) == 0x84 && offsetof(Mesh, boxKnown) == 0x94 && offsetof(Mesh, weightMaps) == 0xB0);

inline constexpr u32 kTriangleList = 4;
inline constexpr u32 kNewSection = 0x533FA0, kAppendSection = 0xB73C60, kClearSections = 0xB73C10, kSetMeshStream = 0xB73BB0, kMeshMemory = 0xB73B60, kMeshConstruct = 0xB73D70;
inline void letGo(CountedObject* object) { if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->users)) == 0) callVirtual(object, 0); }
template <class T> void change(Counted<T>& place, T* to) { if (place.get() != to) place.set(to); }

// a section while it is made: appendTo() hands it over
class NewSection {
public:
    NewSection() : section_(call<Section*>(kNewSection, 0)) { section_->kind = kTriangleList; }
    Section* operator->() const { return section_; }
    void setMaterial(CountedObject* m) { change(section_->material, m); }
    void setLayout(CountedObject* l) { change(section_->layout, l); }
    void addStream(CountedObject* s) { Counted<CountedObject>& place = section_->streams[section_->streamCount++]; place.address = 0; place.set(s); }
    void appendTo(Mesh* mesh) { call(kAppendSection, mesh, {section_}); letGo(reinterpret_cast<CountedObject*>(section_)); }
private:
    Section* section_;
};
inline Mesh* newMesh() { auto* memory = call<Mesh*>(kMeshMemory, sizeof(Mesh)); return memory ? call<Mesh*>(kMeshConstruct, memory) : nullptr; }
}  // namespace game
