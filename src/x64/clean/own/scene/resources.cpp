// resources.cpp - a loaded model file (Resource) and its use in the scene (ResourceInstance): making, reading the hierarchy, finding the items of a node, ending.
#include "resources.h"
#include "../shared/mesh_streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include <algorithm>
#include <array>
#include <span>
#include <vector>

namespace game {
namespace {
using namespace scene;

void complain() { call(::game::exe::fn::crt::invalidParameter, 0); }   // a checked iterator or index of the library: the game ends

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
    const s32 bytes = static_cast<s32>(addressOf(item) - addressOf(block.places));       // a signed division of the bytes, as the game
    block.freePlaces[block.freeCount++] = static_cast<u16>(bytes / static_cast<s32>(sizeof(block.places[0])));
    pool.firstWithSpace = std::min(pool.firstWithSpace, number);
}
// the end of an array of these models: resize(0) by the array's own reserve (at least LEAST places when the capacity is below 0; places
// below a count under 0 are zeroed), then the free of the block; the fields keep their words
template <class T> void endArray(Array<T>& list, s32 least) {
    if (list.capacity < 0) list.reserve(least);
    list.resize(0);
    release(list.items.get());
}
void destroyHierarchyItem(HierarchyItem* self) {                         // B88180
    endArray(self->items, 8);
    self->name.destroy();
}
HierarchyItem* newHierarchyItem() {
    auto* item = callRegisters<HierarchyItem*>(::game::exe::fn::scene::takeHierarchyItem, sizeof(HierarchyItem), 0);
    if (!item) return nullptr;                                            // no place: nothing is set
    item->parent = -1;
    item->name.construct();
    item->place = Matrix{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};  // B7EB90 leaves old memory here when the file gives no matrix; ours is not clean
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
    // B88430: every item lets go (guard: an empty place has nothing to let go), the name is forgotten, every hierarchy item ends and goes back to its pool
    for (s32 i = 0; i < self->items.count; ++i) {
        ResourceItem* item = self->items[i].get();
        if (item && _InterlockedDecrement(reinterpret_cast<WinLong*>(&item->users)) == 0) callVirtual(item, 0);
    }
    call(::game::exe::fn::scene::forgetName, call(::game::exe::fn::effects::resources, 0), {&self->name});
    for (s32 i = 0; i < self->hierarchy.count; ++i)
        if (HierarchyItem* item = self->hierarchy[i].get()) { destroyHierarchyItem(item); giveBack(item); }
    endArray(self->hierarchy, 16);
    endArray(self->items, 16);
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
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&resource->users));
    return self;
}
s32 nodeCount(ResourceInstance* self) { return self->nodes.exactSize(); }     // B76510: an exact division
ResourceItem* boundItem(ResourceInstance* self, s32 number) {             // B87260: guard: no such binding = nothing (the checked index of the exe ends the game)
    if (!self->bindings.first || static_cast<u32>(number) >= static_cast<u32>(self->bindings.size())) return nullptr;
    return self->bindings[number].item.get();
}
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
    // the checked iterators of the library (B78810): the place must lie in this instance's tree; the end has no list (a node pointer
    // compare, not the node's end flag); a place that is read must not be the head of its tree
    if (!self->place.tree || self->place.tree.get() != &owner->byType) complain();
    if (self->place.node.get() == owner->byType.head.get()) { self->count = 0; return self; }
    if (!self->place.tree) complain();
    if (self->place.node.get() == self->place.tree->head.get()) complain();
    self->count = self->place.node->value.list.exactSize();               // sar 3: an exact division
    return self;
}

