// node_places.cpp - where a node stands: its place beside its parent and in the world, moving it to another parent, the lights that reach it, and letting it go.
#include "nodes.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/geometry.h"
#include "game_calls.h"

namespace game {
// ---- place. A node keeps its place in the world and the way back until it or a node above it moves
void placeInWorld(SceneNode* node) { if (!(node->state & kPlaceKnown)) call(::game::exe::fn::node::refreshWorld, node); }
const Matrix& inverseWorldOf(SceneNode* node) {
    if (!(node->state & kInverseKnown)) {
        placeInWorld(node);
        node->inverseWorld = inverseOf(node->worldPlace);
        node->state |= kInverseKnown;
    }
    return node->inverseWorld;
}
namespace {
using namespace scene;
Vec3 times(Vec3 v, const Matrix& m) { return {v.x * m.right.v.x + v.y * m.up.v.x + v.z * m.front.v.x, v.x * m.right.v.y + v.y * m.up.v.y + v.z * m.front.v.y, v.x * m.right.v.z + v.y * m.up.v.z + v.z * m.front.v.z}; }
Matrix::Row times(const Matrix::Row& r, const Matrix& m) {
    const Vec3 v = times(r.v, m) + m.place.v * r.w;
    return {v, r.v.x * m.right.w + r.v.y * m.up.w + r.v.z * m.front.w + r.w * m.place.w};
}
Matrix times(const Matrix& a, const Matrix& b) { return {times(a.right, b), times(a.up, b), times(a.front, b), times(a.place, b)}; }
Sphere inWorld(const Sphere& s, const Matrix& place) {                    // grows with the longest of the three axes
    const float stretch = std::max({lengthSquared(place.right.v), lengthSquared(place.up.v), lengthSquared(place.front.v)});
    return {times(s.centre, place) + place.place.v, s.radius * std::sqrt(stretch)};
}

void tellGroup(SceneNode* self) { if (self->group) callVirtual(self->group.get(), kSizeChanged); }
void forgetPlace(SceneNode* self) {                                       // the parent moved
    if (!(self->state & kPlaceKnown)) return;                             // then nothing below it is known either
    self->sizeState &= ~kWorldSizeKnown;
    self->state &= ~(kPlaceKnown | kInverseKnown);
    if (self->firstChild) call(::game::exe::fn::scene::forgetWorldPlace, self);
}
void setPlace(SceneNode* self, const Matrix* place) {
    self->place = *place;
    if (!(self->state & (kPlaceKnown | kInverseKnown))) return;
    self->sizeState &= ~kWorldSizeKnown;
    self->state = 0;
    tellGroup(self);
    if (self->firstChild) call(::game::exe::fn::scene::forgetWorldPlace, self);
}
const Matrix* inverseWorld(SceneNode* self) { return &inverseWorldOf(self); }
void placeFromWorld(SceneNode* self) {                                    // the other way round: beside the parent, from the world
    SceneNode* parent = self->parent.get();
    self->place = parent ? times(self->worldPlace, inverseWorldOf(parent)) : self->worldPlace;
}
Vec3* positionOf(SceneNode* self, Vec3* to) { *to = self->place.place.v; return to; }      // callers read the place through the answer
void sizeChanged(SceneNode* self) { self->sizeState &= ~0x3Cu; tellGroup(self); }
void worldSizeChanged(SceneNode* self) { self->sizeState &= ~kWorldSizeKnown; tellGroup(self); }
const Sphere* worldSphereOfGroup(GroupNode* self) {
    if (!(self->sizeState & kWorldSizeKnown)) {
        if (self->findsOwnSize) call(::game::exe::fn::scene::sizeOfMembers, self);
        else { placeInWorld(self); self->worldSphere = inWorld(self->sphere, self->worldPlace); }
        self->sizeState |= kWorldSizeKnown;
    }
    return &self->worldSphere;
}
// the node of a game object follows the object
struct Entity { u32 table; u8 a[0x38]; Ref<Entity> carrier; u8 b[0x34]; Matrix place; u8 c[0x14]; u8 worldKnown; u8 d[3]; Matrix worldPlace; u8 e[0x398]; Ref<SceneNode> node; };
static_assert(offsetof(Entity, place) == 0x74 && offsetof(Entity, worldKnown) == 0xC8 && offsetof(Entity, node) == 0x4A4);
void moveNodeOf(Entity* self) {
    constexpr int kIsTurned = 35, kTurn = 36;                             // of the object's table
    SceneNode* node = self->node.get();
    if (!node) return;
    if (self->carrier) {
        if (!self->worldKnown) call(::game::exe::fn::entity::refreshWorld, self);
        callVirtual(node, kSetWorldPlace, {&self->worldPlace});
    } else if (callVirtual<bool>(self, kIsTurned)) {
        Matrix memory;
        Matrix place = self->place;
        place = times(*callVirtual<const Matrix*>(self, kTurn, {&memory}), place);
        callVirtual(self->node.get(), kSetPlace, {&place});
    } else callVirtual(node, kSetPlace, {&self->place});
}
// place, turn (heading, pitch, roll) and size of a keyframe in one matrix
Matrix* matrixFromPose(Matrix* to, const Vec3* position, const Vec3* angles, const Vec3* size) {
    const Turn t = turnFromAngles(angles->y, angles->x, angles->z);
    *to = Matrix::of({{t.right * size->x, t.up * size->y, t.front * size->z}, *position});
    return to;
}
Vec3* toPicture(Vec3* to, const Vec3* point, const Matrix* m, float* overDepth) {                 // with the division by depth
    const Matrix::Row p = times(Matrix::Row{*point, 1.0f}, *m);
    const float over = 1.0f / p.w;
    if (overDepth) *overDepth = over;
    *to = p.v * over;
    return to;
}
Box* includePoint(Box* self, const Vec3* p) { include(*self, *p); return self; }
struct Rectangle { float left, top, right, bottom; };
u32 containsPoint(const Rectangle* self, const float* p) { return p[0] >= self->left && p[0] < self->right && p[1] >= self->top && p[1] < self->bottom; }

// ---- parents and children
void setParent(SceneNode* self, SceneNode* parent) {
    SceneNode* before = self->parent.get();
    if (before == parent) return;
    if (before) {
        call(::game::exe::fn::scene::unlinkChild, before, {self});
        if (self->group) { call(::game::exe::fn::scene::leaveGroup, self->group, {self}); self->group.address = 0; }
    } else call(::game::exe::fn::ship::initModel, self, {0});
    if (parent) {
        const u32 group = callVirtual<bool>(parent, kIsKind, {call(::game::exe::fn::scene::typeGroup, 0)}) ? addressOf(parent) : parent->group.address;
        call(::game::exe::fn::node::addChild, parent, {self});
        if (group) callVirtual(self, kGroupChanged, {group});
        else call(::game::exe::fn::scene::leaveGroups, self);
    } else {                                                              // on its own in the same scene
        const u32 scene = self->root.address;
        self->parent.address = self->root.address = self->group.address = 0;
        call(::game::exe::fn::ship::initModel, self, {scene});
        call(::game::exe::fn::scene::leaveGroups, self);
    }
    forgetPlace(self);
    callVirtual(self, kParentChanged);
}
s32 childCount(SceneNode* self) { return self->childCount; }
void addRoot(Scene* self, SceneNode* node) {
    node->next = self->first;
    node->previous.address = 0;
    if (self->first) setRef(self->first->previous, node);
    setRef(self->first, node);
}
void drawChildren(SceneNode* self, u32 context, float detail, float visibility, u32 inside) {
    if (!(self->visibility > 0.0f)) return;
    forChildren(self->firstChild.get(), [&](SceneNode* child) { callVirtual(child, kDraw, {context, detail, visibility * self->visibility, inside}); });
}
void releaseNode(SceneNode* self) {                                       // the children first; the node itself goes with its last user
    for (u32 i = 0; i < static_cast<u32>(self->lights.count); ++i) call(::game::exe::fn::scene::lightForgetsNode, self->lights[static_cast<s32>(i)], {self});
    call(::game::exe::fn::scene::setLightCount, &self->lights, {0});
    while (SceneNode* child = self->firstChild.get()) {
        self->firstChild = child->next;
        if (child->next) child->next->previous.address = 0;
        child->parent.address = child->next.address = 0;
        callVirtual(child, kRelease);
    }
    if (self->isReleased) return;
    self->root.address = self->parent.address = self->firstChild.address = self->previous.address = self->next.address = 0;
    self->isReleased = 1;
    if (self->group) { call(::game::exe::fn::scene::leaveGroup, self->group, {self}); self->group.address = 0; }
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&self->users)) == 0) callVirtual(self, 0);
}

