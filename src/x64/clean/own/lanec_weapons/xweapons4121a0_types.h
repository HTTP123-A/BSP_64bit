// xweapons4121a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4121a0 {
#pragma pack(push, 1)
struct Object_1;
struct CommandTarget;
struct Object_3;
struct Object_4;
struct Geometry;
struct Entity;
struct Unit;
struct Object_8;
struct Object_9;
struct Object_10;
struct Ship;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Math;
struct UnitController;
struct Object_18;
struct Object_19;
struct Object;
struct Matrix;
struct Node;
struct Object_23;
struct WeaponDirector;
struct ShipAiPathPlan;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_30;
struct ShipAi;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct ShipClass;
struct FoliageGroupManager;
struct ShaderConstants;
struct Transform;
struct Object_41;
struct Object_42;
struct ParticleClock;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_48;
struct FogOwner;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_54;
struct LightEnvironment;
struct Light;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct Object_60;
struct Object_61;
struct UnitOrderRing;
struct Object_63;
struct Object_64;
struct Object_65;
struct Object_66;
struct Object_67;
struct DrawSection;
struct Object_69;
struct Object_70;
struct Object_71;
struct Object_72;
struct Plane;
struct UnitInstance;
struct Object_75;
struct Foliage;
struct D3D9Renderer;
struct RenderService;

