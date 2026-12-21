// xmenu5a18e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5a18e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct MessageResourceReference;
struct Object_6;
struct HudMinimapScreen;
struct MissionTree;
struct StringVector;
struct Game;
struct Object_12;
struct FrontEndManager;
struct InputManager;
struct HudMovieScreen;
struct VehicleCameraLimits;
struct VehicleCameraArray;
struct HudEngineMovieScreen;
struct HudMovieCameraDebugScreen;
struct BriefingScreen;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_4) == 0x14);
struct MessageResourceReference {
    Ref<Object_6> field_0;
};
static_assert(sizeof(MessageResourceReference) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct HudMinimapScreen {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(HudMinimapScreen) == 0x20);
struct MissionTree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionTree) == 0x4);
struct StringVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(StringVector) == 0x1C);
struct Game {
    u8 unknown_0[0x6AC];
    s32 difficulty;
    s32 field_6B0;
    u8 unknown_6B4[0x4];
    String field_6B8;
};
static_assert(sizeof(Game) == 0x6C0);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x5C];
    u32 field_64;
};
static_assert(sizeof(Object_12) == 0x68);
struct FrontEndManager {
    u8 unknown_0[0x64];
    Ref<BriefingScreen> briefingScreen_64;
};
static_assert(sizeof(FrontEndManager) == 0x68);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct HudMovieScreen {
    s32 vtable;
    u8 unknown_4[0x2C];
    u32 camera;
};
static_assert(sizeof(HudMovieScreen) == 0x34);
struct VehicleCameraLimits { float left, right, low, high; };
static_assert(sizeof(VehicleCameraLimits) == 16);
struct VehicleCameraArray {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x40];
    VehicleCameraLimits field_48;
};
static_assert(sizeof(VehicleCameraArray) == 88);
struct HudEngineMovieScreen {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(HudEngineMovieScreen) == 0x1C);
struct HudMovieCameraDebugScreen {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(HudMovieCameraDebugScreen) == 0x20);
struct BriefingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BriefingScreen) == 0x4);
#pragma pack(pop)
}
