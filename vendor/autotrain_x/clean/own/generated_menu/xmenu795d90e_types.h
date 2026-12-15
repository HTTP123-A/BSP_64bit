// xmenu795d90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu795d90e {
#pragma pack(push, 1)
struct Vector3f;
struct MovieCameraKeyframe;
struct Object_3;
struct EntityPose;
struct Object_5;
struct Object_6;
struct Object_8;
struct MovieCameraTrack;
struct Object_9;
struct MovieKeyframe;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;

struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct MovieCameraKeyframe {
    u8 unknown_0[0x1C];
    Ref<EntityPose> entityPose_1C;
    u8 unknown_20[0x7];
    u8 field_27;
    u8 unknown_28[0x4];
    s32 field_2C;
    u8 unknown_30[0x4];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    Vector3f field_4C;
    u8 unknown_50[0x8];
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
};
static_assert(sizeof(MovieCameraKeyframe) == 0x70);
struct Object_3 {
    u8 unknown_0[0x24];
    Vector3f field_24;
    u8 unknown_28[0x8];
    u32 field_30;
    u8 unknown_34[0x2C];
    u32 field_60;
};
static_assert(sizeof(Object_3) == 0x64);
struct EntityPose {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityPose) == 0x4);
struct Object_5 {
    u8 unknown_0[0x6C];
    Ref<Ref<Object_6>> field_6C;
};
static_assert(sizeof(Object_5) == 0x70);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct MovieCameraTrack {
    u8 unknown_0[0x68];
    Object_8 field_68;
    s32 field_70;
    Ref<Object_12> field_74;
    u8 unknown_78[0x4];
    Ref<MovieKeyframe> movieKeyframe_7C;
};
static_assert(sizeof(MovieCameraTrack) == 0x80);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<MovieKeyframe> movieKeyframe_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct MovieKeyframe {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0xBA];
    u16 field_DA;
    u8 unknown_DC[0x8];
    Ref<Object_18> field_E4;
    u8 unknown_E8[0x8];
    float field_F0;
    float field_F4;
    s32 field_F8;
};
static_assert(sizeof(MovieKeyframe) == 0xFC);
struct Object_11 {
    Ref<Object_8> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x3B0];
    float field_3B0;
};
static_assert(sizeof(Object_12) == 0x3B4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    u8 unknown_0[0x68];
    Object_14 field_68;
    s32 field_70;
};
static_assert(sizeof(Object_13) == 0x74);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0xF0];
    float field_F0;
    float field_F4;
};
static_assert(sizeof(Object_17) == 0xF8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x8];
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0xF0];
    float field_F0;
};
static_assert(sizeof(Object_21) == 0xF4);
#pragma pack(pop)
}
