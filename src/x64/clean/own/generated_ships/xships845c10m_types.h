// xships845c10m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships845c10m {
#pragma pack(push, 1)
struct Object_2;
struct Shipyard;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_7;
struct SizedStoragePool;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct WeaponDirector;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Shipyard {
    u8 unknown_0[0x770];
    Object_2 field_770;
    u8 unknown_77C[0x8];
    s32 field_784;
    s32 field_788;
    u8 unknown_78C[0x8];
    s32 field_794;
    s32 field_798;
    u8 unknown_79C[0x4];
    Ref<WeaponDirector> weaponDirector_7A0;
};
static_assert(sizeof(Shipyard) == 0x7A4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Object_10 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_11) == 0x74);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_14> field_8;
    s32 field_C;
    u8 unknown_10[0x1C];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_13) == 0x34);
struct Object_14 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_14) == 0x74);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
#pragma pack(pop)
}
