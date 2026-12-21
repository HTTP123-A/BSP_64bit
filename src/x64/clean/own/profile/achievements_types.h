// xnetworka3eb20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3eb20e {
#pragma pack(push, 1)
struct XenonSystemManager;
struct Object_3;
struct XLiveManager;
struct Object_5;
struct Object_4;
struct Object_7;
struct XLiveSystem;
struct Object_8;
struct Object_9;
struct Timestamp;
struct Object_11;
struct Object_12;
struct Object_13;
struct SizedStoragePool;
struct Object_16;

struct XenonSystemManager {
    u8 unknown_0[0x118];
    u8 items_118[1];
    u8 unknown_119[0x3];
    s32 field_11C;
};
static_assert(sizeof(XenonSystemManager) == 0x120);
struct Object_3 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct XLiveManager {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
    u8 unknown_24[0x68];
    s32 field_8C;
    u8 items_90[6];
    u8 unknown_96[0x7A];
    s32 field_110;
    s32 field_114;
    u8 field_118;
    u8 unknown_119[0xF];
    u8 field_128;
    u8 unknown_129[0x28F];
    s32 field_3B8;
};
static_assert(sizeof(XLiveManager) == 0x3BC);
struct Object_5 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 items_C[6];
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct XLiveSystem {
    u8 unknown_0[0x8C];
    s32 items_8C[41];
    s32 field_130;
    s32 field_134;
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x8];
    Ref<Object_8> field_14C;
    s32 field_150;
    u32 field_154;
    u8 unknown_158[0x1FC];
    s32 field_354;
    s32 field_358;
    s32 field_35C;
    Object_7 field_360;
    u8 unknown_36C[0x4];
    s32 field_370;
    s32 field_374;
    s32 field_378;
    s32 field_37C;
    s32 field_380;
    s32 field_384;
    s32 field_388;
    s32 field_38C;
    s32 field_390;
    s32 field_394;
    u8 unknown_398[0x8];
    Ref<Object_13> field_3A0;
    s32 field_3A4;
    s32 field_3A8;
    u8 unknown_3AC[0x8];
    s32 field_3B4;
};
static_assert(sizeof(XLiveSystem) == 0x3B8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_9) == 0x10);
struct Timestamp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Timestamp) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
