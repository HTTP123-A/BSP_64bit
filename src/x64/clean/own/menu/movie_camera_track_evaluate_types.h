#pragma once
#include "../auto/auto_support.h"

namespace game::menu_movie_camera_track_evaluate {
#pragma pack(push, 1)
struct Matrix;
struct Object_3;
struct MovieCameraTrack;
struct Object_4;
struct Vector2f;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct MovieCameraKeyframe;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MovieCameraTrack {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Matrix field_1C;
    u8 unknown_20[0x3C];
    u8 field_5C;
    u8 unknown_5D[0x3];
    float field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    Object_3 field_68;
    u8 unknown_70[0x4];
    Ref<Object_10> field_74;
    float field_78;
    Ref<MovieCameraKeyframe> movieCameraKeyframe_7C;
    s32 field_80;
};
static_assert(sizeof(MovieCameraTrack) == 0x84);
struct Object_4 {
    u8 items_0[4];
    Ref<Object_11> field_4;
    Ref<MovieCameraTrack> movieCameraTrack_8;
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
};
static_assert(sizeof(Object_4) == 0x4C);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u8 items_C[1];
    u8 unknown_D[0x3];
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    float items_0[1];
    float items_4[1];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float items_0[1];
    float items_4[1];
    u8 unknown_8[0x10];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct Object_10 {
    u8 unknown_0[0x3B0];
    float field_3B0;
};
static_assert(sizeof(Object_10) == 0x3B4);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<MovieCameraKeyframe> movieCameraKeyframe_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct MovieCameraKeyframe {
    u8 unknown_0[0x27];
    u8 field_27;
    u8 unknown_28[0x24];
    Vec3 field_4C;
    u8 unknown_58[0x18];
    Vec3 field_70;
    u32 field_7C;
    u8 unknown_80[0x3C];
    u8 field_BC;
    u8 unknown_BD[0xB];
    float field_C8;
    u8 unknown_CC[0x4];
    float field_D0;
    u8 unknown_D4[0x8];
    u8 field_DC;
    u8 unknown_DD[0x13];
    float field_F0;
    float field_F4;
    s32 field_F8;
};
static_assert(sizeof(MovieCameraKeyframe) == 0xFC);
#pragma pack(pop)
}
