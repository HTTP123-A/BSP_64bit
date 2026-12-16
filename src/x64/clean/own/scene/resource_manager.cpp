// resource_manager.cpp - the list of loaded model files and of the parsers that read them, the registry of generated resources.
#include "../shared/memory.h"
#include "../shared/mesh_streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "resources.h"

namespace game {
namespace {
using namespace scene;
constexpr u32 kTableOfSingleton = 0xCE3818;

struct Named { String name; Ref<void> object; };
using NameTree = Tree<Named>;
struct NamePlace { Ref<NameTree> tree; Ref<NameTree::Node> node; };

void startTree(NameTree& tree, u32 newHead) {
    auto* head = call<NameTree::Node*>(newHead, &tree);
    setRef(tree.head, head);
    head->isEnd = 1;
    setRef(head->left, head); setRef(head->parent, head); setRef(head->right, head);
    tree.count = 0;
}
void endTree(NameTree& tree, u32 eraseAll) {
    NameTree::Node* head = tree.head.get();
    NamePlace next;
    call(eraseAll, &tree, {&next, &tree, head->left, &tree, head});
    release(head);
    tree.head.address = 0;
    tree.count = 0;
}
NameTree::Node* findName(NameTree& tree, u32 find, const String* name) {  // null = not there
    NamePlace place;
    call(find, &tree, {&place, name});
    return place.node.address == tree.head.address ? nullptr : place.node.get();
}

// ---- manager of the loaded files
struct ResourceManager { u32 table; Ref<void> files; NameTree parsers, loaded; };
static_assert(offsetof(ResourceManager, loaded) == 0x14);

bool registerParser(ResourceManager* self, void* parser) {                // false: there is one for this name already
    String name;
    name.construct();
    callVirtual(parser, 1, {&name});
    const bool isNew = !findName(self->parsers, kParserFind, &name);
    if (isNew) {
        Named entry{name, {}};                                            // the tree makes its own copy of the text
        setRef(entry.object, parser);
        u32 answer[3];
        call(kParserInsert, &self->parsers, {answer, &entry});
    }
    name.destroy();
    return isNew;
}
ResourceManager* constructManager(ResourceManager* self) {
    self->table = 0xD63128;
    auto* files = static_cast<u32*>(allocate(4));                         // opens the files; only a table of functions
    *files = 0xD63060;
    setRef(self->files, static_cast<void*>(files));
    startTree(self->parsers, kParserTreeHead);
    startTree(self->loaded, kLoadedTreeHead);
    for (u32 parser : {kMeshParser, kSkinnedMeshParser, kSkinnedAnimationParser, kMatrixMeshParser, kCameraParser, kGroupParser}) registerParser(self, call<void*>(parser, 0));
    return self;
}
void endManagerBase(u32* self) {
    global<u32>(0x10901C4) = 0;
    *self = kTableOfSingleton;
}
void destroyManager(ResourceManager* self) {
    self->table = 0xD63128;
    if (self->files) callVirtual(self->files.get(), 0, {1});
    endTree(self->loaded, kLoadedEraseAll);
    endTree(self->parsers, kParserEraseAll);
    endManagerBase(&self->table);
}
void forgetName(ResourceManager* self, const String* name) {
    if (auto* node = findName(self->loaded, kLoadedFind, name)) {
        NamePlace next;
        call(kLoadedErase, &self->loaded, {&next, &self->loaded, node});
    }
}
void forgetAllNames(ResourceManager* self) {
    NameTree& tree = self->loaded;
    NameTree::Node* head = tree.head.get();
    call(kLoadedFree, &tree, {head->parent});
    setRef(head->left, head); setRef(head->parent, head); setRef(head->right, head);
    tree.count = 0;
}
u32 loadWithOwnFiles(ResourceManager* self, u32 name) {                 // name: a String; the mesh code names it in its log lines
    const mesh_streams::ReadingFile reading(x32::gp<const String>(name) ? x32::gp<const String>(name)->text() : nullptr);
    return call(kLoad, self, {name, self->files});
}

// ---- registry of generated resources: a name and the object that makes the resource
struct Registry { u32 table; NameTree factories; };
Registry* constructRegistry(Registry* self) {
    self->table = 0xD5E594;
    startTree(self->factories, kFactoryTreeHead);
    return self;
}
void endRegistryBase(u32* self) {
    global<u32>(0xF8D41C) = 0;
    *self = kTableOfSingleton;
}
void destroyRegistry(Registry* self) {
    endTree(self->factories, kFactoryEraseAll);
    endRegistryBase(&self->table);
}
u32 createResource(Registry* self, const String* name) {
    const auto* node = findName(self->factories, kFactoryFind, name);
    return node ? callVirtual(node->value.object.get(), 1) : 0;
}
void registerFactory(Registry* self, const String* name, void* factory) {
    if (!findName(self->factories, kFactoryFind, name)) setRef(*call<Ref<void>*>(kFactoryPlace, &self->factories, {name}), factory);
}

// ---- the one-of-a-kind objects
template <u32 KEPT_AT, u32 SIZE, u32 CONSTRUCT, u32 TABLE = 0> void* theObject() {
    auto& kept = global<Ref<void>>(KEPT_AT);
    if (kept) return kept.get();
    const Guard guard(singletons().lock.get());                           // another thread may be faster
    if (!kept) {
        void* object = allocate(SIZE);
        call(CONSTRUCT, object);
        if (TABLE != 0) *static_cast<u32*>(object) = TABLE;
        setRef(kept, object);
        call(kEndSingleton, &singletons(), {object});
    }
    return kept.get();
}

#define SINGLETON(VA, ...) {VA, "scene_manager", "theObject", GAME_STDCALL((theObject<__VA_ARGS__>))},
x32::Rep rows[] = {
    {0xB80A50, "scene_manager", "registerParser", GAME_MEMBER(registerParser)},
    {0xB81040, "scene_manager", "constructManager", GAME_MEMBER(constructManager)},
    {0xB80F10, "scene_manager", "destroyManager", GAME_MEMBER(destroyManager)},
    {0xB7D2C0, "scene_manager", "endManagerBase", GAME_MEMBER(endManagerBase)},
    {0xB801C0, "scene_manager", "forgetName", GAME_MEMBER(forgetName)},
    {0xB806F0, "scene_manager", "forgetAllNames", GAME_MEMBER(forgetAllNames)},
    {0xB80D70, "scene_manager", "loadWithOwnFiles", GAME_MEMBER(loadWithOwnFiles)},
    {0xB1AA70, "scene_manager", "constructRegistry", GAME_MEMBER(constructRegistry)},
    {0xB19760, "scene_manager", "endRegistryBase", GAME_MEMBER(endRegistryBase)},
    {0xB1B5F0, "scene_manager", "destroyRegistry", GAME_MEMBER(destroyRegistry)},
    {0xB19E90, "scene_manager", "createResource", GAME_MEMBER(createResource)},
    {0xB1B3A0, "scene_manager", "registerFactory", GAME_MEMBER(registerFactory)},
    SINGLETON(0x4C1400, 0x10901C4, sizeof(ResourceManager) + 8, 0xB81040)
    SINGLETON(0xB1B730, 0xF8D41C, sizeof(Registry), 0xB1AA70, 0xD5E59C)
    // locks and lists of 8 bytes
    SINGLETON(0x4C1570, 0xF878FC, 8, 0x4BD150)
    SINGLETON(0x875280, 0xF878CC, 8, 0x874BC0)
    SINGLETON(0x875340, 0xF878C8, 8, 0x874C40)
    SINGLETON(0x924480, 0x109CE90, 8, 0x924050)
    SINGLETON(0x924810, 0xF899E4, 8, 0x924100)
    SINGLETON(0x9248D0, 0xF899E8, 8, 0x924180)
    SINGLETON(0x924990, 0xF899EC, 8, 0x924200)
    SINGLETON(0x928240, 0xF899FC, 8, 0x928080)
    SINGLETON(0xB3E730, 0x108FEDC, 8, 0xB61D50)
};
extern "C" const x32::Fn k3a_00B19E90 = GAME_MEMBER(createResource); extern "C" void k3_00B19E90(x32::Cpu& c) { k3a_00B19E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B80A50 = GAME_MEMBER(registerParser); extern "C" void k3_00B80A50(x32::Cpu& c) { k3a_00B80A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B80D70 = GAME_MEMBER(loadWithOwnFiles); extern "C" void k3_00B80D70(x32::Cpu& c) { k3a_00B80D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
