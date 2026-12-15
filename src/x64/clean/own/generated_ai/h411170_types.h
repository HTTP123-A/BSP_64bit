#pragma once
#include "../auto/auto_support.h"

namespace game::h411170 {
#pragma pack(push, 1)
struct BotStateRegistry;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct StateEntry {
    u32 key;
    Ref<Object_5> state;
};
static_assert(sizeof(StateEntry) == 0x8);
struct BotStateRegistry {
    u8 unknown_0[0x8];
    Ref<StateEntry> states;
};
static_assert(sizeof(BotStateRegistry) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
