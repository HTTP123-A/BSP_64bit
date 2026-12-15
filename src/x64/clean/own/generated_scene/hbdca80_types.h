#pragma once
#include "../auto/auto_support.h"

namespace game::hbdca80 {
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
