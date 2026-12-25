// file_system.cpp - the file system: file blocks, the places it looks for files in, second names of files.
// The lines for the log of the developers ("+FileBlock %s", "cFileSystem::Mount(deviceid %d) ...") are left out: the function that took them is empty.
#include "own/files/file_system.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_file_system";

void addFactory(FileSystem* files, u32 factory) { files->factories.append({factory}); }
void cleanForNothing(const char* path) {                                  // a trial of the developers: the clean name is thrown away
    String name, clean;
    name.construct(std::string_view(path));
    callRegisters(exe::fn::scene::cleanPath, &clean, addressOf(&name));
    name.destroy();
    clean.destroy();
}
FileSystem* constructEmpty(FileSystem* files) {
    call(exe::fn::files::BSP_VfsManagerBase_ConstructAndPublish, files);  // from now on it is theFileSystem()
    files->table = exe::var::rdata::rdata_D685B4;
    files->unknown04 = files->unknown08 = 0;
    files->block.construct();
    files->openBlocks = 0;
    files->unknown18 = -1;
    files->loads = 0;
    files->isLoading = false;
    files->unknown24 = files->unknown28 = files->unknown2C = 0;
    files->factories.construct();
    files->mounts.construct();
    files->packages = {};
    files->foldersOfEndings.construct();
    files->groups.construct();
    files->unknown6C.construct();
    files->tellsPolicy = false;
    files->logs = true;
    files->logsBefore.construct();
    files->policy.address = files->unknown8C = files->whenMissing = 0;
    files->aliases = {};
    for (const u32 path : {exe::var::text::a_b, exe::var::text::A_NAGYBETU_C, exe::var::text::a_b_c_d, exe::var::text::a_b_c_d_D68438, exe::var::text::a_b_a_d_y_dy_x_c_d, exe::var::text::a_b_c_d_D68400})
        cleanForNothing(x32::gp<const char>(path));
    return files;
}
FileSystem* construct(FileSystem* files) {                                // it knows the folders of the disk; the game adds archives and the store later
    constructEmpty(files);
    files->table = exe::var::rdata::rdata_D68D04;
    addFactory(files, call(exe::fn::other::BSP_PhysicalDirectoryFactory_Get, 0));
    return files;
}

// ---- loading: how many are under way
void endLoad(FileSystem* files) { files->isLoading = --files->loads > 0; }
void setLoading(FileSystem* files, u8 isLoading) { files->isLoading = isLoading; }
void countLoads(FileSystem* files) { files->isLoading = files->loads > 0; }
void setPolicy(FileSystem* files, u32 policy) { files->policy.address = policy; }
void tellMissing(FileSystem* files, u32 /*unused*/) { call(files->whenMissing, files); }

// ---- file blocks: "the files of this mission". They can lie in each other; the inner one takes the name over, and when it ends there is none
enum PolicySlot { kBlockBegins = 2, kBlockEnds = 3 };                     // (const String* name)
void beginBlock(FileSystem* files, const String* name, u8 logs) {         // it is logged when all around it are, too
    files->logsBefore.append(files->logs);
    files->logs &= logs;
    if (files->tellsPolicy) callVirtual(files->policy.get(), kBlockBegins, {name});
    ++files->openBlocks;
    files->block.assign(*name);
}
void endBlock(FileSystem* files, const String* name) {
    if (files->tellsPolicy) callVirtual(files->policy.get(), kBlockEnds, {name->isEmpty() ? &files->block : name});
    files->block.resize(0, false);
    --files->openBlocks;
    auto* const last = files->logsBefore.head->previous.get();
    files->logs = last->value;
    files->logsBefore.erase(last);
}
FileBlock* constructBlock(FileBlock* block, const String* name, u8 logs) {
    *block = {exe::var::rdata::rdata_D68494, 1, 0, 0, 0, {}};
    block->name.construct(*name);
    call(exe::fn::other::BSP_FileBlock_PrepareIdentifier, block);         // a name that a file of the disk can have (path_names.cpp)
    beginBlock(theFileSystem(), &block->name, logs);
    return block;
}
void destroyBlock(FileBlock* block) {
    block->table = exe::var::rdata::rdata_D68494;
    endBlock(theFileSystem(), &block->name);
    block->name.destroy();
    call(exe::fn::counted::end, block);
}

// ---- a whole file in memory
void* loadWhole(FileSystem* files, const String* name, u32* size) {       // the file must be there: the game reads on without a look
    constexpr int kOpenFile = 1, kSizeInWords = 11;                       // of the file system; of a stream: (where the high word goes) gives the low one
    constexpr u32 kHow = 2;                                               // Opening of streams.h: for reading, the file has to be there
    OwnedString copy;
    copy.construct(*name);
    Stream* const file = callVirtual<Stream*>(files, kOpenFile, {&copy, kHow});
    u32 high = 0;
    const u32 bytes = callVirtual(file, kSizeInWords, {&high});
    void* const content = allocate(bytes);
    callVirtual(file, stream::kRead, {content, bytes, 0});
    letGo(file);
    *size = bytes;
    return content;
}
void freeWhole(void* content) { release(content); }

