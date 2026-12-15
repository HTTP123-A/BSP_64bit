#pragma once
#include "../auto/auto_support.h"

namespace game::h70bc50 {
#pragma pack(push, 1)
struct FlagParams;
struct Object_3;

struct FlagParams {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(FlagParams) == 0x14);
struct Object_3 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
#pragma pack(pop)
}
