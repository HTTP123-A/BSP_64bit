// xnetworka3c3c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3c3c0e {
#pragma pack(push, 1)
struct CriticalSection;
struct Object_3;
struct NetworkConsoleChannel;
struct Object_5;
struct Object_6;
struct Object_7;
struct NetworkConsoleSend;
struct Object_8;
struct Object_9;
struct Object_11;
struct Object_10;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct BSP;
struct Object_23;
struct Object_24;
struct Object_26;
struct Object_25;
struct Object_27;
struct Object_28;

struct CriticalSection {
    Ref<Object_9> field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct NetworkConsoleChannel {
    u8 field_0;
    u8 unknown_1[0x8B];
    u32 field_8C;
    u8 unknown_90[0x3FC];
    s32 field_48C;
    float field_490;
    s32 field_494;
    u8 unknown_498[0x4];
    u32 field_49C;
};
static_assert(sizeof(NetworkConsoleChannel) == 0x4A0);
struct Object_5 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_7) == 0x4);
struct NetworkConsoleSend {
    s32 field_0;
    u8 unknown_4[0x144];
    CriticalSection field_148;
    CriticalSection field_14C;
    u8 field_150;
    u8 unknown_151[0xB];
    u32 field_15C;
    Object_3 field_160;
    u8 unknown_168[0x34];
    NetworkConsoleChannel field_19C;
    u8 unknown_63C[0x4520];
    u8 field_4B5C;
    u8 unknown_4B5D[0x3];
    u32 field_4B60;
    u32 field_4B64;
    u8 items_4B68[6];
    u8 unknown_4B6E[0x7C8];
    u8 items_5336[2];
    u8 items_5338[6];
    u8 unknown_533E[0x7CA];
    u32 field_5B08;
    u8 unknown_5B0C[0x1FEBDC];
    Ref<Object_15> field_2046E8;
    u32 field_2046EC;
    u8 unknown_2046F0[0x1FBCFC];
    Ref<Object_10> field_4003EC;
};
static_assert(sizeof(NetworkConsoleSend) == 0x4003F0);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 items_20[3];
    u32 field_23;
    u8 unknown_27[0x1];
    u32 field_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct Object_13 {
    u8 field_0;
    float field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_12 {
    u8 unknown_0[0x1];
    u8 field_1;
    u8 field_2;
    u8 items_3[5];
    float field_8;
    Ref<NetworkConsoleSend> networkConsoleSend_C;
    float field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
    s32 field_24;
    float field_28;
    Ref<NetworkConsoleChannel> networkConsoleChannel_2C;
    float field_30;
    Ref<Object_9> field_34;
    s32 field_38;
    Ref<Object_9> field_3C;
    s32 field_40;
    Ref<Object_9> field_44;
};
static_assert(sizeof(Object_12) == 0x48);
struct Object_14 {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<NetworkConsoleChannel> networkConsoleChannel_10;
    s32 field_14;
    Ref<Object_9> field_18;
    s32 field_1C;
    Ref<Object_9> field_20;
    u32 field_24;
};
static_assert(sizeof(Object_16) == 0x28);
struct Object_15 {
    Ref<Object_15> field_0;
    s32 field_4;
    Object_16 field_8;
};
static_assert(sizeof(Object_15) == 0x30);
struct Object_17 {
    u8 unknown_0[0x19C];
    NetworkConsoleChannel field_19C;
};
static_assert(sizeof(Object_17) == 0x63C);
struct Object_18 {
    float field_0;
    u8 unknown_4[0x40];
    s32 field_44;
    u8 unknown_48[0xC];
    s32 field_54;
    u8 unknown_58[0x444];
    u32 field_49C;
};
static_assert(sizeof(Object_18) == 0x4A0);
struct Object_19 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_21) == 0x4);
struct BSP {
    u8 unknown_0[0x804];
    u8 field_804;
    u8 unknown_805[0x13];
    u8 field_818;
    u8 unknown_819[0x3];
    u32 field_81C;
    u8 unknown_820[0x20];
    s32 field_840;
    s32 field_844;
    s32 field_848;
    s32 field_84C;
    s32 field_850;
    s32 field_854;
    s32 field_858;
    s32 field_85C;
    u8 field_860;
    u8 field_861;
    u8 unknown_862[0x2];
};
static_assert(sizeof(BSP) == 0x864);
struct Object_23 {
    u8 unknown_0[0x75];
    u8 field_75;
    u8 unknown_76[0x2];
};
static_assert(sizeof(Object_23) == 0x78);
struct Object_24 {
    u8 unknown_0[0x2078];
    Ref<Object_27> field_2078;
    u8 unknown_207C[0x110];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Object_24) == 0x2190);
struct Object_26 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    Object_26 field_14;
    s32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
    u8 unknown_28[0xC];
    u8 field_34;
    u8 unknown_35[0x1];
    u32 field_36;
    u8 unknown_3A[0x3C];
    s32 field_76;
    s32 field_7A;
    s32 field_7E;
    s32 field_82;
    s32 field_86;
    s32 field_8A;
    s32 field_8E;
    s32 field_92;
    u32 field_96;
    u8 unknown_9A[0x20];
    u32 field_BA;
    u8 unknown_BE[0xBE];
    s32 field_17C;
    s32 field_180;
    s32 field_184;
    u8 field_188;
    u8 unknown_189[0x3];
};
static_assert(sizeof(Object_25) == 0x18C);
struct Object_27 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_27) == 0xA0);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
