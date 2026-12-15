// xscene49f9b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene49f9b0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct TrafficRecord;
struct Object_4;
struct Object_5;
struct Object_6;
struct AwardIndexList;
struct Object_9;
struct PathRuntime;
struct Object_11;
struct Object_12;
struct Object_13;
struct SoldierType;
struct LuaObject;
struct SizedStoragePool;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct TrafficConfig;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Aabb3;
struct SceneTrafficRuntime;
struct Object_32;
struct Matrix;
struct Object_33;
struct EntityPose;
struct Object_37;
struct ScenePath;
struct UnitPathRuntime;
struct TrafficManager;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_47;
struct Object_46;
struct Object_48;
struct Aabb;
struct Object_50;
struct UnitTraffic;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct MissionEntity;
struct OwnedPathRuntime;
struct Object_58;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct TrafficRecord {
    s32 unit;
    s32 timer108;
    s32 dir10c;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 heading118;
    float distance11c;
    float weight120;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_2 field_34;
    Object_3 field_40;
};
static_assert(sizeof(TrafficRecord) == 0x4C);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    u32 field_34;
    u8 unknown_38[0x8];
    u32 field_40;
};
static_assert(sizeof(Object_6) == 0x44);
struct AwardIndexList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardIndexList) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct PathRuntime {
    s32 field_0;
    u8 unknown_4[0x1C];
    TrafficRecord field_20;
    u32 field_6C;
    u8 unknown_70[0x8];
    AwardIndexList field_78;
    u8 unknown_7C[0x10];
    TrafficRecord field_8C;
    u8 unknown_D8[0xC];
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    u8 unknown_F0[0x4];
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    u8 unknown_100[0x4];
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    Object_9 field_110;
    u8 unknown_120[0x4];
    s32 field_124;
    s32 field_128;
    s32 field_12C;
};
static_assert(sizeof(PathRuntime) == 0x130);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct SoldierType {
    s32 fireChance;
    u8 unknown_4[0x34];
    u8 field_38;
    u8 unknown_39[0x3];
    Object_11 field_3C;
    Object_12 field_4C;
    u32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    Object_13 field_6C;
};
static_assert(sizeof(SoldierType) == 0x7C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct TrafficConfig {
    s32 nativeVtable00;
    s32 field_4;
    u8 unknown_8[0x8];
    Object_18 field_10;
    Object_19 field_1C;
    Object_20 field_28;
    Object_21 field_34;
    Object_22 field_40;
    Object_23 field_4C;
};
static_assert(sizeof(TrafficConfig) == 0x58);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_25) == 0x24);
struct Object_26 {
    Ref<Object_26> field_0;
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_27) == 0x1C);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
    Ref<Object_28> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_28) == 0x20);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_29) == 0x20);
struct Aabb3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Aabb3) == 0x18);
struct SceneTrafficRuntime {
    s32 field_0;
    u8 unknown_4[0x1C];
    Ref<ScenePath> scenePath_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0xAC];
    Ref<Object_32> field_D8;
    u8 unknown_DC[0x5C];
    float field_138;
    float field_13C;
    float field_140;
    u8 unknown_144[0x8];
    s32 field_14C;
    Aabb3 field_150;
    Ref<Object_33> field_168;
    s32 field_16C;
};
static_assert(sizeof(SceneTrafficRuntime) == 0x170);
struct Object_32 {
    u8 unknown_0[0x48];
    Ref<Object_33> field_48;
};
static_assert(sizeof(Object_32) == 0x4C);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_33 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x4];
    Ref<Object_33> field_44;
    u8 unknown_48[0x2C];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_33) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct ScenePath {
    u8 unknown_0[0x4];
    Object_37 pointers;
};
static_assert(sizeof(ScenePath) == 0x10);
struct UnitPathRuntime {
    s32 field_0;
    u8 unknown_4[0x1C];
    Ref<ScenePath> scenePath_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x58];
    float field_84;
    u8 unknown_88[0xC4];
    s32 field_14C;
    float field_150;
    float field_154;
    float field_158;
    float field_15C;
    float field_160;
    float field_164;
    float field_168;
    float field_16C;
    float field_170;
    float field_174;
    float field_178;
    float field_17C;
};
static_assert(sizeof(UnitPathRuntime) == 0x180);
struct TrafficManager {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(TrafficManager) == 0x14);
struct Object_40 {
    s32 field_0;
    Ref<SceneTrafficRuntime> sceneTrafficRuntime_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x4];
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    s32 field_0;
    Ref<Aabb> aabb_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_45) == 0x14);
struct Object_47 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_50>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_46 {
    Ref<Object_46> field_0;
    Ref<Object_46> field_4;
    Ref<Object_46> field_8;
    u32 field_C;
    Object_47 field_10;
    u8 unknown_1C[0x5];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_46) == 0x24);
struct Object_48 {
    Ref<Object_42> field_0;
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Aabb {
    u8 unknown_0[0xC];
    u32 hi;
};
static_assert(sizeof(Aabb) == 0x10);
struct Object_50 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    Ref<Object_53> field_20;
    s32 field_24;
    u8 unknown_28[0x4C];
    s32 field_74;
    u8 unknown_78[0x8];
    u32 field_80;
    u8 unknown_84[0x4];
    Ref<u32> field_88;
};
static_assert(sizeof(Object_50) == 0x8C);
struct UnitTraffic {
    u8 unknown_0[0x1C];
    Object_42 field_1C;
};
static_assert(sizeof(UnitTraffic) == 0x24);
struct Object_52 {
    Ref<void> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_53 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 field_10C;
    u8 unknown_10D[0x42B];
    s32 field_538;
};
static_assert(sizeof(Object_53) == 0x53C);
struct Object_54 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_55 {
    u8 unknown_0[0x4];
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_55) == 0xC);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct OwnedPathRuntime {
    s32 field_0;
    u8 unknown_4[0x148];
    s32 field_14C;
};
static_assert(sizeof(OwnedPathRuntime) == 0x150);
struct Object_58 {
    u8 unknown_0[0x21D0];
    s32 field_21D0;
};
static_assert(sizeof(Object_58) == 0x21D4);
#pragma pack(pop)
}
