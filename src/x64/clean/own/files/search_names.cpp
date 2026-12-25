// search_names.cpp - where a file is looked for whose name in the game's data has no folder or no ending: groups of endings and folders ("textures": .dds, .tga in textures/)
// and folders that belong to an ending. All these names are kept in small letters; a folder has / inside and at its end.
#include "own/files/file_system.h"
#include <span>
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_search_names";
using Groups = List<SearchGroup>;
using Pairs = Tree<NamePair>;
struct GroupPlace { Ref<Groups> groups; Ref<Groups::Node> node; };        // node = the head of the list: there is none
struct PairPlace { Ref<Pairs> pairs; Ref<Pairs::Node> node; };
enum Kind : u32 { kEnding = 0, kFolder = 1 };                             // of a name in a group

void toSmallLetters(String* name) { call(exe::fn::other::BSP_String_LowercaseAscii, name); }
void toFolder(String* name) {                                             // "" becomes "/", too
    for (char& c : std::span(name->characters.get(), static_cast<size_t>(name->length))) if (c == '\\') c = '/';
    if (!name->view().ends_with('/')) call(exe::fn::text::appendCharacter, name, {'/'});
}
struct SmallName : String {
    explicit SmallName(const String* from) { construct(*from); toSmallLetters(this); }
    SmallName(const String* from, u32 kind) : SmallName(from) { if (kind == kFolder) toFolder(this); }
    ~SmallName() { destroy(); }
};
template <class T, class LIST> auto* nodeOf(LIST& list, T matches) {      // the head = there is none
    auto* node = list.head->next.get();
    while (node != list.head.get() && !matches(node->value)) node = node->next.get();
    return node;
}
auto* placeOfName(List<String>& names, const String& name) { return nodeOf(names, [&](const String& there) { return sameName(there, name); }); }

// ---- a group and the list of groups
SearchGroup* constructGroup(SearchGroup* group, const String* name) {
    group->name.construct(*name);
    group->endings.construct();
    group->folders.construct();
    return group;
}
SearchGroup* copyGroup(SearchGroup* to, const SearchGroup* from) { Element<SearchGroup>::copy(*to, *from); return to; }
void destroyGroup(SearchGroup* group) { Element<SearchGroup>::end(*group); }
void clearGroups(Groups* groups) { groups->clear(); }
void destroyGroups(Groups* groups) { groups->destroy(); }
GroupPlace* eraseGroup(Groups* groups, GroupPlace* next, Groups* listOfPlace, Groups::Node* node) {
    setRef(next->node, groups->erase(node));
    setRef(next->groups, listOfPlace);
    return next;
}

GroupPlace* findGroup(FileSystem* files, GroupPlace* to, const String* rawName) {
    const SmallName name(rawName);
    setRef(to->groups, &files->groups);
    setRef(to->node, nodeOf(files->groups, [&](const SearchGroup& group) { return sameName(group.name, name); }));
    return to;
}
GroupPlace* firstGroupWithEnding(FileSystem* files, GroupPlace* to, const String* ending) {
    setRef(to->groups, &files->groups);
    setRef(to->node, nodeOf(files->groups, [&](SearchGroup& group) { return placeOfName(group.endings, *ending) != group.endings.head.get(); }));
    return to;
}
List<String>* namesOf(FileSystem*, const GroupPlace* group, u32 kind) {   // null = no such kind. No group: the library ends the game
    if (kind != kEnding && kind != kFolder) return nullptr;
    if (group->node.address == group->groups->head.address) call(exe::fn::crt::invalidParameter, 0);
    return kind == kEnding ? &group->node->value.endings : &group->node->value.folders;
}

