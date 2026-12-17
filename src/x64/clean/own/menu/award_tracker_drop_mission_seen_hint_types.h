#pragma once
#include "../auto/auto_support.h"

namespace game::menu_award_tracker_drop_mission_seen_hint {
#pragma pack(push, 1)
struct Length_error_std;
struct AwardTracker;
struct Object_3;
struct Object_5;
struct SizedStoragePool;
struct Object_7;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct AwardTracker {
    u8 unknown_0[0x48];
    Length_error_std field_48;
};
static_assert(sizeof(AwardTracker) == 0x54);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_7> field_4;
    String field_8;
};
static_assert(sizeof(Object_5) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_7>> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
