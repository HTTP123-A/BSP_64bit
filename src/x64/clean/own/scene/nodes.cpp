// nodes.cpp - the tree of the scene: nodes with place and size, their groups and animation, looking them up by name, copying them, and the roots of a scene.
#include "nodes.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/mesh_streams.h"
#include "game_calls.h"
#include <cmath>

namespace game {
namespace {
using namespace scene;
// ---- names. Upper and lower case count as the same
SceneNode* findBelow(SceneNode* first, const String& name, bool everywhere) {                     // brothers first, then their children
    for (SceneNode* node = first; node; node = node->next.get()) if (sameName(node->name, name)) return node;
    if (everywhere)
        for (SceneNode* node = first; node; node = node->next.get())
            if (SceneNode* found = findBelow(node->firstChild.get(), name, true)) return found;
    return nullptr;
}
SceneNode* findChild(SceneNode* self, const String* name, bool everywhere) { return findBelow(self->firstChild.get(), *name, everywhere); }
String* nameOf(SceneNode* self) { return &self->name; }
void setName(SceneNode* self, const String* name) { if (name != &self->name) self->name.assign(name->view()); }
void collectNamed(SceneNode* self, Vector<Ref<SceneNode>>* found, const String* part) {           // all nodes below whose name contains the text
    forChildren(self->firstChild.get(), [&](SceneNode* node) {
        collectNamed(node, found, part);
        if (!part->isEmpty() && (node->name.isEmpty() || node->name.view().find(part->view()) == std::string_view::npos)) return;
        Ref<SceneNode> place;
        setRef(place, node);
        found->append(place);
    });
}

// ---- place and size
void setPosition(SceneNode* self, const Vec3* at) {
    std::memcpy(&self->place.place, at, sizeof(*at));
    callVirtual(self, kSetPlace, {&self->place});
}
Matrix* placeOf(SceneNode* self) { return &self->place; }
// a result in memory: the caller goes on with the returned place
Sphere* sphereOf(SceneNode* self, Sphere* to) { *to = self->sphere; return to; }
Box* boxOf(SceneNode* self, Box* to) { *to = self->box; return to; }
void setSizeLimit(SceneNode* self, float limit) { self->sizeLimit = limit; }
float sizeLimit(SceneNode* self) { return self->sizeLimit; }
void refreshWorld(SceneNode* self) {
    if (!(self->state & kPlaceKnown)) call(::game::exe::fn::node::refreshWorld, self);
    callVirtual(self, kWorldSphere);
    forChildren(self->firstChild.get(), refreshWorld);
}

// ---- groups: a node may stand in one; its children follow
void setGroup(SceneNode* self, void* group) {
    if (self->group) call(::game::exe::fn::scene::leaveGroup, self->group, {self});
    setRef(self->group, group);
    if (!group) return;
    call(::game::exe::fn::scene::enterGroup, group, {self});
    forChildren(self->firstChild.get(), [group](SceneNode* child) { callVirtual(child, kGroupChanged, {group}); });
}
void leaveGroups(SceneNode* self) {
    if (self->group) call(::game::exe::fn::scene::leaveGroup, self->group, {self});
    self->group.address = 0;
    forChildren(self->firstChild.get(), leaveGroups);
}

// ---- children
void detachAll(SceneNode* self) {
    forChildren(self->firstChild.get(), [](SceneNode* child) { child->parent.address = 0; });
    self->firstChild.address = 0;
    self->childCount = 0;
}
void unlinkChild(SceneNode* self, SceneNode* child) {                     // the child keeps its own links, callers go on from them
    if (child->parent.get() != self) return;
    child->parent.address = 0;
    if (child->previous) child->previous->next = child->next;
    if (child->next) child->next->previous = child->previous;
    if (self->firstChild.get() == child) self->firstChild = child->next;
    --self->childCount;
}
void addChild(SceneNode* self, SceneNode* child) {
    if (child->parent.get() == self) return;
    setRef(child->parent, self);
    call(::game::exe::fn::ship::initModel, child, {self->root});
    if (!child->lighting) callVirtual(child, kSetLighting, {self->lighting, 1});
    child->next = self->firstChild;
    child->previous.address = 0;
    if (self->firstChild) setRef(self->firstChild->previous, child);
    setRef(self->firstChild, child);
    ++self->childCount;
    if (child->state & kPlaceKnown) {                                     // it now stands elsewhere in the world
        child->sizeState &= ~kWorldSizeKnown;
        child->state &= ~(kPlaceKnown | kInverseKnown);
        if (child->firstChild) call(::game::exe::fn::scene::forgetWorldPlace, child);
    }
    callVirtual(child, kParentChanged);
}

// ---- animation
void setAnimator(SceneNode* self, CountedObject* animator) { if (self->animator.get() != animator) self->animator.set(animator); }
void animateByName(SceneNode* self, const String* movement, float time) {
    if (!self->animator) return;                                          // the game would stop here
    const u32 registry = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(self->animator.get()) + 0x2C);
    const s32 number = call<s32>(::game::exe::fn::scene::movementNumber, registry, {movement});
    if (number != -1) callVirtual(self, kAnimate, {number, time, 1});
}
void animateAll(SceneNode* self, s32 movement, float time, u32 children) { call(::game::exe::fn::scene::applyAnimation, self, {movement, time, children}); }

// ---- copies
constexpr u32 kWithoutChildren = 0x20;
void copyState(SceneNode* self, SceneNode* to, u32 how, SceneNode* parent) {
    for (Ref<void>& light : self->lights) {
        to->lights.append(light);
        call(::game::exe::fn::scene::nodeOfLight, light, {to});
    }
    to->visibility = self->visibility;
    to->scaleOfSize = self->scaleOfSize;
    callVirtual(to, kSetLighting, {self->lighting, 1});
    setAnimator(to, self->animator.get());
    if (!(how & kWithoutChildren)) forChildren(self->firstChild.get(), [&](SceneNode* child) { callVirtual(child, kCopy, {how, to}); });
    call(::game::exe::fn::node::putBelow, to, {parent});
    call(::game::exe::fn::ship::initModel, to, {self->root});
    callVirtual(to, kSetPlace, {&self->place});
    setAnimator(to, self->animator.get());                                // setting the place may have changed it
    to->group.address = parent ? parent->group.address : 0;
    to->sizeState = self->sizeState;
    to->worldSphere = self->worldSphere;
    to->shownTo = self->shownTo;
}
SceneNode* copyNode(SceneNode* self, u32 how, SceneNode* parent) {
    auto* node = call<SceneNode*>(::game::exe::fn::node::construct, call(::game::exe::fn::scene::takeNode, ::game::exe::var::scene::nodePool), {&self->name});
    copyState(self, node, how, parent);
    return node;
}

// ---- scene: the list of nodes without parent
void buildQuadTrees(Scene* self) {
    forChildren(self->first.get(), [](SceneNode* node) { if (callVirtual<bool>(node, kIsKind, {call(::game::exe::fn::scene::typeQuadTree, 0)})) call(::game::exe::fn::scene::buildQuadTree, node); });
}
void unlinkRoot(Scene* self, SceneNode* node) {
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    else self->first = node->next;
}
void letSceneGo(Scene* self) { if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&self->users)) == 0) callVirtual(self, 0); }
SceneNode* findInScene(Scene* self, const String* name, bool everywhere) { return findBelow(self->first.get(), *name, everywhere); }
SceneNode* findInSceneExcept(Scene* self, const String* name, const String* notBelow) {           // does not look below roots of the second name
    if (SceneNode* root = findBelow(self->first.get(), *name, false)) return root;
    for (SceneNode* root = self->first.get(); root; root = root->next.get())
        if (differentNames(root->name, *notBelow))                       // B72300: the != of 449AF0 (no length test)
            if (SceneNode* found = findBelow(root->firstChild.get(), *name, true)) return found;
    return nullptr;
}
void setSceneLighting(Scene* self, CountedObject* lighting) { if (self->lighting.get() != lighting) self->lighting.set(lighting); }
void destroyScene(Scene* self) {
    self->table = ::game::exe::vtable::DestroySceneTable;
    setSceneLighting(self, nullptr);
    while (self->first) call(::game::exe::fn::effects::endNode, self->first);
    self->name.destroy();
    call(::game::exe::fn::render::endLinked, self);
}

