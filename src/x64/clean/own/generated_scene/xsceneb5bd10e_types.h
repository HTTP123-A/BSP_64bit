// xsceneb5bd10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb5bd10e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct SizedStoragePool;
struct Vtable_D62B64;
struct Vector3f;
struct Matrix;
struct SkinBinding;
struct Object_9;
struct ModelBase;
struct AnimTrack;
struct Object_12;
struct Object_13;
struct Object_14;

struct Object_1 {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 items_0[32];
};
static_assert(sizeof(Object_2) == 0x20);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Vtable_D62B64 {
    s32 actualManagerPublication01090aa0;
};
static_assert(sizeof(Vtable_D62B64) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    Vector3f up;
    float w1;
    Vector3f forward;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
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
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
};
static_assert(sizeof(Matrix) == 0xC0);
struct SkinBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SkinBinding) == 0x4);
struct Object_9 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_9) == 0x54);
struct ModelBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ModelBase) == 0x4);
struct AnimTrack {
    float before;
};
static_assert(sizeof(AnimTrack) == 0x4);
struct Object_12 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x10];
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_12) == 0x28);
struct Object_13 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
#pragma pack(pop)
}
