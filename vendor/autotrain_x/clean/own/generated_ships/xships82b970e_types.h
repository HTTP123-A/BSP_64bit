// xships82b970e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82b970e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct Object_3;
struct Object_4;
struct MSVC;
struct Vec3Vector;
struct GameResource;
struct ShipClass;
struct Object_9;
struct Object_11;
struct Object_10;
struct PartShape;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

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
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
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
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct Vec3Vector {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    s32 field_C;
    float field_10;
    Ref<ShipClass> shipClass_14;
    MSVC field_18;
    u32 field_1C;
    u32 field_20;
    s32 field_24;
    MSVC field_28;
    u32 field_2C;
    u32 field_30;
    s32 field_34;
    float field_38;
    float field_3C;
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
};
static_assert(sizeof(Vec3Vector) == 0x8C);
struct GameResource {
    u8 unknown_0[0x4];
    s32 context;
    Ref<Object_17> field_8;
    s32 field_C;
};
static_assert(sizeof(GameResource) == 0x10);
struct ShipClass {
    u8 unknown_0[0x50];
    Ref<Object_10> damageToDeath;
    u8 unknown_54[0x4C];
    float length;
    float field_A4;
    u8 unknown_A8[0x8];
    float field_B0;
    u8 unknown_B4[0x474];
    MSVC field_528;
    u8 unknown_52C[0x190];
    GameResource field_6BC;
    u8 unknown_6CC[0x54];
    s32 field_720;
};
static_assert(sizeof(ShipClass) == 0x724);
struct Object_9 {
    s32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 unknown_0[0x10];
    Ref<Ref<PartShape>> field_10;
    s32 field_14;
    u8 unknown_18[0x3C];
    Object_11 field_54;
    Ref<Object_16> field_5C;
};
static_assert(sizeof(Object_10) == 0x60);
struct PartShape {
    s32 field_0;
};
static_assert(sizeof(PartShape) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
#pragma pack(pop)
}