struct Object_1 {
    u8 unknown_0[0x68];
    float field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
};
static_assert(sizeof(Object_1) == 0x70);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_3 {
    u8 unknown_0[0x538];
    Ref<Object_4> field_538;
};
static_assert(sizeof(Object_3) == 0x53C);
struct Object_4 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_4) == 0xA4);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Unit {
    u8 unknown_0[0x6D4];
    float torpedoAhead;
};
static_assert(sizeof(Unit) == 0x6D8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Ship {
    u8 unknown_0[0x3EC];
    Ref<Object_12> field_3EC;
};
static_assert(sizeof(Ship) == 0x3F0);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x414];
    s32 field_414;
    u8 unknown_418[0x30];
    s32 field_448;
};
static_assert(sizeof(Object_13) == 0x44C);
struct Object_14 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Math) == 0x10);
struct UnitController {
    u8 unknown_0[0x1C];
    Ref<UnitInstance> poseRow0Y;
    u8 unknown_20[0xC];
    Ref<Object> object_2C;
    u8 unknown_30[0x50];
    Math field_80;
};
static_assert(sizeof(UnitController) == 0x90);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_19) == 0x24);
struct Object {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Node {
    u8 unknown_0[0x5C];
    s32 flags;
    u8 unknown_60[0x40];
    Ref<Object_23> sizeFromParent;
    u8 unknown_A4[0x4C];
    Matrix world;
};
static_assert(sizeof(Node) == 0xF4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x1A4];
    s32 items_1A4[1];
};
static_assert(sizeof(WeaponDirector) == 0x1A8);
struct ShipAiPathPlan {
    u8 unknown_0[0x20];
    Ref<Object_27> first;
    Ref<Object_27> current;
    u8 unknown_28[0xC];
    s32 value2c4;
};
static_assert(sizeof(ShipAiPathPlan) == 0x38);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    Ref<Object_27> field_20;
    Ref<Object_27> field_24;
    u8 unknown_28[0xC];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0xC];
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_27) == 0x54);
struct Object_29 {
    u8 field_0;
    u8 unknown_1[0x2B];
    u32 field_2C;
};
static_assert(sizeof(Object_29) == 0x30);
struct Object_30 {
    u8 unknown_0[0x81C];
    u8 field_81C;
    u8 unknown_81D[0x2B];
    u8 field_848;
    u8 unknown_849[0x3];
};
static_assert(sizeof(Object_30) == 0x84C);
struct ShipAi {
    u8 turnBudget08[388];
    u32 field_184;
    u8 unknown_188[0x3C];
    s32 field_1C4;
    s32 field_1C8;
    u8 unknown_1CC[0x4];
    Math field_1D0;
    u8 unknown_1E0[0x144];
    u32 field_324;
    u8 unknown_328[0x14];
    float field_33C;
    u8 unknown_340[0x4];
    float field_344;
    Math field_348;
    u8 unknown_358[0x4];
    s32 field_35C;
    u8 unknown_360[0x4];
    u8 field_364;
    u8 unknown_365[0x3];
    float field_368;
    u8 field_36C;
    u8 unknown_36D[0x3];
    s32 field_370;
    float field_374;
    s32 field_378;
    float field_37C;
    float field_380;
    float field_384;
    u8 unknown_388[0x3C];
    float field_3C4;
    u8 unknown_3C8[0x2D];
    u8 field_3F5;
    u8 unknown_3F6[0x6];
    Ref<UnitOrderRing> unitOrderRing_3FC;
    u8 unknown_400[0x41C];
    u8 items_81C[308];
    Object_29 field_950;
    u8 unknown_980[0x104];
    Math field_A84;
    u8 unknown_A94[0x6C];
    Ref<Object_31> field_B00;
    u8 unknown_B04[0x1760];
    Ref<Object_75> field_2264;
};
static_assert(sizeof(ShipAi) == 0x2268);
struct Object_31 {
    u8 unknown_0[0x184];
    u8 field_184;
    u8 unknown_185[0x3];
};
static_assert(sizeof(Object_31) == 0x188);
struct Object_32 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct ShipClass {
    u8 unknown_0[0x520];
    float field_520;
};
static_assert(sizeof(ShipClass) == 0x524);
struct FoliageGroupManager {
    u8 unknown_0[0x2C];
    float field_2C;
};
static_assert(sizeof(FoliageGroupManager) == 0x30);
struct ShaderConstants {
    u8 unknown_0[0x40];
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    u8 unknown_8C[0x4];
    float field_90;
    float field_94;
    float field_98;
    u8 unknown_9C[0x4];
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    u8 unknown_CC[0x4];
    float field_D0;
    float field_D4;
    float field_D8;
    u8 unknown_DC[0x4];
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
};
static_assert(sizeof(ShaderConstants) == 0xF0);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0x2C];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x48];
    u8 field_174;
    u8 unknown_175[0xF];
    Ref<FogOwner> fogOwner_184;
    u8 unknown_188[0x10];
    s32 field_198;
    u8 unknown_19C[0x28];
    float field_1C4;
};
static_assert(sizeof(Transform) == 0x1C8);
struct Object_41 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x2C];
    float field_40;
    u8 unknown_44[0xC];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
};
static_assert(sizeof(Object_41) == 0x80);
struct Object_42 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x4C];
    float field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0x4];
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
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
    float field_10C;
    float field_110;
    float field_114;
    float field_118;
    float field_11C;
    float field_120;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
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
    u8 unknown_17C[0x4];
    float field_180;
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    u8 unknown_1A8[0x8];
    float field_1B0;
    float field_1B4;
    float field_1B8;
    u8 unknown_1BC[0x4];
    s32 field_1C0;
    s32 field_1C4;
    s32 field_1C8;
    s32 field_1CC;
    float field_1D0;
    float field_1D4;
    u8 unknown_1D8[0x8];
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
};
static_assert(sizeof(Object_42) == 0x1F0);
struct ParticleClock {
    u8 unknown_0[0x4];
    float lifetimeVtable;
};
static_assert(sizeof(ParticleClock) == 0x8);
struct Object_44 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_44) == 0x1C);
struct Object_45 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_45) == 0x10);
struct Object_46 {
    u8 unknown_0[0x24];
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
};
static_assert(sizeof(Object_46) == 0x2C);
struct Object_48 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_48) == 0x10);
struct FogOwner {
    u8 unknown_0[0x18];
    Object_48 field_18;
    u8 unknown_28[0x5C];
    float field_84;
};
static_assert(sizeof(FogOwner) == 0x88);
struct Object_49 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_49) == 0x10);
struct Object_50 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_50) == 0x10);
struct Object_51 {
    u8 unknown_0[0x10];
    Ref<LightEnvironment> lightEnvironment_10;
    u8 unknown_14[0x8];
    Ref<Ref<Object_52>> field_1C;
};
static_assert(sizeof(Object_51) == 0x20);
struct Object_52 {
    u8 unknown_0[0x8];
    Ref<Light> light_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_54 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_54) == 0x10);
