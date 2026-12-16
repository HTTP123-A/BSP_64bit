// render_calls.h - functions of the game that the drawing code calls: addresses, and the calls with their types.
#pragma once
#include "render_types.h"
#include "../exe/addresses.h"

namespace game::render {

// ---- nodes
inline const Matrix& worldOf(Node* node) {
    if (!(node->flags & kWorldIsFresh)) call(::game::exe::fn::node::refreshWorld, node);
    return node->world;
}
inline Vec3 placeOf(Node* node) { return worldOf(node).place.v; }
inline void show(Node* node, bool visible) { call(::game::exe::fn::node::setVisibility, node, {visible ? 1.0f : 0.0f, 0}); }
inline void releaseNode(Ref<Node>& node) {
    if (!node) return;
    call(::game::exe::fn::effects::endNode, node);
    node.address = 0;
}
template <class... MORE> void releaseNodes(Ref<Node>& first, MORE&... more) {
    releaseNode(first);
    if constexpr (sizeof...(more) > 0) releaseNodes(more...);
}
inline void setParent(Node* node, Node* parent) { call(::game::exe::fn::node::putBelow, node, {parent}); }
inline void setScene(Node* node, Scene* scene) { call(::game::exe::fn::ship::initModel, node, {scene}); }
inline void setPlace(Node* node, const Matrix& place) { callVirtual(node, 14, {&place}); }
inline void setPlace(Node* node, const Vec3& place) { callVirtual(node, 12, {&place}); }

// ---- geometry and materials
inline Section* sectionOf(Model* model, int i = 0) { return model->geometry->sections[i].get(); }
inline void setTexture(Material* material, int slot, Texture* texture) { call(::game::exe::fn::material::setTextureSlot, material, {slot, texture}); }
inline void setValues(Material* material, std::string_view name, const Vec4* values, int count = 1) { const OwnedString key(name); call(::game::exe::fn::render::floats4, material, {&key, values, count}); }
inline void setValue(Material* material, std::string_view name, const Vec3& value) { const OwnedString key(name); call(::game::exe::fn::effects::vectorOfMaterial, material, {&key, &value}); }
inline void setValue(Material* material, std::string_view name, const Matrix& value) { const OwnedString key(name); call(::game::exe::fn::render::matrix, material, {&key, &value}); }
inline Material* newMaterial(std::string_view effect) { const OwnedString key(effect); return call<Material*>(::game::exe::fn::menu::createMaterial, &key); }
inline Geometry* newGeometry() {
    void* memory = call<void*>(::game::exe::fn::menu::allocateMesh, sizeof(Geometry));
    return memory ? call<Geometry*>(::game::exe::fn::menu::constructMesh, memory) : nullptr;
}
inline Model* newModel(std::string_view name) {
    void* memory = call<void*>(::game::exe::fn::menu::allocateNode, 0x184);
    if (!memory) return nullptr;
    const OwnedString key(name);
    return call<Model*>(::game::exe::fn::effects::generatedModel, memory, {&key});
}
inline Section* newSection() {
    void* memory = call<void*>(::game::exe::fn::section::take, 0);
    return memory ? call<Section*>(::game::exe::fn::render::startSection, memory) : nullptr;
}

// ---- cameras and targets
inline Viewport* newViewport() { return call<Viewport*>(::game::exe::fn::render::startViewport, allocate(0x34)); }
inline FrameTargets* newTargets() { return call<FrameTargets*>(::game::exe::fn::render::startTargets, allocate(0x40)); }
inline void setTargets(FrameTargets* targets, Surface* colour, Surface* depth) {
    call(::game::exe::fn::render::colourTarget, targets, {0, colour});
    call(::game::exe::fn::render::depthTarget, targets, {depth});
}
inline Camera* newCamera(std::string_view name) {
    void* memory = call<void*>(::game::exe::fn::render::takeCamera, 0);
    if (!memory) return nullptr;
    const OwnedString key(name);
    return call<Camera*>(::game::exe::fn::render::startCamera, memory, {&key});
}
inline void drawScene(Scene* scene, Camera* camera, FrameTargets* targets, std::string_view name) {
    const u32 queue = call(::game::exe::fn::render::commandQueue, 0);
    OwnedString key(name);
    call(::game::exe::fn::render::submitScene, queue, {scene, camera, targets, key.length, key.characters});
    key.construct();                                                      // a String passed by value belongs to the called function
}

// ---- the renderer: makes everything that lives on the graphics card. Each answer has one user, the caller
enum Format : u32 { kColour8 = 21, kColour5 = 23, kHalf4 = 113, kIndex16 = 101, kDepth24 = 75, kDepth16 = 80 };
enum Usage : u32 { kDynamic = 2, kTarget = 0x10 };
struct Renderer {
    u32 table;
    VertexLayout* vertexFormat(std::string_view name) { const OwnedString key(name); return callVirtual<VertexLayout*>(this, 14, {&key}); }
    VertexLayout* layoutOf(VertexLayout* format) { struct { Ref<VertexLayout> formats[4]; u32 count; } key{{{addressOf(format)}}, 1}; return callVirtual<VertexLayout*>(this, 16, {&key}); }
    VertexStream* vertexStream(u32 count, u32 usage, VertexLayout* format) { return callVirtual<VertexStream*>(this, 23, {count, usage, format}); }
    IndexStream* indexStream(u32 count, u32 usage, Format format) { return callVirtual<IndexStream*>(this, 24, {count, usage, format}); }
    Texture* loadTexture(const String& name) { return callVirtual<Texture*>(this, 25, {&name, 0}); }
    Size screen() { Size size; return *callVirtual<const Size*>(this, 32, {&size}); }
    Texture* texture(Size size, u32 levels, Format format, u32 usage) { return callVirtual<Texture*>(this, 34, {size.width, size.height, levels, format, usage}); }
    Surface* depth(Size size, Format format) { return callVirtual<Surface*>(this, 37, {size.width, size.height, format, 0, 0, 1}); }
};
inline Renderer* renderer() { return global<Ref<Renderer>>(::game::exe::var::mission::renderer).get(); }
}  // namespace game::render