// ---- making places. A factory looks at the name and says null when the place is not of its kind
List<Ref<void>>::Node* makeFactoryNode(u32 next, u32 previous, const u32* factory) {
    auto* const node = static_cast<List<Ref<void>>::Node*>(allocate(sizeof(List<Ref<void>>::Node)));
    node->next.address = next;
    node->previous.address = previous;
    node->value.address = *factory;
    return node;
}
FilePlace* makePlace(FileSystem* files, const String* systemName, const String* mountedAt) {            // null = nobody knows this kind
    constexpr int kMake = 1;
    for (const Ref<void>& factory : files->factories) if (auto* const place = callVirtual<FilePlace*>(factory.get(), kMake, {systemName, mountedAt})) return place;
    return nullptr;
}

// ---- the places in their order
RankedMount* rank(RankedMount* to, const s32* priority, const Mount* mount) {
    to->priority = *priority;
    const u32 place = mount->place.address;
    to->mount.name.construct(mount->name);
    to->mount.place.address = place;
    to->mount.unknown0C = mount->unknown0C;
    return to;
}
RankedMount* copyRanked(RankedMount* to, const RankedMount* from) { return rank(to, &from->priority, &from->mount); }
RankedMount* rankHandedOver(RankedMount* to, s32 priority, s32 nameLength, u32 nameText, u32 place, u8 unknown0C) {                // a Mount by value: this function ends its name
    Mount mount{{nameLength, {nameText}}, {place}, unknown0C};
    rank(to, &priority, &mount);
    mount.name.destroy();
    return to;
}
void mount(FileSystem* files, u32 place, const String* rawName, s32 priority, u8 unknown0C) {             // rawName: where the files appear, "" = at the root
    String name, handedOver;
    RankedMount ranked, copy;
    struct { Ref<Tree<RankedMount>> tree; Ref<Tree<RankedMount>::Node> node; u8 isNew; } where;
    callRegisters(exe::fn::scene::cleanPath, &name, addressOf(rawName));
    call(exe::fn::other::BSP_NativeString_TrimRightSet, &name, {exe::var::rdata::rdata_CE7898});            // "/"
    handedOver.construct(name);
    rankHandedOver(&ranked, priority, handedOver.length, handedOver.characters.address, place, unknown0C);
    copyRanked(&copy, &ranked);
    call(exe::fn::files::BSP_VFS_InsertMountDescendingPriority, &files->mounts, {&where, &copy});
    copy.mount.name.destroy();
    ranked.mount.name.destroy();
    name.destroy();
}
FilePlace* mountSystemName(FileSystem* files, const String* systemName, const String* mountedAt, s32 priority, u8 unknown0C, s32 device) {
    constexpr int kMakePlace = 6;
    auto* const place = callVirtual<FilePlace*>(files, kMakePlace, {systemName, mountedAt});
    if (!place) {
        call(theFileSystem()->whenMissing, 0);
        return nullptr;
    }
    place->device = device;
    mount(files, addressOf(place), mountedAt, priority, unknown0C);
    return place;
}
FilePlace* placeOf(const FileSystem* files, const String* systemName) {   // null = it is not mounted
    for (const RankedMount& at : files->mounts) if (sameName(at.mount.place->systemName, *systemName)) return at.mount.place.get();
    return nullptr;
}
void removePackage(FileSystem* files, const String* name) {
    for (Ref<String> at = files->packages.items; at.address != addressOf(files->packages.items.get() + files->packages.count);) {
        if (sameName(*at.get(), *name)) call(exe::fn::other::BSP_NativeStringVector_EraseUnordered, &files->packages, {&at});                          // the last one is here now: look at it, too
        else at.address += sizeof(String);
    }
}

