// xships977da0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships977da0e {
#pragma pack(push, 1)
struct WarningManager;
struct EntityPose;
struct Object_3;
struct Object_5;
struct Object_6;
struct MessageWarning;
struct Object_8;
struct Object_9;
struct SizedStoragePool;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct ReconSubscription;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;

struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_5> field_24;
    u8 unknown_28[0xA8];
    u8 field_D0;
    u8 unknown_D1[0x3];
};
static_assert(sizeof(WarningManager) == 0xD4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x78];
    s32 field_180;
    u8 unknown_184[0x608];
    s32 field_78C;
    u8 unknown_790[0x20];
    s32 field_7B0;
};
static_assert(sizeof(EntityPose) == 0x7B4);
struct Object_3 {
    u8 unknown_0[0x180];
    s32 field_180;
};
static_assert(sizeof(Object_3) == 0x184);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x18CC];
    Ref<Object_20> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xDC];
    Ref<Object_8> field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct MessageWarning {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MessageWarning) == 0x4);
struct Object_8 {
    u8 unknown_0[0x64];
    Ref<Object_9> field_64;
};
static_assert(sizeof(Object_8) == 0x68);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct ReconSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entity;
    Object_12 field_10;
    s32 oldLevel;
    Object_13 field_20;
    s32 newLevel;
    Object_14 field_30;
    s32 party;
    Object_15 field_40;
};
static_assert(sizeof(ReconSubscription) == 0x4C);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_20) == 0x2C);
#pragma pack(pop)
}
