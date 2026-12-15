// xweapons6e39e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e39e0 {
#pragma pack(push, 1)
struct GunFireMessage;
struct BitCursor;
struct MBombPlatform;
struct Object_4;
struct Object_5;
struct Projectile;
struct Object_7;
struct BombProjectile;
struct Object_9;
struct PointEffect;
struct Object_11;
struct MMultipleBombPlatform;
struct Gun;
struct Matrix;
struct SessionMessage;
struct Object_16;
struct Object_17;
struct Object_18;
struct Owner;
struct EntityPose;
struct Object_21;
struct PilotBot;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_28;
struct Object_27;
struct Object_29;
struct RetainedReference;
struct Vector3f;
struct FlakProjectile;
struct Object_33;
struct BulletBase;
struct SaveWriter;
struct ObserverMember9348;
struct Object_37;
struct Object_38;
struct ProjectileTickableEntity;
struct Object_40;
struct LuaReader;
struct Object_42;
struct Node;
struct Object_44;
struct MissionScoring;
struct Object_46;
struct WarningManager;

struct GunFireMessage {
    s32 field_0;
    u8 unknown_4[0x18];
    u32 field_1C;
    u32 field_20;
};
static_assert(sizeof(GunFireMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct MBombPlatform {
    u8 unknown_0[0x3C];
    Ref<Object_5> field_3C;
    u8 unknown_40[0x1D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x2E8];
    Ref<Object_9> field_3F0;
    Ref<Object_11> field_3F4;
    Ref<Object_7> field_3F8;
    u8 unknown_3FC[0x88];
    s32 field_484;
};
static_assert(sizeof(MBombPlatform) == 0x488);
struct Object_4 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
    u8 unknown_19F0[0xC];
    s32 field_19FC;
    u8 unknown_1A00[0x4D4];
    Ref<Object_26> field_1ED4;
    u8 unknown_1ED8[0x10C];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_4) == 0x21A4);
