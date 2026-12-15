// xmenu7a0770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu7a0770e {
#pragma pack(push, 1)
struct Length_error_std;
struct MovieCameraTrack;
struct Object_4;
struct MovieCameraKeyframe;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Matrix;
struct HudMovieCamera;
struct Observer;
struct MovieKeyframe;
struct Object_13;
struct BitCursor;
struct Object_15;
struct Object_16;
struct Object_17;
struct OrbitInputModifier;
struct GoAroundModifier;
struct Session;
struct Object_20;
struct LuaObject;
struct Object_24;
struct MovieCamLookat;
struct Difficulty;
struct AwardTracker;
struct RenderAliasList;
struct Object_29;
struct Object_30;
struct Object_31;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct MovieCameraTrack {
    u8 unknown_0[0x68];
    Length_error_std field_68;
    u32 field_70;
    Ref<Object_5> field_74;
};
static_assert(sizeof(MovieCameraTrack) == 0x78);
struct Object_4 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct MovieCameraKeyframe {
    u8 unknown_0[0x8];
    Object_4 startF0;
    Ref<MovieCameraKeyframe> movieCameraKeyframe_20;
    u8 field_24;
    u8 unknown_25[0x3];
    u8 field_28;
    u8 unknown_29[0xAF];
    u8 field_D8;
    u8 unknown_D9[0x1];
    u16 field_DA;
    u8 unknown_DC[0x8];
    Ref<Object_24> field_E4;
    u8 unknown_E8[0x8];
    float field_F0;
    float field_F4;
    s32 field_F8;
    u8 unknown_FC[0x318];
    MovieCameraTrack field_414;
    u8 unknown_48C[0xC];
    MovieCameraTrack field_498;
};
static_assert(sizeof(MovieCameraKeyframe) == 0x510);
struct Object_5 {
    u8 unknown_0[0x3B0];
    float field_3B0;
};
static_assert(sizeof(Object_5) == 0x3B4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_7>> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0xF0];
    float field_F0;
};
static_assert(sizeof(Object_8) == 0xF4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct HudMovieCamera {
    u8 unknown_0[0x3C0];
    u16 field_3C0;
    u8 unknown_3C2[0x52];
    MovieCameraTrack field_414;
    u8 unknown_48C[0xC];
    MovieCameraTrack field_498;
    u8 unknown_510[0x18];
    Matrix field_528;
};
static_assert(sizeof(HudMovieCamera) == 0x52C);
struct Observer {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x69];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
struct MovieKeyframe {
    u8 unknown_0[0x8];
    Object_4 thenNone30;
    u8 unknown_20[0x4];
    u8 eval4c;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 up58;
    u8 unknown_31[0x3];
    Vec3 field_34;
    u8 unknown_40[0x18];
    Vec3 zoomC4;
    u8 unknown_64[0x60];
    u32 field_C4;
    u8 unknown_C8[0x4];
    u32 field_CC;
    u8 unknown_D0[0x4];
    u32 field_D4;
    u8 field_D8;
    u8 field_D9;
    u8 unknown_DA[0x2];
    u8 field_DC;
    u8 unknown_DD[0x13];
    u32 field_F0;
    u32 field_F4;
};
static_assert(sizeof(MovieKeyframe) == 0xF8);
struct Object_13 {
    u16 field_0;
    u8 unknown_2[0x2];
    s32 field_4;
    Ref<GoAroundModifier> goAroundModifier_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct OrbitInputModifier {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OrbitInputModifier) == 0x4);
struct GoAroundModifier {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GoAroundModifier) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_20 {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_20) == 0x1FE8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct MovieCamLookat {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(MovieCamLookat) == 0x5C);
struct Difficulty {
    Ref<u8> field_0;
    s32 field_4;
};
static_assert(sizeof(Difficulty) == 0x8);
struct AwardTracker {
    u8 unknown_0[0x8];
    Length_error_std blockCount;
    u8 unknown_10[0x90];
    u32 field_A0;
    s32 field_A4;
};
static_assert(sizeof(AwardTracker) == 0xA8);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(RenderAliasList) == 0x8);
struct Object_29 {
    Ref<Object_29> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    Ref<RenderAliasList> renderAliasList_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
#pragma pack(pop)
}
