// xmenu683380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu683380e {
#pragma pack(push, 1)
struct Object_2;
struct GuiScroller;
struct GuiWidget;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct GuiManager;
struct Object_10;
struct LogoSequence;
struct InterfaceRequest;
struct Observer;
struct FrontEndManager;
struct Object_14;
struct MoviePlayer;
struct Object_16;
struct MainMenu;
struct StringBuilder;
struct FileBlockScope;
struct FileStore;
struct FileStoreFactory;
struct SizedStoragePool;
struct Game;
struct MainMenuScreen;
struct Object_26;
struct MissionTreeScreen;
struct Object_28;
struct RewardsScreen;
struct Object_30;
struct BriefingScreen;
struct Object_32;
struct CreditsScreen;
struct Object_34;
struct LeaderboardsScreen;
struct Object_36;
struct TacticalLibraryScreen;
struct Object_38;
struct Localization;
struct Object_40;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct GuiScroller {
    Ref<GuiWidget> guiWidget_0;
    Ref<Object_4> field_4;
    Ref<Object_5> field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    float field_24;
    Ref<GuiWidget> guiWidget_28;
    float field_2C;
    float field_30;
    Object_2 field_34;
    u8 dragging;
    u8 unknown_49[0x3];
    float field_4C;
    float field_50;
    float field_54;
    u8 field_58;
    u8 field_59;
    u8 field_5A;
    u8 field_5B;
};
static_assert(sizeof(GuiScroller) == 0x5C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct GuiManager {
    u8 unknown_0[0x5C];
    float pointer;
    float field_60;
};
static_assert(sizeof(GuiManager) == 0x64);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct LogoSequence {
    u8 unknown_0[0x4];
    s32 entryCount;
    Object_10 delays;
    s32 field_20;
    Object_10 field_24;
    u8 unknown_3C[0x8];
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x8];
    Ref<float> field_54;
    u8 unknown_58[0x8];
    u32 field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    float field_78;
};
static_assert(sizeof(LogoSequence) == 0x7C);
struct InterfaceRequest {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(InterfaceRequest) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct FrontEndManager {
    s32 vtable;
    s32 currentInterface;
    s32 firstObserver;
    s32 observerWords;
    s32 field_10;
    s32 field_14;
    u8 observerEnabled;
    u8 unknown_19[0x3];
    s32 currentArgument;
    s32 requestedInterface;
    s32 secondObserver;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    s32 requestedArgument;
    u8 active;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(FrontEndManager) == 0x40);
struct Object_14 {
    Ref<FrontEndManager> frontEndManager_0;
    Ref<FrontEndManager> frontEndManager_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct MoviePlayer {
    u8 unknown_0[0x4];
    u8 visibility;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(MoviePlayer) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct MainMenu {
    u8 unknown_0[0x40];
    String field_40;
    String field_48;
    u8 unknown_50[0x8];
    Ref<Object_26> field_58;
    Ref<Object_28> missions;
    Ref<Object_30> field_60;
    Ref<Object_32> field_64;
    Ref<Object_34> field_68;
    Ref<Object_36> field_6C;
    Ref<Object_38> field_70;
};
static_assert(sizeof(MainMenu) == 0x74);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct FileBlockScope {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlockScope) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Game {
    u8 unknown_0[0x1EE1];
    u8 field_1EE1;
    u8 unknown_1EE2[0x2];
};
static_assert(sizeof(Game) == 0x1EE4);
struct MainMenuScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuScreen) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct MissionTreeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionTreeScreen) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct RewardsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RewardsScreen) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct BriefingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BriefingScreen) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct CreditsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CreditsScreen) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct LeaderboardsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LeaderboardsScreen) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryScreen) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
#pragma pack(pop)
}
