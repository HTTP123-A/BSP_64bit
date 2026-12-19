// render_calls.h - functions of the game that the drawing code calls: addresses, and the calls with their types.
#pragma once
#include "render_types.h"

namespace game::render {
namespace calls {
inline constexpr u32 kRenderer = 0xF8D394, kRenderService = 0xF8D39C;
inline constexpr u32 kRefreshWorld = 0xB6DB70, kReleaseNode = 0xB6DFA0, kSetParent = 0xB6E680, kSetScene = 0xB6D890, kSetVisible = 0xB6DA70;
inline constexpr u32 kModelBounds = 0xB74390, kModelType = 0xB74310, kGeometryCount = 0xB74650, kSetModelGeometry = 0xB74510;
inline constexpr u32 kSetStream = 0xB73BB0, kSetIndexes = 0xB73B70, kAddSection = 0xB73C60, kForgetSections = 0xB73C10, kReadPosition = 0x4768D0;
inline constexpr u32 kClearStreams = 0xB86550, kSetLayout = 0xB86650, kAddStream = 0xB85B80, kRebuildLayout = 0xB865A0, kSetMaterial = 0xB864C0;
inline constexpr u32 kTakeSection = 0xB85EE0, kStartSection = 0xB857F0;
inline constexpr u32 kSetTexture = 0xB189F0, kFloats4 = 0xB18AC0, kFloats3 = 0xB18AE0, kMatrix = 0xB18B40, kMaterialOwner = 0xB18A40, kEffectName = 0xB172D0;
inline constexpr u32 kViewProjection = 0xB70490, kProjection = 0xB6FCF0, kView = 0xB6FCB0, kSetProjection = 0xB6FD60, kSetView = 0xB71490, kFarCorners = 0xB0EB10;
inline constexpr u32 kClearFlags = 0xB6FE10, kClearColour = 0xB6FE50, kSetViewport = 0xB71990, kViewport = 0xB6FDE0, kTakeCamera = 0xB71930, kStartCamera = 0xB71A80;
inline constexpr u32 kStartViewport = 0xB1F850, kViewportSize = 0xB1F940, kStartTargets = 0xB1FBB0, kColourTarget = 0xB1FAB0, kDepthTarget = 0xB1FB00;
inline constexpr u32 kCommandQueue = 0x4C11F0, kSubmitScene = 0xB1F4D0, kCopyTarget = 0xB1FF70, kSetTextureSize = 0xB3CEB0;
inline constexpr u32 kTakeModel = 0xB74EC0, kStartModel = 0xB75030, kTakeStaticModel = 0xB74EB0, kGiveGeometry = 0xB75170;
inline constexpr u32 kTakeGeometry = 0xB73B60, kStartGeometry = 0xB73D70, kMaterialForEffect = 0x535320, kNewSection = 0x533FA0;
inline constexpr u32 kEndCounted = 0xBD30F0, kStartLinked = 0x925490, kEndLinked = 0x925540;
inline constexpr u32 kPerspective = 0xB642F0, kLookAt = 0xB63F10, kMultiply = 0x413920;
}  // namespace calls

// ---- nodes
inline const Matrix& worldOf(Node* node) {
    if (!(node->flags & kWorldIsFresh)) call(calls::kRefreshWorld, node);
    return node->world;
}
inline Vec3 placeOf(Node* node) { return worldOf(node).place.v; }
inline void show(Node* node, bool visible) { call(calls::kSetVisible, node, {visible ? 1.0f : 0.0f, 0}); }
inline void releaseNode(Ref<Node>& node) {
    if (!node) return;
    call(calls::kReleaseNode, node);
    node.address = 0;
}
template <class... MORE> void releaseNodes(Ref<Node>& first, MORE&... more) {
    releaseNode(first);
    if constexpr (sizeof...(more) > 0) releaseNodes(more...);
}
inline void setParent(Node* node, Node* parent) { call(calls::kSetParent, node, {parent}); }
inline void setScene(Node* node, Scene* scene) { call(calls::kSetScene, node, {scene}); }
inline void setPlace(Node* node, const Matrix& place) { callVirtual(node, 14, {&place}); }
inline void setPlace(Node* node, const Vec3& place) { callVirtual(node, 12, {&place}); }

// ---- geometry and materials
inline Section* sectionOf(Model* model, int i = 0) { return model->geometry->sections[i].get(); }
inline void setTexture(Material* material, int slot, Texture* texture) { call(calls::kSetTexture, material, {slot, texture}); }
inline void setValues(Material* material, std::string_view name, const Vec4* values, int count = 1) { const OwnedString key(name); call(calls::kFloats4, material, {&key, values, count}); }
inline void setValue(Material* material, std::string_view name, const Vec3& value) { const OwnedString key(name); call(calls::kFloats3, material, {&key, &value}); }
inline void setValue(Material* material, std::string_view name, const Matrix& value) { const OwnedString key(name); call(calls::kMatrix, material, {&key, &value}); }
inline Material* newMaterial(std::string_view effect) { const OwnedString key(effect); return call<Material*>(calls::kMaterialForEffect, &key); }
inline Geometry* newGeometry() {
    void* memory = call<void*>(calls::kTakeGeometry, 0, {sizeof(Geometry)});
    return memory ? call<Geometry*>(calls::kStartGeometry, memory) : nullptr;
}
inline Model* newModel(std::string_view name) {
    void* memory = call<void*>(calls::kTakeStaticModel, 0, {0x184});
    if (!memory) return nullptr;
    const OwnedString key(name);
    return call<Model*>(calls::kStartModel, memory, {&key});
}
inline Section* newSection() {
    void* memory = call<void*>(calls::kTakeSection, 0);
    return memory ? call<Section*>(calls::kStartSection, memory) : nullptr;
}

// ---- cameras and targets
inline Viewport* newViewport() { return call<Viewport*>(calls::kStartViewport, allocate(0x34)); }
inline FrameTargets* newTargets() { return call<FrameTargets*>(calls::kStartTargets, allocate(0x40)); }
inline void setTargets(FrameTargets* targets, Surface* colour, Surface* depth) {
    call(calls::kColourTarget, targets, {0, colour});
    call(calls::kDepthTarget, targets, {depth});
}
inline Camera* newCamera(std::string_view name) {
    void* memory = call<void*>(calls::kTakeCamera, 0);
    if (!memory) return nullptr;
    const OwnedString key(name);
    return call<Camera*>(calls::kStartCamera, memory, {&key});
}
inline void drawScene(Scene* scene, Camera* camera, FrameTargets* targets, std::string_view name) {
    const u32 queue = call(calls::kCommandQueue, 0);
    OwnedString key(name);
    call(calls::kSubmitScene, queue, {scene, camera, targets, key.length, key.characters});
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
inline Renderer* renderer() { return global<Ref<Renderer>>(calls::kRenderer).get(); }
}  // namespace game::render
