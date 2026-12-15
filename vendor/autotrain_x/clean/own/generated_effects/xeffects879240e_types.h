// xeffects879240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects879240e {
#pragma pack(push, 1)
struct DamageableClass;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct GlobalConfigEffectState;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_16;
struct PowerUpManager;
struct Object_17;
struct PowerupModifier;
struct Object_19;
struct SizedStoragePool;
struct Object_21;

struct DamageableClass {
    u8 unknown_0[0x4];
    Ref<Object_2> refCount;
    Ref<Object_2> ownerRows;
    Ref<Object_5> field_C;
    u32 field_10;
};
static_assert(sizeof(DamageableClass) == 0x14);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    float field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 items_0[16];
    u32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_8> field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    Ref<Object_12> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct GlobalConfigEffectState {
    Ref<Object_11> items_0[3];
    Object_10 field_C;
    u8 unknown_14[0x4];
    float field_18;
};
static_assert(sizeof(GlobalConfigEffectState) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    u8 unknown_8[0x4];
};
static_assert(sizeof(Object_16) == 0xC);
struct PowerUpManager {
    u8 unknown_0[0x80];
    Object_16 items_80[1];
};
static_assert(sizeof(PowerUpManager) == 0x8C);
struct Object_17 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x1C];
    s32 field_38;
};
static_assert(sizeof(Object_17) == 0x3C);
struct PowerupModifier {
    s32 item;
    u8 unknown_4[0x1C];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(PowerupModifier) == 0x28);
struct Object_19 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_19) == 0x1FE8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_21 {
    Ref<Object_21> field_0;
    s32 field_4;
    PowerupModifier field_8;
};
static_assert(sizeof(Object_21) == 0x30);
#pragma pack(pop)
}
