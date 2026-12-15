// xscene4d6f70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4d6f70e {
#pragma pack(push, 1)
struct PooledStringList;
struct StringAliasRecord;
struct Object_4;
struct SceneEnvironmentBlock;
struct Object_7;
struct LightingConfiguration;
struct CloudLightColours;
struct SceneRecord;
struct Object_10;
struct SceneRecordTextureLayer;
struct Object_12;
struct SceneRecordList;
struct Game;
struct SceneCommandRecord;
struct Object_16;
struct Object_17;
struct SceneUnit;
struct ScenePropertyBag;
struct SceneProperty;
struct PatchIndexList;
struct Object_22;
struct SharedArray1C;
struct Object_24;
struct SharedArray4;
struct Object_26;
struct Object_28;
struct EnumNodePool;
struct EnumNodePage;
struct Object_30;
struct Object_31;
struct Object_32;
struct SceneDatabase;

struct PooledStringList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledStringList) == 0x4);
struct StringAliasRecord {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(StringAliasRecord) == 0x2C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct SceneEnvironmentBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEnvironmentBlock) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct LightingConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightingConfiguration) == 0x4);
struct CloudLightColours {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudLightColours) == 0x4);
struct SceneRecord {
    s32 missionId;
    u32 field_4;
    u8 unknown_8[0x8FC];
    u8 field_904;
    u8 field_905;
    u8 unknown_906[0x2];
    s32 field_908;
    s32 scenePath;
    s32 field_910;
    u8 filePresent;
    u8 unknown_915[0x3];
    s32 field_918;
    s32 field_91C;
    s32 field_920;
    s32 field_924;
    u32 scriptNames;
    u8 unknown_92C[0x54];
    s32 localeTableList;
    s32 field_984;
    s32 field_988;
    s32 field_98C;
    SceneEnvironmentBlock field_990;
    u8 unknown_994[0x284];
    s32 field_C18;
    s32 field_C1C;
    u8 field_C20;
    u8 unknown_C21[0x3];
    s32 field_C24;
    s32 field_C28;
    s32 field_C2C;
    s32 field_C30;
    s32 field_C34;
    s32 field_C38;
    s32 field_C3C;
    s32 field_C40;
    s32 field_C44;
    s32 field_C48;
    s32 field_C4C;
    s32 field_C50;
    String field_C54;
    float field_C5C;
    float field_C60;
    s32 field_C64;
    s32 field_C68;
    s32 field_C6C;
    s32 int_;
    s32 field_C74;
    Object_7 field_C78;
    u8 unknown_C84[0xCC];
    s32 field_D50;
    s32 field_D54;
    s32 field_D58;
    u32 field_D5C;
    u8 unknown_D60[0x1E8];
    LightingConfiguration field_F48;
    u8 unknown_F4C[0xC0];
    float field_100C;
    float field_1010;
    CloudLightColours field_1014;
    u8 unknown_1018[0x2C];
    s32 field_1044;
    s32 field_1048;
    s32 field_104C;
    s32 field_1050;
    u8 unknown_1054[0x4];
    s32 field_1058;
    s32 field_105C;
    s32 field_1060;
    u8 unknown_1064[0x4];
    s32 field_1068;
    s32 field_106C;
    s32 field_1070;
    s32 field_1074;
    s32 field_1078;
    s32 field_107C;
    s32 field_1080;
    s32 field_1084;
    s32 field_1088;
    s32 field_108C;
    s32 field_1090;
    s32 field_1094;
    s32 field_1098;
};
static_assert(sizeof(SceneRecord) == 0x109C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_10) == 0x18);
struct SceneRecordTextureLayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecordTextureLayer) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct SceneRecordList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecordList) == 0x4);
struct Game {
    u8 unknown_0[0x5F0];
    SceneRecordList field_5F0;
    u8 unknown_5F4[0x8];
    s32 mission;
    String field_600;
};
static_assert(sizeof(Game) == 0x608);
struct SceneCommandRecord {
    s32 owner;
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
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(SceneCommandRecord) == 0x38);
struct Object_16 {
    u8 unknown_0[0x4];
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
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_16) == 0x38);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_17) == 0x48);
struct SceneUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneUnit) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct PatchIndexList {
    Ref<Object_22> field_0;
};
static_assert(sizeof(PatchIndexList) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct SharedArray1C {
    Ref<Object_24> field_0;
};
static_assert(sizeof(SharedArray1C) == 0x4);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct SharedArray4 {
    Ref<Object_26> field_0;
};
static_assert(sizeof(SharedArray4) == 0x4);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_28 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_28) == 0x1C);
struct EnumNodePool {
    u8 unknown_0[0xC];
    Object_28 field_C;
    Ref<Ref<Object_31>> field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(EnumNodePool) == 0x38);
struct EnumNodePage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumNodePage) == 0x4);
struct Object_30 {
    u8 unknown_0[0x580];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_30) == 0x584);
struct Object_31 {
    u8 items_0[20];
    u8 unknown_14[0x4EC];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_31) == 0x584);
struct Object_32 {
    Ref<Object_30> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
#pragma pack(pop)
}
