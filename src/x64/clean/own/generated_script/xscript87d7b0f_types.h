// xscript87d7b0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript87d7b0f {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct GlobalConfig;
struct LuaStateOwner;
struct SizedStoragePool;
struct Object_10;

struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct GlobalConfig {
    u8 unknown_0[0x4];
    float lookSensitivity;
    float field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    Object_2 field_1C;
    Object_3 field_2C;
    Object_4 field_3C;
    u32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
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
    Ref<SizedStoragePool> limboTexts;
    s32 field_AC;
    Ref<SizedStoragePool> sizedStoragePool_B0;
    s32 field_B4;
    Ref<SizedStoragePool> sizedStoragePool_B8;
    s32 field_BC;
    Ref<SizedStoragePool> sizedStoragePool_C0;
    s32 field_C4;
    Ref<SizedStoragePool> sizedStoragePool_C8;
    s32 field_CC;
    Ref<SizedStoragePool> sizedStoragePool_D0;
    s32 field_D4;
    Ref<SizedStoragePool> sizedStoragePool_D8;
    s32 field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    s32 field_134;
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    s32 field_168;
    s32 field_16C;
    s32 field_170;
    s32 field_174;
    s32 field_178;
    s32 field_17C;
    s32 field_180;
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    s32 field_194;
    s32 field_198;
    s32 field_19C;
    s32 field_1A0;
    s32 field_1A4;
    Object_5 field_1A8;
    u8 unknown_1BC[0x4C];
    Object_6 field_208;
    u8 unknown_21C[0x9C];
    float field_2B8;
    float field_2BC;
    u8 unknown_2C0[0x1C];
    float field_2DC;
    float field_2E0;
    float field_2E4;
};
static_assert(sizeof(GlobalConfig) == 0x2E8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct SizedStoragePool {
    u8 config[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