// ---- pairs of names
NamePair* makePair(NamePair* to, const String* name, const String* meaning) {
    to->name.construct(*name);
    to->meaning.construct(*meaning);
    return to;
}
NamePair* copyPair(NamePair* to, const NamePair* from) { return makePair(to, &from->name, &from->meaning); }
void reservePairs(Array<NamePair>* pairs, s32 wanted) { pairs->reserve(wanted); }
void appendPair(Array<NamePair>* pairs, const NamePair* pair) { pairs->append(*pair); }
void resizePairs(Array<NamePair>* pairs, s32 wanted) { pairs->resize(wanted); }
void clearAliases(FileSystem* files) { files->aliases.resize(0); }
void addAlias(FileSystem* files, const String* name, const String* meaning) {
    NamePair clean{};
    clean.name.assign(*name);
    call(exe::fn::effects::normalizePath, &clean.name);
    clean.meaning.assign(*meaning);
    call(exe::fn::effects::normalizePath, &clean.meaning);
    files->aliases.append(clean);
    Element<NamePair>::end(clean);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_NativeVfsManager_ConstructStorage), kModule, "constructEmpty", GAME_MEMBER(constructEmpty)},
    {EXE_ROW(fn::files::BSP_VFS_ProviderManager_Construct), kModule, "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::scene::VfsProviderManager_DecrementBlockCount), kModule, "endLoad", GAME_MEMBER(endLoad)},
    {EXE_ROW(fn::files::BSP_VfsProviderManager_SetBlockActiveByte), kModule, "setLoading", GAME_MEMBER(setLoading)},
    {EXE_ROW(fn::files::BSP_VfsProviderManager_RecomputeBlockActiveByte), kModule, "countLoads", GAME_MEMBER(countLoads)},
    {EXE_ROW(fn::other::BSP_FileManager_SetProviderPolicy), kModule, "setPolicy", GAME_MEMBER(setPolicy)},
    {EXE_ROW(fn::scene::NotifyNativeVfsRequestFailure), kModule, "tellMissing", GAME_MEMBER(tellMissing)},
    {EXE_ROW(fn::vfs::enterFileBlock), kModule, "beginBlock", GAME_MEMBER(beginBlock)},
    {EXE_ROW(fn::files::BSP_VFS_LeaveFileBlock), kModule, "endBlock", GAME_MEMBER(endBlock)},
    {EXE_ROW(fn::other::BSP_FileBlock_Construct), kModule, "constructBlock", GAME_MEMBER(constructBlock)},
    {EXE_ROW(fn::other::BSP_FileBlockScope_Construct), kModule, "constructBlock", GAME_MEMBER(constructBlock)},
    {EXE_ROW(fn::other::BSP_FileBlock_Destroy), kModule, "destroyBlock", GAME_MEMBER(destroyBlock)},
    {EXE_ROW(fn::scene::VFS_LoadWholeFile_Provisional), kModule, "loadWhole", GAME_MEMBER(loadWhole)},
    {EXE_ROW(fn::scene::VFS_ReleaseWholeFileMemory_Provisional), kModule, "freeWhole", GAME_STDCALL(freeWhole)},
    {EXE_ROW(fn::files::BSP_VFSFactoryNode_Allocate), kModule, "makeFactoryNode", GAME_STDCALL(makeFactoryNode)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterProviderFactory), kModule, "addFactory", GAME_MEMBER(addFactory)},
    {EXE_ROW(fn::scene::VFS_CreateProviderForPath), kModule, "makePlace", GAME_MEMBER(makePlace)},
    {EXE_ROW(fn::weapons::BSP_NativeVfsMountRecord_ConstructFromPayload), kModule, "rank", GAME_MEMBER(rank)},
    {EXE_ROW(fn::files::BSP_NativeVfsMountRecord_CopyConstruct), kModule, "copyRanked", GAME_MEMBER(copyRanked)},
    {EXE_ROW(fn::script::VfsMountRecord_CopyForNode), kModule, "copyRanked", GAME_MEMBER(copyRanked)},
    {EXE_ROW(fn::weapons::BSP_NativeVfsPriorityRecord_ConstructConsumePayl), kModule, "rankHandedOver", GAME_REGISTERS(rankHandedOver)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterPrioritizedMount), kModule, "mount", GAME_MEMBER(mount)},
    {EXE_ROW(fn::files::BSP_VFS_MountSystemPath), kModule, "mountSystemName", GAME_MEMBER(mountSystemName)},
    {EXE_ROW(fn::files::BSP_VFS_FindMountedSystemName), kModule, "placeOf", GAME_MEMBER(placeOf)},
    {EXE_ROW(fn::files::BSP_VFS_RemoveContentPackageName), kModule, "removePackage", GAME_MEMBER(removePackage)},
    {EXE_ROW(fn::other::BSP_Path_CanonicalizeAndDiscard), kModule, "cleanForNothing", GAME_STDCALL(cleanForNothing)},
    {EXE_ROW(fn::files::BSP_VfsExtensionPrefixPair_Construct), kModule, "makePair", GAME_MEMBER(makePair)},
    {EXE_ROW(fn::files::BSP_NativeVfsStringPair_CopyConstruct), kModule, "copyPair", GAME_MEMBER(copyPair)},
    {EXE_ROW(fn::files::BSP_VfsExtensionPrefixPair_CopyConstruct), kModule, "copyPair", GAME_MEMBER(copyPair)},
    {EXE_ROW(fn::files::BSP_NativeVfsPairVector_Reserve), kModule, "reservePairs", GAME_MEMBER(reservePairs)},
    {EXE_ROW(fn::files::BSP_NativeVfsPairVector_PushBack), kModule, "appendPair", GAME_MEMBER(appendPair)},
    {EXE_ROW(fn::nativeVfsPairVector::resize), kModule, "resizePairs", GAME_MEMBER(resizePairs)},
    {EXE_ROW(fn::files::BSP_VFS_ClearAliases), kModule, "clearAliases", GAME_MEMBER(clearAliases)},
    {EXE_ROW(fn::files::BSP_VFS_AddAlias), kModule, "addAlias", GAME_MEMBER(addAlias)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BE1DC0 = GAME_MEMBER(::files::constructEmpty); extern "C" void k3_00BE1DC0(x32::Cpu& c) { k3a_00BE1DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEDA60 = GAME_MEMBER(::files::construct); extern "C" void k3_00BEDA60(x32::Cpu& c) { k3a_00BEDA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9210 = GAME_MEMBER(::files::setLoading); extern "C" void k3_00BD9210(x32::Cpu& c) { k3a_00BD9210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9220 = GAME_MEMBER(::files::countLoads); extern "C" void k3_00BD9220(x32::Cpu& c) { k3a_00BD9220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9230 = GAME_MEMBER(::files::setPolicy); extern "C" void k3_00BD9230(x32::Cpu& c) { k3a_00BD9230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0980 = GAME_MEMBER(::files::beginBlock); extern "C" void k3_00BE0980(x32::Cpu& c) { k3a_00BE0980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC9B0 = GAME_MEMBER(::files::endBlock); extern "C" void k3_00BDC9B0(x32::Cpu& c) { k3a_00BDC9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0A30 = GAME_MEMBER(::files::constructBlock); extern "C" void k3_00BE0A30(x32::Cpu& c) { k3a_00BE0A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0AE0 = GAME_MEMBER(::files::constructBlock); extern "C" void k3_00BE0AE0(x32::Cpu& c) { k3a_00BE0AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCB30 = GAME_MEMBER(::files::destroyBlock); extern "C" void k3_00BDCB30(x32::Cpu& c) { k3a_00BDCB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDAB20 = GAME_STDCALL(::files::makeFactoryNode); extern "C" void k3_00BDAB20(x32::Cpu& c) { k3a_00BDAB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0660 = GAME_MEMBER(::files::addFactory); extern "C" void k3_00BE0660(x32::Cpu& c) { k3a_00BE0660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCE40 = GAME_MEMBER(::files::copyRanked); extern "C" void k3_00BDCE40(x32::Cpu& c) { k3a_00BDCE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCFC0 = GAME_MEMBER(::files::rank); extern "C" void k3_00BDCFC0(x32::Cpu& c) { k3a_00BDCFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEEC0 = GAME_REGISTERS(::files::rankHandedOver); extern "C" void k3_00BDEEC0(x32::Cpu& c) { k3a_00BDEEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1740 = GAME_MEMBER(::files::mount); extern "C" void k3_00BE1740(x32::Cpu& c) { k3a_00BE1740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1890 = GAME_MEMBER(::files::mountSystemName); extern "C" void k3_00BE1890(x32::Cpu& c) { k3a_00BE1890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB120 = GAME_MEMBER(::files::placeOf); extern "C" void k3_00BDB120(x32::Cpu& c) { k3a_00BDB120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD020 = GAME_MEMBER(::files::removePackage); extern "C" void k3_00BDD020(x32::Cpu& c) { k3a_00BDD020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCBB0 = GAME_MEMBER(::files::makePair); extern "C" void k3_00BDCBB0(x32::Cpu& c) { k3a_00BDCBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCC60 = GAME_MEMBER(::files::copyPair); extern "C" void k3_00BDCC60(x32::Cpu& c) { k3a_00BDCC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCEA0 = GAME_MEMBER(::files::copyPair); extern "C" void k3_00BDCEA0(x32::Cpu& c) { k3a_00BDCEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCD10 = GAME_MEMBER(::files::reservePairs); extern "C" void k3_00BDCD10(x32::Cpu& c) { k3a_00BDCD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEC00 = GAME_MEMBER(::files::appendPair); extern "C" void k3_00BDEC00(x32::Cpu& c) { k3a_00BDEC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEC70 = GAME_MEMBER(::files::resizePairs); extern "C" void k3_00BDEC70(x32::Cpu& c) { k3a_00BDEC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF940 = GAME_MEMBER(::files::clearAliases); extern "C" void k3_00BDF940(x32::Cpu& c) { k3a_00BDF940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF590 = GAME_MEMBER(::files::addAlias); extern "C" void k3_00BDF590(x32::Cpu& c) { k3a_00BDF590(c); }   // K3 direct target
