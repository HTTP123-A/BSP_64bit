// xsave437ea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave437ea0e {
#pragma pack(push, 1)
struct VehicleClassPartyRows;
struct VehicleClassRegistry;
struct DownloadManager;
struct Object_4;
struct Object_6;
struct Object_7;
struct GunBase;
struct Object_9;
struct Object_10;
struct Wreck;
struct Object_12;
struct Object_13;
struct Object_14;
struct PlayerProfile;
struct ProfileBonusRecord;
struct StorageOperation;
struct SingletonBase;
struct MissionSave;
struct LuaValue;
struct LuaObject;
struct Object_22;

struct VehicleClassPartyRows {
    s32 field_0;
};
static_assert(sizeof(VehicleClassPartyRows) == 0x4);
struct VehicleClassRegistry {
    s32 slots;
    u8 unknown_4[0x400C];
    VehicleClassPartyRows field_4010;
};
static_assert(sizeof(VehicleClassRegistry) == 0x4014);
struct DownloadManager {
    u8 unknown_0[0x4];
    s32 directories20;
    s32 packages2c;
};
static_assert(sizeof(DownloadManager) == 0xC);
struct Object_4 {
    Ref<String> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_7) == 0x2);
struct GunBase {
    u8 unknown_0[0x354];
    Ref<Object_10> field_354;
    u8 unknown_358[0x34];
    s32 field_38C;
};
static_assert(sizeof(GunBase) == 0x390);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x6C];
    s32 field_6C;
};
static_assert(sizeof(Object_10) == 0x70);
struct Wreck {
    u8 unknown_0[0x188];
    s32 field_188;
    u8 unknown_18C[0x8];
    s32 field_194;
    s32 field_198;
};
static_assert(sizeof(Wreck) == 0x19C);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct PlayerProfile {
    u8 unknown_0[0x68];
    String field_68;
};
static_assert(sizeof(PlayerProfile) == 0x70);
struct ProfileBonusRecord {
    u8 unknown_0[0x8];
    String field_8;
    String field_10;
};
static_assert(sizeof(ProfileBonusRecord) == 0x18);
struct StorageOperation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageOperation) == 0x4);
struct SingletonBase {
    s32 vtable;
};
static_assert(sizeof(SingletonBase) == 0x4);
struct MissionSave {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(MissionSave) == 0x8);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct Object_22 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_22) == 0x178);
#pragma pack(pop)
}
