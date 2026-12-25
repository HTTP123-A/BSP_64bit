// models.cpp - nodes with content: groups, models whose parts or vertices follow bones, quad trees, and how the loader makes them.
#include "nodes.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "../shared/exe_frame.h"

namespace game {
namespace {
using namespace scene;
// tables of the classes
// a pool with the functions that take from it and give back
struct NodePool {
    u32 pool, take, give;
    void* place() const { return call<void*>(take, pool); }
    void back(void* node) const { call(give, pool, {node}); }
};
constexpr NodePool kGroups{::game::exe::var::scene::backValue, ::game::exe::fn::groupPool::allocateRawSlot, ::game::exe::fn::groupPool::returnRawSlot}, kBoneModels{::game::exe::var::scene::backValue2, ::game::exe::fn::mit::poolAllocator40032Allocate, ::game::exe::fn::mit::poolAllocator40032Free}, kSkinModels{::game::exe::var::scene::backValue3, ::game::exe::fn::mit::poolAllocator40432Allocate, ::game::exe::fn::mit::poolAllocator40432Free}, kQuadTrees{::game::exe::var::scene::backValue4, ::game::exe::fn::mit::poolAllocator40432Allocate, ::game::exe::fn::mit::poolAllocator40432Free};
constexpr NodePool kModels{::game::exe::var::scene::nodePool2, 0, ::game::exe::fn::nativeNodePool::returnRawSlot};

template <class NODE, u32 END, const NodePool& POOL> NODE* deleteNode(NODE* self, u32 how) {
    call(END, self);
    if (how & 1) POOL.back(self);
    return self;
}

// ---- groups
GroupNode* constructGroup(GroupNode* self, const String* name) {
    call(::game::exe::fn::node::construct, self, {name});
    self->table = ::game::exe::var::scene::tableGroup;
    self->members = {};
    self->ratio = 1;
    self->findsOwnSize = 1;
    self->sizeState |= 2;
    self->sphere = {{0, 0, 0}, kFar};                                      // seen from everywhere until its size is known
    return self;
}
void endGroup(GroupNode* self) {
    self->table = ::game::exe::var::scene::tableGroup;
    self->members.destroy();
    call(::game::exe::fn::render::endNode, self);
}
// Only nodes that come in through this function stand in the list. Nodes that get their group from the node above (setGroup) have it written down first and
// are then taken for members already; the exe is the same, and the game does not rely on the list
void enterGroup(GroupNode* self, SceneNode* node) {
    if (node->group.address == addressOf(self)) return;
    Ref<SceneNode> place;
    setRef(place, node);
    self->members.append(place);
    node->group.address = addressOf(self);
}
void leaveGroup(GroupNode* self, SceneNode* node) {
    if (node->group.address != addressOf(self)) return;
    for (s32 i = 0; i < self->members.count && i < self->members.reach(); ++i)
        if (self->members[i].get() == node) { self->members.removeUnordered(i); break; }
    node->group.address = 0;
}
void moveToGroup(GroupNode* self, GroupNode* group) {
    if (auto* old = static_cast<GroupNode*>(self->group.get())) leaveGroup(old, self);
    self->group.address = addressOf(group);
    if (group) enterGroup(group, self);
}
void forgetMembers(GroupNode* self) {
    while (self->members.count > 0) self->members[--self->members.count]->group.address = 0;
}
void detachGroup(GroupNode* self) { call(::game::exe::fn::scene::detachAll, self); forgetMembers(self); }
void letGroupGo(GroupNode* self) { forgetMembers(self); call(::game::exe::fn::scene::letNodeGo, self); }
void findOwnSize(GroupNode* self) { self->findsOwnSize = 1; call(::game::exe::fn::scene::sizeOfMembers, self); }

// Groups below this one go to the end of the list of children, because a copy of a group needs the copies of the other children
void groupsLast(SceneNode* self) {
    SceneNode *groups = nullptr, *last = nullptr;
    for (SceneNode *node = self->firstChild.get(), *next; node; node = next) {
        next = node->next.get();
        if (!callVirtual<bool>(node, kIsKind, {global<u32>(::game::exe::var::render::ambientNameOfRoom)})) { last = node; continue; }
        if (last) last->next = node->next;
        else self->firstChild = node->next;
        if (next) next->previous = node->previous;
        setRef(node->next, groups);
        node->previous.address = 0;
        if (groups) setRef(groups->previous, node);
        groups = node;
    }
    if (!groups) return;
    if (!last) { setRef(self->firstChild, groups); return; }              // nothing but groups: the exe ended here
    setRef(last->next, groups);
    setRef(groups->previous, last);
}
GroupNode* copyGroup(GroupNode* self, u32 how, SceneNode* parent) {
    groupsLast(self);
    auto* node = constructGroup(static_cast<GroupNode*>(kGroups.place()), &self->name);
    call(::game::exe::fn::scene::copyState, self, {node, how, parent});
    node->isPicture = self->isPicture;
    node->findsOwnSize = self->findsOwnSize;
    return node;
}
ResourceItem* readRatioItem(void*, NodeFile* file) {                      // the group's own part of a model file
    ExeFrame frame(20); // B8EB50: saved exception record, ECX and ESI precede the nested stream read
    constexpr u32 kBytes = 12;
    constexpr int kRead = 8;
    auto* item = static_cast<ResourceItem*>(allocate(kBytes));
    call(::game::exe::fn::physics::startResource, item);
    item->table = ::game::exe::vtable::Models;
    callVirtual(item, kRead, {file});
    return item;
}

// ---- models whose parts follow bones
template <class MODEL, u32 TABLE> MODEL* constructModel(MODEL* self, const String* name) {
    call(::game::exe::fn::effects::generatedModel, self, {name});
    self->table = TABLE;
    std::memset(reinterpret_cast<u8*>(self) + sizeof(ModelNode), 0, sizeof(MODEL) - sizeof(ModelNode));
    return self;
}
void endBoneModel(BoneModel* self) { self->bones.destroy(); call(::game::exe::fn::effects::endModel, self); }
BoneModel* copyBoneModel(BoneModel* self, u32 how, SceneNode* parent) {
    constexpr int kCopyGeometry = 4;
    auto* model = constructModel<BoneModel, ::game::exe::var::scene::tableBoneModel>(static_cast<BoneModel*>(kBoneModels.place()), &self->name);
    call(::game::exe::fn::scene::copyState, self, {model, how, parent});
    model->bones.resize(self->bones.count);
    for (s32 i = 0; i < self->bones.count; ++i)                           // the copy follows the nodes of the same name below its own parent. Safe: no bone, no parent
        if (self->bones[i] && parent) model->bones[i].address = call(::game::exe::fn::scene::findChild, parent, {&self->bones[i]->name, 1});
    if (self->geometry) {
        auto* geometry = callVirtual<ResourceItem*>(self->geometry.get(), kCopyGeometry, {how, 0});
        call(::game::exe::fn::menu::setMesh, model, {0, geometry, self->geometryNumbers[0], self->geometryNumbers[1]});
        letGo(geometry);
    }
    call(::game::exe::fn::scene::setMaterial, model, {self->material});
    model->sphere = self->sphere;
    return model;
}

// ---- models whose vertices follow bones
void endSkinModel(SkinModel* self) {
    self->table = ::game::exe::var::scene::tableSkinModel;
    self->bindings.destroy();
    call(::game::exe::fn::effects::endModel, self);
}
void bind(SkinModel* self, s32 number, CountedObject* node, const Vec3* position, const Vec3* angles, float length) {
    self->bindings.place(number)->node.set(node);
    SkinBinding& b = *self->bindings.place(number);
    b.position = *position;
    b.angles = *angles;
    b.length = length;
}
void findMatrix(SkinBinding& b, const Matrix& above) {
    const Vec3 size{1, 1, 1};
    Matrix back, all;
    callRegisters(::game::exe::fn::scene::backFromPose, &back, &b.position, {&b.angles, &size});
    call(::game::exe::fn::ship::multiplied, &above, {&all, &back});
    b.toBone = all;
}
void findMatricesBelow(SkinModel* self, const SceneNode* node, s32 number) {
    // as B90CC0: no test of number (the callers give a binding of this model); the children found by the address of their node
    forChildren(node->firstChild.get(), [&](SceneNode* child) {
        for (s32 i = 0; i < self->bindings.count; ++i)
            if (self->bindings[i].node.address == addressOf(child)) {
                findMatrix(self->bindings[i], self->bindings[number].toBone);
                findMatricesBelow(self, child, i);
                break;
            }
    });
}
void finishBindings(SkinModel* self) {                                    // puts the bones where they were when the skin was made, and finds the matrices
    for (SkinBinding& b : self->bindings) {
        auto* node = reinterpret_cast<SceneNode*>(b.node.get());
        if (!node || !node->animator) continue;                           // the exe ended at a bone without animator
        call(::game::exe::fn::scene::setAnimatorPlace, node->animator, {&b.position});
        call(::game::exe::fn::scene::setAngles, node->animator, {&b.angles});
    }
    for (s32 i = 0; i < self->bindings.count; ++i) {
        const auto* node = reinterpret_cast<const SceneNode*>(self->bindings[i].node.get());
        if (!node || node->parent.address != addressOf(self)) continue;
        findMatrix(self->bindings[i], kNoChange);
        findMatricesBelow(self, node, i);
    }
}
// safe: when the list grew, the exe let the nodes go although the longer list still held them
void reserveBindings(Array<SkinBinding>* self, s32 count) { self->reserve(count); }
void resizeBindings(Array<SkinBinding>* self, s32 count) {
    if (count > self->capacity) self->reserve(count);
    for (s32 i = self->count; i < count; ++i)
        if (auto* b = self->place(i)) {
            b->position = b->angles = {};
            b->node.address = 0;
            b->toBone = kNoChange;                                       // B914B7 skips length
        }
    while (self->count > count) {
        auto* b = self->place(--self->count);
        b->node.set(nullptr);                                            // the last user lets go
    }
    self->count = count;
}

// ---- quad trees
QuadTreeNode* deleteQuadTree(QuadTreeNode* self, u32 how) { self->table = ::game::exe::var::scene::tableQuadTree; return deleteNode<QuadTreeNode, ::game::exe::fn::render::endNode, kQuadTrees>(self, how); }
QuadTreeNode* copyQuadTree(QuadTreeNode* self, u32 how, SceneNode* parent) {
    auto* node = call<QuadTreeNode*>(::game::exe::fn::node::construct, kQuadTrees.place(), {&self->name});
    node->table = ::game::exe::var::scene::tableQuadTree;
    node->root = 0;
    call(::game::exe::fn::scene::copyState, self, {node, how, parent});
    return node;
}
void includeBoxes(void*, SceneNode* node, Box* size) {                    // of all visible models from this node on
    constexpr u32 kInTree = 1u << 30;
    constexpr int kBox = 19;
    constexpr float kDeepest = -100;
    if (callVirtual<bool>(node, kIsKind, {call(::game::exe::fn::render::modelType, 0)}) && node->visibility != 0) {
        if (!(node->state & kPlaceKnown)) call(::game::exe::fn::node::refreshWorld, node);
        Box own, world;
        call(::game::exe::fn::scene::boxInWorld, callVirtual(node, kBox, {&own}), {&world, &node->worldPlace});
        world.low.y = std::max(world.low.y, kDeepest);                    // what stands on the sea floor does not count to the floor
        include(*size, world.low);
        include(*size, world.high);
    }
    forChildren(node->firstChild.get(), [size](SceneNode* child) { if (child->shownTo & kInTree) includeBoxes(nullptr, child, size); });
}

// ---- items of a model file that hold a mesh, and the nodes made for them
struct MeshHandle { Ref<ResourceItem> mesh; u32 phases; };
struct MeshItem : ResourceItem { MeshHandle content; };
static_assert(sizeof(MeshItem) == 16);
template <u32 TABLE> MeshItem* readMeshItem(void*, NodeFile* file) {
    MeshHandle content{};
    call(::game::exe::fn::scene::readMesh, &content, {file});                                    // gives a mesh with one use, the item takes it over
    auto* item = static_cast<MeshItem*>(allocate(sizeof(MeshItem)));
    call(::game::exe::fn::physics::startResource, item);
    item->table = TABLE;
    item->content = content;
    return item;
}
void endMeshItem(MeshItem* self) {
    self->table = ::game::exe::vtable::ModelsModels;
    letGo(self->content.mesh.get());
    call(::game::exe::fn::physics::endResource, self);
}
// the three kinds of item differ in the model they ask for
ModelNode* newModel(void*, const String* name) { return call<ModelNode*>(::game::exe::fn::effects::generatedModel, call(::game::exe::fn::menu::allocateNode, sizeof(ModelNode)), {name}); }
SkinModel* newSkinModel(void*, const String* name) { return constructModel<SkinModel, ::game::exe::var::scene::tableSkinModel>(static_cast<SkinModel*>(kSkinModels.place()), name); }
BoneModel* newBoneModel(void*, const String* name) { return constructModel<BoneModel, ::game::exe::var::scene::tableBoneModel>(static_cast<BoneModel*>(kBoneModels.place()), name); }

// ---- numbers of a model file
template <int COUNT> float* readFloats(NodeFile* file, float* to) { for (int i = 0; i < COUNT; ++i) to[i] = file->readFloat(); return to; }
template <int COUNT> void skipFloats(void*, u32, NodeFile* file) { for (int i = 0; i < COUNT; ++i) file->readFloat(); }

// ---- animation of soldiers: for every movement one matrix per picture
struct PackedFrame { float row[3][4]; };
struct PackedMovement { float length; String name; Array<PackedFrame> frames; };
static_assert(sizeof(PackedMovement) == 24);
}  // namespace
template <> struct Element<PackedMovement> {
    static void begin(PackedMovement& m) { m = {}; }
    static void copy(PackedMovement& to, const PackedMovement& from) {
        to.length = from.length;
        to.name.construct(from.name.view());
        to.frames = {};
        to.frames.reserve(from.frames.count);
        for (const PackedFrame& f : from.frames) to.frames.append(f);
    }
    static void end(PackedMovement& m) { m.frames.destroy(); m.name.destroy(); }
};
namespace {
float* readPackedFrame(float* to, NodeFile* file) { return readFloats<12>(file, to); }
struct PackedItem : ResourceItem { u32 number; Array<PackedMovement> movements; };
static_assert(sizeof(PackedItem) == 24);
void readPacked(PackedItem* self, NodeFile* file) {
    self->number = file->readNumber();
    while (file->hasMore()) {
        PackedMovement empty{};
        PackedMovement& m = self->movements.append(empty);
        m.length = file->readFloat();
        file->readText(m.name);
        const s32 count = static_cast<s32>(file->readNumber());
        if (count > 0) m.frames.reserve(count);
        for (s32 i = 0; i < count && file->hasMore(); ++i) {              // a file that ends too early stops here
            PackedFrame f;
            readFloats<12>(file, f.row[0]);
            m.frames.append(f);
        }
    }
    // memreview: a picture of every movement is `number` matrices: the draw copies that many (pose.h frameAddress), into the vertex constants at most
    constexpr u32 kMostBones = 256 / 3;
    if (self->number < 1 || self->number > kMostBones) {
        x32::glog("model file: an animation of %d bones, 1 .. %u are possible", static_cast<s32>(self->number), kMostBones);
        self->number = std::clamp<u32>(self->number, 1, static_cast<s32>(self->number) < 1 ? 1 : kMostBones);
    }
    const s32 bones = static_cast<s32>(self->number);
    for (PackedMovement& m : self->movements) {
        if (m.frames.count >= bones && m.frames.count % bones == 0) continue;
        x32::glog("model file: the movement \"%s\" has %d matrices for %d bones", m.name.text(), m.frames.count, bones);
        if (m.frames.count > bones) m.frames.count -= m.frames.count % bones;
        else while (m.frames.count < bones) m.frames.append(PackedFrame{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}});
    }
}
PackedItem* readPackedItem(void*, NodeFile* file) {
    auto* item = static_cast<PackedItem*>(allocate(sizeof(PackedItem)));
    call(::game::exe::fn::physics::startResource, item);
    item->table = ::game::exe::vtable::ModelsModels2;
    item->movements = {};
    readPacked(item, file);
    return item;
}
void endPacked(PackedItem* self) { self->movements.destroy(); call(::game::exe::fn::physics::endResource, self); }
void registerMovements(PackedItem* self, void* registry) { for (PackedMovement& m : self->movements) call(::game::exe::fn::scene::registerName, registry, {&m.name}); }
void tellLengths(PackedItem* self, void* registry) {
    for (s32 i = 0; i < self->movements.count; ++i) call(::game::exe::fn::scene::includeLength, registry, {i, self->movements[i].length});
}

#define ROW(VA, NAME, ...) {VA, "scene_models", NAME, GAME_MEMBER((__VA_ARGS__))},
#define ROW_REGISTERS(VA, NAME, ...) {VA, "scene_models", NAME, GAME_REGISTERS((__VA_ARGS__))},
x32::Rep rows[] = {
    ROW(0xB8F5E0, "constructGroup", constructGroup)
    ROW(0xB8F680, "endGroup", endGroup)
    ROW(0xB8F8C0, "deleteGroup", deleteNode<GroupNode, 0xB8F680, kGroups>)
    ROW(0xB8F460, "enterGroup", enterGroup)
    ROW(0xB8F4C0, "leaveGroup", leaveGroup)
    ROW(0xB8F4F0, "moveToGroup", moveToGroup)
    ROW(0xB8F090, "detachGroup", detachGroup)
    ROW(0xB8EEC0, "letGroupGo", letGroupGo)
    ROW(0xB8F0F0, "findOwnSize", findOwnSize)
    ROW(0xB8F6F0, "copyGroup", copyGroup)
    ROW(0xB8EB50, "readRatioItem", readRatioItem)
    ROW(0xB74B60, "deleteModel", deleteNode<SceneNode, 0xB6F440, kModels>)
    ROW(0xB91220, "constructBoneModel", constructModel<BoneModel, ::game::exe::var::scene::tableBoneModel>)
    ROW(0xB91280, "endBoneModel", endBoneModel)
    ROW(0xB915A0, "deleteBoneModel", deleteNode<BoneModel, 0xB91280, kBoneModels>)
    ROW(0xB912E0, "copyBoneModel", copyBoneModel)
    ROW(0xB915E0, "constructSkinModel", constructModel<SkinModel, ::game::exe::var::scene::tableSkinModel>)
    ROW(0xB91650, "endSkinModel", endSkinModel)
    ROW(0xB916C0, "deleteSkinModel", deleteNode<SkinModel, 0xB91650, kSkinModels>)
    ROW(0xB90C30, "bind", bind)
    ROW(0xB90CC0, "findMatricesBelow", findMatricesBelow)
    ROW(0xB91000, "finishBindings", finishBindings)
    ROW(0xB90EA0, "reserveBindings", reserveBindings)
    ROW(0xB91460, "resizeBindings", resizeBindings)
    ROW(0xB91B20, "includeBoxes", includeBoxes)
    ROW(0xB91C00, "deleteQuadTree", deleteQuadTree)
    ROW(0xB91C40, "copyQuadTree", copyQuadTree)
    ROW(0xB94850, "readMeshItem", readMeshItem<0xD6375C>)
    ROW(0xB94900, "readMeshItem", readMeshItem<0xD63780>)
    ROW(0xB93910, "endMeshItem", endMeshItem)
    ROW(0xB93020, "newModel", newModel)
    ROW(0xB930F0, "newSkinModel", newSkinModel)
    ROW(0xB931F0, "newBoneModel", newBoneModel)
    ROW_REGISTERS(0xB932E0, "readSphere", readFloats<4>)
    ROW_REGISTERS(0xB93310, "readBox", readFloats<6>)
    ROW_REGISTERS(0xB936E0, "readMatrix", readFloats<16>)
    ROW_REGISTERS(0xB92300, "readPackedFrame", readPackedFrame)
    ROW(0xB93590, "skipSphere", skipFloats<4>)
    ROW(0xB935C0, "skipBox", skipFloats<6>)
    ROW(0xB92CD0, "readPacked", readPacked)
    ROW(0xB92F20, "readPackedItem", readPackedItem)
    ROW(0xB92EC0, "endPacked", endPacked)
    ROW(0xB925D0, "registerMovements", registerMovements)
    ROW(0xB92610, "tellLengths", tellLengths)
};
extern "C" const x32::Fn k3a_00B91000 = (GAME_MEMBER((finishBindings))); extern "C" void k3_00B91000(x32::Cpu& c) { k3a_00B91000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8F5E0 = (GAME_MEMBER((constructGroup))); extern "C" void k3_00B8F5E0(x32::Cpu& c) { k3a_00B8F5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B90C30 = (GAME_MEMBER((bind))); extern "C" void k3_00B90C30(x32::Cpu& c) { k3a_00B90C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B91650 = (GAME_MEMBER((endSkinModel))); extern "C" void k3_00B91650(x32::Cpu& c) { k3a_00B91650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B925D0 = (GAME_MEMBER((registerMovements))); extern "C" void k3_00B925D0(x32::Cpu& c) { k3a_00B925D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
