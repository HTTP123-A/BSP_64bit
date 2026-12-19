// nodes.cpp - the tree of the scene: nodes with place and size, their groups and animation, looking them up by name, copying them, and the roots of a scene.
#include "resources.h"
#include "game_calls.h"
#include <cmath>

namespace game {
struct SceneNode {
    u32 table;
    u8 a[4];
    Sphere sphere;
    Box box;
    Ref<SceneNode> parent, firstChild;
    s32 childCount;
    Ref<SceneNode> next, previous;
    u8 b[4];
    u32 tag;
    float scaleOfSize, sizeLimit;
    String name;
    u32 state;                                                            // kPlaceKnown ...
    u8 c[0x40];
    Ref<void> group, root;
    u8 d[4];
    float visibility;
    Matrix place;                                                         // relative to the parent
    u8 e[0x40];
    Counted<CountedObject> animator;
    u8 f[4];
    u32 sizeState;
    float worldSphere[4];
    u8 g[0x18];
    Array<Ref<void>> lights;
    u32 layers;
};
static_assert(offsetof(SceneNode, name) == 0x54 && offsetof(SceneNode, group) == 0xA0 && offsetof(SceneNode, place) == 0xB0);
static_assert(offsetof(SceneNode, animator) == 0x130 && offsetof(SceneNode, sizeState) == 0x138 && offsetof(SceneNode, lights) == 0x164 && sizeof(SceneNode) == 0x174);

namespace {
using namespace scene;
enum NodeState : u32 { kPlaceKnown = 2, kParentPlaceKnown = 8, kWorldSizeKnown = 0x30 };
enum NodeFunction { kIsKind = 3, kCopy = 4, kGroupChanged = 7, kAnimate = 9, kSetPlace = 14, kParentChanged = 16, kPlaceChanged = 18, kSetLayers = 20 };
template <class F> void forChildren(SceneNode* first, F&& f) { for (SceneNode* node = first; node; node = node->next.get()) f(node); }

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
    std::memcpy(&self->place.m[12], at, sizeof(*at));
    callVirtual(self, kSetPlace, {&self->place});
}
Matrix* placeOf(SceneNode* self) { return &self->place; }
// a result in memory: the caller goes on with the returned place
Sphere* sphereOf(SceneNode* self, Sphere* to) { *to = self->sphere; return to; }
Box* boxOf(SceneNode* self, Box* to) { *to = self->box; return to; }
void setSizeLimit(SceneNode* self, float limit) { self->sizeLimit = limit; }
float sizeLimit(SceneNode* self) { return self->sizeLimit; }
void refreshWorld(SceneNode* self) {
    if (!(self->state & kPlaceKnown)) call(kFindWorldPlace, self);
    callVirtual(self, kPlaceChanged);
    forChildren(self->firstChild.get(), refreshWorld);
}

// ---- groups: a node may stand in one; its children follow
void setGroup(SceneNode* self, void* group) {
    if (self->group) call(kLeaveGroup, self->group, {self});
    setRef(self->group, group);
    if (!group) return;
    call(kEnterGroup, group, {self});
    forChildren(self->firstChild.get(), [group](SceneNode* child) { callVirtual(child, kGroupChanged, {group}); });
}
void leaveGroups(SceneNode* self) {
    if (self->group) call(kLeaveGroup, self->group, {self});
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
    call(kSetRoot, child, {self->root});
    if (child->layers == 0) callVirtual(child, kSetLayers, {self->layers, 1});
    child->next = self->firstChild;
    child->previous.address = 0;
    if (self->firstChild) setRef(self->firstChild->previous, child);
    setRef(self->firstChild, child);
    ++self->childCount;
    if (child->state & kPlaceKnown) {                                     // it now stands elsewhere in the world
        child->sizeState &= ~kWorldSizeKnown;
        child->state &= ~(kPlaceKnown | kParentPlaceKnown);
        if (child->firstChild) call(kForgetWorldPlace, child);
    }
    callVirtual(child, kParentChanged);
}

// ---- animation
void setAnimator(SceneNode* self, CountedObject* animator) { if (self->animator.get() != animator) self->animator.set(animator); }
void animateByName(SceneNode* self, const String* movement, float time) {
    if (!self->animator) return;                                          // the game would stop here
    const u32 registry = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(self->animator.get()) + 0x2C);
    const s32 number = call<s32>(kMovementNumber, registry, {movement});
    if (number != -1) callVirtual(self, kAnimate, {number, time, 1});
}
void animateAll(SceneNode* self, s32 movement, float time, u32 children) { call(kApplyAnimation, self, {movement, time, children}); }

