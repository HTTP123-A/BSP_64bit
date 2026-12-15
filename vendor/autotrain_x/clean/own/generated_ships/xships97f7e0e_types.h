// xships97f7e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships97f7e0e {
#pragma pack(push, 1)
struct ReconWarning;
struct Object_3;
struct PowerupRandomNameMap;
struct WarningMessageTable;
struct WarningManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct LuaVariantVector;
struct Object_13;
struct Aabb;
struct SpatialIndex;
struct Object_16;
struct Object_17;
struct Object_18;
struct MissionLuaHost;
struct Object_20;

struct ReconWarning {
    u8 unknown_0[0x4];
    String field_4;
    s32 field_C;
    float field_10;
    u8 unknown_14[0x6C];
    s32 field_80;
    u8 unknown_84[0x14];
    u8 field_98;
    u8 unknown_99[0x3];
};
static_assert(sizeof(ReconWarning) == 0x9C);
struct Object_3 {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct PowerupRandomNameMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupRandomNameMap) == 0x4);
struct WarningMessageTable {
    u8 unknown_0[0x108];
    PowerupRandomNameMap field_108;
};
static_assert(sizeof(WarningMessageTable) == 0x10C);
struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_8> field_24;
    u8 unknown_28[0xDC];
    u8 field_104;
    u8 field_105;
    u8 unknown_106[0x2];
};
static_assert(sizeof(WarningManager) == 0x108);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_7) == 0x178);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_13 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_13) == 0x1A0C);
struct Aabb {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Aabb) == 0x4);
struct SpatialIndex {
    s32 vtable;
    s32 field_4;
};
static_assert(sizeof(SpatialIndex) == 0x8);
struct Object_16 {
    Ref<Object_17> field_0;
    u32 field_4;
    u8 unknown_8[0x250];
    u32 field_258;
};
static_assert(sizeof(Object_16) == 0x25C);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    Ref<Object_18> field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4C];
    Ref<Object_20> field_4C;
    u8 unknown_50[0xEC];
    u32 field_13C;
    u8 unknown_140[0x8];
    u32 field_148;
};
static_assert(sizeof(Object_18) == 0x14C);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
