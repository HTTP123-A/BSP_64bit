// xscene419330_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene419330 {
#pragma pack(push, 1)
struct SizedStoragePool;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct CharacterString;
struct Logic_error_std;
struct Object_16;
struct Object_17;
struct Object_18;
struct ShipAi;
struct Object_20;
struct Math;
struct Geometry;
struct Object_24;
struct Object_23;
struct Object_26;
struct Object_25;
struct Object_27;
struct Object_28;
struct Object_29;
struct PostEffect;
struct TextureVector12;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct AnimEntity;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct GunBot;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Bad_alloc_std;
struct Exception_std;

struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_3> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_3> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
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
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    Ref<Object_17> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    Ref<Object_17> field_0;
};
static_assert(sizeof(Object_18) == 0x4);
struct ShipAi {
    u8 unknown_0[0x14];
    Ref<Object_25> deadline158;
    u8 unknown_18[0x8];
    float value164;
    float classReference168;
    u8 unknown_28[0x4D];
    u8 field_75;
    u8 unknown_76[0x12];
    s32 field_88;
    s32 valueA18;
};
static_assert(sizeof(ShipAi) == 0x90);
struct Object_20 {
    u8 unknown_0[0x14];
    Ref<Object_23> field_14;
    u8 unknown_18[0x8];
    float field_20;
    float field_24;
    u8 unknown_28[0x60];
    s32 field_88;
};
static_assert(sizeof(Object_20) == 0x8C);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Math) == 0x10);
struct Geometry {
    double field_0;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct Object_24 {
    u8 unknown_0[0x40];
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x8];
};
static_assert(sizeof(Object_24) == 0x54);
struct Object_23 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x96A];
    float field_9C8;
    float field_9CC;
    u8 unknown_9D0[0xC8];
    Object_24 items_A98[1];
    u8 unknown_AEC[0x54];
    s32 field_B40;
};
static_assert(sizeof(Object_23) == 0xB44);
struct Object_26 {
    u8 unknown_0[0x40];
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
};
static_assert(sizeof(Object_26) == 0x4C);
struct Object_25 {
    u8 unknown_0[0x9C8];
    float field_9C8;
    u8 unknown_9CC[0xCC];
    u8 items_A98[1];
    u8 unknown_A99[0xA7];
    s32 field_B40;
};
static_assert(sizeof(Object_25) == 0xB44);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_29> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct PostEffect {
    u8 unknown_0[0x8];
    Ref<Object_34> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(PostEffect) == 0x24);
struct TextureVector12 {
    Ref<Object_32> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(TextureVector12) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    float field_0;
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_37) == 0x10);
struct AnimEntity {
    u8 unknown_0[0x3C];
    Ref<Object_42> field_3C;
    u8 unknown_40[0x8];
    Ref<Object_43> field_48;
    u8 unknown_4C[0x14];
    u8 field_60;
    u8 unknown_61[0xF];
    s32 field_70;
};
static_assert(sizeof(AnimEntity) == 0x74);
struct Object_39 {
    Ref<AnimEntity> animEntity_0;
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_41) == 0x1C);
struct Object_42 {
    u8 unknown_0[0x60];
    u8 field_60;
    u8 unknown_61[0xF];
    s32 field_70;
};
static_assert(sizeof(Object_42) == 0x74);
struct Object_43 {
    u8 unknown_0[0x44];
    Ref<Object_43> field_44;
    u8 unknown_48[0x28];
    s32 field_70;
};
static_assert(sizeof(Object_43) == 0x74);
struct Object_44 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_45>> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct GunBot {
    s32 field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0x44];
    float field_64;
    s32 field_68;
};
static_assert(sizeof(GunBot) == 0x6C);
struct Object_47 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    u8 unknown_0[0x4];
    Ref<Object_50> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_49) == 0xC);
struct Object_50 {
    Ref<Object_50> field_0;
    Ref<Ref<Object_50>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_50) == 0xC);
struct Object_51 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_51) == 0xC);
struct Object_52 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
