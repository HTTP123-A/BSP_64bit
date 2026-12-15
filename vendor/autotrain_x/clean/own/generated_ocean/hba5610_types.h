#pragma once
#include "../auto/auto_support.h"

namespace game::hba5610 {
#pragma pack(push, 1)
struct OceanVector12;
struct OceanWaveField;
struct Material;
struct Object_5;
struct Object_6;
struct GeneratedModel;
struct MeshObject;
struct Object_9;
struct Object_10;

struct OceanVector12 {
    s32 field_0;
};
static_assert(sizeof(OceanVector12) == 0x4);
struct OceanWaveField {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x23];
    u32 field_34;
    u8 unknown_38[0xC];
    u32 field_44;
    u8 unknown_48[0x24];
    u32 field_6C;
    u8 unknown_70[0xC];
    u32 field_7C;
    u8 unknown_80[0x64];
    s32 field_E4;
    u8 unknown_E8[0x11];
    u8 disabled;
    u8 unknown_FA[0x2];
    s32 field_FC;
    s32 field_100;
    u8 unknown_104[0x18];
    Ref<GeneratedModel> generatedModel_11C;
    u8 unknown_120[0x8];
    s32 field_128;
    Ref<Material> material_12C;
    Ref<Material> material_130;
    u32 field_134;
    u8 unknown_138[0xC];
    u32 field_144;
    u8 unknown_148[0xC];
    u32 field_154;
    u8 unknown_158[0xC];
    u32 field_164;
    u8 unknown_168[0xCC];
    u32 field_234;
    u8 unknown_238[0x3C];
    s32 field_274;
    s32 field_278;
    u8 unknown_27C[0x34];
    OceanVector12 field_2B0;
    u8 unknown_2B4[0x8];
    s32 field_2BC;
    u32 field_2C0;
    u8 unknown_2C4[0x8C];
    u32 field_350;
    u8 unknown_354[0xC];
    u32 field_360;
    u8 unknown_364[0x8];
    u32 field_36C;
    u8 unknown_370[0xC];
    u32 field_37C;
    u8 unknown_380[0xC];
    u32 field_38C;
    u8 unknown_390[0xC];
    u32 field_39C;
    u8 unknown_3A0[0xC];
    u32 field_3AC;
    u8 unknown_3B0[0x2C];
    u32 field_3DC;
    u8 unknown_3E0[0x12C];
    u32 field_50C;
    u8 unknown_510[0x3C];
    u32 field_54C;
    u8 unknown_550[0x3C];
    u32 field_58C;
    u8 unknown_590[0x30];
    u32 field_5C0;
    u8 unknown_5C4[0x68];
    u32 field_62C;
};
static_assert(sizeof(OceanWaveField) == 0x630);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