// ---- groups and models: nodes with their own size or content
void forgetWorldSize(SceneNode* self) { self->sizeState &= ~kWorldSizeKnown; }
void setGroupSphere(GroupNode* self, const Sphere* sphere) { forgetWorldSize(self); self->findsOwnSize = 0; self->sphere = *sphere; }
void setGroupBox(GroupNode* self, const Box* box) { forgetWorldSize(self); self->findsOwnSize = 0; self->box = *box; }
Vec3* directionOf(Vec3* to, const Vec3* way, float* length) {
    *length = std::sqrt(way->x * way->x + way->y * way->y + way->z * way->z);
    *to = *length > 0 ? Vec3{way->x / *length, way->y / *length, way->z / *length} : Vec3{0, 0, 0};
    return to;
}
void includeSphere(Sphere* self, const Sphere* other) {                   // the smallest sphere around both
    const Vec3 way{other->centre.x - self->centre.x, other->centre.y - self->centre.y, other->centre.z - self->centre.z};
    Vec3 direction;
    float distance;
    directionOf(&direction, &way, &distance);
    if (self->radius >= distance + other->radius) return;
    if (other->radius >= distance + self->radius) { *self = *other; return; }
    const float radius = (distance + self->radius + other->radius) * 0.5f, shift = radius - self->radius;
    self->centre = {self->centre.x + direction.x * shift, self->centre.y + direction.y * shift, self->centre.z + direction.z * shift};
    self->radius = radius;
}

