#pragma once
#include "../auto/auto_support.h"

namespace game::ai_unit_instance_retire_ai_sub_nodes {
#pragma pack(push, 1)
struct Object {
    u32 table;
};
static_assert(sizeof(Object) == 0x4);
struct UnitInstance {
    u8 unknown_0[0x520];
    u8 hasAi;
    u8 unknown_521[0x1BB];
    Ref<Object> helper;
    u8 unknown_6E0[0x714];
    Ref<Object> ai;
};
static_assert(sizeof(UnitInstance) == 0xDF8);
#pragma pack(pop)
}
