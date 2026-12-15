// xnetwork781430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork781430e {
#pragma pack(push, 1)
struct LuaObject;
struct NetTableKey;
struct NetTableSyncEntity;
struct SessionMessage;
struct BitCursor;
struct MissionLuaVariant;
struct Object_8;
struct SizedStoragePool;
struct MultiScore;
struct Object_11;
struct MultiScoreHolder;
struct MissionLuaVariantMap;
struct LuaStateOwner;
struct Object_15;
struct Object_16;
struct Object_17;
struct StringBuilder;
struct Object_19;
struct SessionTarget;
struct SessionTransport;
struct MNetworkClientXLive;
struct MNetworkClient;
struct Object_25;
struct Object_26;
struct SessionTransportBuffers;
struct Object_27;

struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NetTableKey {
    s32 field_0;
    String field_4;
    u8 unknown_C[0x4];
    double field_10;
    LuaObject field_18;
    u8 unknown_1C[0x10];
    LuaObject field_2C;
};
static_assert(sizeof(NetTableKey) == 0x30);
struct NetTableSyncEntity {
    s32 field_0;
    String field_4;
};
static_assert(sizeof(NetTableSyncEntity) == 0xC);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u32 direction;
    Ref<Object_8> entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct MissionLuaVariant {
    Ref<void> field_0;
    Ref<Object_8> field_4;
    s32 field_8;
    LuaObject field_C;
    u8 unknown_10[0x10];
    LuaObject field_20;
    u8 unknown_24[0x10];
    LuaObject field_34;
    u8 unknown_38[0x14];
    Ref<MultiScore> multiScore_4C;
    LuaObject field_50;
};
static_assert(sizeof(MissionLuaVariant) == 0x54);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x8];
    NetTableSyncEntity field_C;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    Ref<String> field_24;
};
static_assert(sizeof(Object_8) == 0x28);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MultiScore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiScore) == 0x4);
struct Object_11 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_11) == 0x24);
struct MultiScoreHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiScoreHolder) == 0x4);
struct MissionLuaVariantMap {
    u8 unknown_0[0x24];
    MultiScoreHolder field_24;
    u8 unknown_28[0x2C];
    u32 field_54;
};
static_assert(sizeof(MissionLuaVariantMap) == 0x58);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_15 {
    u8 unknown_0[0x1A08];
    Ref<Object_16> field_1A08;
};
static_assert(sizeof(Object_15) == 0x1A0C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct StringBuilder {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(StringBuilder) == 0x8);
struct Object_19 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct SessionTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTarget) == 0x4);
struct SessionTransport {
    u8 unknown_0[0x48];
    float field_48;
};
static_assert(sizeof(SessionTransport) == 0x4C);
struct MNetworkClientXLive {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(MNetworkClientXLive) == 0xA0);
struct MNetworkClient {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(MNetworkClient) == 0xA0);
struct Object_25 {
    u8 field_0;
    u8 unknown_1[0x463];
    u32 field_464;
};
static_assert(sizeof(Object_25) == 0x468);
struct Object_26 {
    Ref<Object_27> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct SessionTransportBuffers {
    s32 field_0;
    Object_25 field_4;
    u8 unknown_46C[0x8C4];
    Object_26 field_D30;
};
static_assert(sizeof(SessionTransportBuffers) == 0xD38);
struct Object_27 {
    Ref<Object_25> field_0;
    s32 field_4;
    Ref<Object_25> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
#pragma pack(pop)
}