// ---- names of a group come and go. The group is made with its first name and goes with the last one
void addToGroup(FileSystem* files, const String* groupName, const String* rawName, u32 kind) {
    GroupPlace group;
    findGroup(files, &group, groupName);
    const SmallName name(rawName, kind);
    List<String>* names;
    if (group.node.address == files->groups.head.address) {
        const SmallName small(groupName);
        SearchGroup fresh;
        constructGroup(&fresh, &small);
        files->groups.insert(files->groups.head->next.get(), fresh);      // a new group is asked first
        group.node = files->groups.head->next;
        names = namesOf(files, &group, kind);
        destroyGroup(&fresh);
    } else {
        names = namesOf(files, &group, kind);
        if (placeOfName(*names, name) != names->head.get()) return;            // it is there already
    }
    names->append(name);
}
void removeFromGroup(FileSystem* files, const String* groupName, const String* rawName, u32 kind) {
    const SmallName name(rawName, kind);
    GroupPlace group;
    findGroup(files, &group, groupName);
    List<String>* const names = namesOf(files, &group, kind);
    if (group.node.address == files->groups.head.address) return;
    auto* const node = placeOfName(*names, name);
    if (node == names->head.get()) return;
    names->erase(node);
    if (group.node->value.endings.isEmpty() && group.node->value.folders.isEmpty()) files->groups.erase(group.node.get());
}
void addEnding(FileSystem* files, const String* group, const String* ending) { addToGroup(files, group, ending, kEnding); }
void addFolder(FileSystem* files, const String* group, const String* rawFolder) {
    const SmallName folder(rawFolder, kFolder);
    addToGroup(files, group, &folder, kFolder);
}

