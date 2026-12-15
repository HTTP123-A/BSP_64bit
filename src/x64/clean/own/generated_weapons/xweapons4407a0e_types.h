// xweapons4407a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4407a0e {
#pragma pack(push, 1)
struct DamageableClass;
struct DeviceClassRegistry;
struct Out_of_range_std;
struct Object_4;
struct SingletonLifetime;
struct Object_6;
struct DeviceClass;
struct Object_8;
struct Object_10;
struct GunRecord;
struct Object_11;

struct DamageableClass {
    u8 unknown_0[0x4C];
    float field_4C;
};
static_assert(sizeof(DamageableClass) == 0x50);
struct DeviceClassRegistry {
    Ref<s32> field_0;
};
static_assert(sizeof(DeviceClassRegistry) == 0x4);
struct Out_of_range_std {
    s32 field_0;
};
static_assert(sizeof(Out_of_range_std) == 0x4);
struct Object_4 {
    s32 field_0;
    DeviceClassRegistry field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_6> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_6 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct DeviceClass {
    s32 field_0;
    u8 unknown_4[0x68];
    s32 field_6C;
    Ref<Object_8> field_70;
};
static_assert(sizeof(DeviceClass) == 0x74);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct GunRecord {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x18];
    s32 field_34;
    s32 field_38;
    Object_10 field_3C;
};
static_assert(sizeof(GunRecord) == 0x48);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_11) == 0x14);
#pragma pack(pop)
}
