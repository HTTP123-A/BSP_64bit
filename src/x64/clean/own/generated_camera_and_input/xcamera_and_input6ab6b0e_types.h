// xcamera_and_input6ab6b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input6ab6b0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct LuaStateOwner;
struct InputSettings;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct LuaObject;
struct LuaObjectVector;
struct LuaReader;
struct CommandBuilding;
struct VehicleCameraLimits;
struct MovCam;
struct CameraModifier;
struct OrbitInputModifier;
struct GameCameraModifier;
struct Object_23;
struct Object_24;
struct Object_25;
struct Camera;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct InputSettings {
    s32 scripts;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    Object_2 field_8;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Object_3 field_24;
    u8 unknown_30[0x4];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x4];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    Object_4 field_54;
    Object_5 field_60;
    Object_6 field_6C;
    LuaStateOwner field_78;
};
static_assert(sizeof(InputSettings) == 0x7C);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0x8D];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_8) == 0x9C);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x1D];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_11) == 0x24);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x8D];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_12) == 0x9C);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    s32 vtable;
    LuaObjectVector field_4;
    u8 unknown_8[0xC];
    LuaObject field_14;
    LuaObject field_28;
};
static_assert(sizeof(LuaReader) == 0x3C);
struct CommandBuilding {
    u8 unknown_0[0x758];
    u32 field_758;
};
static_assert(sizeof(CommandBuilding) == 0x75C);
struct VehicleCameraLimits {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(VehicleCameraLimits) == 0x10);
struct MovCam {
    float heading;
    float submode388;
    float pitch;
    float lookTarget390;
    u8 unknown_10[0x1AC];
    Ref<Camera> camera_1BC;
    u8 unknown_1C0[0x2A0];
    float field_460;
    u8 unknown_464[0x90];
    float field_4F4;
};
static_assert(sizeof(MovCam) == 0x4F8);
struct CameraModifier {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(CameraModifier) == 0x8);
struct OrbitInputModifier {
    s32 owner4;
    s32 yaw8;
    float yawRateC;
    float pitch10;
    float pitchRate14;
    float distance18;
    float distanceRate1c;
    float lastTime20;
    float deckIndex24;
    s32 deckCount28;
    s32 field_28;
};
static_assert(sizeof(OrbitInputModifier) == 0x2C);
struct GameCameraModifier {
    u8 unknown_0[0x8];
    s32 lastTimeC;
};
static_assert(sizeof(GameCameraModifier) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x34];
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_25) == 0x3C);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
#pragma pack(pop)
}