ModelNode* constructModel(ModelNode* self, const String* name) {
    call(::game::exe::fn::node::construct, self, {name});
    self->table = ::game::exe::vtable::TableModel;
    return self;
}
u32 geometryOf(ModelNode* self, u32) { return self->geometry.address; }
void setBone(BoneModel* self, s32 number, SceneNode* node) { if (number >= 0 && number < self->bones.count) setRef(self->bones[number], node); }
void setBoneRoom(BoneModel* self, s32 count) { call(::game::exe::fn::scene::setBoneRoom, &self->bones, {count}); }
void setBindingRoom(SkinModel* self, s32 count) { call(::game::exe::fn::scene::setBindingRoom, &self->bindings, {count}); }

// ---- size of a mesh, found from its vertices when it is first asked for
struct VertexStream { u32 table; };
struct MeshParts { u8 a[0x64]; Ref<VertexStream> streams[limits::kInlineVertexStreams]; s32 streamCount; u8 b[0x14]; u8 sizeKnown; u8 c[3]; Box size; };   // streams: mesh_streams
static_assert(offsetof(MeshParts, streamCount) == 0x7C && offsetof(MeshParts, size) == 0x98);
void findMeshSize(MeshParts* self) {
    constexpr int kPosition = 0, kThreeFloats = 2;
    if (self->sizeKnown) return;
    constexpr float kFarOut = 1.0e11f;
    Box size{{kFarOut, kFarOut, kFarOut}, {-kFarOut, -kFarOut, -kFarOut}};
    for (s32 i = 0; i < self->streamCount; ++i) {
        auto* stream = reinterpret_cast<VertexStream*>(mesh_streams::at(self, i));
        if (!stream) continue;
        const u32 layout = callVirtual(stream, 9);
        if (call(::game::exe::fn::render::typeOf, layout, {kPosition, 0}) != kThreeFloats) continue;
        const s32 bytes = *x32::gp<s32>(layout + 0xCC), offset = call<s32>(::game::exe::fn::render::offsetOf, layout, {kPosition, 0});
        const u8* vertex = callVirtual<const u8*>(stream, 4, {0, 0, 0});
        if (!vertex) continue;
        vertex += offset;
        for (s32 corner = 0; corner < callVirtual<s32>(stream, 8); ++corner, vertex += bytes) include(size, *reinterpret_cast<const Vec3*>(vertex));
        callVirtual(stream, 5);
    }
    self->size = size;
    self->sizeKnown = 1;
}
u8* treePartAt(u8* self, s32 number) { return self + 16 * (number + 1); }