struct LightEnvironment {
    u8 unknown_0[0x28];
    Object_54 field_28;
};
static_assert(sizeof(LightEnvironment) == 0x38);
struct Light {
    u8 unknown_0[0x184];
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    s32 field_194;
    s32 field_198;
    s32 field_19C;
    s32 field_1A0;
    u8 unknown_1A4[0x10];
    s32 field_1B4;
    s32 field_1B8;
    s32 field_1BC;
    s32 field_1C0;
    u8 unknown_1C4[0x1C];
    float field_1E0;
    float field_1E4;
    float field_1E8;
};
static_assert(sizeof(Light) == 0x1EC);
struct Object_56 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_56) == 0x10);
struct Object_57 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_57) == 0x10);
struct Object_58 {
    u8 unknown_0[0x38];
    float field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x100];
    float field_144;
    float field_148;
    float field_14C;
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
    float field_180;
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    float field_1A8;
    float field_1AC;
    float field_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    float field_1C0;
    float field_1C4;
    float field_1C8;
    float field_1CC;
    float field_1D0;
    float field_1D4;
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
    float field_1F0;
    float field_1F4;
    float field_1F8;
    float field_1FC;
    float field_200;
    float field_204;
    float field_208;
    float field_20C;
    float field_210;
    float field_214;
    float field_218;
    float field_21C;
    float field_220;
    float field_224;
    float field_228;
    float field_22C;
    float field_230;
    float field_234;
    float field_238;
    float field_23C;
    float field_240;
    u8 unknown_244[0x14C];
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
};
static_assert(sizeof(Object_58) == 0x3A0);
struct Object_59 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_59) == 0x4);
struct Object_60 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_60) == 0x4);
struct Object_61 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_61) == 0x10);
struct UnitOrderRing {
    u8 unknown_0[0x97C];
    s32 field_97C;
    u8 unknown_980[0x4C];
    float field_9CC;
    u8 unknown_9D0[0x648];
    Ref<UnitController> unitController_1018;
    u8 unknown_101C[0x10];
    float field_102C;
    u8 unknown_1030[0x4];
    float field_1034;
};
static_assert(sizeof(UnitOrderRing) == 0x1038);
struct Object_63 {
    u8 unknown_0[0x5E];
    u8 field_5E;
    u8 unknown_5F[0x125];
    u8 field_184;
    u8 unknown_185[0xE93];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(Object_63) == 0x101C);
struct Object_64 {
    u8 unknown_0[0x4];
    Ref<Object_67> field_4;
};
static_assert(sizeof(Object_64) == 0x8);
struct Object_65 {
    Ref<Object_64> field_0;
    Ref<Object_67> field_4;
};
static_assert(sizeof(Object_65) == 0x8);
struct Object_66 {
    Ref<Object_64> field_0;
    Ref<Object_67> field_4;
};
static_assert(sizeof(Object_66) == 0x8);
struct Object_67 {
    Ref<Object_67> field_0;
    Ref<Object_67> field_4;
    Ref<Object_67> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_67) == 0x14);
struct DrawSection {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(DrawSection) == 0x20);
struct Object_69 {
    u8 unknown_0[0x4];
    Ref<Object_72> field_4;
};
static_assert(sizeof(Object_69) == 0x8);
struct Object_70 {
    Ref<Object_69> field_0;
    Ref<Object_72> field_4;
};
static_assert(sizeof(Object_70) == 0x8);
struct Object_71 {
    Ref<Object_69> field_0;
    Ref<Object_72> field_4;
};
static_assert(sizeof(Object_71) == 0x8);
struct Object_72 {
    Ref<Object_72> field_0;
    Ref<Object_72> field_4;
    Ref<Object_72> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_72) == 0x14);
struct Plane {
    float vtable;
    float field_4;
    float unit;
    float distance;
};
static_assert(sizeof(Plane) == 0x10);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Object_75 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_75) == 0x4);
struct Foliage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Foliage) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
