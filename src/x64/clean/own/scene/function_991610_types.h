#pragma once
#include "../auto/auto_support.h"

namespace game::scene_function_991610 {
#pragma pack(push, 1)
struct Facet {
    u8 unknown_0[0x4];
    u32 users;
};
struct Locale {
    Ref<Facet> all;
};
struct Lock {
    u32 kind;
};
#pragma pack(pop)
}
