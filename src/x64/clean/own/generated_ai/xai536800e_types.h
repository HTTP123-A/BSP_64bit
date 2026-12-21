// xai536800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai536800e {
#pragma pack(push, 1)
struct Simple3dScene;
struct CallbackOwner;
struct Object_4;
struct Object_5;
struct HudFormationScreen;
struct Object_6;
struct InGameInterface;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct CharacterString;
struct Logic_error_std;
struct Object_14;
struct Object_15;
struct Observer;
struct Object_17;
struct GuiManager;
struct Object_19;
struct Object_20;
struct Object_21;
struct HudMap;
struct SceneNode;
struct Object_24;
struct Object_26;
struct UnitGroup;
struct Object_29;
struct EntityPose;
struct Object_30;
struct Object_31;
struct AwardTracker;
struct GuiWidget;
struct Object_34;
struct SizedStoragePool;
struct HudWeaponGroupScreen;
struct Unit;
struct Object_39;
struct HudMapArrowWidget;
struct Object_40;
struct Object_41;
struct GuiCurve;
struct Object_43;
struct Object_44;
struct ObservedOwnerBase;
struct SupportSites;
struct Object_47;
struct Object_48;
struct ShipAi;
struct Vector2f;
struct Object_50;
struct Object_52;
struct AvoidZoneManager;
struct AvoidZone;
struct GuiListbox;
struct HudHintsScreen;
struct Object_57;
struct Object_58;
struct Object_59;

struct Simple3dScene {
    s32 field_0;
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct HudFormationScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    Simple3dScene field_8;
    s32 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x40];
    CallbackOwner field_64;
    u8 unknown_68[0x10];
    s32 field_78;
    u8 field_7C;
    u8 field_7D;
    u8 unknown_7E[0x1A];
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiListbox> guiListbox_AC;
    Ref<GuiWidget> guiWidget_B0;
    u8 unknown_B4[0x5C];
    Object_4 field_110;
    Object_4 field_11C;
    u32 field_128;
    Ref<Object_10> field_12C;
    Ref<Object_10> field_130;
    s32 field_134;
    Ref<UnitGroup> unitGroup_138;
    s32 field_13C;
    u8 unknown_140[0x34];
    Ref<Object_31> field_174;
    Ref<Object_30> field_178;
    float field_17C;
    float field_180;
    u8 unknown_184[0x4];
    float field_188;
    float field_18C;
    u8 unknown_190[0x8];
    Ref<Object_21> field_198;
    s32 field_19C;
    Object_5 field_1A0;
};
static_assert(sizeof(HudFormationScreen) == 0x1AC);
struct Object_6 {
    Ref<Object_4> field_0;
    Ref<Object_8> field_4;
    u8 unknown_8[0x4];
    Ref<Object_8> field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct InGameInterface {
    u8 unknown_0[0xA8];
    Ref<HudHintsScreen> hudHintsScreen_A8;
};
static_assert(sizeof(InGameInterface) == 0xAC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u32 field_C;
    Ref<Object_9> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Observer> observer_4;
    u8 unknown_8[0x120];
    Ref<SceneNode> sceneNode_128;
};
static_assert(sizeof(Object_9) == 0x12C);
struct Object_10 {
    s32 items_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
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
struct Object_14 {
    Ref<Observer> observer_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Observer> observer_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Observer {
    u8 unknown_0[0x538];
    s32 field_538;
};
static_assert(sizeof(Observer) == 0x53C);
struct Object_17 {
    Ref<Object_4> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_20> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct HudMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMap) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_24 {
    Ref<GuiWidget> guiWidget_0;
    String field_4;
    String field_C;
    String field_14;
    String field_1C;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(Object_24) == 0x38);
struct Object_26 {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Object_26) == 0x288);
struct UnitGroup {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0x8];
    Ref<EntityPose> entityPose_14;
    u8 unknown_18[0x4E0];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct Object_29 {
    u8 unknown_0[0x30];
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
};
static_assert(sizeof(Object_29) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_29 world;
    u8 unknown_108[0x630];
    Ref<Object_57> field_738;
};
static_assert(sizeof(EntityPose) == 0x73C);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x48);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_39 {
    Ref<GuiCurve> guiCurve_0;
    u32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct HudMapArrowWidget {
    u8 unknown_0[0x4];
    Ref<Object_58> curve;
    Object_39 segments;
};
static_assert(sizeof(HudMapArrowWidget) == 0x10);
struct Object_40 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    u8 unknown_38[0x514];
    float field_54C;
    float field_550;
    u8 unknown_554[0x78];
    float field_5CC;
};
static_assert(sizeof(Object_40) == 0x5D0);
struct Object_41 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_41) == 0x14);
struct GuiCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiCurve) == 0x4);
struct Object_43 {
    u8 unknown_0[0x61F];
    u8 field_61F;
};
static_assert(sizeof(Object_43) == 0x620);
struct Object_44 {
    Ref<Object_59> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct ObservedOwnerBase {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObservedOwnerBase) == 0x18);
struct SupportSites {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSites) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
    Ref<Object_48> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    Ref<Object_48> field_0;
    Ref<Ref<Object_48>> field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
};
static_assert(sizeof(Object_48) == 0x18);
struct ShipAi {
    u8 unknown_0[0xC8];
    u8 flagA90;
    u8 unknown_C9[0x33];
    float lookAhead340;
    float shoulderAngle1b4;
    float shoulderOffset1b8;
    u8 unknown_108[0x100];
    s32 field_208;
    float field_20C;
    float field_210;
    float field_214;
    float field_218;
    float field_21C;
};
static_assert(sizeof(ShipAi) == 0x220);
struct Vector2f {
    float field_0;
};
static_assert(sizeof(Vector2f) == 0x4);
struct Object_50 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    Vector2f field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_50) == 0x28);
struct Object_52 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_52) == 0x10);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneManager) == 0x4);
struct AvoidZone {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZone) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct Object_57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_57) == 0x4);
struct Object_58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_58) == 0x4);
struct Object_59 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_59) == 0x4);
#pragma pack(pop)
}
