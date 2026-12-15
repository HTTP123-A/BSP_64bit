#pragma once
#include "../auto/auto_support.h"

namespace game::hae6840 {
#pragma pack(push, 1)
struct FoliageTypeRecord;
struct Object_3;

struct FoliageTypeRecord {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    String field_C;
    String field_14;
    String field_1C;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(FoliageTypeRecord) == 0x30);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    String field_C;
    String field_14;
    String field_1C;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
#pragma pack(pop)
}
