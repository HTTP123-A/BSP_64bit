// file_store.cpp - the files that are kept in memory: find, list, add, remove; the only store of the game. file_store.h says what it is.
// The game wrote lines for its developers here ("cFileStore::AddFile: File %s added twice"); the function that took them is empty, they are left out.
#include "own/files/file_store.h"
#include "own/guest_field.h"
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_file_store";
template <class T> using Node = typename Tree<T>::Node;
template <class T> struct Found { Ref<const Tree<T>> tree; Ref<Node<T>> node; };                                               // the end node of the tree = there is none

// ---- entries. The copies follow the game step by step: each takes a block for the name and holds the content once more
KeptFile* makeKept(KeptFile* to, const String* name, const StreamRef* content) {
    to->name.construct(*name);
    to->content.stream.address = 0;                                       // before the other one is read: a copy of itself holds nothing
    if (content->stream) hold((to->content = *content).stream.get());
    return to;
}
KeptFile* copyKept(KeptFile* to, const KeptFile* from) { return makeKept(to, &from->name, &from->content); }
void endKept(KeptFile* file) {
    if (file->content.stream) {
        letGo(file->content.stream.get());
        file->content.stream.address = 0;
    }
    file->name.destroy();
}
AwaitedFile* makeAwaited(AwaitedFile* to, const String* name, const u32* whenReady) {
    to->name.construct(*name);
    to->whenReady = *whenReady;
    return to;
}
AwaitedFile* copyAwaited(AwaitedFile* to, const AwaitedFile* from) { return makeAwaited(to, &from->name, &from->whenReady); }
template <class NODE> auto* valueOf(NODE* node) { return Ref<decltype(node->value)>{hot::guestField(addressOf(node), offsetof(NODE, value))}.get(); }
Node<AwaitedFile>* makeAwaitedNode(Node<AwaitedFile>* node, u32 left, u32 parent, u32 right, const AwaitedFile* file, u8 black) {
    node->left.address = left;
    node->parent.address = parent;
    node->right.address = right;
    copyAwaited(valueOf(node), file);
    node->black = black;
    node->isEnd = false;
    return node;
}

// ---- finding. kLowerBound: the function of the game that gives the first entry whose name is not before this one
template <class T, u32 kLowerBound> Found<T>* find(const Tree<T>* tree, Found<T>* to, const String* name) {
    Node<T>* node = call<Node<T>*>(kLowerBound, tree, {name});
    if (node != tree->endNode() && call<bool>(exe::fn::other::BSP_NativeString_LessCaseInsensitive, tree, {name, hot::guestField(addressOf(node), offsetof(Node<T>, value.name))})) node = tree->endNode();
    setRef(to->tree, tree);
    setRef(to->node, node);
    return to;
}
Found<KeptFile>* findKept(const Tree<KeptFile>* tree, Found<KeptFile>* to, const String* name) { return find<KeptFile, exe::fn::files::BSP_FileStore_LowerBoundNativeName>(tree, to, name); }
Found<AwaitedFile>* findAwaited(const Tree<AwaitedFile>* tree, Found<AwaitedFile>* to, const String* name) { return find<AwaitedFile, exe::fn::files::BSP_LowerBoundNativeFileStorePendingName>(tree, to, name); }
Node<KeptFile>* keptFile(const FileStore* store, const String* name) {    // null = there is none
    Found<KeptFile> found;
    findKept(&store->files, &found, name);
    return found.node.get() == store->files.endNode() ? nullptr : found.node.get();
}

// ---- what the file system asks a place of files
bool contains(const FileStore* store, const String* name) { return keptFile(store, name) != nullptr; }
FileDate* dateOf(const FileStore* store, FileDate* to, const String* name) {
    *to = {};
    if (keptFile(store, name)) for (s32& word : to->words) word = -1;
    return to;
}
String* nameInside(String* to, const String* name) {                      // the name under which the place knows the file: the same
    to->construct(*name);
    return to;
}
// Adds the names that begin and end like this. The game looks for the first place where the ending stands, so "a.lua.lua" does not end with ".lua" for it;
// and a name that lacks the ending and is one character shorter than it does. Both kept: the store holds a handful of full names
void list(const FileStore* store, const String* beginning, const String* ending, u32 /*unused*/, Array<String>* to) {
    const auto placeOf = [](const String& text, const String& part) {     // -1 = nowhere; an empty text has nothing and is nowhere
        const char* const at = text.characters && part.characters ? std::strstr(text.characters.get(), part.characters.get()) : nullptr;
        return at ? static_cast<s32>(at - text.characters.get()) : -1;
    };
    for (const KeptFile& file : store->files)
        if (placeOf(file.name, *beginning) == 0 && placeOf(file.name, *ending) == file.name.length - ending->length) call(exe::fn::stringArray::append, to, {&file.name});
}
bool openLater(u32, u32, u32, u32) { return false; }                      // a file of the store is there at once
void step() {}                                                            // nothing to do from picture to picture

