// xscenebb5670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebb5670e {
#pragma pack(push, 1)
struct PakRegistry;
struct PakArchiveRegistrySlots;
struct PakArchiveRegistry;
struct Object_5;
struct MpakProvider;
struct Object_7;
struct VfsProviderManager;
struct CharacterString;
struct Logic_error_std;
struct Object_11;
struct Object_12;
struct Object_14;
struct MpakDirectoryRecord;
struct MpakFileRecord;

struct PakRegistry {
    s32 field_0;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(PakRegistry) == 0x10);
struct PakArchiveRegistrySlots {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PakArchiveRegistrySlots) == 0xC);
struct PakArchiveRegistry {
    u8 unknown_0[0xC];
    s32 list14;
    PakArchiveRegistrySlots list18;
};
static_assert(sizeof(PakArchiveRegistry) == 0x1C);
struct Object_5 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x4];
    String field_8;
};
static_assert(sizeof(Object_5) == 0x10);
struct MpakProvider {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
    u8 unknown_20[0x20];
    s32 field_40;
};
static_assert(sizeof(MpakProvider) == 0x44);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct VfsProviderManager {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(VfsProviderManager) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_11 {
    u8 unknown_0[0x14];
    u32 field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct MpakDirectoryRecord {
    s32 field_0;
    s32 field_4;
    Object_14 field_8;
};
static_assert(sizeof(MpakDirectoryRecord) == 0x14);
struct MpakFileRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    u32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(MpakFileRecord) == 0x24);
#pragma pack(pop)
}
