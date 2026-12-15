// xweapons485880_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons485880 {
#pragma pack(push, 1)
struct GunPlatform;
struct Object_2;
struct Object_3;
struct Object_4;
struct GunRecordArray;
struct GunClassBase;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_11;
struct Bad_alloc_std;
struct Exception_std;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct IntrusiveList;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct SoundSamplePointers;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct MessageTimedKey;
struct Object_38;
struct Object_39;
struct DeviceClass;

struct GunPlatform {
    u8 unknown_0[0x20];
    Ref<Object_2> field_20;
    u8 unknown_24[0x18];
    Ref<Object_4> field_3C;
    s32 field_40;
};
static_assert(sizeof(GunPlatform) == 0x44);
struct Object_2 {
    Ref<Object_2> field_0;
    u8 unknown_4[0x4];
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x6C];
    Ref<DeviceClass> deviceClass_6C;
};
static_assert(sizeof(Object_3) == 0x70);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct GunRecordArray {
    s32 field_0;
};
static_assert(sizeof(GunRecordArray) == 0x4);
struct GunClassBase {
    s32 field_0;
    u8 unknown_4[0x70];
    GunRecordArray field_74;
    u8 unknown_78[0x24];
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    u8 unknown_A8[0x14];
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    Ref<Object_7> field_C8;
};
static_assert(sizeof(GunClassBase) == 0xCC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_11 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    Ref<Object_17> field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    Ref<Object_24> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct IntrusiveList {
    s32 field_0;
    Ref<Object_26> field_4;
    Ref<Object_27> field_8;
};
static_assert(sizeof(IntrusiveList) == 0xC);
struct Object_26 {
    Ref<Object_27> field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    s32 field_0;
    Ref<Object_29> field_4;
    Ref<Object_30> field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    Ref<Object_30> field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct SoundSamplePointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSamplePointers) == 0xC);
struct Object_33 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<Object_35> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_36) == 0x10);
struct MessageTimedKey {
    u8 unknown_0[0x1C];
    s32 field_1C;
    Ref<Object_36> field_20;
};
static_assert(sizeof(MessageTimedKey) == 0x24);
struct Object_38 {
    u8 unknown_0[0x8];
    Ref<MessageTimedKey> messageTimedKey_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
#pragma pack(pop)
}