// ---- copies
constexpr u32 kWithoutChildren = 0x20;
void copyState(SceneNode* self, SceneNode* to, u32 how, SceneNode* parent) {
    for (Ref<void>& light : self->lights) {
        to->lights.append(light);
        call(kNodeOfLight, light, {to});
    }
    to->visibility = self->visibility;
    to->scaleOfSize = self->scaleOfSize;
    callVirtual(to, kSetLayers, {self->layers, 1});
    setAnimator(to, self->animator.get());
    if (!(how & kWithoutChildren)) forChildren(self->firstChild.get(), [&](SceneNode* child) { callVirtual(child, kCopy, {how, to}); });
    call(kSetParent, to, {parent});
    call(kSetRoot, to, {self->root});
    callVirtual(to, kSetPlace, {&self->place});
    setAnimator(to, self->animator.get());                                // setting the place may have changed it
    to->group.address = parent ? parent->group.address : 0;
    to->sizeState = self->sizeState;
    std::memcpy(to->worldSphere, self->worldSphere, sizeof(to->worldSphere));
    to->tag = self->tag;
}
SceneNode* copyNode(SceneNode* self, u32 how, SceneNode* parent) {
    auto* node = call<SceneNode*>(kNodeConstruct, call(kTakeNode, kNodePool), {&self->name});
    copyState(self, node, how, parent);
    return node;
}

// ---- scene: the list of nodes without parent
struct Scene { u32 table; s32 users; u8 a[4]; Ref<SceneNode> first; String name; u8 b[4]; Counted<CountedObject> resource; };
static_assert(offsetof(Scene, resource) == 0x1C);
void buildQuadTrees(Scene* self) {
    forChildren(self->first.get(), [](SceneNode* node) { if (callVirtual<bool>(node, kIsKind, {call(kTypeQuadTree, 0)})) call(kBuildQuadTree, node); });
}
void unlinkRoot(Scene* self, SceneNode* node) {
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    else self->first = node->next;
}
void letSceneGo(Scene* self) { if (_InterlockedDecrement(reinterpret_cast<long*>(&self->users)) == 0) callVirtual(self, 0); }
SceneNode* findInScene(Scene* self, const String* name, bool everywhere) { return findBelow(self->first.get(), *name, everywhere); }
SceneNode* findInSceneExcept(Scene* self, const String* name, const String* notBelow) {           // does not look below roots of the second name
    if (SceneNode* root = findBelow(self->first.get(), *name, false)) return root;
    for (SceneNode* root = self->first.get(); root; root = root->next.get())
        if (!sameName(root->name, *notBelow))
            if (SceneNode* found = findBelow(root->firstChild.get(), *name, true)) return found;
    return nullptr;
}
void setSceneResource(Scene* self, CountedObject* resource) { if (self->resource.get() != resource) self->resource.set(resource); }
void destroyScene(Scene* self) {
    self->table = 0xD62D48;
    setSceneResource(self, nullptr);
    while (self->first) call(kEndNode, self->first);
    self->name.destroy();
    call(kEndWeakOwner, self);
}

// ---- groups and models: nodes with their own size or content
void forgetWorldSize(SceneNode* self) { self->sizeState &= ~kWorldSizeKnown; }
struct GroupNode : SceneNode { u8 h; u8 findsOwnSize; };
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

struct ModelNode : SceneNode { u8 h[0xC]; Ref<void> geometry; Array<Ref<SceneNode>> bones; };
static_assert(offsetof(ModelNode, geometry) == 0x180 && offsetof(ModelNode, bones) == 0x184);
ModelNode* constructModel(ModelNode* self, const String* name) {
    call(kNodeConstruct, self, {name});
    self->table = 0xD62D78;
    return self;
}
u32 geometryOf(ModelNode* self, u32) { return self->geometry.address; }
void setBone(ModelNode* self, s32 number, SceneNode* node) { if (number >= 0 && number < self->bones.count) setRef(self->bones[number], node); }
void setBoneRoom(ModelNode* self, s32 count) { call(kSetBoneRoom, &self->bones, {count}); }
void setBindingRoom(ModelNode* self, s32 count) { call(kSetBindingRoom, &self->bones, {count}); }

