// xmenu63ee50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu63ee50e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct CallbackOwner;
struct Object_5;
struct HudMarkersScreen;
struct GuiManager;
struct Object_7;
struct Object_9;
struct InGameHudMarkers;
struct HudNameMarker;
struct Object_11;
struct Vector3f;
struct Object_13;
struct Object_15;
struct UnitInstance;
struct Object_17;
struct GlobalConfig;
struct Transform;
struct Unit;
struct Object_21;
struct Object_22;
struct HudMarker;
struct Object_24;
struct EntityPose;
struct Object_27;
struct Object_26;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_32;
struct Object_31;
struct Object_33;
struct GuiWidget;
struct HudSpectatorScreen;
struct InGameInterface;
struct Object_38;
struct InGameHudRootScreen;
struct Object_39;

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
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct HudMarkersScreen {
    s32 page;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x1F];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0xC];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    u8 unknown_6C[0x4];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    u8 unknown_7C[0x10];
    s32 field_8C;
    u8 unknown_90[0x4];
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u8 unknown_A0[0x4];
    Object_5 field_A4;
};
static_assert(sizeof(HudMarkersScreen) == 0xB0);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct InGameHudMarkers {
    u8 unknown_0[0x20];
    Ref<UnitInstance> groupTarget;
    u8 unknown_24[0x48];
    Object_9 leadMarkers;
    u8 unknown_78[0xC];
    u32 usedLeadMarkers;
    u8 unknown_88[0x4];
    s32 page;
};
static_assert(sizeof(InGameHudMarkers) == 0x90);
struct HudNameMarker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudNameMarker) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<GuiWidget> guiWidget_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Vector3f {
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
};
static_assert(sizeof(Vector3f) == 0x3C);
struct Object_13 {
    float field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    Vec3 field_1C;
    Ref<InGameHudMarkers> inGameHudMarkers_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    Ref<Object_24> field_40;
    Vector3f field_44;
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
};
static_assert(sizeof(Object_13) == 0xB0);
struct Object_15 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct UnitInstance {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    u32 field_CC;
};
static_assert(sizeof(UnitInstance) == 0xD0);
struct Object_17 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_17) == 0x18);
struct GlobalConfig {
    float field_0;
    float lookSensitivity;
    float field_8;
    u8 unknown_C[0x18C0];
    Ref<Object_31> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x10C];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x4D4];
    Ref<EntityPose> entityPose_1ED4;
};
static_assert(sizeof(GlobalConfig) == 0x1ED8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(Object_22) == 0x48);
struct HudMarker {
    float table;
    float isPlain;
    float closeParts;
    u8 unknown_C[0x14];
    Ref<Vec3> field_20;
    Ref<GlobalConfig> globalConfig_24;
};
static_assert(sizeof(HudMarker) == 0x28);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xA4];
    s32 field_1AC;
};
static_assert(sizeof(EntityPose) == 0x1B0);
struct Object_27 {
    u8 unknown_0[0x3];
    float field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_26 {
    u8 unknown_0[0x1];
    u8 items_1[7];
    float field_8;
    Ref<EntityPose> entityPose_C;
    Ref<void> field_10;
    Ref<String> field_14;
    Ref<Object_29> field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_28 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    float field_0;
    Ref<InGameHudMarkers> inGameHudMarkers_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_32 {
    u8 field_0;
};
static_assert(sizeof(Object_32) == 0x1);
struct Object_31 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x2C];
    Object_32 field_58;
    u8 unknown_59[0x1F];
    Object_32 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(Object_31) == 0x7C);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct HudSpectatorScreen {
    u8 unknown_0[0x4];
    u8 active;
    u8 unknown_5[0x3];
    s32 root;
};
static_assert(sizeof(HudSpectatorScreen) == 0xC);
struct InGameInterface {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(InGameInterface) == 0x20);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Ref<Unit>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct InGameHudRootScreen {
    u8 unknown_0[0x8C];
    Object_38 units;
    u8 unknown_98[0x4];
    Object_38 formation;
    u8 unknown_A8[0x1A];
    u8 selection;
    u8 unknown_C3[0x1];
    u16 field_C4;
    u8 unknown_C6[0x2];
};
static_assert(sizeof(InGameHudRootScreen) == 0xC8);
struct Object_39 {
    s32 field_0;
};
static_assert(sizeof(Object_39) == 0x4);
#pragma pack(pop)
}
