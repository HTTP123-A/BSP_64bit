// xnetworka3d740e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3d740e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct BSP;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct Length_error_std;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_16;
struct XenonSystemManager;
struct NetworkConsoleSend;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BSP {
    s32 model;
    u8 unknown_4[0x814];
    u8 field_818;
    u8 field_819;
    u8 unknown_81A[0x26];
    Object_2 field_840;
    u8 unknown_841[0x3];
    s32 field_844;
    s32 field_848;
    s32 field_84C;
    s32 field_850;
    s32 field_854;
    s32 field_858;
    u8 unknown_85C[0x5];
    u8 field_861;
    u8 unknown_862[0x6];
    Object_3 field_868;
    Ref<Object_3> field_874;
    Ref<Object_7> field_878;
};
static_assert(sizeof(BSP) == 0x87C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x2];
    u16 field_2;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_9 {
    u8 unknown_0[0x2];
    u16 field_2;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 unknown_0[0xD74];
    Object_9 field_D74;
    s32 field_D78;
};
static_assert(sizeof(Object_8) == 0xD7C);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_13>> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_15 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct XenonSystemManager {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x2];
    u8 field_2F;
    u8 unknown_30[0x1];
    u8 field_31;
    s32 field_32;
    s32 field_36;
    s32 field_3A;
    s32 field_3E;
    u8 unknown_42[0x4A];
    Object_15 field_8C;
    u8 unknown_94[0x7C];
    Object_16 field_110;
    u8 unknown_11C[0x2A4];
    s32 field_3C0;
};
static_assert(sizeof(XenonSystemManager) == 0x3C4);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
