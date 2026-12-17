// resources.cpp - a loaded model file (Resource) and its use in the scene (ResourceInstance): making, reading the hierarchy, finding the items of a node, ending.
#include "resources.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace {
using namespace scene;

// ---- size
Box* boxOfSphere(Box* to, const Sphere* s) {
    const float r = s->radius;
    *to = {{s->centre.x - r, s->centre.y - r, s->centre.z - r}, {s->centre.x + r, s->centre.y + r, s->centre.z + r}};
    return to;
}
Box* setBoxFromSphere(Box* self, const Sphere* s) { return boxOfSphere(self, s); }

// ---- hierarchy items lie in blocks of 128 in a pool of the game
struct ItemBlock { struct { HierarchyItem item; u32 block; } places[128]; u16 freePlaces[128]; u16 freeCount; };
static_assert(offsetof(ItemBlock, freePlaces) == 0x4400 && offsetof(ItemBlock, freeCount) == 0x4500);
struct ItemPool { Lock lock; Ref<Ref<ItemBlock>> blocks; s32 blockCount, blockCapacity; u32 firstWithSpace; };
static_assert(offsetof(ItemPool, blocks) == 0x1C && offsetof(ItemPool, firstWithSpace) == 0x28);
ItemPool& itemPool() { return *x32::gp<ItemPool>(::game::exe::var::scene::itemPoolValue); }

void giveBack(HierarchyItem* item) {
    ItemPool& pool = itemPool();
    const Guard guard(&pool.lock);
    const u32 number = *reinterpret_cast<u32*>(item + 1);
    ItemBlock& block = *pool.blocks.get()[number].get();
    block.freePlaces[block.freeCount++] = static_cast<u16>(reinterpret_cast<decltype(&block.places[0])>(item) - block.places);
    pool.firstWithSpace = std::min(pool.firstWithSpace, number);
}
void destroyHierarchyItem(HierarchyItem* self) {
    self->items.destroy();
    self->name.destroy();
}
HierarchyItem* newHierarchyItem() {
    auto* item = callRegisters<HierarchyItem*>(::game::exe::fn::scene::takeHierarchyItem, sizeof(HierarchyItem), 0);
    item->parent = -1;
    item->name.construct();
    item->place = Matrix{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};  // the game leaves old memory here when the file gives no matrix
    item->items = {};
    item->flags = 0;
    item->sphere = {{0, 0, 0}, kFar};
    item->box = kEverything;
    return item;
}

// ---- lists that grow in fixed steps
template <class T> void appendInSteps(Array<T>& list, const T& item, s32 step, s32 least = 1) {   // least: the smallest room the list's own reserve gives
    if (list.count == list.capacity) list.reserve(std::max(list.capacity + step, least));
    list.append(item);
}
void appendItem(Resource* self, u32 item) { appendInSteps(self->items, Ref<ResourceItem>{item}, 16, 16); }                    // as B87AA0 / B872F0: at least 16
void appendHierarchyItem(Resource* self, u32 item) { appendInSteps(self->hierarchy, Ref<HierarchyItem>{item}, 16, 16); }      // as B87AE0 / B87350

// ---- resource
Resource* constructResource(Resource* self, const String* name) {
    self->table = ::game::exe::vtable::ConstructResourceTable;
    self->users = 1;
    self->name.construct(name->view());
    self->items = {};
    self->hierarchy = {};
    for (float& number : self->extent) number = 0;
    self->state = 0;
    return self;
}
Resource* newResource(void*, const String* name) { return constructResource(static_cast<Resource*>(allocate(sizeof(Resource))), name); }
void destroyResource(Resource* self) {
    self->table = ::game::exe::vtable::ConstructResourceTable;
    for (Ref<ResourceItem>& item : self->items) letGo(item.get());
    call(::game::exe::fn::scene::forgetName, call(::game::exe::fn::effects::resources, 0), {&self->name});
    for (Ref<HierarchyItem>& item : self->hierarchy)
        if (item) { destroyHierarchyItem(item.get()); giveBack(item.get()); }
    self->hierarchy.destroy();
    self->items.destroy();
    self->name.destroy();
    call(::game::exe::fn::counted::end, self);
}

