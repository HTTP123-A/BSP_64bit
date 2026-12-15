// xnetworka3b870m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3b870m {
#pragma pack(push, 1)
struct Object_2;
struct NetworkConsoleChannel;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct NetworkConsoleSend;
struct Object_9;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct NetworkConsoleChannel {
    u8 unknown_0[0x49C];
    u32 field_49C;
};
static_assert(sizeof(NetworkConsoleChannel) == 0x4A0);
struct Object_4 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    Ref<Object_6> field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct NetworkConsoleSend {
    s32 field_0;
    float field_4;
    u8 unknown_8[0x140];
    Ref<Object_9> field_148;
    Ref<Object_9> field_14C;
    u8 unknown_150[0x4];
    s32 field_154;
    s32 field_158;
    u8 items_15C[4];
    Object_2 field_160;
    u8 unknown_168[0x27];
    u8 items_18F[13];
    NetworkConsoleChannel field_19C;
    u8 unknown_63C[0x4520];
    u8 field_4B5C;
    u8 unknown_4B5D[0x3];
    u32 field_4B60;
    u32 field_4B64;
    u8 items_4B68[6];
    u8 unknown_4B6E[0x7CA];
    Object_5 field_5338;
    u8 unknown_533C[0x7CC];
    Object_6 field_5B08;
    u8 unknown_5B0C[0x1FE3B0];
    s32 field_203EBC;
    u8 unknown_203EC0[0x828];
    Ref<Object_6> field_2046E8;
    Object_7 field_2046EC;
    u8 unknown_2046F4[0x1FB4D8];
    s32 field_3FFBCC;
    u8 unknown_3FFBD0[0x81C];
    Ref<Object_7> field_4003EC;
};
static_assert(sizeof(NetworkConsoleSend) == 0x4003F0);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
#pragma pack(pop)
}
