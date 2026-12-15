// xnetwork783f20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork783f20e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct SessionTransport;
struct SessionMessage;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_11;
struct Object_12;
struct GamePeer;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_20;
struct MNetworkServer;
struct Object_21;
struct Object_23;
struct MNetwork;
struct Object_24;
struct Object_25;
struct Object_26;
struct LanHostRecord;
struct MNetworkClient;
struct Object_29;
struct NetworkConsoleSend;

struct Object_1 {
    u8 unknown_0[0xA4];
    Ref<s32> field_A4;
};
static_assert(sizeof(Object_1) == 0xA8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SessionTransport {
    u8 unknown_0[0x8];
    Object_3 field_8;
};
static_assert(sizeof(SessionTransport) == 0x10);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 name;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage) == 0x1C);
struct Object_6 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    u8 unknown_8[0xD38];
    Object_6 field_D40;
};
static_assert(sizeof(Object_5) == 0xD48);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x4];
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    Ref<u8> field_0;
    u8 unknown_4[0x4];
    Ref<u8> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct GamePeer {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    Object_11 field_8;
    u8 unknown_10[0x28];
    Object_12 field_38;
    Ref<Object_14> field_44;
};
static_assert(sizeof(GamePeer) == 0x48);
struct Object_13 {
    u32 items_0[8];
};
static_assert(sizeof(Object_13) == 0x20);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_5> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct MNetworkServer {
    u8 unknown_0[0x8];
    Object_20 field_8;
    u32 field_10;
};
static_assert(sizeof(MNetworkServer) == 0x14);
struct Object_21 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x4];
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct MNetwork {
    u8 unknown_0[0x8];
    Object_23 field_8;
};
static_assert(sizeof(MNetwork) == 0x10);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0xD50];
    Ref<Object_26> field_D50;
};
static_assert(sizeof(Object_25) == 0xD54);
struct Object_26 {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Object_26) == 0x1C);
struct LanHostRecord {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u32 field_1C;
    s32 field_20;
};
static_assert(sizeof(LanHostRecord) == 0x24);
struct MNetworkClient {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u32 field_1C;
    s32 field_20;
};
static_assert(sizeof(MNetworkClient) == 0x24);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
