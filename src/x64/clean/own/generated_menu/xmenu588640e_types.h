// xmenu588640e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu588640e {
#pragma pack(push, 1)
struct LegacySboStringPair;
struct Object_2;
struct Object_4;
struct MainMenu;
struct ProfileCheckpointMap;
struct Session;
struct Game;
struct Object_9;
struct MenuPromptScreen;
struct StringVector;
struct Object_13;
struct MissionRecord;
struct VehicleClassRegistry;
struct Object_15;
struct Object_16;
struct InputManager;
struct MetricsSystem;
struct Object_19;
struct GuiWidget;
struct SizedStoragePool;
struct Object_23;
struct DebugTextList;
struct TextListenerBase;
struct GuiScroller;
struct Object_27;
struct Object_28;
struct Object_29;
struct MainMenuScreen;
struct Object_30;
struct AwardTracker;
struct FrontEndScreen;
struct MainMenuCommandBar;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct MissionScore;
struct Object_39;
struct Object_40;
struct GuiListbox;
struct LuaMachine;
struct SoundStream;
struct GuiMovie;
struct OptionsScreen;
struct XenonSystemManager;

struct LegacySboStringPair {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(LegacySboStringPair) == 0x3C);
struct Object_2 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(Object_2) == 0x3C);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_19> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct MainMenu {
    u8 unknown_0[0x5C];
    u8 missions;
    u8 unknown_5D[0x7];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    u8 unknown_70[0x148];
    Ref<GuiListbox> guiListbox_1B8;
    u8 unknown_1BC[0x10C];
    Ref<GuiWidget> guiWidget_2C8;
    Object_4 field_2CC;
    Object_4 field_2DC;
    Ref<char> field_2EC;
    u8 unknown_2F0[0x8];
    Ref<Object_39> field_2F8;
    u8 unknown_2FC[0x204];
    u8 field_500;
    u8 unknown_501[0x3];
};
static_assert(sizeof(MainMenu) == 0x504);
struct ProfileCheckpointMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileCheckpointMap) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x650];
    ProfileCheckpointMap profile;
    u8 unknown_654[0x58];
    Ref<VehicleClassRegistry> difficulty;
    Ref<VehicleClassRegistry> vehicleClassRegistry_6B0;
    s32 field_6B4;
    String field_6B8;
    u8 unknown_6C0[0x1348];
    Ref<Object_9> scriptHost;
    u8 unknown_1A0C[0x4E4];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0xB];
    String field_2198;
};
static_assert(sizeof(Game) == 0x21A0);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct StringVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(StringVector) == 0x1C);
struct Object_13 {
    u8 unknown_0[0x38];
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x24];
    u32 field_64;
    u8 unknown_68[0xEC];
};
static_assert(sizeof(Object_13) == 0x154);
struct MissionRecord {
    u8 unknown_0[0x8];
    String ranking;
    u8 unknown_10[0x14];
    s32 field_24;
    u8 unknown_28[0x30];
    s32 actionPoints;
    u8 unknown_5C[0x58];
    Ref<VehicleClassRegistry> vehicleClassRegistry_B4;
    Object_13 sides[2];
};
static_assert(sizeof(MissionRecord) == 0x360);
struct VehicleClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_15 {
    u8 unknown_0[0x50];
    Ref<SoundStream> soundStream_50;
    u8 unknown_54[0x4];
    Ref<Object_16> field_58;
    u8 unknown_5C[0x8];
    s32 field_64;
};
static_assert(sizeof(Object_15) == 0x68);
struct Object_16 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Object_16) == 0x60);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct MetricsSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MetricsSystem) == 0x4);
struct Object_19 {
    Ref<char> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct DebugTextList {
    s32 field_0;
    u8 unknown_4[0xC];
    Object_23 lineCount;
};
static_assert(sizeof(DebugTextList) == 0x20);
struct TextListenerBase {
    s32 field_0;
};
static_assert(sizeof(TextListenerBase) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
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
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct MainMenuScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 listListener;
    TextListenerBase textVtable;
    u8 unknown_10[0x30];
    s32 pageListener;
    s32 items_44[60];
    u32 mapPoints;
    u8 unknown_138[0x4C];
    float centre;
    float field_188;
    float field_18C;
    u8 unknown_190[0x44];
    GuiScroller field_1D4;
    u8 unknown_1D8[0xA8];
    Object_27 field_280;
    u8 unknown_28C[0xC];
    Object_28 field_298;
    Object_29 field_2A4;
    u8 unknown_2B0[0x14];
    u8 field_2C4;
    u8 unknown_2C5[0xB];
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    u8 unknown_2DC[0x4];
    s32 field_2E0;
    s32 field_2E4;
    s32 field_2E8;
    u8 unknown_2EC[0x54];
    Ref<GuiMovie> guiMovie_340;
    u8 unknown_344[0x10];
    GuiScroller field_354;
    u8 unknown_358[0x6C];
    s32 listScreen;
    u8 unknown_3C8[0x8];
    s32 field_3D0;
    s32 field_3D4;
    s32 field_3D8;
    u8 unknown_3DC[0x8];
    s32 field_3E4;
    u8 unknown_3E8[0x2C];
    s32 textScreen;
    u8 unknown_418[0x10];
    s32 field_428;
    s32 field_42C;
    s32 field_430;
    u8 unknown_434[0x4C];
    s32 field_480;
    s32 field_484;
    s32 field_488;
    u8 unknown_48C[0x68];
    s32 field_4F4;
    s32 field_4F8;
    s32 field_4FC;
    u8 field_500;
    u8 unknown_501[0x7];
    u8 field_508;
    u8 unknown_509[0xF];
    s32 field_518;
    s32 field_51C;
    u8 unknown_520[0x4];
    u8 field_524;
    u8 unknown_525[0xF];
    s32 field_534;
    s32 field_538;
    u8 unknown_53C[0x34];
    s32 previews;
    s32 field_574;
};
static_assert(sizeof(MainMenuScreen) == 0x578);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2A];
    u8 refresh;
    u8 unknown_31[0x3];
};
static_assert(sizeof(FrontEndScreen) == 0x34);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_34 {
    Ref<VehicleClassRegistry> vehicleClassRegistry_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    u8 unknown_0[0x10];
    s32 items_10[1];
    u8 unknown_14[0x1FFC];
    s32 items_2010[1];
};
static_assert(sizeof(Object_35) == 0x2014);
struct Object_36 {
    Ref<VehicleClassRegistry> vehicleClassRegistry_0;
    u32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    s32 field_0;
};
static_assert(sizeof(Object_37) == 0x4);
struct MissionScore {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MissionScore) == 0x8);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x40];
    Ref<OptionsScreen> optionsScreen_40;
};
static_assert(sizeof(Object_40) == 0x44);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct GuiMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiMovie) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsScreen) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
