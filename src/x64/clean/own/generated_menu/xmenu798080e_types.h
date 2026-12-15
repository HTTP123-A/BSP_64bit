// xmenu798080e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu798080e {
#pragma pack(push, 1)
struct Object_2;
struct MovieCameraTrack;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct HudMovieCamera;
struct Object_9;
struct SizedStoragePool;
struct ObserverLink;
struct MovieCameraKeyframe;
struct Observer;
struct Object_15;
struct Object_16;
struct Object_17;
struct MovieKeyframe;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct Object_2 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x2];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MovieCameraTrack {
    s32 field_0;
    u8 unknown_4[0x60];
    u8 field_64;
    u8 unknown_65[0x3];
    Object_2 field_68;
    s32 field_74;
};
static_assert(sizeof(MovieCameraTrack) == 0x78);
struct Object_3 {
    u8 unknown_0[0xDA];
    u16 field_DA;
    u8 unknown_DC[0x14];
    float field_F0;
};
static_assert(sizeof(Object_3) == 0xF4);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Ref<Object_4>> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0xDA];
    u16 field_DA;
    u8 unknown_DC[0x14];
    float field_F0;
};
static_assert(sizeof(Object_5) == 0xF4);
struct Object_6 {
    u8 unknown_0[0x3C0];
    s32 field_3C0;
};
static_assert(sizeof(Object_6) == 0x3C4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct HudMovieCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0xAD];
    u8 field_221;
    u8 unknown_222[0x32];
    s32 items_254[20];
    MovieCameraTrack field_2A4;
    u8 unknown_31C[0xC];
    MovieCameraTrack field_328;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    float field_3AC;
    float field_3B0;
    float field_3B4;
    u8 unknown_3B8[0x8];
    s32 field_3C0;
    u8 unknown_3C4[0x40];
    s32 field_404;
    u8 unknown_408[0x8];
    float field_410;
    s32 field_414;
    u8 unknown_418[0x60];
    u8 field_478;
    u8 unknown_479[0x3];
    Object_8 field_47C;
    Ref<HudMovieCamera> hudMovieCamera_488;
    float field_48C;
    u8 unknown_490[0x4];
    s32 field_494;
    MovieCameraTrack field_498;
    float field_510;
    Ref<Object_9> field_514;
    s32 field_518;
    float field_51C;
    float field_520;
    float field_524;
    u8 unknown_528[0x40];
    u8 field_568;
    u8 unknown_569[0x3];
};
static_assert(sizeof(HudMovieCamera) == 0x56C);
struct Object_9 {
    u8 unknown_0[0xDA];
    u16 field_DA;
};
static_assert(sizeof(Object_9) == 0xDC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ObserverLink {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> object;
};
static_assert(sizeof(ObserverLink) == 0x18);
struct MovieCameraKeyframe {
    s32 entity1c;
    s32 idDa;
    ObserverLink startF0;
    Ref<Object_16> field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    u8 unknown_7C[0x40];
    u8 field_BC;
    u8 unknown_BD[0x3];
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    u8 field_D8;
    u8 field_D9;
    u16 field_DA;
    u8 field_DC;
    u8 unknown_DD[0x7];
    Ref<Object_15> field_E4;
    u8 field_E8;
    u8 unknown_E9[0x3];
    Ref<Object_17> field_EC;
    float field_F0;
    float field_F4;
    s32 field_F8;
    String field_FC;
};
static_assert(sizeof(MovieCameraKeyframe) == 0x104);
struct Observer {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x371];
    Ref<Observer> observer_3D0;
};
static_assert(sizeof(Observer) == 0x3D4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x20];
    Ref<MovieCameraKeyframe> movieCameraKeyframe_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct MovieKeyframe {
    u8 unknown_0[0x1C];
    Ref<Object_20> field_1C;
    u8 unknown_20[0x5];
    u8 field_25;
    u8 unknown_26[0x9A];
    float field_C0;
    u8 unknown_C4[0x20];
    Ref<Object_19> field_E4;
};
static_assert(sizeof(MovieKeyframe) == 0xE8);
struct Object_19 {
    u8 unknown_0[0x78];
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(Object_19) == 0x7C);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x84];
    float field_84;
};
static_assert(sizeof(Object_21) == 0x88);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
#pragma pack(pop)
}
