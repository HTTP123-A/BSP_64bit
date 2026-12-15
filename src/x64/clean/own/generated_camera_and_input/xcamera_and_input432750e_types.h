// xcamera_and_input432750e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input432750e {
#pragma pack(push, 1)
struct TickRegistration;
struct Matrix;
struct CameraMover;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct WeatherFloatMap;
struct WeatherConfig;
struct SizedStoragePool;
struct BSP;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct ShakeList;
struct CameraTrack;
struct EntityPose;
struct Object_25;
struct Camera;
struct Object_27;
struct Game;
struct MissionEntity;

struct TickRegistration {
    s32 field_0;
};
static_assert(sizeof(TickRegistration) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct CameraMover {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    TickRegistration field_170;
    u8 unknown_174[0x10];
    s32 field_184;
    u8 unknown_188[0x34];
    s32 camera;
    float field_1C0;
    float field_1C4;
    float field_1C8;
    float field_1CC;
    float field_1D0;
    float field_1D4;
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
    float field_1F0;
    u8 field_1F4;
    u8 unknown_1F5[0xC3];
    Matrix field_2B8;
    u8 unknown_2BC[0x3C];
    Matrix field_2F8;
    u8 unknown_2FC[0x3C];
    s32 field_338;
    u8 field_33C;
    u8 unknown_33D[0x43];
    u8 field_380;
    u8 unknown_381[0x23];
    float field_3A4;
    u8 unknown_3A8[0x4];
    Ref<Object_6> field_3AC;
    u8 unknown_3B0[0x38];
    s32 field_3E8;
    u8 unknown_3EC[0x8];
    s32 field_3F4;
    float field_3F8;
    float field_3FC;
};
static_assert(sizeof(CameraMover) == 0x400);
struct Object_4 {
    float field_0;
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
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
    u8 unknown_0[0x78];
    float field_78;
    float field_7C;
};
static_assert(sizeof(Object_5) == 0x80);
struct Object_6 {
    u8 unknown_0[0x538];
    Ref<Object_7> field_538;
};
static_assert(sizeof(Object_6) == 0x53C);
struct Object_7 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_7) == 0xA4);
struct Object_8 {
    u8 unknown_0[0x450];
    float field_450;
};
static_assert(sizeof(Object_8) == 0x454);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeatherFloatMap) == 0x4);
struct WeatherConfig {
    u8 unknown_0[0x2C];
    String field_2C;
    u8 unknown_34[0x10];
    float field_44;
    float field_48;
    float field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    WeatherFloatMap field_5C;
    u8 unknown_60[0x8];
    WeatherFloatMap field_68;
};
static_assert(sizeof(WeatherConfig) == 0x6C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct BSP {
    u8 unknown_0[0x1D4];
    s32 field_1D4;
};
static_assert(sizeof(BSP) == 0x1D8);
struct Object_14 {
    u8 unknown_0[0x38];
    Ref<Object_25> field_38;
    u8 unknown_3C[0x1990];
    Ref<BSP> bsp_19CC;
    u8 unknown_19D0[0x504];
    Ref<Object_15> field_1ED4;
};
static_assert(sizeof(Object_14) == 0x1ED8);
struct Object_15 {
    u8 unknown_0[0x1BC];
    s32 field_1BC;
};
static_assert(sizeof(Object_15) == 0x1C0);
struct Object_16 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    s32 field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct ShakeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShakeList) == 0x4);
struct CameraTrack {
    u8 unknown_0[0x148];
    float field_148;
    u8 unknown_14C[0x88];
    Ref<Camera> camera_1D4;
    u8 unknown_1D8[0x4];
    ShakeList field_1DC;
    u8 unknown_1E0[0x8];
    ShakeList field_1E8;
};
static_assert(sizeof(CameraTrack) == 0x1EC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x58];
    s32 field_60;
};
static_assert(sizeof(Object_25) == 0x64);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Game {
    u8 unknown_0[0x19FC];
    s32 camera;
    u8 unknown_1A00[0x4D4];
    Ref<MissionEntity> missionEntity_1ED4;
    u8 unknown_1ED8[0x2EC];
    Ref<WeatherConfig> rules;
};
static_assert(sizeof(Game) == 0x21C8);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
#pragma pack(pop)
}
