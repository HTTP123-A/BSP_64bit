#pragma once
#include "../auto/auto_support.h"

namespace game::menu_movie_camera_keyframe_begin {
#pragma pack(push, 1)
struct MovieCameraKeyframe;
struct Object_2;
struct Object_3;
struct Object_4;

struct MovieCameraKeyframe {
    u8 unknown_0[0x4];
    Ref<Object_2> idDa;
    u8 unknown_8[0x1C];
    u8 field_24;
    u8 unknown_25[0x3];
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 unknown_30[0x4];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0xC];
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    u8 unknown_70[0x50];
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    u8 unknown_D4[0x4];
    u8 field_D8;
    u8 unknown_D9[0xB];
    Ref<Object_4> field_E4;
    u8 unknown_E8[0x10];
    s32 field_F8;
};
static_assert(sizeof(MovieCameraKeyframe) == 0xFC);
struct Object_2 {
    u8 unknown_0[0x74];
    Ref<Object_3> field_74;
};
static_assert(sizeof(Object_2) == 0x78);
struct Object_3 {
    u8 unknown_0[0x410];
    float field_410;
    u8 unknown_414[0x124];
    float field_538;
    float field_53C;
    float field_540;
    u8 unknown_544[0x4];
    float field_548;
    float field_54C;
    float field_550;
    u8 unknown_554[0x4];
    float field_558;
    float field_55C;
    float field_560;
};
static_assert(sizeof(Object_3) == 0x564);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
