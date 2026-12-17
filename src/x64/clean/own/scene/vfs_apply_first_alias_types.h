#pragma once
#include "../auto/auto_support.h"

namespace game::scene_vfs_apply_first_alias {
#pragma pack(push, 1)
struct Alias {
    String name;
    String meaning;
};
struct VFS {
    u8 unknown_0[0x94];
    Ref<Alias> aliases;
    s32 aliasCount;
};
#pragma pack(pop)
}
