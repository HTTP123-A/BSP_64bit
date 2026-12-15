// xmenu8d6c00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu8d6c00e {
#pragma pack(push, 1)
struct StorageManager;
struct XenonSystemManager;
struct GameSettings;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct SceneProperty;
struct Out_of_range_std;
struct Object_11;
struct Object_12;
struct CharacterString;
struct Logic_error_std;
struct Object_15;
struct Object_16;
struct Object_17;
struct ScoreRecord;
struct Object_21;
struct Object_20;
struct MissionScoring;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct SceneEnumDecl;

struct StorageManager {
    u8 unknown_0[0x21];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(StorageManager) == 0x24);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct GameSettings {
    s32 language;
    s32 width;
    u8 height;
    u8 hiresShadow1d;
    u8 unknown_A[0x2];
    s32 resolutionIndex;
    u8 shaderModel;
    u8 unknown_11[0x3];
    s32 antialias;
    s32 antialiasIndex;
    u8 textureDetail;
    u8 field_1D;
    u8 field_1E;
    u8 unknown_1F[0x1];
    float objectDetail;
    u8 fullscreen;
    u8 unknown_25[0x3];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    s32 field_3C;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 unknown_45[0x4];
    u8 field_49;
    u8 field_4A;
    u8 field_4B;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
    float field_64;
    s32 field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
    s32 field_70;
    u8 field_74;
    u8 unknown_75[0x3];
    s32 field_78;
    u8 field_7C;
    u8 unknown_7D[0x3];
    float field_80;
    u8 field_84;
    u8 field_85;
    u8 field_86;
    u8 unknown_87[0x1];
    s32 field_88;
    u8 field_8C;
    u8 field_8D;
    u8 unknown_8E[0x2];
    s32 field_90;
    u8 field_94;
    u8 field_95;
    u8 unknown_96[0x2];
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    u8 field_B0;
    u8 field_B1;
    u8 field_B2;
    u8 unknown_B3[0x1];
    String field_B4;
};
static_assert(sizeof(GameSettings) == 0xBC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x24];
    Object_6 field_24;
};
static_assert(sizeof(Object_5) == 0x2C);
struct Object_7 {
    u8 unknown_0[0x3D0];
    Ref<Object_7> field_3D0;
};
static_assert(sizeof(Object_7) == 0x3D4);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
    float text;
    float field_14;
    u8 unknown_18[0x4];
    s32 enumDeclaration;
    u8 unknown_20[0x4];
    s32 field_24;
    Ref<SceneEnumDecl> sceneEnumDecl_28;
};
static_assert(sizeof(SceneProperty) == 0x2C);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_11 {
    s32 field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 field_2D;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(Object_12) == 0x30);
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
struct Object_15 {
    s32 field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    Ref<Object_17> field_0;
    u8 unknown_4[0x4];
    Ref<Object_17> field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
    u8 unknown_28[0x5];
    u8 field_2D;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(Object_17) == 0x30);
struct ScoreRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScoreRecord) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_20 {
    u8 unknown_0[0x70];
    Object_21 field_70;
};
static_assert(sizeof(Object_20) == 0x78);
struct MissionScoring {
    u8 vtable[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(MissionScoring) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_25) == 0x20);
struct SceneEnumDecl {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEnumDecl) == 0x4);
#pragma pack(pop)
}
