// xweapons952140e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons952140e {
#pragma pack(push, 1)
struct Object_1;
struct WarningManager;
struct Unit;
struct Object_5;
struct Object_6;
struct PlaneSquadron;
struct Object_8;
struct Object_9;
struct Object_10;
struct LuaVariantVector;
struct MissionLuaHost;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_5> field_24;
    u8 unknown_28[0xA8];
    u8 field_D0;
    u8 unknown_D1[0x3];
    u32 field_D4;
    u8 unknown_D8[0x2C];
    u8 field_104;
    u8 field_105;
    u8 unknown_106[0x2];
};
static_assert(sizeof(WarningManager) == 0x108);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Unit) == 0x64);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0x118];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_6) == 0x1A0C);
struct PlaneSquadron {
    u8 unknown_0[0x174];
    u16 number;
    u8 unknown_176[0x2];
};
static_assert(sizeof(PlaneSquadron) == 0x178);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
