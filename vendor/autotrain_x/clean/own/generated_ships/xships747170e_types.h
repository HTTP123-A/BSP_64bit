// xships747170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships747170e {
#pragma pack(push, 1)
struct LandFort;
struct Object_2;
struct PointEffect;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct CharacterString;
struct Logic_error_std;

struct LandFort {
    u8 unknown_0[0x48];
    Ref<Object_10> field_48;
    u8 unknown_4C[0x24];
    s32 field_70;
    u8 unknown_74[0x2EC];
    Ref<Object_4> field_360;
    u8 unknown_364[0x140];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_7> field_538;
    u8 unknown_53C[0x1FC];
    s32 field_738;
};
static_assert(sizeof(LandFort) == 0x73C);
struct Object_2 {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct PointEffect {
    Ref<Object_9> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_4 {
    u8 unknown_0[0xD0];
    Ref<void> items_D0[1];
    u8 unknown_D4[0x24];
    s32 field_F8;
    u8 unknown_FC[0x9C];
    Ref<Object_5> field_198;
    s32 field_19C;
};
static_assert(sizeof(Object_4) == 0x1A0);
struct Object_5 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_6) == 0x64);
struct Object_7 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x11C];
    Ref<Object_8> field_13C;
    u8 unknown_140[0x24];
    float field_164;
};
static_assert(sizeof(Object_7) == 0x168);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x44];
    Ref<Object_10> field_44;
    u8 unknown_48[0x318];
    Ref<Object_11> field_360;
};
static_assert(sizeof(Object_10) == 0x364);
struct Object_11 {
    u8 unknown_0[0x16C];
    s32 field_16C;
    s32 field_170;
};
static_assert(sizeof(Object_11) == 0x174);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
