// xmenu458050e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu458050e {
#pragma pack(push, 1)
struct MovieRecord38;
struct Object_3;
struct Length_error_std;
struct MovieTrack;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct ShakeList;
struct ShakeChannel;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct MovieNamedList;
struct Object_21;
struct MovieTimedFlag;
struct MovieEntityTrack;
struct Object_23;
struct MovieAction;
struct Object_26;
struct Object_27;
struct MovieCameraTrack;
struct Object_28;
struct EntityTrack;

struct MovieRecord38 {
    float field_0;
    String field_4;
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
    s32 field_34;
};
static_assert(sizeof(MovieRecord38) == 0x38);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x8];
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
    s32 field_34;
};
static_assert(sizeof(Object_3) == 0x38);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct MovieTrack {
    u8 unknown_0[0x108];
    Length_error_std actions;
    u8 unknown_110[0xC];
    Ref<Object_28> entity;
    u8 unknown_120[0x2C];
    s32 mode;
    float glideDuration;
    Ref<EntityTrack> parent;
    float start;
    u8 unknown_15C[0x8];
    float field_164;
    float field_168;
    float field_16C;
    u8 unknown_170[0x4];
    float field_174;
    float field_178;
    float field_17C;
    float field_180;
    float field_184;
    float field_188;
    u8 unknown_18C[0x4];
    float end;
    u8 unknown_194[0x8];
    float field_19C;
    float field_1A0;
    float field_1A4;
    u8 unknown_1A8[0x4];
    float field_1AC;
    float field_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    float field_1C0;
    u8 unknown_1C4[0x4];
    float parentOffset;
    float field_1CC;
    float field_1D0;
};
static_assert(sizeof(MovieTrack) == 0x1D4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    float field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_11> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_9> field_0;
    Ref<Ref<Object_11>> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct ShakeList {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(ShakeList) == 0xC);
struct ShakeChannel {
    float values00;
};
static_assert(sizeof(ShakeChannel) == 0x4);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_16> field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_16>> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct MovieNamedList {
    u8 unknown_0[0x4];
    s32 head;
    s32 size;
};
static_assert(sizeof(MovieNamedList) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct MovieTimedFlag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieTimedFlag) == 0x4);
struct MovieEntityTrack {
    s32 field_0;
    u8 unknown_4[0x8];
    Object_19 field_C;
    u8 unknown_1C[0xD8];
    MovieNamedList field_F4;
    s32 field_100;
    s32 field_104;
    Object_21 field_108;
    Ref<Object_21> field_114;
    Ref<Object_23> field_118;
    u8 unknown_11C[0x4];
    String field_120;
    u8 unknown_128[0x18];
    Ref<Object_21> field_140;
    Ref<Object_23> field_144;
    float field_148;
    s32 field_14C;
    u8 unknown_150[0x8];
    MovieTimedFlag field_158;
    String field_15C;
    u8 unknown_164[0x2C];
    MovieTimedFlag field_190;
    String field_194;
};
static_assert(sizeof(MovieEntityTrack) == 0x19C);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<MovieAction> movieAction_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct MovieAction {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieAction) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct MovieCameraTrack {
    s32 field_0;
    u8 unknown_4[0x1D0];
    s32 field_1D4;
    u8 unknown_1D8[0x4];
    Object_26 field_1DC;
    Object_27 field_1E8;
};
static_assert(sizeof(MovieCameraTrack) == 0x1F4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct EntityTrack {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityTrack) == 0x4);
#pragma pack(pop)
}
