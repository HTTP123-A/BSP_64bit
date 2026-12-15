// xnetworka3a320e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3a320e {
#pragma pack(push, 1)
struct BSP;
struct NetworkConsoleSlot;
struct NetworkConsoleQueue82c;
struct NetworkConsoleQueue820;
struct Object_5;
struct Object_7;
struct Object_8;
struct NetworkConsoleChannel;
struct Object_10;
struct NetworkConsoleSend;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct NetworkConsoleSlot {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
};
static_assert(sizeof(NetworkConsoleSlot) == 0x8);
struct NetworkConsoleQueue82c {
    Ref<void> field_0;
    u8 unknown_4[0x828];
    u32 field_82C;
};
static_assert(sizeof(NetworkConsoleQueue82c) == 0x830);
struct NetworkConsoleQueue820 {
    Ref<void> field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0x800];
    u32 field_820;
};
static_assert(sizeof(NetworkConsoleQueue820) == 0x824);
struct Object_5 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_7 {
    Ref<Object_14> field_0;
    Ref<Object_13> field_4;
    u8 unknown_8[0x4];
    Ref<Object_14> field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    Ref<Object_11> field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_11> field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct NetworkConsoleChannel {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x10];
    u8 field_29;
    u8 unknown_2A[0x2];
    s32 items_2C[6];
    Object_7 field_44;
    u8 unknown_54[0x20];
    Object_8 field_74;
    u8 unknown_84[0x8];
    u32 field_8C;
};
static_assert(sizeof(NetworkConsoleChannel) == 0x90);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct NetworkConsoleSend {
    u8 unknown_0[0x8];
    Object_10 items_8[1];
    u8 unknown_1C[0x134];
    u8 field_150;
    u8 unknown_151[0x4A0B];
    u8 field_4B5C;
    u8 unknown_4B5D[0x3];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4B60);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x20];
    float field_24;
    u8 unknown_28[0x800];
    u32 field_828;
};
static_assert(sizeof(Object_11) == 0x82C);
struct Object_12 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 unknown_3[0x1];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x18];
    u32 field_1C;
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    Ref<Object_14> field_0;
    s32 field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
#pragma pack(pop)
}