// ---- folders that belong to an ending
Pairs::Node* firstBehind(const Pairs* pairs, const String* ending) { return pairs->lowerBound(*ending, [](const NamePair& pair, const String& key) { return compareNames(key, pair.name) >= 0; }); }
PairPlace* findFolderOfEnding(FileSystem* files, PairPlace* to, const String* rawEnding, const String* rawFolder) {
    String folder, ending;
    folder.construct(*rawFolder);
    ending.construct(*rawEnding);
    toSmallLetters(&ending);
    toSmallLetters(&folder);
    toFolder(&folder);
    Pairs* const pairs = &files->foldersOfEndings;
    auto* const end = firstBehind(pairs, &ending);
    auto* node = pairs->lowerBound(ending, [](const NamePair& pair, const String& key) { return compareNames(pair.name, key) < 0; });
    while (node != end && !sameName(node->value.meaning, folder)) node = Pairs::next(node);
    setRef(to->pairs, pairs);
    setRef(to->node, node == end ? pairs->endNode() : node);
    ending.destroy();
    folder.destroy();
    return to;
}
void addFolderOfEnding(FileSystem* files, const String* ending, const String* folder) {
    PairPlace there;
    findFolderOfEnding(files, &there, ending, folder);
    if (there.node.get() != files->foldersOfEndings.endNode()) return;
    NamePair pair, copy;
    Element<NamePair>::copy(pair, {*ending, *folder});
    toSmallLetters(&pair.name);
    toSmallLetters(&pair.meaning);
    toFolder(&pair.meaning);
    Element<NamePair>::copy(copy, pair);
    struct { PairPlace place; u8 isNew; } added;                          // the answer of an insertion has 12 bytes; not looked at
    call(exe::fn::files::BSP_VfsExtensionPrefixTree_InsertEqual, &files->foldersOfEndings, {&added, &copy});
    Element<NamePair>::end(copy);
    Element<NamePair>::end(pair);
}
bool tryFoldersOfEnding(FileSystem* files, String* found, const String* name, const String* ending) {                                // found = the folder in which there is such a file
    Pairs* const pairs = &files->foldersOfEndings;
    auto* const end = firstBehind(pairs, ending);
    auto* node = pairs->lowerBound(*ending, [](const NamePair& pair, const String& key) { return compareNames(pair.name, key) < 0; });
    for (; node != end; node = Pairs::next(node)) {
        String folder;
        folder.construct(node->value.meaning);
        const bool isThere = call<bool>(exe::fn::files::BSP_VFS_TryConstructedCandidate, files, {&folder, name, ending});
        if (isThere) found->assign(folder);
        folder.destroy();
        if (isThere) return true;
    }
    return false;
}
void describeFind(FileSystem* files, const String* name, const String* found) {       // a line for the log of the developers; the game that was sold throws it away
    if (global<u32>(owners::fileAccessLogPlace()) == 0 || !files->logs) return;
    TextBuilder line;
    call(exe::fn::other::BSP_StringBuilder_Construct, &line);
    call(exe::fn::other::BSP_StringBuilder_AppendCString, &line, {exe::var::text::SRCH});                        // "<SRCH><"
    call(exe::fn::other::BSP_StringBuilder_AppendHeader, &line, {name});
    call(exe::fn::other::BSP_StringBuilder_AppendCString, &line, {exe::var::rdata::rdata_CF100C});
    call(exe::fn::other::BSP_StringBuilder_AppendHeader, &line, {found});
    call(exe::fn::other::BSP_StringBuilder_AppendCString, &line, {exe::var::rdata::rdata_CFD358});
    call(exe::fn::other::BSP_StringBuilder_Destroy, &line);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_VfsSearchGroupPayload_Construct), kModule, "constructGroup", GAME_MEMBER(constructGroup)},
    {EXE_ROW(fn::scene::VfsSearchGroupPayload_CopyConstruct), kModule, "copyGroup", GAME_MEMBER(copyGroup)},
    {EXE_ROW(fn::weapons::BSP_VFSRequestPayload_DestroyStorage), kModule, "destroyGroup", GAME_MEMBER(destroyGroup)},
    {EXE_ROW(fn::files::BSP_VFSRequestList_ClearStorage), kModule, "clearGroups", GAME_MEMBER(clearGroups)},
    {EXE_ROW(fn::scene::VFSRequestList_DestroyStorage), kModule, "destroyGroups", GAME_MEMBER(destroyGroups)},
    {EXE_ROW(fn::files::BSP_VfsSearchGroupList_EraseNode), kModule, "eraseGroup", GAME_MEMBER(eraseGroup)},
    {EXE_ROW(fn::files::BSP_VFS_FindSearchGroup), kModule, "findGroup", GAME_MEMBER(findGroup)},
    {EXE_ROW(fn::scene::VFS_FindFirstExtensionGroup), kModule, "firstGroupWithEnding", GAME_MEMBER(firstGroupWithEnding)},
    {EXE_ROW(fn::files::BSP_VfsSearchGroup_SelectValueList), kModule, "namesOf", GAME_MEMBER(namesOf)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterSearchGroupValue), kModule, "addToGroup", GAME_MEMBER(addToGroup)},
    {EXE_ROW(fn::scene::VFS_UnregisterSearchGroupValue), kModule, "removeFromGroup", GAME_MEMBER(removeFromGroup)},
    {EXE_ROW(fn::scene::VFS_RegisterSearchExtension), kModule, "addEnding", GAME_MEMBER(addEnding)},
    {EXE_ROW(fn::scene::VFS_RegisterSearchDirectory), kModule, "addFolder", GAME_MEMBER(addFolder)},
    {EXE_ROW(fn::files::BSP_VFS_ExtensionPrefixUpperBound), kModule, "firstBehind", GAME_MEMBER(firstBehind)},
    {EXE_ROW(fn::files::BSP_VFS_FindExtensionPrefixPair), kModule, "findFolderOfEnding", GAME_MEMBER(findFolderOfEnding)},
    {EXE_ROW(fn::scene::VFS_RegisterExtensionPrefix), kModule, "addFolderOfEnding", GAME_MEMBER(addFolderOfEnding)},
    {EXE_ROW(fn::scene::VFS_TryExtensionPrefixes), kModule, "tryFoldersOfEnding", GAME_MEMBER(tryFoldersOfEnding)},
    {EXE_ROW(fn::files::BSP_VFS_BuildSuccessfulSearchDiagnostic), kModule, "describeFind", GAME_MEMBER(describeFind)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BE10A0 = GAME_MEMBER(::files::constructGroup); extern "C" void k3_00BE10A0(x32::Cpu& c) { k3a_00BE10A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1220 = GAME_MEMBER(::files::destroyGroup); extern "C" void k3_00BE1220(x32::Cpu& c) { k3a_00BE1220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE19E0 = GAME_MEMBER(::files::clearGroups); extern "C" void k3_00BE19E0(x32::Cpu& c) { k3a_00BE19E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1AC0 = GAME_MEMBER(::files::eraseGroup); extern "C" void k3_00BE1AC0(x32::Cpu& c) { k3a_00BE1AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC230 = GAME_MEMBER(::files::findGroup); extern "C" void k3_00BDC230(x32::Cpu& c) { k3a_00BDC230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB2E0 = GAME_MEMBER(::files::namesOf); extern "C" void k3_00BDB2E0(x32::Cpu& c) { k3a_00BDB2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2310 = GAME_MEMBER(::files::addToGroup); extern "C" void k3_00BE2310(x32::Cpu& c) { k3a_00BE2310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDA2C0 = GAME_MEMBER(::files::firstBehind); extern "C" void k3_00BDA2C0(x32::Cpu& c) { k3a_00BDA2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC3F0 = GAME_MEMBER(::files::findFolderOfEnding); extern "C" void k3_00BDC3F0(x32::Cpu& c) { k3a_00BDC3F0(c); }   // K3 direct target
