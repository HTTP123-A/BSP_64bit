// xships92ca60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships92ca60e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct UnitMessage;
struct Object_8;
struct Object_9;
struct Object_10;
struct Vector3f;
struct Object_12;
struct UnitController;
struct Object_14;
struct Object;
struct Object_16;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct UnitMessage {
    s32 table;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(UnitMessage) == 0x24);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_12) == 0x2C);
struct UnitController {
    u8 unknown_0[0x2C];
    Ref<Object> object_2C;
    u8 unknown_30[0x10];
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    s32 target;
    float field_54;
    float field_58;
    float field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(UnitController) == 0x64);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct Object {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object) == 0x4);
struct Object_16 {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    u8 unknown_28[0x4];
    float field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
#pragma pack(pop)
}