// ---- adding and removing
String* cleanName(String* to, const String* name) { return callRegisters<String*>(exe::fn::files::BSP_NativeResourcePath_CopyConstructNormalized, to, addressOf(name)); }                   // one kind of slash and so on
template <class T> void erase(Tree<T>* tree, Node<T>* node, u32 function) {
    Found<T> next;
    call(function, tree, {&next, tree, node});
}
void eraseKept(FileStore* store, Node<KeptFile>* node) { erase(&store->files, node, exe::fn::files::BSP_FileStoreResidentTree_EraseIterator); }

void remove(FileStore* store, const String* rawName) {
    String name;
    cleanName(&name, rawName);
    if (Node<KeptFile>* const file = keptFile(store, &name)) eraseKept(store, file);
    name.destroy();
}
void clear(FileStore* store) { while (store->files.count != 0) eraseKept(store, store->files.first()); }                       // who still reads one of them holds its content
void add(FileStore* store, const String* rawName, Stream* content) {      // a name that is there already keeps its content
    if (!content) return;                                                 // the file was not found: the game counted a holder at address 0
    String name;
    cleanName(&name, rawName);
    if (!keptFile(store, &name)) {
        const StreamRef holder{hot::Ref<Stream>{addressOf(content)}};
        struct { Ref<Node<KeptFile>> tree, node; u8 isNew; } place;
        KeptFile fresh, copy;
        hold(content);
        makeKept(&fresh, &name, &holder);
        copyKept(&copy, &fresh);
        call(exe::fn::files::BSP_InsertNativeFileStoreResidentPair, &store->files, {&place, &copy});
        endKept(&copy);
        endKept(&fresh);
        letGo(content);
    }
    name.destroy();
}
void load(FileStore* store, const String* name, u32 how) {                // from the file system; how = Opening of streams.h
    StreamRef file;
    constexpr int kOpen = 1;
    file.stream.address = callVirtual(owners::fileSystem<Ref<void>>().get(), kOpen, {name, how});
    Stream* const content = call<Stream*>(exe::fn::scene::toMemory, file.stream);
    call(exe::fn::files::BSP_FileStore_AddFile, store, {name, content});
    if (content) letGo(content);
    if (file.stream) letGo(file.stream.get());
}

// ---- a file that was on its way is here
void complete(FileStore* store, const String* rawName, u32 result, Stream* content) {
    String name;
    cleanName(&name, rawName);
    Found<AwaitedFile> found;
    findAwaited(&store->awaited, &found, &name);
    Node<AwaitedFile>* const awaited = found.node.get();
    if (awaited == store->awaited.endNode()) call(exe::fn::crt::invalidParameter, 0);                                          // nobody waits for it: ends the game
    const u32 whenReady = awaited->value.whenReady;
    erase(&store->awaited, awaited, exe::fn::files::BSP_FileStorePendingTree_EraseIterator);
    call(exe::fn::files::BSP_FileStore_AddFile, store, {&name, content});
    call(whenReady, 0, {rawName, result});
    name.destroy();
}

// ---- end of the store
void eraseBranch(Tree<KeptFile>* tree, Node<KeptFile>* node) {
    while (!node->isEnd) {
        eraseBranch(tree, node->right.get());
        Node<KeptFile>* const left = node->left.get();
        endKept(valueOf(node));
        release(node);
        node = left;
    }
}
template <class T> void eraseAll(Tree<T>* tree, u32 eraseRange) {
    Found<T> next;
    call(eraseRange, tree, {&next, tree, tree->first(), tree, tree->endNode()});
    release(tree->endNode());
    tree->head.address = 0;
    tree->count = 0;
}
void destroy(FileStore* store) {
    store->table = exe::var::rdata::rdata_D689E8;
    call(exe::fn::files::BSP_FileStore_ClearStore, store);
    eraseAll(&store->awaited, exe::fn::fileStorePendingTree::eraseRange);
    eraseAll(&store->files, exe::fn::fileStoreResidentTree::eraseRange);
    call(exe::fn::other::BSP_FileProviderBase_Destroy, store);
}