// ---- the hierarchy in the file
struct HierarchyReader { u8 other[0x24]; Ref<Resource> resource; };
void readHierarchyItem(HierarchyReader* self, NodeFile* file) {
    HierarchyItem* item = newHierarchyItem();
    while (file->hasMore()) {
        FilePartReader part(*file);
        if (part->isNamed("Parent")) item->parent = static_cast<s32>(part->readNumber());
        else if (part->isNamed("Resource")) appendInSteps(item->items, static_cast<s32>(part->readNumber()), 4);
        else if (part->isNamed("Matrix")) callRegisters(::game::exe::fn::scene::fileReadMatrix, &*part, &item->place);
        else if (part->isNamed("Name")) part->readText(item->name);
        else if (part->isNamed("Flags")) item->flags = part->readNumber();
        else if (part->isNamed("BoundingSphere")) {
            callRegisters(::game::exe::fn::scene::fileReadSphere, &*part, &item->sphere);
            boxOfSphere(&item->box, &item->sphere);
        } else if (part->isNamed("BoundingBox")) callRegisters(::game::exe::fn::scene::fileReadBox, &*part, &item->box);
        else part->skip();
    }
    appendHierarchyItem(self->resource.get(), addressOf(item));
}
void readHierarchy(HierarchyReader* self, NodeFile* file) {
    while (file->hasMore()) {
        FilePartReader part(*file);
        if (part->isNamed("Item")) readHierarchyItem(self, &*part);
        else part->skip();
    }
}

// ---- use in the scene
ResourceInstance* constructInstance(ResourceInstance* self, Resource* resource) {
    self->table = ::game::exe::vtable::ConstructInstanceTable;
    self->users = 1;
    setRef(self->resource, resource);
    self->nodes.construct();
    self->bindings.construct();
    auto* head = call<Tree<BindingsOfType>::Node*>(::game::exe::fn::scene::newTypeTree, &self->byType);
    setRef(self->byType.head, head);
    head->isEnd = 1;
    setRef(head->left, head); setRef(head->parent, head); setRef(head->right, head);
    self->byType.count = 0;
    _InterlockedIncrement(reinterpret_cast<long*>(&resource->users));
    return self;
}
s32 nodeCount(ResourceInstance* self) { return self->nodes.size(); }
ResourceItem* boundItem(ResourceInstance* self, s32 number) { return number >= 0 && number < self->bindings.size() ? self->bindings[number].item.get() : nullptr; }
void bindItem(ResourceInstance* self, ResourceItem* item, SceneNode* node) {
    Binding binding;
    setRef(binding.node, node);
    setRef(binding.item, item);
    self->bindings.append(binding);
    u32 type = callVirtual(item, 2);
    call<Vector<Binding>*>(::game::exe::fn::scene::bindingsForType, &self->byType, {&type})->append(binding);
}

// all bindings of one type of item, as the game hands them round: the instance, the place in its tree, how many
struct TypePlace { Ref<Tree<BindingsOfType>> tree; Ref<Tree<BindingsOfType>::Node> node; };
struct BindingRange { Ref<ResourceInstance> owner; TypePlace place; s32 count; };
TypePlace* findType(Tree<BindingsOfType>* self, TypePlace* to, const u32* type) {
    auto* found = self->head.get();
    for (auto* node = found->parent.get(); !node->isEnd;) {
        if (node->value.type < *type) node = node->right.get();
        else { found = node; node = node->left.get(); }
    }
    if (!found->isEnd && found->value.type != *type) found = self->head.get();
    setRef(to->tree, self);
    setRef(to->node, found);
    return to;
}
template <u32 TYPE> BindingRange* bindingsOf(BindingRange* self, ResourceInstance* owner) {
    const u32 type = call(TYPE, 0);
    setRef(self->owner, owner);
    findType(&owner->byType, &self->place, &type);
    const auto* node = self->place.node.get();
    self->count = node->isEnd ? 0 : node->value.list.size();
    return self;
}

