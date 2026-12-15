// xcamera_and_input5cb9f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input5cb9f0e {
#pragma pack(push, 1)
struct MovCam;
struct VehicleCameraRow;
struct VehicleCameraArray;
struct Object_5;
struct SizedStoragePool;
struct InputManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Game;
struct FrontEndManager;

struct MovCam {
    u8 unknown_0[0x4];
    u8 submode388;
    u8 unknown_5[0x2B];
    Ref<MovCam> movCam_30;
    float viktorAngles488;
    float field_38;
    u8 unknown_3C[0x8];
    float field_44;
    u8 unknown_48[0x4];
    float field_4C;
    float field_50;
};
static_assert(sizeof(MovCam) == 0x54);
struct VehicleCameraRow {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x3C];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 field_58;
    u8 unknown_59[0x3];
};
static_assert(sizeof(VehicleCameraRow) == 0x5C);
struct VehicleCameraArray {
    Ref<Object_5> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(VehicleCameraArray) == 0xC);
struct Object_5 {
    u8 items_0[92];
};
static_assert(sizeof(Object_5) == 0x5C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Object_11> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
#pragma pack(pop)
}
