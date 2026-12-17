// by hand: fix_network, 15.12.2026; the judge: proven
#include "file_store_contains_file_calls.h"

namespace game::scene_file_store_contains_file {
namespace {
// BE5C00
bool FileStore_ContainsFile(FileStore* self, s32 arg1) {
    auto* fileStore = advance(self, 20);
    Object_2 local{};
    exe::FileStore_FindNativeName(fileStore, &local, arg1);
    const s32 value_4 = fileStore->field_4;
    return local.field_4 != value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::FileStore_ContainsFile), "scene_file_store_contains_file", "FileStore_ContainsFile", GAME_MEMBER(FileStore_ContainsFile)},
};
const bool installed = install(rows);
}  // namespace
}
