#pragma once
#include "../auto/auto_support.h"

namespace game::h6b89f0 {
#pragma pack(push, 1)
struct LuaMachine;
struct LuaVariantVectorHolder;

struct LuaMachine {
    u8 unknown_0[0x4];
    s32 state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct LuaVariantVectorHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaVariantVectorHolder) == 0x4);
#pragma pack(pop)
}
