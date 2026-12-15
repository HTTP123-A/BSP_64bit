// xnetwork6e8320_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6e8320 {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Exception_std;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Vector3f;
struct Object_9;
struct BotApproachTargetRef;
struct BotApproachTorpedo;
struct Vector2f;
struct Object_11;
struct Object_13;
struct WeaponController;
struct EntityPose;
struct AvoidZoneLayer;
struct Object_17;
struct BulletClassCache;
struct Object_19;
struct BotTaskTorpedo;
struct Object_21;
struct Object_22;
struct GuiTextureRef;
struct BulletClass;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct PlaneNeighbours;
struct World;

struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    u8 unknown_0[0x18];
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_9 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachTorpedo {
    u8 unknown_0[0x4];
    Ref<WeaponController> weaponController_4;
    u8 unknown_8[0x4];
    Ref<Object_13> field_C;
    u8 unknown_10[0x20];
    u8 items_30[5];
    u8 unknown_35[0x1F];
    u8 field_54;
    u8 unknown_55[0x3];
    s32 field_58;
    float field_5C;
    u8 unknown_60[0x4];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    u8 unknown_84[0x4];
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    u8 unknown_9C[0xC];
    u8 field_A8;
    u8 field_A9;
    u8 field_AA;
    u8 unknown_AB[0x1];
    float field_AC;
    float field_B0;
    BotApproachTargetRef field_B4;
    u8 unknown_B8[0x14];
    Ref<EntityPose> entityPose_CC;
    u8 unknown_D0[0x28];
    float field_F8;
    u8 unknown_FC[0x2C];
    float field_128;
    float field_12C;
    u8 unknown_130[0x1];
    u8 field_131;
    u8 field_132;
    u8 unknown_133[0x1];
    float field_134;
};
static_assert(sizeof(BotApproachTorpedo) == 0x138);
struct Vector2f {
    double field_0;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_11 {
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
    u8 unknown_28[0x4];
    float field_2C;
    float field_30;
    float field_34;
    Ref<AvoidZoneLayer> avoidZoneLayer_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    Vector2f field_50;
    u8 unknown_58[0x4];
    float field_5C;
    float field_60;
};
static_assert(sizeof(Object_11) == 0x64);
struct Object_13 {
    u8 unknown_0[0x34C];
    Ref<AvoidZoneLayer> avoidZoneLayer_34C;
    u8 unknown_350[0x19];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
    float field_39C;
    u8 unknown_3A0[0xD];
    u8 field_3AD;
    u8 unknown_3AE[0x22];
    Ref<WeaponController> weaponController_3D0;
};
static_assert(sizeof(Object_13) == 0x3D4);
struct WeaponController {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0xB48];
    Ref<PlaneNeighbours> planeNeighbours_C50;
};
static_assert(sizeof(WeaponController) == 0xC54);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct AvoidZoneLayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneLayer) == 0x4);
struct Object_17 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
};
static_assert(sizeof(Object_17) == 0x19D0);
struct BulletClassCache {
    Ref<Ref<Object_19>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(BulletClassCache) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct BotTaskTorpedo {
    u8 unknown_0[0x310];
    Ref<Object_21> field_310;
};
static_assert(sizeof(BotTaskTorpedo) == 0x314);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<GuiTextureRef> guiTextureRef_4;
    Ref<GuiTextureRef> guiTextureRef_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct GuiTextureRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiTextureRef) == 0x4);
struct BulletClass {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x8];
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    float field_68;
    u8 unknown_6C[0xC];
    s32 field_78;
    s32 field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    u8 unknown_AC[0x1C];
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(BulletClass) == 0xCC);
struct Object_25 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    u16 field_4;
    u32 field_6;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_31) == 0x18);
struct Object_32 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_33) == 0x18);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
    Ref<Object_32> field_8;
    Ref<Object_32> field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_32> field_10;
};
static_assert(sizeof(Object_36) == 0x14);
struct Object_37 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_32> field_10;
};
static_assert(sizeof(Object_39) == 0x14);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
    Ref<Object_41> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct PlaneNeighbours {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneNeighbours) == 0x4);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