// ---- the only store
FileStoreFactory* constructFactory(FileStoreFactory* f) {
    *f = {exe::var::rdata::rdata_D688B4, exe::var::rdata::rdata_D688B0, {0}};
    return f;
}
FileStore* store(FileStoreFactory* f) {
    if (!f->store) f->store.address = call(exe::fn::files::BSP_FileStore_Construct, allocate(sizeof(FileStore)));
    return f->store.get();
}
FileStoreFactory* factory() {
    Ref<FileStoreFactory>& made = global<Ref<FileStoreFactory>>(owners::fileStoreFactoryPlace());
    const auto singletonsOfGame = [] { return call<Singletons*>(exe::fn::shared::getSingletons, 0); };
    if (made) return made.get();
    Guard guard(singletonsOfGame()->lock.get());
    if (!made) {                                                          // another thread may have been faster
        setRef(made, constructFactory(static_cast<FileStoreFactory*>(allocate(sizeof(FileStoreFactory)))));
        call(exe::fn::scene::endSingleton, singletonsOfGame(), {&made->tableOfLifetime});             // it is deleted with the others at the end of the game
    }
    return made.get();
}
FileStore* open(FileStoreFactory* f, const String* place, u32 /*unused*/) {                           // null = not a name for this factory
    if (static_cast<u32>(place->length) == 0 || !call<bool>(exe::fn::nativeString::equalsCStringInsensitive, place, {exe::var::text::filestore})) return nullptr;
    return store(f);
}
void completeInStore(Stream* content, const String* name, u32 result) {   // called by the one who brought the file
    call(exe::fn::files::BSP_FileStore_CompletePendingRequest, factory()->store, {name, result, content});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_ConstructNativeFileStoreResidentPair), kModule, "makeKept", GAME_MEMBER(makeKept)},
    {EXE_ROW(fn::scene::CopyNativeFileStoreResidentPair_BE6170), kModule, "copyKept", GAME_MEMBER(copyKept)},
    {EXE_ROW(fn::files::BSP_CopyNativeFileStoreResidentPair_00be6250), kModule, "copyKept", GAME_MEMBER(copyKept)},
    {EXE_ROW(fn::files::BSP_DestroyNativeFileStoreResidentPair), kModule, "endKept", GAME_MEMBER(endKept)},
    {EXE_ROW(fn::weapons::BSP_FileStorePayload_Destroy), kModule, "endKept", GAME_MEMBER(endKept)},
    {EXE_ROW(fn::scene::ConstructNativeFileStorePendingPair), kModule, "makeAwaited", GAME_MEMBER(makeAwaited)},
    {EXE_ROW(fn::ships::CopyNativeFileStorePendingPair), kModule, "copyAwaited", GAME_MEMBER(copyAwaited)},
    {EXE_ROW(fn::files::BSP_ConstructNativeFileStorePendingNode), kModule, "makeAwaitedNode", GAME_MEMBER(makeAwaitedNode)},
    {EXE_ROW(fn::files::BSP_FileStore_FindNativeName), kModule, "findKept", GAME_MEMBER(findKept)},
    {EXE_ROW(fn::files::BSP_FileStore_FindNativeOpenName), kModule, "findKept", GAME_MEMBER(findKept)},
    {EXE_ROW(fn::files::BSP_FindNativeFileStorePendingName), kModule, "findAwaited", GAME_MEMBER(findAwaited)},
    {EXE_ROW(fn::scene::FileStore_ContainsName), kModule, "contains", GAME_MEMBER(contains)},
    {EXE_ROW(fn::scene::FileStore_GetFileDateSentinel), kModule, "dateOf", GAME_MEMBER(dateOf)},
    {EXE_ROW(fn::scene::FileStore_CopyName), kModule, "nameInside", GAME_STDCALL(nameInside)},
    {EXE_ROW(fn::scene::FileStore_AppendFilteredNames), kModule, "list", GAME_MEMBER(list)},
    {EXE_ROW(fn::scene::FileStore_RejectPendingOpen), kModule, "openLater", GAME_STDCALL(openLater)},
    {EXE_ROW(fn::scene::FileStore_TickNoOp), kModule, "step", GAME_STDCALL(step)},
    {EXE_ROW(fn::menu::removeFile), kModule, "remove", GAME_MEMBER(remove)},
    {EXE_ROW(fn::files::BSP_FileStore_ClearStore), kModule, "clear", GAME_MEMBER(clear)},
    {EXE_ROW(fn::files::BSP_FileStore_AddFile), kModule, "add", GAME_MEMBER(add)},
    {EXE_ROW(fn::files::BSP_FileStore_CacheFromVFS), kModule, "load", GAME_MEMBER(load)},
    {EXE_ROW(fn::files::BSP_FileStore_CompletePendingRequest), kModule, "complete", GAME_MEMBER(complete)},
    {EXE_ROW(fn::scene::FileStore_CompletePendingRequestAdapter), kModule, "completeInStore", GAME_STDCALL(completeInStore)},
    {EXE_ROW(fn::files::BSP_FileStoreResidentTree_EraseSubtree), kModule, "eraseBranch", GAME_MEMBER(eraseBranch)},
    {EXE_ROW(fn::scene::FileStore_Destroy), kModule, "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::files::BSP_FileStoreFactory_Construct), kModule, "constructFactory", GAME_MEMBER(constructFactory)},
    {EXE_ROW(fn::menu::files), kModule, "factory", GAME_STDCALL(factory)},
    {EXE_ROW(fn::menu::fileStore), kModule, "store", GAME_MEMBER(store)},
    {EXE_ROW(fn::scene::FileStoreFactory_Create), kModule, "open", GAME_MEMBER(open)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BE6090 = GAME_MEMBER(::files::makeKept); extern "C" void k3_00BE6090(x32::Cpu& c) { k3a_00BE6090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE6250 = GAME_MEMBER(::files::copyKept); extern "C" void k3_00BE6250(x32::Cpu& c) { k3a_00BE6250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5CF0 = GAME_MEMBER(::files::endKept); extern "C" void k3_00BE5CF0(x32::Cpu& c) { k3a_00BE5CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5D70 = GAME_MEMBER(::files::endKept); extern "C" void k3_00BE5D70(x32::Cpu& c) { k3a_00BE5D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE63E0 = GAME_MEMBER(::files::makeAwaitedNode); extern "C" void k3_00BE63E0(x32::Cpu& c) { k3a_00BE63E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5A50 = GAME_MEMBER(::files::findKept); extern "C" void k3_00BE5A50(x32::Cpu& c) { k3a_00BE5A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5E90 = GAME_MEMBER(::files::findKept); extern "C" void k3_00BE5E90(x32::Cpu& c) { k3a_00BE5E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5F00 = GAME_MEMBER(::files::findAwaited); extern "C" void k3_00BE5F00(x32::Cpu& c) { k3a_00BE5F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE7130 = GAME_MEMBER(::files::remove); extern "C" void k3_00BE7130(x32::Cpu& c) { k3a_00BE7130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE72C0 = GAME_MEMBER(::files::clear); extern "C" void k3_00BE72C0(x32::Cpu& c) { k3a_00BE72C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE7760 = GAME_MEMBER(::files::add); extern "C" void k3_00BE7760(x32::Cpu& c) { k3a_00BE7760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE7AB0 = GAME_MEMBER(::files::load); extern "C" void k3_00BE7AB0(x32::Cpu& c) { k3a_00BE7AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE78B0 = GAME_MEMBER(::files::complete); extern "C" void k3_00BE78B0(x32::Cpu& c) { k3a_00BE78B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE6720 = GAME_MEMBER(::files::eraseBranch); extern "C" void k3_00BE6720(x32::Cpu& c) { k3a_00BE6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5320 = GAME_MEMBER(::files::constructFactory); extern "C" void k3_00BE5320(x32::Cpu& c) { k3a_00BE5320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC150 = GAME_STDCALL(::files::factory); extern "C" void k3_004FC150(x32::Cpu& c) { k3a_004FC150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE80B0 = GAME_MEMBER(::files::store); extern "C" void k3_00BE80B0(x32::Cpu& c) { k3a_00BE80B0(c); }   // K3 direct target
