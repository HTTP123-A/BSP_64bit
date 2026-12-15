// xscene428d30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene428d30 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct HudWeaponGroupScreen;
struct Object_10;
struct Unit;
struct StationaryProp;
struct Object_13;
struct Object_15;
struct LuaReader;
struct Matrix;
struct Object_14;
struct Object_18;
struct SceneProperty;
struct ScenePropertyBag;
struct Object_21;
struct Vector3f;
struct Object_23;
struct HudWeaponGroupState;
struct Object_26;
struct Object_27;
struct HudWeaponGroup;
struct SpatialIndex;
struct Aim;
struct Gun;
struct Object_31;
struct Object_32;
struct Lighting;
struct HitRecord;
struct Object_34;
struct Object_37;
struct EntityPose;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Entity;
struct GunPlatform;
struct Object_44;
struct Object_45;
struct Object_46;
struct RefCountedPointerArray;
struct GuiWidget;
struct Object_49;
struct GunAimMessage79;
struct EntityList;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct SceneClassMap;
struct Object_58;
struct CString;
struct BitCursor;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_64;
struct Object_65;
struct Object_66;
struct Object_67;
struct EntityRegistry;
struct Object_69;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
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
    u8 unknown_8[0x8];
    s32 field_10;
    Ref<Object_3> field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_9 {
    Ref<Object_63> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x20];
    Ref<Object_10> entries;
    s32 field_24;
    u8 unknown_28[0x18];
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0x14];
    Object_9 field_5C;
    u8 unknown_64[0x5C];
    Ref<Object_64> field_C0;
    Ref<Object_65> field_C4;
    Ref<Object_66> field_C8;
    Ref<Object_67> field_CC;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0xD0);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct StationaryProp {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x1];
    u8 field_5D;
    u8 unknown_5E[0x12];
    s32 field_70;
    u8 unknown_74[0x4C];
    Ref<Object_18> field_C0;
};
static_assert(sizeof(StationaryProp) == 0xC4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    Ref<Object_15> field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_15 {
    float field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_14 {
    u8 unknown_0[0x2];
    u8 field_2;
    Object_15 field_3;
    u8 unknown_7[0x5];
    Object_15 field_C;
    LuaReader field_10;
    u8 unknown_14[0x10];
    Matrix field_24;
    u8 unknown_28[0x3C];
    u32 field_64;
};
static_assert(sizeof(Object_14) == 0x68);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_21 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
    u8 unknown_19D0[0x2C];
    Ref<Object_45> field_19FC;
};
static_assert(sizeof(Object_21) == 0x1A00);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_23 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_23) == 0x20);
struct HudWeaponGroupState {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 field_34;
    u8 field_35;
    u8 unknown_36[0x2];
};
static_assert(sizeof(HudWeaponGroupState) == 0x38);
struct Object_26 {
    Ref<Ref<GuiWidget>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    Ref<Ref<GuiWidget>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct HudWeaponGroup {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    Ref<Object_37> field_20;
    s32 field_24;
    u8 unknown_28[0x18];
    Ref<EntityPose> entityPose_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    u8 unknown_50[0x4];
    Ref<Object_39> field_54;
    u8 unknown_58[0x7D];
    u8 field_D5;
    u8 unknown_D6[0x2];
    Ref<GuiWidget> guiWidget_D8;
    u8 unknown_DC[0x4];
    u8 field_E0;
    u8 unknown_E1[0x3];
    Object_26 field_E4;
    Object_27 field_F0;
    Ref<GuiWidget> guiWidget_FC;
};
static_assert(sizeof(HudWeaponGroup) == 0x100);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Aim {
    u8 unknown_0[0x538];
    s32 field_538;
};
static_assert(sizeof(Aim) == 0x53C);
struct Gun {
    u8 unknown_0[0x44];
    Ref<Gun> next;
    u8 unknown_48[0x15];
    u8 inactive;
    u8 unknown_5E[0x32E];
    s32 mountIndex;
    u8 unknown_390[0x60];
    Ref<Object_69> owner;
    Ref<Object_38> gunClass;
    Ref<Object_40> bulletRecord;
    u8 unknown_3FC[0x18];
    Ref<float> reloadTimers;
    Ref<float> secondaryTimers;
    u8 unknown_41C[0x34];
    float field_450;
    u8 unknown_454[0x20];
    float field_474;
    u8 unknown_478[0x8];
    u32 field_480;
    u32 now;
    u8 unknown_488[0x8];
    u8 artilleryRange;
    u8 unknown_491[0x3];
};
static_assert(sizeof(Gun) == 0x494);
struct Object_31 {
    float field_0;
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u32 field_0;
    float field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Lighting {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Lighting) == 0xC);
struct HitRecord {
    Ref<Entity> unit;
};
static_assert(sizeof(HitRecord) == 0x4);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
    u8 unknown_10[0x8];
    HitRecord field_18;
};
static_assert(sizeof(Object_34) == 0x1C);
struct Object_37 {
    u8 unknown_0[0x14];
    u8 items_14[1];
    u8 unknown_15[0x1F];
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_37) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_37 world;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_38 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_38) == 0x84);
struct Object_39 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_39) == 0x58);
struct Object_40 {
    u8 unknown_0[0x34];
    Ref<Object_41> field_34;
};
static_assert(sizeof(Object_40) == 0x38);
struct Object_41 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_41) == 0x54);
struct Entity {
    u8 unknown_0[0x71C];
    Ref<Entity> entity_71C;
    u8 unknown_720[0xB0];
    s32 field_7D0;
};
static_assert(sizeof(Entity) == 0x7D4);
struct GunPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunPlatform) == 0x4);
struct Object_44 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Object_31 field_18;
    u8 unknown_1C[0x4];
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
    u32 field_48;
    Ref<s32> field_4C;
    s32 field_50;
    s32 field_54;
    u32 field_58;
    Ref<s32> field_5C;
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(Object_44) == 0x68);
struct Object_45 {
    u8 unknown_0[0x1C4];
    float field_1C4;
};
static_assert(sizeof(Object_45) == 0x1C8);
struct Object_46 {
    u8 unknown_0[0x48];
    Ref<Gun> gun_48;
    u8 unknown_4C[0x4EC];
    s32 field_538;
};
static_assert(sizeof(Object_46) == 0x53C);
struct RefCountedPointerArray {
    Ref<Ref<Object_49>> field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_49 {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_49) == 0x10);
