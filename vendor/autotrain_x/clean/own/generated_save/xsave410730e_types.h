// xsave410730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave410730e {
#pragma pack(push, 1)
struct ArchiveReaderRef;
struct PlayerProfile;
struct ArchiveWriterRef;
struct ProfileManagerOwner;
struct LuaObject;
struct ProfileManager;
struct ProfileCheckpointRecord;
struct Object_9;
struct Object_11;
struct VehicleClassPartyRows;
struct VehicleClassRegistry;
struct Object_13;
struct Object_14;

struct ArchiveReaderRef {
    u8 unknown_0[0x8];
    Ref<Object_13> field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
struct PlayerProfile {
    s32 field_0;
};
static_assert(sizeof(PlayerProfile) == 0x4);
struct ArchiveWriterRef {
    s32 field_0;
    Ref<s32> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct ProfileManagerOwner {
    s32 luaObject04;
};
static_assert(sizeof(ProfileManagerOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct ProfileManager {
    s32 field_0;
    LuaObject field_4;
};
static_assert(sizeof(ProfileManager) == 0x8);
struct ProfileCheckpointRecord {
    s32 words;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(ProfileCheckpointRecord) == 0x14);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_11 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct VehicleClassPartyRows {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(VehicleClassPartyRows) == 0xC);
struct VehicleClassRegistry {
    s32 slots;
    s32 remap;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x2000];
    Object_11 field_2010;
    u8 unknown_2018[0x1FF8];
    VehicleClassPartyRows field_4010;
};
static_assert(sizeof(VehicleClassRegistry) == 0x401C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
