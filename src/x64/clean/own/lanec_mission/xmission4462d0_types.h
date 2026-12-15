// xmission4462d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4462d0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct GameDynamicsList;
struct Object_17;
struct Object_16;
struct Object;
struct Object_19;
struct Object_20;
struct Object_21;
struct DistortionRecords;
struct Object_23;
struct RendererIndexPointerArray;
struct Object_25;
struct CharacterString;
struct Logic_error_std;
struct Unit;
struct Object_31;
struct PilotAvoidBands;
struct PilotBot;
struct Object_32;
struct Matrix;
struct Vector3f;
struct EntityPose;
struct Math;
struct BotTaskGun;
struct Vector2f;
struct Object_40;
struct BotTask;
struct Object_41;
struct Object_42;
struct Vector3;
struct Object_44;
struct UnitInstance;
struct Object_46;
struct Object_47;
struct Object_48;
struct GameTuning;
struct Object_50;
struct MotherShipSite;
struct SessionMessage;
struct PilotPlan;
struct Object_54;
struct Geometry;
struct Object_56;
struct Observer;
struct GameWorld;
struct Session;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    u32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_11> field_0;
    Ref<Ref<Object_11>> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x808];
    u8 field_808;
    u8 unknown_809[0x23];
    u8 field_82C;
    u8 unknown_82D[0x3];
};
static_assert(sizeof(Object_13) == 0x830);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct GameDynamicsList {
    u8 unknown_0[0x14];
    Ref<Object_16> recordHandles;
    s32 field_18;
};
static_assert(sizeof(GameDynamicsList) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x1C];
    float field_1C;
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_16 {
    u8 items_0[1];
};
static_assert(sizeof(Object_16) == 0x1);
struct Object {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x8];
    float field_10;
    u8 unknown_14[0x8];
    float field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    float field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_19) == 0x30);
struct Object_20 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
};
static_assert(sizeof(Object_20) == 0x19F4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct DistortionRecords {
    Ref<Object_23> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(DistortionRecords) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct RendererIndexPointerArray {
    Ref<Object_25> field_0;
    s32 field_4;
};
static_assert(sizeof(RendererIndexPointerArray) == 0x8);
struct Object_25 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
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
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_31 {
    float field_0;
    u8 unknown_4[0x4];
    Ref<Observer> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct PilotAvoidBands {
    u8 unknown_0[0x8];
    Object_31 field_8;
    u8 unknown_14[0xB0];
    s32 field_C4;
};
static_assert(sizeof(PilotAvoidBands) == 0xC8);
struct PilotBot {
    u8 unknown_0[0x4];
    PilotAvoidBands field_4;
    PilotAvoidBands field_CC;
    PilotAvoidBands field_194;
    u8 unknown_25C[0x10];
    u8 field_26C;
    u8 unknown_26D[0x3];
    s32 field_270;
    float field_274;
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x3];
    float field_280;
    float field_284;
    u8 field_288;
    u8 unknown_289[0x3];
    float field_28C;
    float field_290;
    u8 field_294;
    u8 unknown_295[0x3];
    float field_298;
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x3];
    float field_2A4;
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    float field_2C8;
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    u8 field_2DC;
    u8 unknown_2DD[0x7];
    u8 field_2E4;
    u8 field_2E5;
    u8 unknown_2E6[0x2];
    float field_2E8;
    float field_2EC;
    Ref<Object_32> field_2F0;
    Ref<EntityPose> entityPose_2F4;
    u8 unknown_2F8[0x4];
    Ref<UnitInstance> unitInstance_2FC;
    u8 unknown_300[0xE8];
    float field_3E8;
    float field_3EC;
};
static_assert(sizeof(PilotBot) == 0x3F0);
struct Object_32 {
    u8 unknown_0[0x9E4];
    float field_9E4;
    float field_9E8;
    float field_9EC;
    float field_9F0;
    float field_9F4;
};
static_assert(sizeof(Object_32) == 0x9F8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct EntityPose {
    u8 unknown_0[0x94];
    float field_94;
    float field_98;
    float field_9C;
    u8 unknown_A0[0x28];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_D0[0x2C];
    Vector3f field_FC;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x7C];
    float field_190;
    u8 unknown_194[0x3A4];
    Ref<Object_41> field_538;
    u8 unknown_53C[0x304];
    float field_840;
    u8 unknown_844[0x190];
    Ref<UnitInstance> unitInstance_9D4;
    u8 unknown_9D8[0x41C];
    Ref<Object_56> field_DF4;
};
static_assert(sizeof(EntityPose) == 0xDF8);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct BotTaskGun {
    Ref<BotTask> owner00;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    u8 unknown_10[0x10];
    float field_20;
    float field_24;
    float f28;
    Math f2c;
    Math f30;
    float f34;
    float f38;
    float f3c;
    float field_40;
    float f44;
    u8 b48;
    u8 b49;
    u8 b4a;
    u8 b4b;
    float f4c;
    float f50;
    float field_54;
    float field_58;
    Vector3f field_5C;
    float field_68;
    float field_6C;
    float field_70;
    Ref<UnitInstance> u74;
};
static_assert(sizeof(BotTaskGun) == 0x78);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_40 {
    u8 unknown_0[0x284];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x13];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x2F];
    s32 field_2D0;
    s32 field_2D4;
};
static_assert(sizeof(Object_40) == 0x2D8);
struct BotTask {
    u8 unknown_0[0x4];
    Object_40 ownerBot;
    u8 unknown_2DC[0x4];
    u8 field_2E0;
    u8 unknown_2E1[0x13];
    Ref<EntityPose> entityPose_2F4;
};
static_assert(sizeof(BotTask) == 0x2F8);
struct Object_41 {
    u8 unknown_0[0x1AC];
    float field_1AC;
    float field_1B0;
    u8 unknown_1B4[0xC];
    float field_1C0;
    float field_1C4;
};
static_assert(sizeof(Object_41) == 0x1C8);
struct Object_42 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_44 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_44) == 0x2C);
struct UnitInstance {
    float pose;
    float classId;
    float active;
    u8 unknown_C[0x3C0];
    s32 field_3CC;
    Ref<EntityPose> entityPose_3D0;
    u8 unknown_3D4[0xA20];
    Ref<Object_48> field_DF4;
};
static_assert(sizeof(UnitInstance) == 0xDF8);
struct Object_46 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_46) == 0x4C);
struct Object_47 {
    u8 unknown_0[0x604];
    s32 field_604;
    s32 field_608;
    s32 field_60C;
    s32 field_610;
    float field_614;
    u8 unknown_618[0x30];
    float field_648;
    float field_64C;
};
static_assert(sizeof(Object_47) == 0x650);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct GameTuning {
    Ref<EntityPose> vtable;
    u32 closeToCameraDist;
};
static_assert(sizeof(GameTuning) == 0x8);
struct Object_50 {
    u8 unknown_0[0x234];
    float field_234;
    s32 field_238;
    float field_23C;
    s32 field_240;
};
static_assert(sizeof(Object_50) == 0x244);
struct MotherShipSite {
    u8 unknown_0[0xB8];
    Ref<Session> session_B8;
};
static_assert(sizeof(MotherShipSite) == 0xBC);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct PilotPlan {
    u8 unknown_0[0x10];
    Ref<Object_54> turnScale2e8;
};
static_assert(sizeof(PilotPlan) == 0x14);
struct Object_54 {
    u8 unknown_0[0xC8];
    float field_C8;
};
static_assert(sizeof(Object_54) == 0xCC);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_56 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_56) == 0x38);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
