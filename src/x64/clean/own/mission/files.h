// files.h - files and folders of the saves. All calls go through the import table of the game, so paths are treated like those of the game itself.
#pragma once
#include <functional>
#include "mission_game.h"
#include <string>

namespace mission::files {
bool exists(const std::string& path);
// data = memory from game::allocate; nothing when the file cannot be read
struct Content { void* data = nullptr; u32 size = 0; bool isMeasured = false; };                          // isMeasured: the size is known, also when reading failed
Content read(const std::string& path);
bool write(const std::string& path, const void* data, u32 size);          // a new file or instead of the old one
void erase(const std::string& path);
bool touch(const std::string& path);                                      // makes an empty file; its time is now
u64 timeOf(const std::string& path);                                      // 0 = no such file
void makeFolder(const std::string& path);
void eraseFolder(const std::string& path);                                // an empty one
bool hasRoom(const char* folder, u64 bytes);
std::string documents();                                                  // the folder of the user
u32 eachName(const char* pattern, const std::function<void(const char*)>& visit);   // returns the open search (~0u when nothing was found)
void closeSearch(u32 search);
}  // namespace mission::files
