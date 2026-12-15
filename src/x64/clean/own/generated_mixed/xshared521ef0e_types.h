// xshared521ef0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared521ef0e {
#pragma pack(push, 1)
struct WordArray;
struct BSP;
struct Matrix;
struct Object_4;
struct SessionMessage;
struct Object_6;
struct Object_7;
struct FreeCameraEffectRecord;
struct RefCountedPointerArray;
struct Object_10;

struct WordArray {
    Ref<u16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(WordArray) == 0xC);
struct BSP {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 particles;
    u8 unknown_10[0xDC];
    s32 field_EC;
};
static_assert(sizeof(BSP) == 0xF0);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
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
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x24];
    s32 field_28;
    s32 position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_6) == 0x28);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_4;
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct FreeCameraEffectRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FreeCameraEffectRecord) == 0x4);
struct RefCountedPointerArray {
    Ref<Ref<Object_10>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RefCountedPointerArray) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
