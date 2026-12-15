// xmenu66cc80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu66cc80e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_4;
struct Object_3;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct HudSupportManagerScreen;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct HudTacticalSheetScreen;
struct GuiWidget;
struct GuiManager;
struct GuiListbox;
struct HudScreenSlot24;
struct MissionEntity;
struct InGameInterface;
struct Object_48;
struct InputAction;
struct Object_51;
struct Object_49;
struct Object_52;
struct RenderService;
struct HudBinocularsOverlayScreen;
struct Math;
struct HudUnitOrder;
struct Object_57;
struct Object_58;
struct Object_59;
struct Singleton;
struct UnitInstance;
struct Object_62;
struct PressStartScreen;
struct InGameHudRoot;
struct HudWeaponGroupScreen;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_1 {
    Ref<Object_1> field_0;
    u8 unknown_4[0x4];
    Ref<Object_1> field_8;
    u8 unknown_C[0x4];
    Object_2 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_1) == 0x20);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_3> field_8;
    u8 unknown_C[0x8];
    Object_4 field_14;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_3) == 0x24);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_37> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct HudSupportManagerScreen {
    s32 record;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x4];
    Object_6 field_34;
    Object_7 field_40;
    u8 unknown_4C[0x4];
    Object_8 field_50;
    u8 unknown_5C[0x20];
    Object_9 half;
    u8 unknown_84[0xD8];
    Object_10 field_15C;
    u8 unknown_168[0x84];
    Object_11 newUnits;
    Object_12 knownUnits;
    u8 unknown_204[0x4];
    s32 field_208;
    s32 field_20C;
    s32 field_210;
    s32 field_214;
    u8 field_218;
    u8 unknown_219[0x3];
    s32 field_21C;
    u8 unknown_220[0x4];
    s32 field_224;
    s32 field_228;
    s32 field_22C;
    s32 field_230;
    u8 unknown_234[0x4];
    u8 field_238;
    u8 unknown_239[0xF];
    s32 field_248;
    s32 field_24C;
    s32 field_250;
    s32 field_254;
    s32 field_258;
    s32 field_25C;
    s32 field_260;
    s32 field_264;
    u8 field_268;
    u8 unknown_269[0x3];
    s32 field_26C;
    Object_13 field_270;
    Object_14 field_27C;
    u8 field_288;
    u8 unknown_289[0x3];
    float field_28C;
    u8 unknown_290[0x21];
    u8 field_2B1;
    u8 unknown_2B2[0x32];
    Object_15 field_2E4;
    Object_16 field_2F0;
    u8 unknown_2FC[0x4];
    s32 entryCursor;
    s32 selectedNode;
    u8 unknown_308[0x4];
    s32 field_30C;
    u8 unknown_310[0x28];
    Object_17 allSites;
    Object_18 sites;
    s32 siteCursor;
    s32 field_354;
    u8 unknown_358[0x4];
    Object_19 field_35C;
    u8 unknown_368[0x8];
    Object_20 field_370;
    Object_21 field_37C;
    Object_22 field_388;
    Object_23 field_394;
    u8 unknown_3A0[0xC];
    Object_24 field_3AC;
    Object_25 field_3B8;
    Object_26 field_3C4;
    u8 unknown_3D0[0x10];
    Object_27 field_3E0;
    Object_28 field_3EC;
    u8 unknown_3F8[0x4];
    Object_29 markers;
    Object_30 field_408;
    Object_31 field_414;
    Object_32 field_420;
    Object_33 field_42C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x438);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
    Ref<Object_34> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_34) == 0x24);
struct Object_35 {
    Ref<Object_35> field_0;
    Ref<Object_35> field_4;
    Ref<Object_35> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_35) == 0x18);
struct Object_36 {
    Ref<Object_36> field_0;
    Ref<Object_36> field_4;
    Ref<Object_36> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_36) == 0x18);
struct Object_37 {
    Ref<Object_37> field_0;
    Ref<Object_37> field_4;
    Ref<Object_37> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_37) == 0x20);
struct Object_38 {
    Ref<Object_38> field_0;
    Ref<Object_38> field_4;
    Ref<Object_38> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_38) == 0x18);
struct Object_39 {
    Ref<Object_39> field_0;
    Ref<Object_39> field_4;
    Ref<Object_39> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_39) == 0x18);
struct HudTacticalSheetScreen {
    u8 unknown_0[0x8];
    u32 format;
    Ref<GuiWidget> buffers;
};
static_assert(sizeof(HudTacticalSheetScreen) == 0x10);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct HudScreenSlot24 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    Ref<MissionEntity> missionEntity_4C;
    Ref<MissionEntity> missionEntity_50;
    float field_54;
};
static_assert(sizeof(HudScreenSlot24) == 0x58);
struct MissionEntity {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x2E8];
    float field_3F0;
    float field_3F4;
};
static_assert(sizeof(MissionEntity) == 0x3F8);
struct InGameInterface {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x17];
    Ref<InGameHudRoot> screenConstructed;
    float field_44;
    float field_48;
    Ref<InGameInterface> inGameInterface_4C;
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
    u8 unknown_54[0x48];
    Ref<Object_52> field_9C;
    u8 unknown_A0[0x38];
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
};
static_assert(sizeof(InGameInterface) == 0xE4);
struct Object_48 {
    u8 unknown_0[0x4];
    Ref<Object_49> field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct InputAction {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputAction) == 0x4);
struct Object_51 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_51) == 0x2C);
struct Object_49 {
    u8 unknown_0[0x1B90];
    InputAction field_1B90;
    u8 unknown_1B94[0x20];
    float field_1BB4;
    u8 unknown_1BB8[0x2C];
    float field_1BE4;
    u8 unknown_1BE8[0x14A8];
    u8 items_3090[41];
    u8 unknown_30B9[0x3];
};
static_assert(sizeof(Object_49) == 0x30BC);
struct Object_52 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_52) == 0x24);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
struct HudBinocularsOverlayScreen {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
    s32 secondTarget;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(HudBinocularsOverlayScreen) == 0x30);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct HudUnitOrder {
    u8 unknown_0[0x1C];
    Math unit;
    u8 field_20;
    u8 unknown_21[0x3];
    Ref<UnitInstance> rudder;
};
static_assert(sizeof(HudUnitOrder) == 0x28);
struct Object_57 {
    double field_0;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_57) == 0x10);
struct Object_58 {
    u8 unknown_0[0x70];
    Ref<Ref<Object_59>> field_70;
    s32 field_74;
};
static_assert(sizeof(Object_58) == 0x78);
struct Object_59 {
    u8 unknown_0[0x53];
    u8 field_53;
    u8 unknown_54[0xFF];
    u8 field_153;
};
static_assert(sizeof(Object_59) == 0x154);
struct Singleton {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Singleton) == 0x4);
struct UnitInstance {
    u8 unknown_0[0x6C8];
    u8 field_6C8;
    u8 unknown_6C9[0xA67];
    s32 field_1130;
};
static_assert(sizeof(UnitInstance) == 0x1134);
struct Object_62 {
    u8 unknown_0[0x19C4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_62) == 0x19C8);
struct PressStartScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> promptElement;
};
static_assert(sizeof(PressStartScreen) == 0xC);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
