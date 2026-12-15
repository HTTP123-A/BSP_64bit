// xships425500_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships425500 {
#pragma pack(push, 1)
struct Platform;
struct WeaponDirector;
struct Object_4;
struct Object_5;
struct ShipAi;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_11;
struct PlaneSet;
struct Object_12;
struct Camera;
struct Object_14;
struct Object_15;
struct AutoTest;
struct RecordVector;
struct Object_18;
struct Object_20;
struct GuiListbox;
struct Object_21;
struct MainMenu;
struct Object_23;
struct Object_24;
struct LuaObject;
struct SizedStoragePool;
struct LuaStateOwner;
struct EngineMovie;
struct ProfileManager;
struct MultiModeSelectorScreen;
struct Object_31;
struct MenuPromptScreen;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct MultiGameLobby;
struct LobbySettings;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct FrontEnd;
struct LuaMachine;
struct GuiMovie;

struct Platform {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Platform) == 0x34);
struct WeaponDirector {
    u8 unknown_0[0x243];
    u8 field_243;
    float field_244;
    float field_248;
};
static_assert(sizeof(WeaponDirector) == 0x24C);
struct Object_4 {
    u8 unknown_0[0x244];
    float field_244;
};
static_assert(sizeof(Object_4) == 0x248);
struct Object_5 {
    u8 unknown_0[0x244];
    float field_244;
};
static_assert(sizeof(Object_5) == 0x248);
struct ShipAi {
    s32 turnBudget08;
    u8 unknown_4[0x1C0];
    s32 field_1C4;
    u8 unknown_1C8[0xC];
    float field_1D4;
    u8 unknown_1D8[0x188];
    float field_360;
    u8 unknown_364[0x4];
    float field_368;
};
static_assert(sizeof(ShipAi) == 0x36C);
struct Object_7 {
    u8 unknown_0[0x10C];
    Ref<Object_9> field_10C;
};
static_assert(sizeof(Object_7) == 0x110);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct PlaneSet {
    Object_11 planes[1];
    u8 unknown_14[0x12C];
    s32 count;
};
static_assert(sizeof(PlaneSet) == 0x144);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Camera {
    u8 unknown_0[0x2E0];
    float field_2E0;
    float field_2E4;
    float field_2E8;
    float field_2EC;
    u32 state;
    PlaneSet planes;
};
static_assert(sizeof(Camera) == 0x438);
struct Object_14 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 field_7;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct AutoTest {
    u8 unknown_0[0x8];
    Ref<ProfileManager> profileManager_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u8 unknown_34[0x58];
    s32 field_8C;
    u8 unknown_90[0x198];
    Ref<GuiListbox> guiListbox_228;
};
static_assert(sizeof(AutoTest) == 0x22C);
struct RecordVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RecordVector) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct GuiListbox {
    u8 unknown_0[0xFC];
    Object_20 items;
    u8 unknown_104[0x4];
    Ref<Object_20> selection;
    Ref<Object_39> field_10C;
};
static_assert(sizeof(GuiListbox) == 0x110);
struct Object_21 {
    u8 unknown_0[0x58];
    Ref<MainMenu> mainMenu_58;
    u8 unknown_5C[0x14];
    Ref<FrontEnd> frontEnd_70;
};
static_assert(sizeof(Object_21) == 0x74);
struct MainMenu {
    u8 unknown_0[0x1B8];
    Ref<GuiListbox> guiListbox_1B8;
};
static_assert(sizeof(MainMenu) == 0x1BC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 field_3;
    String field_4;
};
static_assert(sizeof(Object_24) == 0xC);
struct LuaObject {
    u8 unknown_0[0x14];
    String owned;
    String accuracy60percentRange;
    String accuracy80percentRange;
    String accuracy100percentRange;
    String field_34;
    String accuracy40percentRange;
};
static_assert(sizeof(LuaObject) == 0x44);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct EngineMovie {
    u8 unknown_0[0x38];
    Ref<EngineMovie> engineMovie_38;
    u8 unknown_3C[0x24];
    s32 field_60;
    u8 unknown_64[0x19A4];
    Ref<Object_33> field_1A08;
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(EngineMovie) == 0x1A10);
struct ProfileManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileManager) == 0x4);
struct MultiModeSelectorScreen {
    u8 unknown_0[0x8];
    Object_18 field_8;
    u8 unknown_C[0x14];
    Ref<GuiListbox> guiListbox_20;
};
static_assert(sizeof(MultiModeSelectorScreen) == 0x24);
struct Object_31 {
    u8 unknown_0[0x44];
    Ref<MultiModeSelectorScreen> multiModeSelectorScreen_44;
    Ref<AutoTest> autoTest_48;
};
static_assert(sizeof(Object_31) == 0x4C);
struct MenuPromptScreen {
    u8 unknown_0[0x1D0];
    s32 field_1D0;
};
static_assert(sizeof(MenuPromptScreen) == 0x1D4);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0xD8];
    Ref<Object_35> field_D8;
    u8 unknown_DC[0x8];
    Ref<MultiModeSelectorScreen> multiModeSelectorScreen_E4;
};
static_assert(sizeof(Object_34) == 0xE8);
struct Object_35 {
    u8 unknown_0[0x8];
    Object_18 field_8;
    u8 unknown_C[0x130];
    Ref<GuiListbox> guiListbox_13C;
};
static_assert(sizeof(Object_35) == 0x140);
struct Object_36 {
    u8 unknown_0[0x20];
    Ref<GuiMovie> guiMovie_20;
};
static_assert(sizeof(Object_36) == 0x24);
struct MultiGameLobby {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(MultiGameLobby) == 0x14);
struct LobbySettings {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(LobbySettings) == 0x8);
struct Object_39 {
    Ref<Object_39> field_0;
    u8 unknown_4[0x4];
    Ref<Object_40> field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0x60];
    s32 field_D8;
};
static_assert(sizeof(Object_40) == 0xDC);
struct Object_41 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_42) == 0xC);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct Object_44 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_46) == 0x10);
struct Object_47 {
    u32 field_0;
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    Ref<Object_48> field_0;
    Ref<Object_48> field_4;
    Ref<Object_48> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_48) == 0x24);
struct Object_49 {
    Ref<Object_45> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct FrontEnd {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEnd) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct GuiMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiMovie) == 0x4);
#pragma pack(pop)
}
