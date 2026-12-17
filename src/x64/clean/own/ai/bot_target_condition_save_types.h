#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_target_condition_save {
#pragma pack(push, 1)
struct BotCondition;
struct BotTargetCondition;
struct EntityObserver;
struct Object_4;

struct BotCondition {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x10];
    Ref<Object_4> field_18;
};
static_assert(sizeof(BotCondition) == 0x1C);
struct BotTargetCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTargetCondition) == 0x4);
struct EntityObserver {
    u32 table;
    s32 entity14;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(EntityObserver) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