struct Object_5 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_5) == 0x58);
struct Projectile {
    u8 unknown_0[0x60];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    u8 unknown_78[0x54];
    Ref<BombProjectile> bombProjectile_CC;
};
static_assert(sizeof(Projectile) == 0xD0);
struct Object_7 {
    u8 unknown_0[0x34];
    Ref<Object_46> field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct BombProjectile {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x6C];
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
    u8 unknown_10C[0x68];
    u16 field_174;
    u8 unknown_176[0x1A2];
    float field_318;
    float field_31C;
    float field_320;
    u8 unknown_324[0x13C];
    s32 field_460;
};
static_assert(sizeof(BombProjectile) == 0x464);
struct Object_9 {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_9) == 0x5C);
struct PointEffect {
    u32 table;
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
    Ref<Node> node_C;
    u8 unknown_10[0x10];
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    u8 unknown_30[0x10];
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0xC];
    float field_54;
    u8 unknown_58[0x10];
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(PointEffect) == 0x74);
struct Object_11 {
    u8 unknown_0[0xE4];
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(Object_11) == 0xE8);
struct MMultipleBombPlatform {
    u8 unknown_0[0x48];
    s32 field_48;
    u8 unknown_4C[0x7C];
    u8 field_C8;
    u8 unknown_C9[0x13];
    float field_DC;
    float field_E0;
    float field_E4;
    u8 unknown_E8[0x308];
    Ref<Owner> owner_3F0;
    Ref<Object_25> field_3F4;
    Ref<Object_18> field_3F8;
    u8 unknown_3FC[0x4];
    float field_400;
    float field_404;
    u8 unknown_408[0x78];
    float field_480;
    s32 field_484;
    u8 unknown_488[0x4];
    float field_48C;
    float field_490;
    float field_494;
    u8 unknown_498[0x2];
    u16 field_49A;
    s32 field_49C;
    float field_4A0;
    float field_4A4;
    float field_4A8;
    float field_4AC;
    float field_4B0;
    float field_4B4;
    float field_4B8;
    float field_4BC;
    float field_4C0;
    float field_4C4;
    float field_4C8;
    float field_4CC;
    float field_4D0;
    float field_4D4;
    float field_4D8;
    float field_4DC;
    float field_4E0;
    float field_4E4;
    float field_4E8;
    Vec3 field_4EC;
    u8 field_4F8;
    u8 unknown_4F9[0x3];
    float field_4FC;
    float field_500;
    float field_504;
    float field_508;
    float field_50C;
    float field_510;
};
static_assert(sizeof(MMultipleBombPlatform) == 0x514);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_16 {
    Ref<Owner> owner_0;
    Ref<float> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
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
};
static_assert(sizeof(Object_17) == 0x74);
struct Object_18 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    Ref<Owner> owner_C;
    u8 unknown_10[0x24];
    s32 field_34;
};
static_assert(sizeof(Object_18) == 0x38);
struct Owner {
    u8 unknown_0[0x4];
    s32 section;
    u8 unknown_8[0x1A8];
    s32 field_1B0;
    u8 unknown_1B4[0x2F0];
    s32 field_4A4;
    u8 unknown_4A8[0x94C];
    Ref<PilotBot> pilotBot_DF4;
};
static_assert(sizeof(Owner) == 0xDF8);
struct EntityPose {
    u32 table;
    Ref<void> field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x34];
    s32 field_44;
    u8 unknown_48[0x2C];
    u32 local;
    u8 unknown_78[0x50];
    u8 worldValid;
    u8 unknown_C9[0x3];
    PointEffect world;
    u8 unknown_140[0x1D4];
    Ref<Object_24> field_314;
};
static_assert(sizeof(EntityPose) == 0x318);
struct Object_21 {
    u8 unknown_0[0x1B0];
    u32 field_1B0;
    u8 unknown_1B4[0x820];
    s32 field_9D4;
    u8 unknown_9D8[0x4B4];
    float field_E8C;
    s32 field_E90;
};
static_assert(sizeof(Object_21) == 0xE94);
struct PilotBot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotBot) == 0x4);
struct Object_23 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
    u8 unknown_20[0x25];
    u8 field_45;
    u8 unknown_46[0x66];
    Ref<Object_27> field_AC;
    u8 unknown_B0[0x1C];
    Ref<BombProjectile> bombProjectile_CC;
};
static_assert(sizeof(Object_23) == 0xD0);
struct Object_24 {
    u8 unknown_0[0xE0];
    float field_E0;
};
static_assert(sizeof(Object_24) == 0xE4);
struct Object_25 {
    u8 unknown_0[0xDC];
    float field_DC;
};
static_assert(sizeof(Object_25) == 0xE0);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_28 {
    Ref<Object_27> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_27 {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
    Object_28 field_3D0;
};
static_assert(sizeof(Object_27) == 0x3D8);
struct Object_29 {
    u8 unknown_0[0x3D0];
    Ref<Object_21> field_3D0;
};
static_assert(sizeof(Object_29) == 0x3D4);
struct RetainedReference {
    s32 field_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct FlakProjectile {
    u8 unknown_0[0x170];
    Ref<Object_38> field_170;
    Ref<PointEffect> pointEffect_174;
    float field_178;
    float field_17C;
    float field_180;
    u8 unknown_184[0x10];
    Ref<PointEffect> pointEffect_194;
    RetainedReference field_198;
    Vector3f field_19C;
    u8 unknown_1A0[0x14];
    u8 field_1B4;
    u8 unknown_1B5[0x17];
    u8 field_1CC;
    u8 unknown_1CD[0x6F];
    s32 field_23C;
    float field_240;
    u8 unknown_244[0x34];
    u8 field_278;
    u8 unknown_279[0x3];
    float field_27C;
    Ref<Object_33> field_280;
};
static_assert(sizeof(FlakProjectile) == 0x284);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct BulletBase {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
    u32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0xC];
    u32 field_38;
    u8 unknown_3C[0x8];
    u8 field_44;
    u8 unknown_45[0xF];
    float field_54;
    float field_58;
    u8 unknown_5C[0x38];
    float field_94;
    u8 unknown_98[0x18];
    u16 field_B0;
    u8 unknown_B2[0x2];
    u32 field_B4;
    u8 unknown_B8[0x18];
    float field_D0;
};
static_assert(sizeof(BulletBase) == 0xD4);
struct SaveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveWriter) == 0x4);
struct ObserverMember9348 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(ObserverMember9348) == 0x18);
struct Object_37 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Matrix field_18;
    u8 unknown_1C[0x1C];
    float field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_37) == 0x54);
struct Object_38 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_38) == 0x30);
struct ProjectileTickableEntity {
    u8 unknown_0[0xC0];
    Ref<Object_44> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0xA0];
    BulletBase field_170;
    u8 unknown_244[0x3C];
    Ref<PointEffect> pointEffect_280;
};
static_assert(sizeof(ProjectileTickableEntity) == 0x284);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_40) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_42 {
    u8 unknown_0[0xA8];
    s32 field_A8;
};
static_assert(sizeof(Object_42) == 0xAC);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