// ---- size of a mesh, found from its vertices when it is first asked for
struct VertexStream { u32 table; };
struct MeshParts { u8 a[0x64]; Ref<VertexStream> streams[6]; s32 streamCount; u8 b[0x14]; u8 sizeKnown; u8 c[3]; Box size; };
static_assert(offsetof(MeshParts, streamCount) == 0x7C && offsetof(MeshParts, size) == 0x98);
void findMeshSize(MeshParts* self) {
    constexpr int kPosition = 0, kThreeFloats = 2;
    if (self->sizeKnown) return;
    constexpr float kFarOut = 1.0e11f;
    Box size{{kFarOut, kFarOut, kFarOut}, {-kFarOut, -kFarOut, -kFarOut}};
    for (s32 i = 0; i < self->streamCount; ++i) {
        VertexStream* stream = self->streams[i].get();
        const u32 layout = callVirtual(stream, 9);
        if (call(kVertexPartType, layout, {kPosition, 0}) != kThreeFloats) continue;
        const s32 bytes = *x32::gp<s32>(layout + 0xCC), offset = call<s32>(kStreamPartOffset, layout, {kPosition, 0});
        const u8* vertex = callVirtual<const u8*>(stream, 4, {0, 0, 0});
        if (!vertex) continue;
        vertex += offset;
        for (s32 left = callVirtual<s32>(stream, 8); left > 0; --left, vertex += bytes) include(size, *reinterpret_cast<const Vec3*>(vertex));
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
    if (callVirtual<bool>(node, kIsKind, {global<u32>(0x109032C)})) *reinterpret_cast<float*>(reinterpret_cast<u8*>(node) + 0x184) = self->value;
}
template <u32 TABLE> ResourceItem* constructItem(ResourceItem* self) { *self = {TABLE, 1}; return self; }
s32 itemCount(ResourceInstance* self) { return self->bindings.size(); }
struct AnimatorPlace { u8 a[8]; Vec3 place; };
void setAnimatorPlace(AnimatorPlace* self, const Vec3* place) { self->place = *place; }
Matrix* matrixFromRows(Matrix* to, const float* row) {                    // three rows of four, lying on their side
    *to = {{row[0], row[4], row[8], 0, row[1], row[5], row[9], 0, row[2], row[6], row[10], 0, row[3], row[7], row[11], 1}};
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
    if (effect) call(kAttachGenerator, effect, {self, generator});
}

#define ROW(VA, F) {VA, "scene_nodes", #F, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xB6D7B0, setGroup) ROW(0xB6D800, nameOf) ROW(0xB6D820, detachAll) ROW(0xB6D850, leaveGroups) ROW(0xB6D940, unlinkChild)
    ROW(0xB6DAB0, setPosition) ROW(0xB6DB60, placeOf) ROW(0xB6DC00, sphereOf) ROW(0xB6DC20, boxOf) ROW(0xB6DCA0, setSizeLimit) ROW(0xB6DCB0, sizeLimit)
    ROW(0xB6E010, addChild) ROW(0xB6E110, animateByName) ROW(0xB6E380, refreshWorld) ROW(0xB6E750, findChild) ROW(0xB6EE80, setAnimator)
    ROW(0xB6F150, copyState) ROW(0xB6F8F0, copyNode) ROW(0xB6F960, setName) ROW(0xB6F9A0, collectNamed) ROW(0xB8E690, animateAll)
    ROW(0xB72030, buildQuadTrees) ROW(0xB72220, unlinkRoot) ROW(0xB72250, letSceneGo) ROW(0xB72270, findInScene) ROW(0xB72300, findInSceneExcept)
    ROW(0xB723F0, setSceneResource) ROW(0xB72430, destroyScene)
    ROW(0xB8E6B0, forgetWorldSize) ROW(0xB8E6C0, setGroupSphere) ROW(0xB8E6F0, setGroupBox) ROW(0xB8E9F0, includeSphere)
    {0xB8E980, "scene_nodes", "directionOf", GAME_REGISTERS(directionOf)},
    ROW(0xB743C0, constructModel) ROW(0xB74640, geometryOf) ROW(0xB90600, setBone) ROW(0xB90E30, setBoneRoom) ROW(0xB91590, setBindingRoom)
    ROW(0xB732D0, findMeshSize) ROW(0xB732B0, treePartAt)
    ROW(0xB8E580, readRatio) ROW(0xB8EB20, applyRatio) ROW(0xB868B0, constructItem<0xD631A0>) ROW(0xB86930, constructItem<0xD631C0>) ROW(0xB87200, itemCount)
    ROW(0xB75D80, setAnimatorPlace) {0xB75DE0, "scene_nodes", "matrixFromRows", GAME_REGISTERS(matrixFromRows)},
    ROW(0xB77480, lengthOfMovement) {0xB7C920, "scene_nodes", "largerFirst", GAME_CDECL(largerFirst)},
    ROW(0xB74410, setFourZeros) ROW(0xB74ED0, setCounted<0x174>) ROW(0xB74F20, endCounted) ROW(0xB85610, attachGenerator)
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
