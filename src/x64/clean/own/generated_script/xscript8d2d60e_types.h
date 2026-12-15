// xscript8d2d60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8d2d60e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct Object_6;
struct Object_7;
struct PowerupFaction;
struct LuaObjectVector;
struct PowerupItem;
struct SessionMessage67;
struct LuaReader;
struct Object_13;
struct Object_15;
struct PowerupClass;
struct Object_16;
struct Object_17;
struct Object_18;
struct PowerupClassMap;
struct PowerupRandomNameMap;
struct PowerupConfig;
struct Object_23;
struct Object_22;
struct MissionPlayerRecords;
struct PowerUpManager;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    Ref<char> tracked;
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x6B4];
    Ref<Object_6> field_6B4;
    u8 unknown_6B8[0x1214];
    Ref<Object_17> items_18CC[393];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionPlayerRecords> missionPlayerRecords_21A0;
};
static_assert(sizeof(Object_5) == 0x21A4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct PowerupFaction {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xC];
    u32 field_18;
    u32 field_1C;
    s32 field_20;
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(PowerupFaction) == 0x2C);
struct LuaObjectVector {
    s32 field_0;
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct PowerupItem {
    s32 word00;
    s32 cls;
    s32 binding;
    s32 useLimit;
};
static_assert(sizeof(PowerupItem) == 0x10);
struct SessionMessage67 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage67) == 0x4);
struct LuaReader {
    u32 table;
    LuaObjectVector field_4;
    s32 field_8;
    Ref<String> field_C;
    s32 field_10;
    PowerupItem field_14;
    u32 field_24;
    s32 field_28;
    s32 field_2C;
    SessionMessage67 field_30;
};
static_assert(sizeof(LuaReader) == 0x34);
struct Object_13 {
    u8 unknown_0[0x1];
    u8 items_1[1];
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    Ref<PowerupFaction> powerupFaction_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_15) == 0x40);
struct PowerupClass {
    u8 unknown_0[0xC];
    PowerupFaction support;
    u8 unknown_38[0xC];
    PowerupFaction field_44;
    u8 unknown_70[0xC];
    u32 duration;
    String cooldown;
    Ref<LuaReader> unitKinds;
    Object_15 factors;
    u32 field_CC;
    s32 picture;
    u32 color;
};
static_assert(sizeof(PowerupClass) == 0xD8);
struct Object_16 {
    Ref<LuaReader> luaReader_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_18 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct PowerupClassMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupClassMap) == 0x4);
struct PowerupRandomNameMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupRandomNameMap) == 0x4);
struct PowerupConfig {
    u8 unknown_0[0x14];
    PowerupClassMap field_14;
    u8 unknown_18[0x1A0];
    PowerupRandomNameMap field_1B8;
};
static_assert(sizeof(PowerupConfig) == 0x1BC);
struct Object_23 {
    s32 field_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_22 {
    s32 field_0;
    Object_23 field_4;
    u32 field_8;
    u8 unknown_C[0x7C4];
    s32 field_7D0;
};
static_assert(sizeof(Object_22) == 0x7D4);
struct MissionPlayerRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionPlayerRecords) == 0x4);
struct PowerUpManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerUpManager) == 0x4);
#pragma pack(pop)
}