// ---- skinned meshes: each weight of the mesh names a bone; finds the nodes of this instance with these names and gives the bones the size of the mesh around them
struct VertexStream { u32 table, users, other; s32 stride; };
struct NamePart { String name; };
// the node of this instance with that name; the count of the nodes is asked again at every step, each step is a checked index
SceneNode* nodeNamed(ResourceInstance& instance, const String& name) {
    for (s32 n = 0; n < nodeCount(&instance); ++n) {
        if (!instance.nodes.first || static_cast<u32>(n) >= static_cast<u32>(instance.nodes.size())) complain();
        SceneNode* node = instance.nodes[n].get();
        if (sameName(*call<const String*>(::game::exe::fn::node::nameOf, node), name)) return node;
    }
    return nullptr;
}
Box& boxOf(SceneNode* node) { return *reinterpret_cast<Box*>(reinterpret_cast<u8*>(node) + 0x18); }
// every vertex of the stream names its bone (a float); the bone's box grows round the vertex. The boxes grow here and are written back at the end: three calls of the game for
// every vertex were a third of the frame in which a fleet appears (JM16, 24.12). No class of nodes has its own function 19 (the box): all of them give the field boxOf writes.
struct GrowingBox { SceneNode* bone; Box box; };
class GrowingBoxes {                                                      // of one stream; few bones, so a list is enough
public:
    explicit GrowingBoxes(void* model) : model_(model) { placeOfNumber_.fill(kNotAsked); }
    ~GrowingBoxes() { for (GrowingBox& g : boxes_) boxOf(g.bone) = g.box; }
    Box* of(s32 number) {                                                 // null: a bone name without a node in the file (guard; the exe calls through address 0)
        if (number < 0 || number >= static_cast<s32>(placeOfNumber_.size())) return boxAt(ask(number));
        s32& place = placeOfNumber_[static_cast<size_t>(number)];
        if (place == kNotAsked) place = ask(number);
        return boxAt(place);
    }
private:
    static constexpr s32 kNotAsked = -2, kNoBone = -1;
    Box* boxAt(s32 place) { return place == kNoBone ? nullptr : &boxes_[static_cast<size_t>(place)].box; }
    s32 ask(s32 number) {
        auto* bone = call<SceneNode*>(::game::exe::fn::scene::bone, model_, {number});
        if (!bone) return kNoBone;
        for (size_t i = 0; i < boxes_.size(); ++i) if (boxes_[i].bone == bone) return static_cast<s32>(i);      // two numbers may name one node
        Box box;                                                          // on the stack: the game writes only below 4 GB
        callVirtual(bone, 19, {&box});
        boxes_.push_back({bone, box});
        return static_cast<s32>(boxes_.size()) - 1;
    }
    void* model_; std::array<s32, 256> placeOfNumber_; std::vector<GrowingBox> boxes_;
};
void includeStream(void* model, VertexStream* stream, s32 bones) {
    constexpr int kBoneNumber = 2;                                        // part of a vertex: the number of its bone, as a float
    const u32 layout = callVirtual(stream, 9, {});
    if (!call<bool>(::game::exe::fn::render::has, layout, {kBoneNumber, 0})) return;
    const s32 offset = call<s32>(::game::exe::fn::render::offsetOf, callVirtual(stream, 9), {kBoneNumber, 0});
    const u8* vertex = callVirtual<const u8*>(stream, 4, {0, 0, 1});
    if (!vertex) { callVirtual(stream, 5); return; }                      // guard: a buffer that cannot be locked
    vertex += offset;
    const s32 stride = stream->stride;
    const s32 count = callVirtual<s32>(stream, 8);
    s32 wrong = 0;
    {
        GrowingBoxes boxes(model);
        std::array<Vec3, 64> points;
        for (s32 i = 0; i < count; ++i, vertex += stride) {
            const s32 place = i % static_cast<s32>(points.size());
            if (place == 0) mesh_streams::positionsOf(stream, static_cast<u32>(i), std::span(points).first(static_cast<size_t>(std::min<s32>(count - i, static_cast<s32>(points.size())))));
            const float number = *reinterpret_cast<const float*>(vertex);
            if (!(number > -1.0f && number < static_cast<float>(bones))) { ++wrong; continue; }   // memreview: the list of the bones was read at any place
            if (Box* box = boxes.of(static_cast<s32>(number))) include(*box, points[static_cast<size_t>(place)]);
        }
    }
    if (wrong) x32::glog("model: %d vertices name a bone that their mesh has not (it has %d)", wrong, bones);
    callVirtual(stream, 5);
}
void giveBones(ResourceInstance& self, void* model, const Array<NamePart>& names) {
    call(::game::exe::fn::scene::setBoneCount, model, {names.count});
    for (s32 i = 0; i < names.count; ++i) {
        SceneNode* node = nodeNamed(self, names[i].name);
        call(::game::exe::fn::scene::setBone, model, {i, node});
        if (!node) {                                                      // memreview: the file has no node of this name; the drawing takes the model's own place then (hot_draw.cpp setBones)
            x32::glog("model: a mesh names the bone \"%s\", which the file has not", names[i].name.text());
            continue;
        }
        if (!callVirtual<bool>(node, 3, {call(::game::exe::fn::render::modelType, 0)})) boxOf(node) = kNothing;
    }
}
// B87E80: for every mesh of the instance, its bones are the nodes named by the mesh; a plain node starts empty (a mesh keeps its own
// size), then every skinned stream gives the bones the size of their vertices
void bindBones(ResourceInstance* self) {
    BindingRange range;
    bindingsOf<::game::exe::fn::scene::typeMesh>(&range, self);
    for (u32 b = 0; b < static_cast<u32>(range.count); ++b) {
        if (!range.place.tree) complain();
        auto* place = range.place.node.get();
        if (place == range.place.tree->head.get()) complain();
        if (!place->value.list.first || b >= static_cast<u32>(place->value.list.size())) complain();
        void* model = place->value.list[static_cast<s32>(b)].node.get();
        const void* const bones = call<const void*>(::game::exe::fn::effects::geometry, model, {0});
        if (!bones) continue;                                             // guard: a model without a mesh has no bone names
        const auto& names = *call<const Array<NamePart>*>(::game::exe::fn::scene::boneNames, bones);
        giveBones(*self, model, names);
        const void* mesh = call<const void*>(::game::exe::fn::effects::geometry, model, {0});
        if (!mesh) continue;
        const s32 streams = call<s32>(::game::exe::fn::scene::streamCount, mesh);
        for (s32 i = 0; i < streams; ++i) includeStream(model, call<VertexStream*>(::game::exe::fn::effects::vertexStream, mesh, {i}), names.count);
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
