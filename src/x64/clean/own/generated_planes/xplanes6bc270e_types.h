// xplanes6bc270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6bc270e {
#pragma pack(push, 1)
struct Object_1;
struct AirOpsSlot;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct BufferedCallbackOwner;
struct AirOpsBlock;
struct AirOps;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct AirOpsCallbackList;
struct CallbackOwner;

struct Object_1 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct AirOpsSlot {
    u8 unknown_0[0x24];
    s32 orderPlayer50;
    u8 unknown_28[0xC];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(AirOpsSlot) == 0x38);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_4) == 0x60);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct BufferedCallbackOwner {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(BufferedCallbackOwner) == 0x18);
struct AirOpsBlock {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(AirOpsBlock) == 0x18);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct AirOpsCallbackList {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Object_17 field_14;
};
static_assert(sizeof(AirOpsCallbackList) == 0x20);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
#pragma pack(pop)
}