// ---- skinned meshes: each weight of the mesh names a bone; finds the nodes of this instance with these names and gives the bones the size of the mesh around them
struct VertexStream { u32 table, users, other; s32 stride; };
struct NamePart { String name; };
SceneNode* nodeNamed(ResourceInstance& instance, const String& name) {
    for (Ref<SceneNode>& node : instance.nodes)
        if (sameName(*call<const String*>(::game::exe::fn::node::nameOf, node), name)) return node.get();
    return nullptr;
}
Box& boxOf(SceneNode* node) { return *reinterpret_cast<Box*>(reinterpret_cast<u8*>(node) + 0x18); }
void includeStream(void* model, VertexStream* stream) {
    constexpr int kBoneNumber = 2;                                        // part of a vertex: the number of its bone, as a float
    const u32 layout = callVirtual(stream, 9, {});
    if (!call<bool>(::game::exe::fn::render::has, layout, {kBoneNumber, 0})) return;
    const s32 offset = call<s32>(::game::exe::fn::render::offsetOf, callVirtual(stream, 9), {kBoneNumber, 0});
    const u8* vertex = callVirtual<const u8*>(stream, 4, {0, 0, 1});
    const s32 count = callVirtual<s32>(stream, 8);
    for (s32 i = 0; vertex && i < count; ++i, vertex += stream->stride) {
        auto* bone = call<SceneNode*>(::game::exe::fn::scene::bone, model, {static_cast<s32>(*reinterpret_cast<const float*>(vertex + offset))});
        if (!bone) continue;                                              // a name without a node: the game would stop here
        Box box;
        callVirtual(bone, 19, {&box});
        Vec3 point;
        include(box, *call<const Vec3*>(::game::exe::fn::render::readPosition, stream, {&point, i}));
        boxOf(bone) = box;
    }
    callVirtual(stream, 5);
}
void bindBones(ResourceInstance* self) {
    BindingRange range;
    bindingsOf<::game::exe::fn::scene::typeMesh>(&range, self);
    for (s32 b = 0; b < range.count; ++b) {
        void* model = range.place.node->value.list[b].node.get();
        const void* mesh = call<const void*>(::game::exe::fn::effects::geometry, model, {0});
        if (!mesh) continue;
        const auto& names = *call<const Array<NamePart>*>(::game::exe::fn::scene::boneNames, mesh);
        call(::game::exe::fn::scene::setBoneCount, model, {names.count});
        for (s32 i = 0; i < names.count; ++i) {
            SceneNode* node = nodeNamed(*self, names[i].name);
            if (!node) continue;
            call(::game::exe::fn::scene::setBone, model, {i, node});
            if (!callVirtual<bool>(node, 3, {call(::game::exe::fn::render::modelType, 0)})) boxOf(node) = kNothing;      // a plain node starts empty, a mesh keeps its own size
        }
        mesh = call<const void*>(::game::exe::fn::effects::geometry, model, {0});
        const s32 streams = call<s32>(::game::exe::fn::scene::streamCount, mesh);
        for (s32 i = 0; i < streams; ++i) includeStream(model, call<VertexStream*>(::game::exe::fn::effects::vertexStream, mesh, {i}));
    }
}

// ---- nodes for an item of the hierarchy
void* newNode(void*, u32 argument) {
    void* memory = callRegisters<void*>(::game::exe::fn::node::memory, 0x174, 0);
    return memory ? call<void*>(::game::exe::fn::node::construct, memory, {argument}) : nullptr;
}
void* newModel(void*, u32 argument) {
    void* memory = callRegisters<void*>(::game::exe::fn::render::takeModel, 0x174, 0);
    return memory ? call<void*>(::game::exe::fn::scene::modelConstruct, memory, {argument}) : nullptr;
}

