#pragma once
#include "../auto/auto_support.h"

namespace game::script_variant_assign {
#pragma pack(push, 1)
struct MissionLuaVariant;

struct MissionLuaVariant {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MissionLuaVariant) == 0xC);
#pragma pack(pop)
}