struct GunAimMessage79 {
    s32 group;
    s32 camera;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 held34;
    float target38;
    float yaw2c;
    float pitch30;
    float anglesCarried;
    float field_30;
    u8 field_34;
    u8 field_35;
    u8 field_36;
    u8 unknown_37[0x1];
    u16 field_38;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(GunAimMessage79) == 0x3C);
struct EntityList {
    s32 field_0;
    Ref<Object_52> field_4;
    Ref<Object_53> field_8;
};
static_assert(sizeof(EntityList) == 0xC);
struct Object_52 {
    Ref<Object_53> field_0;
    Ref<Object_52> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_53 {
    u8 unknown_0[0x4];
    Ref<Object_52> field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_54) == 0xC);
struct Object_55 {
    Ref<Object_54> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_55) == 0xC);
struct SceneClassMap {
    u8 unknown_0[0x8];
    Ref<Object_58> value[1];
};
static_assert(sizeof(SceneClassMap) == 0xC);
struct Object_58 {
    Ref<Object_13> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_58> field_C;
};
static_assert(sizeof(Object_58) == 0x10);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_61 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_62) == 0x8);
struct Object_63 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_63) == 0x4);
struct Object_64 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_64) == 0x4);
struct Object_65 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_65) == 0x4);
struct Object_66 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_66) == 0x4);
struct Object_67 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_67) == 0x4);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
struct Object_69 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_69) == 0x4);
#pragma pack(pop)
}