x32::Rep rows[] = {
    {0xB7D160, "scene_resources", "boxOfSphere", GAME_REGISTERS(boxOfSphere)},
    {0xB7D220, "scene_resources", "setBoxFromSphere", GAME_MEMBER(setBoxFromSphere)},
    {0xB88180, "scene_resources", "destroyHierarchyItem", GAME_MEMBER(destroyHierarchyItem)},
    {0xB87AA0, "scene_resources", "appendItem", GAME_MEMBER(appendItem)},
    {0xB87AE0, "scene_resources", "appendHierarchyItem", GAME_MEMBER(appendHierarchyItem)},
    {0xB88260, "scene_resources", "constructResource", GAME_MEMBER(constructResource)},
    {0xB88340, "scene_resources", "newResource", GAME_MEMBER(newResource)},
    {0xB88430, "scene_resources", "destroyResource", GAME_MEMBER(destroyResource)},
    {0xB7EB90, "scene_resources", "readHierarchyItem", GAME_MEMBER(readHierarchyItem)},
    {0xB7F100, "scene_resources", "readHierarchy", GAME_MEMBER(readHierarchy)},
    {0xB89F20, "scene_resources", "constructInstance", GAME_MEMBER(constructInstance)},
    {0xB76510, "scene_resources", "nodeCount", GAME_MEMBER(nodeCount)},
    {0xB87260, "scene_resources", "boundItem", GAME_MEMBER(boundItem)},
    {0xB89E90, "scene_resources", "bindItem", GAME_MEMBER(bindItem)},
    {0xB783E0, "scene_resources", "findType", GAME_MEMBER(findType)},
    {0xB78750, "scene_resources", "packedTracksOf", GAME_MEMBER(bindingsOf<::game::exe::fn::scene::typePackedTrack>)},
    {0xB78810, "scene_resources", "tracksOf", GAME_MEMBER(bindingsOf<::game::exe::fn::scene::typeTrack>)},
    {0xB788D0, "scene_resources", "skinsOf", GAME_MEMBER(bindingsOf<::game::exe::fn::scene::typeSkin>)},
    {0xB87CE0, "scene_resources", "meshesOf", GAME_MEMBER(bindingsOf<::game::exe::fn::scene::typeMesh>)},
    {0xB87E80, "scene_resources", "bindBones", GAME_MEMBER(bindBones)},
    {0xB866C0, "scene_resources", "newNode", GAME_MEMBER(newNode)},
    {0xB86720, "scene_resources", "newModel", GAME_MEMBER(newModel)},
};
extern "C" const x32::Fn k3a_00B87260 = GAME_MEMBER(boundItem); extern "C" void k3_00B87260(x32::Cpu& c) { k3a_00B87260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B87AA0 = GAME_MEMBER(appendItem); extern "C" void k3_00B87AA0(x32::Cpu& c) { k3a_00B87AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B88260 = GAME_MEMBER(constructResource); extern "C" void k3_00B88260(x32::Cpu& c) { k3a_00B88260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B88430 = GAME_MEMBER(destroyResource); extern "C" void k3_00B88430(x32::Cpu& c) { k3a_00B88430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B76510 = GAME_MEMBER(nodeCount); extern "C" void k3_00B76510(x32::Cpu& c) { k3a_00B76510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B783E0 = GAME_MEMBER(findType); extern "C" void k3_00B783E0(x32::Cpu& c) { k3a_00B783E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00B78750 = &x32::FnT<decltype(&::game::bindingsOf<12133056>)>::adapt<x32::CC_THISCALL, &::game::bindingsOf<12133056>>; extern "C" void k3_00B78750(x32::Cpu& c) { k3a_00B78750(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B78810 = &x32::FnT<decltype(&::game::bindingsOf<12099648>)>::adapt<x32::CC_THISCALL, &::game::bindingsOf<12099648>>; extern "C" void k3_00B78810(x32::Cpu& c) { k3a_00B78810(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B788D0 = &x32::FnT<decltype(&::game::bindingsOf<12099872>)>::adapt<x32::CC_THISCALL, &::game::bindingsOf<12099872>>; extern "C" void k3_00B788D0(x32::Cpu& c) { k3a_00B788D0(c); }   // K3 direct target (batch 6: adapter of this module)