// ---- small parts of resources
struct RatioItem : ResourceItem { float value; };                         // a group's parameter in the model file
void readRatio(RatioItem* self, NodeFile* file) { self->value = file->readFloat(); file->skip(); }
void applyRatio(RatioItem* self, u32, u32, SceneNode* node, u32) {
    if (callVirtual<bool>(node, kIsKind, {global<u32>(::game::exe::var::scene::applyRatioValue)})) *reinterpret_cast<float*>(reinterpret_cast<u8*>(node) + 0x184) = self->value;
}
template <u32 TABLE> ResourceItem* constructItem(ResourceItem* self) { *self = {TABLE, 1}; return self; }
s32 itemCount(ResourceInstance* self) {                                    // B87200: (last - first) >> 3 (a pointer difference: the shift, not a signed division), 0 without a first
    const auto& list = self->bindings;
    static_assert(sizeof(Binding) == 8);
    return list.first ? static_cast<s32>(list.last.address - list.first.address) >> 3 : 0;
}
struct AnimatorPlace { u8 a[8]; Vec3 place; };
void setAnimatorPlace(AnimatorPlace* self, const Vec3* place) { self->place = *place; }
Matrix* matrixFromRows(Matrix* to, const float* row) {                    // three rows of four, lying on their side
    *to = Matrix{row[0], row[4], row[8], 0, row[1], row[5], row[9], 0, row[2], row[6], row[10], 0, row[3], row[7], row[11], 1};
    return to;
}
struct LengthOwner { u8 a[0x2C]; Ref<u32> lengths; };
float lengthOfMovement(LengthOwner* self, s32 movement) { return x32::gp<float>(self->lengths.get()[5])[movement]; }
struct DumpEntry { u32 name; s32 bytes, count; };
s32 largerFirst(const DumpEntry* a, const DumpEntry* b) { return b->bytes - a->bytes; }
float* setFourZeros(void*, float* to) { std::fill_n(to, 4, 0.0f); return to; }
template <size_t AT> void setCounted(u8* self, CountedObject* to) {
    auto& place = *reinterpret_cast<Counted<CountedObject>*>(self + AT);
    if (place.get() != to) place.set(to);
}
void endCounted(u8* self) { reinterpret_cast<Counted<CountedObject>*>(self + 8)->set(nullptr); }
struct MeshSection { u8 a[0x20]; Ref<u32> material; };
void attachGenerator(MeshSection* self, u32 generator) {
    const u32 effect = self->material ? self->material.get()[0x7C / 4] : 0;
    if (effect) call(::game::exe::fn::scene::attachGenerator, effect, {self, generator});
}

