// file_store.h - files that the game keeps in memory under their name: pictures and films of the menu that are loaded once and opened often, and what a download brings.
// To the file system the store is one more place where files are (own/files/... mounts); names are compared without capitals.
#pragma once
#include "own/files/streams.h"

namespace files {
struct KeptFile { String name; StreamRef content; };                      // content: a stream in memory
struct AwaitedFile { String name; u32 whenReady; };                       // a file that is on its way; whenReady(name, result) is called when it is here
static_assert(sizeof(KeptFile) == 0xC && sizeof(AwaitedFile) == 0xC);

struct FileStore {
    u32 table;
    GAP(04, 14);                                                          // what every place of files has
    Tree<KeptFile> files;                                                 // sorted by name
    Tree<AwaitedFile> awaited;
};
AT_OFFSET(FileStore, files, 0x14); AT_OFFSET(FileStore, awaited, 0x20); static_assert(sizeof(FileStore) == 0x2C);

struct FileStoreFactory { u32 table, tableOfLifetime; Ref<FileStore> store; };                                                 // makes the store at its first use; it lives until the game ends

struct FileDate { s32 words[5]; };                                        // of a file: 0 = there is none; -1 = in the store, newer than any of the disk
}  // namespace files
