// xoceanbb0c90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanbb0c90 {
#pragma pack(push, 1)
struct CoastMesh;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct CoastMesh {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_8> field_C;
    Ref<Object_7> field_10;
    Ref<Object_6> field_14;
    Ref<Object_5> field_18;
    Ref<Object_4> field_1C;
    Ref<Object_3> field_20;
    u8 unknown_24[0x18];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    float field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    String field_68;
    String field_70;
    String field_78;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    u8 unknown_DC[0x44];
    float field_120;
};
static_assert(sizeof(CoastMesh) == 0x124);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
