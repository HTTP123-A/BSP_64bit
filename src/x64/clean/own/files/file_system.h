// file_system.h - the file system of the game: every file is asked for by one kind of name ("maps/usn01.scn"), and the places where files are answer in turn:
// folders of the disk, archives, the store in memory (file_store.h), content that was downloaded. A place is put into the tree of names at a mount and has a priority.
#pragma once
#include "own/files/streams.h"
#include "own/files/file_store.h"
#include <array>

namespace files {
struct FilePlace { u32 table; s32 users; String systemName; s32 device; };                    // a folder, an archive or the store; device: the number it was put in with
static_assert(sizeof(FilePlace) == 0x14);
enum PlaceSlot { kOpen = 2, kOpenLater = 3, kContainsFile = 4, kList = 5, kContainsName = 6, kNameInside = 7, kDateOf = 8 };                                   // of its class table

struct Mount { String name; Ref<FilePlace> place; u8 unknown0C; };        // name "" = the root. unknown0C: one question of the game goes to such places only (existsInMarked) - a place of the disk?
struct RankedMount { s32 priority; Mount mount; };                        // the tree is sorted by it, highest first
static_assert(sizeof(Mount) == 0x10 && sizeof(RankedMount) == 0x14);

struct NamePair { String name, meaning; };                                // an alias and what it stands for, or the ending of a name and what to put before the name
struct FileBlock { u32 table; s32 users; u32 unknown08, unknown0C, unknown10; String name; };                                    // while it lives, what is loaded belongs together
static_assert(sizeof(FileBlock) == 0x1C);
struct SearchGroup {                                                      // "textures": a file that is named without folder and ending is looked for in these folders with these endings
    String name;                                                          // small letters, as all of these
    List<String> endings, folders;                                        // ".dds"; "textures/"
};
static_assert(sizeof(SearchGroup) == 0x20);

struct FileSystem {
    u32 table, unknown04, unknown08;
    String block;                                                         // the file block that is open: what is loaded together, "" = none
    s32 openBlocks;
    s32 unknown18;                                                        // -1 before every walk over the mounts; read by nobody we know
    s32 loads;                                                            // how many loadings are under way
    u8 isLoading;
    u32 unknown24, unknown28, unknown2C;
    List<Ref<void>> factories;                                            // they make a place for a name that a mod or the game puts in: folder, archive, store ...
    Tree<RankedMount> mounts;
    Array<String> packages;                                               // the names of the content packages that are in
    Tree<NamePair> foldersOfEndings;                                      // name = ending, meaning = a folder to look in; an ending can be there more than once
    List<SearchGroup> groups;
    Tree<std::array<u32, 2>> unknown6C;
    u8 tellsPolicy;                                                       // the policy is told of file blocks
    u8 logs;                                                              // the open block is written into the log of the developers
    List<u8> logsBefore;                                                  // one for every open block
    Ref<void> policy;
    u32 unknown8C;
    u32 whenMissing;                                                      // called when a place could not be made
    Array<NamePair> aliases;
};
AT_OFFSET(FileSystem, block, 0x0C); AT_OFFSET(FileSystem, loads, 0x1C); AT_OFFSET(FileSystem, factories, 0x30); AT_OFFSET(FileSystem, mounts, 0x3C); AT_OFFSET(FileSystem, packages, 0x48);
AT_OFFSET(FileSystem, foldersOfEndings, 0x54); AT_OFFSET(FileSystem, groups, 0x60); AT_OFFSET(FileSystem, unknown6C, 0x6C); AT_OFFSET(FileSystem, tellsPolicy, 0x78); AT_OFFSET(FileSystem, logsBefore, 0x7C); AT_OFFSET(FileSystem, policy, 0x88); AT_OFFSET(FileSystem, whenMissing, 0x90); AT_OFFSET(FileSystem, aliases, 0x94); static_assert(sizeof(FileSystem) == 0xA0);
inline FileSystem* theFileSystem() { return owners::fileSystem<Ref<FileSystem>>().get(); }
}  // namespace files
template <> struct game::Element<files::NamePair> {
    static void begin(files::NamePair& pair) { pair.name.construct(); pair.meaning.construct(); }
    static void copy(files::NamePair& to, const files::NamePair& from) { to.name.construct(from.name); to.meaning.construct(from.meaning); }
    static void end(files::NamePair& pair) { pair.meaning.destroy(); pair.name.destroy(); }
};
template <> struct game::Element<files::SearchGroup> {
    static void copy(files::SearchGroup& to, const files::SearchGroup& from) {
        to.name.construct(from.name);
        to.endings.construct();
        for (const String& ending : from.endings) to.endings.append(ending);
        to.folders.construct();
        for (const String& folder : from.folders) to.folders.append(folder);
    }
    static void end(files::SearchGroup& group) { group.folders.destroy(); group.endings.destroy(); group.name.destroy(); }
};
