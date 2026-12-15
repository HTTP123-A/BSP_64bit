// xmission984800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission984800e {
#pragma pack(push, 1)
struct WarningManager;
struct MissionEvents;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct LuaVariantVector;
struct Object_11;
struct Object_12;
struct MissionLua;
struct Object_13;
struct Object_15;
struct WarningEventRecord;
struct Object_17;
struct MissionLuaHost;

struct WarningManager {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x16];
    Ref<Object_15> field_24;
    u8 unknown_28[0xDC];
    u8 field_104;
    u8 field_105;
    u8 unknown_106[0x2];
};
static_assert(sizeof(WarningManager) == 0x108);
struct MissionEvents {
    u8 unknown_0[0x24];
    Ref<Object_5> field_24;
    u8 unknown_28[0xD0];
    u8 items_F8[262];
    u8 unknown_1FE[0x2];
};
static_assert(sizeof(MissionEvents) == 0x200);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_3) == 0x178);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_11 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_11) == 0x1A0C);
struct Object_12 {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(Object_12) == 0xC8);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_13 {
    Ref<WarningEventRecord> warningEventRecord_0;
    String field_4;
    String field_C;
    s32 field_14;
    Ref<Object_15> field_18;
    u32 field_1C;
    Ref<String> field_20;
    Ref<String> field_24;
    s32 field_28;
    u32 field_2C;
    Ref<Ref<Object_17>> field_30;
    s32 field_34;
    s32 field_38;
    MissionLua field_3C;
};
static_assert(sizeof(Object_13) == 0x40);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct WarningEventRecord {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(WarningEventRecord) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
