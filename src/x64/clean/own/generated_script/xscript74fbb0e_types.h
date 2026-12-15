// xscript74fbb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript74fbb0e {
#pragma pack(push, 1)
struct LuaTriggerList;
struct Object_2;
struct LuaTrigger;
struct LuaVariantVector;
struct MissionLuaVariant;
struct MissionLua;
struct Object_8;
struct Object_9;
struct Object_11;
struct CommandTarget;
struct ProximityTrigger;
struct Observer;
struct MissionLuaHost;

struct LuaTriggerList {
    u8 unknown_0[0x1C];
    Ref<Object_2> field_1C;
};
static_assert(sizeof(LuaTriggerList) == 0x20);
struct Object_2 {
    u8 unknown_0[0xC];
    Ref<Object_2> field_C;
    u8 unknown_10[0xC];
    String field_1C;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_2) == 0x28);
struct LuaTrigger {
    u32 table;
    Ref<Object_8> field_4;
    u8 unknown_8[0x14];
    String field_1C;
    u8 field_24;
    u8 unknown_25[0x3];
    String field_28;
};
static_assert(sizeof(LuaTrigger) == 0x30);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MissionLuaVariant {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MissionLuaVariant) == 0x8);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_8 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_8) == 0x2C);
struct Object_9 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_9) == 0x1A0C);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_11) == 0x14);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct ProximityTrigger {
    s32 kind;
    s32 rangeSq48;
    s32 timer4c;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    u8 items_30[17];
    u8 unknown_41[0x3];
    CommandTarget field_44;
    float field_5C;
};
static_assert(sizeof(ProximityTrigger) == 0x60);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