// ---- lights. Lights are nodes themselves and stand in the list of the lighting of their scene
struct LightNode : SceneNode { u8 h[0x78]; Sphere reach; };
static_assert(offsetof(LightNode, reach) == 0x1EC);
void setLighting(SceneNode* self, CountedObject* lighting, bool children) {
    if (self->lighting.get() != lighting) {
        if (self->lighting) call(::game::exe::fn::scene::lightLeaves, self->lighting, {self});
        self->lighting.set(lighting);
        if (self->lighting) call(::game::exe::fn::scene::lightEnters, self->lighting, {self});
    }
    if (children) forChildren(self->firstChild.get(), [lighting](SceneNode* child) { callVirtual(child, kSetLighting, {lighting, 1}); });
}
void removeLighting(SceneNode* self, CountedObject* lighting, bool children) {                    // only if it is this one
    if (self->lighting.get() == lighting && lighting) {
        call(::game::exe::fn::scene::lightLeaves, lighting, {self});
        self->lighting.set(nullptr);
    }
    if (children) forChildren(self->firstChild.get(), [lighting](SceneNode* child) { callVirtual(child, kRemoveLighting, {lighting, 1}); });
}
bool isReached(SceneNode* self, const LightNode* light) {
    const Vec3 way = light->reach.centre - callVirtual<const Sphere*>(self, kWorldSphere)->centre;
    return length(way) < light->reach.radius + callVirtual<const Sphere*>(self, kWorldSphere)->radius;
}
bool isModel(SceneNode* self) {
    for (const u32 type : {::game::exe::fn::render::modelType, ::game::exe::fn::scene::typeSkinModel, ::game::exe::fn::scene::typeBoneModel}) if (callVirtual<bool>(self, kIsKind, {call(type, 0)})) return true;
    return false;
}
void addLight(SceneNode* self, LightNode* light) {                        // to all models it reaches
    if (callVirtual<bool>(self, kIsKind, {call(::game::exe::fn::scene::typeGroup, 0)})) {
        if (!isReached(self, light)) return;                              // a group knows how far its members go
    } else if (isModel(self) && isReached(self, light)) call(::game::exe::fn::scene::appendLight, self, {light});
    forChildren(self->firstChild.get(), [light](SceneNode* child) { addLight(child, light); });
}
bool eraseLight(Array<u32>* self, const u32* light) {
    for (s32 i = 0; i < self->count; ++i) if ((*self)[i] == *light) { self->removeUnordered(i); return true; }
    return false;
}

