#pragma once
#include "../auto/auto_support.h"

namespace game::h6addc0 {
#pragma pack(push, 1)
struct LuaObject;

struct LuaObject {
    s32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
#pragma pack(pop)
}
