#pragma once
#include "../auto/auto_support.h"

namespace game::scene_score_map_sum_campaign_best_scores {
#pragma pack(push, 1)
struct ScoreMap;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;

struct ScoreMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScoreMap) == 0x4);
struct Object_3 {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x27C];
    s32 field_27C;
};
static_assert(sizeof(Object_6) == 0x280);
struct Object_7 {
    u8 unknown_0[0x278];
    s32 field_278;
};
static_assert(sizeof(Object_7) == 0x27C);
struct Object_8 {
    u8 unknown_0[0x280];
    s32 field_280;
};
static_assert(sizeof(Object_8) == 0x284);
#pragma pack(pop)
}