Scene* constructScene(Scene* self, const String* name) {
    call(::game::exe::fn::render::startLinked, self);
    self->table = ::game::exe::vtable::DestroySceneTable;
    self->first.address = 0;
    self->name = {};
    self->lighting.address = 0;
    self->unused20 = 0;
    self->name.assign(name->view());
    self->unused18 = 1.0f;
    return self;
}
u32 lightingOf(Scene* self) { return self->lighting.address; }

#define ROW(VA, F) {VA, "scene_places", #F, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB6DB10, setPlace) ROW(0xB6DBC0, sizeChanged) ROW(0xB6DBE0, worldSizeChanged) ROW(0xB6E0A0, positionOf) ROW(0xB6E0D0, inverseWorld)
    ROW(0xB6FCB0, inverseWorld)                                           // of a camera: its view. The exe has the same function twice
    ROW(0xB6E7E0, placeFromWorld) ROW(0xB8F100, worldSphereOfGroup) ROW(0x955970, moveNodeOf) ROW(0x427D10, includePoint) ROW(0x414F50, containsPoint)
    {0xB64CE0, "scene_places", "matrixFromPose", GAME_REGISTERS(matrixFromPose)}, {0x439820, "scene_places", "toPicture", GAME_REGISTERS(toPicture)},
    ROW(0xB6E680, setParent) ROW(0xB6D980, childCount) ROW(0xB721F0, addRoot) ROW(0xB6D990, drawChildren) ROW(0xB6F310, releaseNode)
    ROW(0xB6ED80, setLighting) ROW(0xB6EE10, removeLighting) ROW(0xB6EF20, addLight) ROW(0xB6F090, eraseLight)
    ROW(0xB724E0, constructScene) ROW(0xB72110, lightingOf)
};
extern "C" const x32::Fn k3a_00439820 = GAME_REGISTERS(toPicture); extern "C" void k3_00439820(x32::Cpu& c) { k3a_00439820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6E680 = (GAME_MEMBER(setParent)); extern "C" void k3_00B6E680(x32::Cpu& c) { k3a_00B6E680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6E7E0 = (GAME_MEMBER(placeFromWorld)); extern "C" void k3_00B6E7E0(x32::Cpu& c) { k3a_00B6E7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B724E0 = (GAME_MEMBER(constructScene)); extern "C" void k3_00B724E0(x32::Cpu& c) { k3a_00B724E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00414F50 = &x32::FnT<decltype(&::game::containsPoint)>::adapt<x32::CC_THISCALL, &::game::containsPoint>; extern "C" void k3_00414F50(x32::Cpu& c) { k3a_00414F50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00427D10 = &x32::FnT<decltype(&::game::includePoint)>::adapt<x32::CC_THISCALL, &::game::includePoint>; extern "C" void k3_00427D10(x32::Cpu& c) { k3a_00427D10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6D980 = &x32::FnT<decltype(&::game::childCount)>::adapt<x32::CC_THISCALL, &::game::childCount>; extern "C" void k3_00B6D980(x32::Cpu& c) { k3a_00B6D980(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6D990 = &x32::FnT<decltype(&::game::drawChildren)>::adapt<x32::CC_THISCALL, &::game::drawChildren>; extern "C" void k3_00B6D990(x32::Cpu& c) { k3a_00B6D990(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E0A0 = &x32::FnT<decltype(&::game::positionOf)>::adapt<x32::CC_THISCALL, &::game::positionOf>; extern "C" void k3_00B6E0A0(x32::Cpu& c) { k3a_00B6E0A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E0D0 = &x32::FnT<decltype(&::game::inverseWorld)>::adapt<x32::CC_THISCALL, &::game::inverseWorld>; extern "C" void k3_00B6E0D0(x32::Cpu& c) { k3a_00B6E0D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6FCB0 = &x32::FnT<decltype(&::game::inverseWorld)>::adapt<x32::CC_THISCALL, &::game::inverseWorld>; extern "C" void k3_00B6FCB0(x32::Cpu& c) { k3a_00B6FCB0(c); }   // the same function for a camera
extern "C" const x32::Fn k3a_00B72110 = &x32::FnT<decltype(&::game::lightingOf)>::adapt<x32::CC_THISCALL, &::game::lightingOf>; extern "C" void k3_00B72110(x32::Cpu& c) { k3a_00B72110(c); }   // K3 direct target (batch 6: adapter of this module)
