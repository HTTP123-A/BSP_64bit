// resource_manager.cpp - the list of loaded model files and of the parsers that read them, the registry of generated resources.
#include "../shared/owners.h"
#include "../shared/memory.h"
#include "../shared/exe_frame.h"
#include "../shared/mesh_streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "resources.h"

namespace game {
namespace {
using namespace scene;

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
NameTree::Node* findName(NameTree& tree, u32 find, const String* name, NamePlace* result) {
    const auto head = tree.head.address;
    const auto* found = call<NamePlace*>(find, &tree, {result, name});
    return found->node.address == head ? nullptr : found->node.get();
}

// ---- manager of the loaded files
struct ResourceManager { u32 table; Ref<void> files; NameTree parsers, loaded; };
static_assert(offsetof(ResourceManager, loaded) == 0x14);

bool registerParser(ResourceManager* self, void* parser) {                // false: there is one for this name already
    const u32 stack = cpu().esp;
    ExeFrame frame(64);
    const auto nameAt = [stack](s32 offset) -> auto& { return frameWord<String>(stack, offset); };
    auto& name = nameAt(-48);
    // Both result buffers belong to the parser until it returns.
    const auto* key = callVirtual<decltype(&name)>(parser, 1, {&name});
    auto& place = frameWord<NamePlace>(stack, -36);
    const bool isNew = !findName(self->parsers, ::game::exe::fn::scene::parserFind, key, &place);
    name.destroy();
    if (isNew) {
        auto& parsed = frameWord<Named>(stack, -24);
        {
            ExeFrame argument(8);
            auto& second = nameAt(-72);
            callVirtual(parser, 1, {&second});
            parsed.name.construct(second);
            setRef(parsed.object, parser);
            second.destroy();
        }
        auto& entry = frameWord<Named>(stack, -36);
        entry.name.construct(parsed.name);
        entry.object = parsed.object;
        auto& answer = frameWord<u32>(stack, -48);
        call(::game::exe::fn::scene::parserInsert, &self->parsers, {&answer, &entry});
        entry.name.destroy();
        parsed.name.destroy();
    }
    return isNew;
}
ResourceManager* constructManager(ResourceManager* self) {
    self->table = ::game::exe::vtable::ConstructManagerTable;
    auto* files = static_cast<u32*>(allocate(4));                         // opens the files; only a table of functions
    *files = ::game::exe::var::scene::constructManagerValue;
    setRef(self->files, static_cast<void*>(files));
    startTree(self->parsers, ::game::exe::fn::scene::parserTreeHead);
    startTree(self->loaded, ::game::exe::fn::scene::loadedTreeHead);
    for (u32 parser : {::game::exe::fn::scene::meshParser, ::game::exe::fn::scene::skinnedMeshParser, ::game::exe::fn::scene::skinnedAnimationParser, ::game::exe::fn::scene::matrixMeshParser, ::game::exe::fn::scene::cameraParser, ::game::exe::fn::scene::groupParser}) registerParser(self, call<void*>(parser, 0));
    return self;
}
void endManagerBase(u32* self) {
    owners::resourceManagerPlace<u32>() = 0;
    *self = ::game::exe::vtable::NoTable;
}
void destroyManager(ResourceManager* self) {
    self->table = ::game::exe::vtable::ConstructManagerTable;
    if (self->files) callVirtual(self->files.get(), 0, {1});
    endTree(self->loaded, ::game::exe::fn::scene::loadedEraseAll);
    endTree(self->parsers, ::game::exe::fn::scene::parserEraseAll);
    endManagerBase(&self->table);
}
void forgetName(ResourceManager* self, const String* name) {
    const u32 stack = cpu().esp;
    ExeFrame frame(20);
    auto& place = frameWord<NamePlace>(stack, -8);
    if (auto* node = findName(self->loaded, ::game::exe::fn::scene::loadedFind, name, &place)) {
        call(::game::exe::fn::scene::loadedErase, &self->loaded, {&place, &self->loaded, node});
    }
}
void forgetAllNames(ResourceManager* self) {
    NameTree& tree = self->loaded;
    NameTree::Node* head = tree.head.get();
    call(::game::exe::fn::scene::loadedFree, &tree, {head->parent});
    setRef(head->left, head); setRef(head->parent, head); setRef(head->right, head);
    tree.count = 0;
}
u32 loadWithOwnFiles(ResourceManager* self, u32 name) {                 // name: a String; the mesh code names it in its log lines
    const mesh_streams::ReadingFile reading(x32::gp<const String>(name) ? x32::gp<const String>(name)->text() : nullptr);
    return call(::game::exe::fn::effects::loadResource, self, {name, self->files});
}

// ---- registry of generated resources: a name and the object that makes the resource
struct Registry { u32 table; NameTree factories; };
Registry* constructRegistry(Registry* self) {
    self->table = ::game::exe::vtable::ConstructRegistryTable;
    startTree(self->factories, ::game::exe::fn::scene::factoryTreeHead);
    return self;
}
void endRegistryBase(u32* self) {
    owners::resourceRegistryPlace<u32>() = 0;
    *self = ::game::exe::vtable::NoTable;
}
void destroyRegistry(Registry* self) {
    endTree(self->factories, ::game::exe::fn::scene::factoryEraseAll);
    endRegistryBase(&self->table);
}
u32 createResource(Registry* self, const String* name) {
    const u32 stack = cpu().esp;
    ExeFrame frame(24);
    auto& place = frameWord<NamePlace>(stack, -8);
    const auto* node = findName(self->factories, ::game::exe::fn::scene::factoryFind, name, &place);
    return node ? callVirtual(node->value.object.get(), 1) : 0;
}
void registerFactory(Registry* self, const String* name, void* factory) {
    const u32 stack = cpu().esp;
    ExeFrame frame(16);
    auto& place = frameWord<NamePlace>(stack, -8);
    if (!findName(self->factories, ::game::exe::fn::scene::factoryFind, name, &place)) setRef(*call<Ref<void>*>(::game::exe::fn::scene::factoryPlace, &self->factories, {name}), factory);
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
        call(::game::exe::fn::scene::endSingleton, &singletons(), {object});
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
    SINGLETON(0x4C1400, owners::resourceManagerPlace(), sizeof(ResourceManager) + 8, ::game::exe::fn::resourceManager::construct)
    SINGLETON(0xB1B730, owners::resourceRegistryPlace(), sizeof(Registry), ::game::exe::fn::resourceRegistry::constructTreeProfile, ::game::exe::vtable::ResourceRegistry)
    // locks and lists of 8 bytes
    SINGLETON(0x4C1570, owners::missionEntityLockPlace(), 8, ::game::exe::fn::missionEntityLock::construct)
    SINGLETON(0x875280, owners::pendingRegistryPlace(), 8, ::game::exe::fn::pendingRegistry::constructRaw8)
    SINGLETON(0x875340, owners::fixedStepCallbacksPlace(), 8, ::game::exe::fn::fixedStepCallbackRegistry::construct)
    SINGLETON(0x924480, owners::weakOwnerMutexPlace(), 8, ::game::exe::fn::weakOwnerMutex::construct)
    SINGLETON(0x924810, owners::pendingInitLockPlace(), 8, ::game::exe::fn::entityRegistry::constructPendingInitLock)
    SINGLETON(0x9248D0, owners::pendingEntityLockPlace(), 8, ::game::exe::fn::pendingEntityLock::construct)
    SINGLETON(0x924990, owners::registryClientPlace(), 8, ::game::exe::fn::singleton::construct)
    SINGLETON(0x928240, owners::sceneLockPlace(), 8, ::game::exe::fn::entityRegistry::constructSceneLock)
    SINGLETON(0xB3E730, owners::resourceSupportPlace(), 8, ::game::exe::fn::bsp::resourceSupportConstruct)
};
extern "C" const x32::Fn k3a_004C1400 = (GAME_STDCALL((theObject<owners::resourceManagerPlace(), sizeof(ResourceManager) + 8, ::game::exe::fn::resourceManager::construct>))); extern "C" void k3_004C1400(x32::Cpu& c) { k3a_004C1400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C1570 = (GAME_STDCALL((theObject<owners::missionEntityLockPlace(), 8, ::game::exe::fn::missionEntityLock::construct>))); extern "C" void k3_004C1570(x32::Cpu& c) { k3a_004C1570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00875280 = (GAME_STDCALL((theObject<owners::pendingRegistryPlace(), 8, ::game::exe::fn::pendingRegistry::constructRaw8>))); extern "C" void k3_00875280(x32::Cpu& c) { k3a_00875280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00875340 = (GAME_STDCALL((theObject<owners::fixedStepCallbacksPlace(), 8, ::game::exe::fn::fixedStepCallbackRegistry::construct>))); extern "C" void k3_00875340(x32::Cpu& c) { k3a_00875340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924480 = (GAME_STDCALL((theObject<owners::weakOwnerMutexPlace(), 8, ::game::exe::fn::weakOwnerMutex::construct>))); extern "C" void k3_00924480(x32::Cpu& c) { k3a_00924480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924810 = (GAME_STDCALL((theObject<owners::pendingInitLockPlace(), 8, ::game::exe::fn::entityRegistry::constructPendingInitLock>))); extern "C" void k3_00924810(x32::Cpu& c) { k3a_00924810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009248D0 = (GAME_STDCALL((theObject<owners::pendingEntityLockPlace(), 8, ::game::exe::fn::pendingEntityLock::construct>))); extern "C" void k3_009248D0(x32::Cpu& c) { k3a_009248D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924990 = (GAME_STDCALL((theObject<owners::registryClientPlace(), 8, ::game::exe::fn::singleton::construct>))); extern "C" void k3_00924990(x32::Cpu& c) { k3a_00924990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00928240 = (GAME_STDCALL((theObject<owners::sceneLockPlace(), 8, ::game::exe::fn::entityRegistry::constructSceneLock>))); extern "C" void k3_00928240(x32::Cpu& c) { k3a_00928240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3E730 = (GAME_STDCALL((theObject<owners::resourceSupportPlace(), 8, ::game::exe::fn::bsp::resourceSupportConstruct>))); extern "C" void k3_00B3E730(x32::Cpu& c) { k3a_00B3E730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1B730 = (GAME_STDCALL((theObject<owners::resourceRegistryPlace(), sizeof(Registry), ::game::exe::fn::resourceRegistry::constructTreeProfile, ::game::exe::vtable::ResourceRegistry>))); extern "C" void k3_00B1B730(x32::Cpu& c) { k3a_00B1B730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B19E90 = GAME_MEMBER(createResource); extern "C" void k3_00B19E90(x32::Cpu& c) { k3a_00B19E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B80A50 = GAME_MEMBER(registerParser); extern "C" void k3_00B80A50(x32::Cpu& c) { k3a_00B80A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B80D70 = GAME_MEMBER(loadWithOwnFiles); extern "C" void k3_00B80D70(x32::Cpu& c) { k3a_00B80D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
