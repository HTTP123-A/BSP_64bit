// xeffectsafb3a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsafb3a0e {
#pragma pack(push, 1)
struct ParticleKey;
struct Object_2;
struct BSP;
struct Object_4;
struct SizedStoragePool;
struct NamedPointerList;
struct NamedPointerListArray;
struct Object_10;
struct Object_9;

struct ParticleKey {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    float field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(ParticleKey) == 0x2C);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct BSP {
    u8 unknown_0[0x10];
    Ref<BSP> capacity;
    u8 unknown_14[0x10];
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x8];
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0xC];
    float field_54;
    float field_58;
    float field_5C;
    u8 unknown_60[0x40];
    s32 field_A0;
    s32 field_A4;
    u8 unknown_A8[0xC];
    float field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(BSP) == 0x108);
struct Object_4 {
    Ref<SizedStoragePool> sizedStoragePool_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct SizedStoragePool {
    float config[1];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct NamedPointerList {
    s32 field_0;
    s32 field_4;
    Object_4 field_8;
};
static_assert(sizeof(NamedPointerList) == 0x14);
struct NamedPointerListArray {
    Ref<Object_9> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(NamedPointerListArray) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    u8 items_8[20];
};
static_assert(sizeof(Object_9) == 0x1C);
#pragma pack(pop)
}
