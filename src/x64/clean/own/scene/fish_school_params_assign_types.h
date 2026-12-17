#pragma once
#include "../auto/auto_support.h"

namespace game::scene_fish_school_params_assign {
#pragma pack(push, 1)
struct FishSchoolParams;
struct Object_3;

struct FishSchoolParams {
    s32 count00;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    String field_54;
};
static_assert(sizeof(FishSchoolParams) == 0x5C);
struct Object_3 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    String field_54;
};
static_assert(sizeof(Object_3) == 0x5C);
#pragma pack(pop)
}
