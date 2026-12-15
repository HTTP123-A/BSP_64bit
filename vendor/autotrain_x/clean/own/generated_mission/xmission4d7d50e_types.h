// xmission4d7d50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4d7d50e {
#pragma pack(push, 1)
struct InputConfiguration;
struct LuaStateOwner;
struct Session;
struct Game;
struct Object_6;
struct Object_7;
struct MenuPromptScreen;
struct Object_9;
struct Object_10;
struct MultiMenu;
struct Object_12;
struct MultiErrorScreen;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct GameRecord;
struct MissionLuaHost;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct CommonResourceCache;
struct GuiSoundSet;
struct GuiManager;
struct Object_27;
struct FileBlock;
struct LuaGlobals;
struct Object_30;
struct FrameStatsScreen;
struct Object_32;
struct Object_33;
struct Object_34;
struct AwardTracker;
struct CommandTarget;
struct Unit;
struct Object_38;
struct Object_39;
struct ObserverHandle;
struct Object_41;
struct Observer;
struct CommandBar;
struct Object_44;
struct Object_45;
struct GuiWidget;
struct Object_47;
struct BSP;
struct SzurkeNyil;
struct Object_50;
struct InputBackend;
struct TextureAtlas;

struct InputConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputConfiguration) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x3C];
    InputConfiguration inputConfiguration;
    u8 unknown_40[0x51C];
    u8 field_55C;
    u8 unknown_55D[0x77];
    s32 state;
    u8 unknown_5D8[0x30];
    u8 field_608;
    u8 unknown_609[0x7];
    u8 field_610;
    u8 unknown_611[0x13];
    s32 field_624;
    u8 unknown_628[0x12A4];
    Ref<Object_17> players[80];
    LuaStateOwner lua;
    u8 unknown_1A10[0xC];
    s32 field_1A1C;
    u8 unknown_1A20[0x4D0];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x94];
    Ref<Object_12> field_207C;
    u8 unknown_2080[0x120];
    Ref<Object_20> scoring;
    u8 unknown_21A4[0x34];
    Ref<Object_21> field_21D8;
    u8 unknown_21DC[0x10];
    s32 frameTime;
    u8 unknown_21F0[0x4FAC];
    u8 field_719C;
    u8 unknown_719D[0x3];
};
static_assert(sizeof(Game) == 0x71A0);
struct Object_6 {
    u8 unknown_0[0xBC];
    s32 field_BC;
    u8 unknown_C0[0x24];
    Ref<Object_7> field_E4;
};
static_assert(sizeof(Object_6) == 0xE8);
struct Object_7 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct MenuPromptScreen {
    u8 unknown_0[0x288];
    u8 field_288;
    u8 unknown_289[0x3];
};
static_assert(sizeof(MenuPromptScreen) == 0x28C);
struct Object_9 {
    s32 field_0;
    Ref<Session> session_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x50];
    Ref<MultiErrorScreen> multiErrorScreen_50;
};
static_assert(sizeof(MultiMenu) == 0x54);
struct Object_12 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_12) == 0xA0);
struct MultiErrorScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiErrorScreen) == 0x4);
struct Object_14 {
    u8 unknown_0[0x128];
    u8 field_128;
    u8 unknown_129[0x3];
};
static_assert(sizeof(Object_14) == 0x12C);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x614];
    s32 field_614;
    u8 unknown_618[0x4];
    u8 field_61C;
    u8 unknown_61D[0x12CF];
    s32 field_18EC;
    u8 unknown_18F0[0x6F4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1BC];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_16) == 0x21A8);
struct Object_17 {
    u8 unknown_0[0x10];
    u16 field_10;
    u8 unknown_12[0x6];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_17) == 0x1C);
struct GameRecord {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(GameRecord) == 0x34);
struct MissionLuaHost {
    u8 unknown_0[0x4];
    Ref<Object_50> luaMachine;
};
static_assert(sizeof(MissionLuaHost) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct CommonResourceCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommonResourceCache) == 0x4);
struct GuiSoundSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiSoundSet) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(GuiManager) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct LuaGlobals {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    FileBlock field_10;
};
static_assert(sizeof(LuaGlobals) == 0x14);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct FrameStatsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameStatsScreen) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct ObserverHandle {
    u8 unknown_0[0x14];
    Ref<Observer> observed;
};
static_assert(sizeof(ObserverHandle) == 0x18);
struct Object_41 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_41) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct CommandBar {
    u8 unknown_0[0x8];
    Ref<Object_47> field_8;
    u8 unknown_C[0x8];
    s32 selected;
};
static_assert(sizeof(CommandBar) == 0x18);
struct Object_44 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_44) == 0x10);
struct Object_45 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_47) == 0x8);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
#pragma pack(pop)
}
