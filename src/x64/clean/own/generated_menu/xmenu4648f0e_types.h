// xmenu4648f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4648f0e {
#pragma pack(push, 1)
struct Unit;
struct MovieAction;
struct Object_4;
struct Object_5;
struct Plane;
struct MovieCameraTrack;
struct EngineMovie;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Entity;
struct Object_15;
struct Object_16;
struct MovieTimedItem;
struct HudEngineMovieScreen;
struct Object_19;
struct Object_20;
struct Object_21;

struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct MovieAction {
    u8 unknown_0[0x4];
    s32 time;
    u8 unknown_8[0xC];
    Ref<Object_16> entity;
    u8 unknown_18[0x8];
    float num;
    u8 unknown_24[0x8];
    String enumText;
    s32 offsetX;
    s32 offsetZ;
    s32 offsetY;
};
static_assert(sizeof(MovieAction) == 0x40);
struct Object_4 {
    u8 unknown_0[0x1235];
    u8 field_1235;
    u8 unknown_1236[0x2];
};
static_assert(sizeof(Object_4) == 0x1238);
struct Object_5 {
    u8 unknown_0[0x62];
    u8 field_62;
    u8 unknown_63[0x1];
};
static_assert(sizeof(Object_5) == 0x64);
struct Plane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Plane) == 0x4);
struct MovieCameraTrack {
    u8 unknown_0[0x38];
    Ref<EngineMovie> engineMovie_38;
};
static_assert(sizeof(MovieCameraTrack) == 0x3C);
struct EngineMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EngineMovie) == 0x4);
struct Object_9 {
    u8 unknown_0[0x84];
    Ref<Object_10> field_84;
    u8 unknown_88[0x18];
    Ref<HudEngineMovieScreen> hudEngineMovieScreen_A0;
};
static_assert(sizeof(Object_9) == 0xA4);
struct Object_10 {
    u8 unknown_0[0x20];
    Ref<Object_19> field_20;
    u8 unknown_24[0x48];
    Ref<Object_20> field_6C;
    Ref<Object_21> field_70;
};
static_assert(sizeof(Object_10) == 0x74);
struct Object_11 {
    u8 unknown_0[0x64];
    float field_64;
};
static_assert(sizeof(Object_11) == 0x68);
struct Object_12 {
    u8 unknown_0[0x748];
    u8 field_748;
    u8 unknown_749[0x3];
};
static_assert(sizeof(Object_12) == 0x74C);
struct Object_13 {
    u8 unknown_0[0x68];
    u8 field_68;
    u8 unknown_69[0x3];
};
static_assert(sizeof(Object_13) == 0x6C);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_15 {
    u16 field_0;
    u16 field_2;
    Ref<Object_16> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_16) == 0x178);
struct MovieTimedItem {
    float field_0;
    String field_4;
};
static_assert(sizeof(MovieTimedItem) == 0xC);
struct HudEngineMovieScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudEngineMovieScreen) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
