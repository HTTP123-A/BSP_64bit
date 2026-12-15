// xweapons72d7e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons72d7e0e {
#pragma pack(push, 1)
struct GunBarrelTable;
struct TurningGunBase;
struct Object_3;
struct CharacterString;
struct Logic_error_std;
struct Object_6;
struct Object_7;
struct Object_9;
struct GunClassEffectRecord;
struct PointEffect;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct MSVC;

struct GunBarrelTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunBarrelTable) == 0x4);
struct TurningGunBase {
    u8 unknown_0[0x3C];
    s32 field_3C;
    u8 unknown_40[0x368];
    GunBarrelTable field_3A8;
    u8 unknown_3AC[0x44];
    s32 field_3F0;
    Ref<Object_3> field_3F4;
};
static_assert(sizeof(TurningGunBase) == 0x3F8);
struct Object_3 {
    u8 unknown_0[0x78];
    s32 field_78;
};
static_assert(sizeof(Object_3) == 0x7C);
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
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct GunClassEffectRecord {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_15> field_C;
    Ref<Object_14> field_10;
    Ref<Object_13> field_14;
    Ref<Object_12> field_18;
    u8 unknown_1C[0x18];
    Ref<Object_11> field_34;
    Ref<PointEffect> pointEffect_38;
    Object_9 field_3C;
};
static_assert(sizeof(GunClassEffectRecord) == 0x48);
struct PointEffect {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 field_0;
    Ref<MSVC> msvc_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
#pragma pack(pop)
}