#define ROW(VA, F) {VA, "scene_nodes", #F, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB6D7B0, setGroup) ROW(0xB6D800, nameOf) ROW(0xB6D820, detachAll) ROW(0xB6D850, leaveGroups) ROW(0xB6D940, unlinkChild)
    ROW(0xB6DAB0, setPosition) ROW(0xB6DB60, placeOf) ROW(0xB6DC00, sphereOf) ROW(0xB6DC20, boxOf) ROW(0xB6DCA0, setSizeLimit) ROW(0xB6DCB0, sizeLimit)
    ROW(0xB6E010, addChild) ROW(0xB6E110, animateByName) ROW(0xB6E380, refreshWorld) ROW(0xB6E750, findChild) ROW(0xB6EE80, setAnimator)
    ROW(0xB6F150, copyState) ROW(0xB6F8F0, copyNode) ROW(0xB6F960, setName) ROW(0xB6F9A0, collectNamed) ROW(0xB8E690, animateAll)
    ROW(0xB72030, buildQuadTrees) ROW(0xB72220, unlinkRoot) ROW(0xB72250, letSceneGo) ROW(0xB72270, findInScene) ROW(0xB72300, findInSceneExcept)
    ROW(0xB723F0, setSceneLighting) ROW(0xB72430, destroyScene)
    ROW(0xB8E6B0, forgetWorldSize) ROW(0xB8E6C0, setGroupSphere) ROW(0xB8E6F0, setGroupBox) ROW(0xB8E9F0, includeSphere)
    {0xB8E980, "scene_nodes", "directionOf", GAME_REGISTERS(directionOf)},
    ROW(0xB743C0, constructModel) ROW(0xB74640, geometryOf) ROW(0xB90600, setBone) ROW(0xB90E30, setBoneRoom) ROW(0xB91590, setBindingRoom)
    ROW(0xB732D0, findMeshSize) ROW(0xB732B0, treePartAt)
    ROW(0xB8E580, readRatio) ROW(0xB8EB20, applyRatio) ROW(0xB868B0, constructItem<0xD631A0>) ROW(0xB86930, constructItem<0xD631C0>) ROW(0xB87200, itemCount)
    ROW(0xB75D80, setAnimatorPlace) {0xB75DE0, "scene_nodes", "matrixFromRows", GAME_REGISTERS(matrixFromRows)},
    ROW(0xB77480, lengthOfMovement) {0xB7C920, "scene_nodes", "largerFirst", GAME_CDECL(largerFirst)},
    ROW(0xB74410, setFourZeros) ROW(0xB74ED0, setCounted<0x174>) ROW(0xB74F20, endCounted) ROW(0xB85610, attachGenerator)
};
extern "C" const x32::Fn k3a_00B72030 = (GAME_MEMBER(buildQuadTrees)); extern "C" void k3_00B72030(x32::Cpu& c) { k3a_00B72030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B723F0 = (GAME_MEMBER(setSceneLighting)); extern "C" void k3_00B723F0(x32::Cpu& c) { k3a_00B723F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B77480 = (GAME_MEMBER(lengthOfMovement)); extern "C" void k3_00B77480(x32::Cpu& c) { k3a_00B77480(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00B6D800 = &x32::FnT<decltype(&::game::nameOf)>::adapt<x32::CC_THISCALL, &::game::nameOf>; extern "C" void k3_00B6D800(x32::Cpu& c) { k3a_00B6D800(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6DB60 = &x32::FnT<decltype(&::game::placeOf)>::adapt<x32::CC_THISCALL, &::game::placeOf>; extern "C" void k3_00B6DB60(x32::Cpu& c) { k3a_00B6DB60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6DCA0 = &x32::FnT<decltype(&::game::setSizeLimit)>::adapt<x32::CC_THISCALL, &::game::setSizeLimit>; extern "C" void k3_00B6DCA0(x32::Cpu& c) { k3a_00B6DCA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E750 = &x32::FnT<decltype(&::game::findChild)>::adapt<x32::CC_THISCALL, &::game::findChild>; extern "C" void k3_00B6E750(x32::Cpu& c) { k3a_00B6E750(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6EE80 = &x32::FnT<decltype(&::game::setAnimator)>::adapt<x32::CC_THISCALL, &::game::setAnimator>; extern "C" void k3_00B6EE80(x32::Cpu& c) { k3a_00B6EE80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6F9A0 = &x32::FnT<decltype(&::game::collectNamed)>::adapt<x32::CC_THISCALL, &::game::collectNamed>; extern "C" void k3_00B6F9A0(x32::Cpu& c) { k3a_00B6F9A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B72250 = &x32::FnT<decltype(&::game::letSceneGo)>::adapt<x32::CC_THISCALL, &::game::letSceneGo>; extern "C" void k3_00B72250(x32::Cpu& c) { k3a_00B72250(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B72270 = &x32::FnT<decltype(&::game::findInScene)>::adapt<x32::CC_THISCALL, &::game::findInScene>; extern "C" void k3_00B72270(x32::Cpu& c) { k3a_00B72270(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B74640 = &x32::FnT<decltype(&::game::geometryOf)>::adapt<x32::CC_THISCALL, &::game::geometryOf>; extern "C" void k3_00B74640(x32::Cpu& c) { k3a_00B74640(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B85610 = &x32::FnT<decltype(&::game::attachGenerator)>::adapt<x32::CC_THISCALL, &::game::attachGenerator>; extern "C" void k3_00B85610(x32::Cpu& c) { k3a_00B85610(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B87200 = &x32::FnT<decltype(&::game::itemCount)>::adapt<x32::CC_THISCALL, &::game::itemCount>; extern "C" void k3_00B87200(x32::Cpu& c) { k3a_00B87200(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8E6C0 = &x32::FnT<decltype(&::game::setGroupSphere)>::adapt<x32::CC_THISCALL, &::game::setGroupSphere>; extern "C" void k3_00B8E6C0(x32::Cpu& c) { k3a_00B8E6C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B91590 = &x32::FnT<decltype(&::game::setBindingRoom)>::adapt<x32::CC_THISCALL, &::game::setBindingRoom>; extern "C" void k3_00B91590(x32::Cpu& c) { k3a_00B91590(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B868B0 = &x32::FnT<decltype(&::game::constructItem<14037408>)>::adapt<x32::CC_THISCALL, &::game::constructItem<14037408>>; extern "C" void k3_00B868B0(x32::Cpu& c) { k3a_00B868B0(c); }   // K3 direct target (batch 6: adapter of this module)
