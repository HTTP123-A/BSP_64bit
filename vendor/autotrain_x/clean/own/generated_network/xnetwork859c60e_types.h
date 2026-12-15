// xnetwork859c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork859c60e {
#pragma pack(push, 1)
struct Unit;
struct SessionMessage;
struct BitCursor;
struct Object_4;
struct Object_5;
struct SizedStoragePool;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct MultiLobbySettings;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct SessionMessage55Entry;
struct Object_23;
struct SessionMessage56;

struct Unit {
    u8 unknown_0[0x36C];
    float fullHealth;
    float health;
};
static_assert(sizeof(Unit) == 0x374);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_8 {
    u8 unknown_0[0x19CC];
    Ref<Object_9> field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1BC];
    s32 field_21A4;
};
static_assert(sizeof(Object_8) == 0x21A8);
struct Object_9 {
    u8 unknown_0[0x498];
    s32 field_498;
    Ref<Object_10> field_49C;
};
static_assert(sizeof(Object_9) == 0x4A0);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x310];
    u8 field_310;
    u8 unknown_311[0x3];
};
static_assert(sizeof(Object_11) == 0x314);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct MultiLobbySettings {
    s32 field_0;
    Object_13 field_4;
    Object_14 field_10;
    Object_15 field_1C;
    Object_16 field_28;
    Object_14 field_34;
};
static_assert(sizeof(MultiLobbySettings) == 0x40);
struct Object_17 {
    Ref<Object_14> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<s32> field_0;
    Ref<Object_20> field_4;
    u8 unknown_8[0x4];
    Ref<Object_20> field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    Ref<Object_20> field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct SessionMessage55Entry {
    s32 vtable;
    String name;
    String text;
    u8 unknown_14[0xC];
    Object_22 parts;
};
static_assert(sizeof(SessionMessage55Entry) == 0x2C);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct SessionMessage56 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(SessionMessage56) == 0x30);
#pragma pack(pop)
}
