// xmenu5c0810e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5c0810e {
#pragma pack(push, 1)
struct Object_2;
struct HudMinimapScreen;
struct Object_3;
struct MissionTreeScreen;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct Game;
struct Object_13;
struct MissionTree;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct HudMovieScreen;
struct SessionMessage;
struct Object_21;
struct HudMovieCamera;
struct BSP;
struct Transform;
struct MovCam;
struct Object_26;
struct Object_27;
struct GuiText;
struct SizedStoragePool;
struct HudMovieCameraDebugScreen;
struct LuaStateOwner;
struct GuiWidget;
struct GuiManager;
struct LuaObject;
struct Object_36;
struct HudEngineMovieScreen;
struct Object_38;
struct MissionProgress;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct HudMinimapScreen {
    s32 widget1c;
    u8 unknown_4[0x4];
    s32 observer;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0xDF];
    Object_2 markers;
    u8 unknown_104[0x4];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    u8 unknown_114[0x4];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    u8 unknown_124[0x4];
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x4];
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x4];
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    u8 unknown_154[0x2C];
    s32 field_180;
    s32 field_184;
};
static_assert(sizeof(HudMinimapScreen) == 0x188);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
struct MissionTreeScreen {
    u8 unknown_0[0x18];
    s32 groups;
    s32 field_1C;
};
static_assert(sizeof(MissionTreeScreen) == 0x20);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x28];
    Ref<Object_8> field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct Object_10 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Game {
    u8 unknown_0[0x6B4];
    Ref<MissionProgress> missionProgress_6B4;
    u8 unknown_6B8[0x1314];
    s32 world;
    u8 unknown_19D0[0x2C];
    Ref<Transform> camera;
    u8 unknown_1A00[0x4F0];
    u32 session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct MissionTree {
    u8 unknown_0[0x18];
    Ref<Object_14> groups;
    Ref<Object_14> field_1C;
    u8 unknown_20[0x4];
    Object_13 field_24;
};
static_assert(sizeof(MissionTree) == 0x30);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_14 {
    u8 unknown_0[0x24];
    Object_15 field_24;
    u8 unknown_30[0x4];
    u32 field_34;
};
static_assert(sizeof(Object_14) == 0x38);
struct Object_16 {
    u8 unknown_0[0xB8];
    u8 field_B8;
    u8 unknown_B9[0x3];
    u8 items_BC[888];
    u32 field_434;
};
static_assert(sizeof(Object_16) == 0x438);
struct Object_17 {
    u8 unknown_0[0xBC];
    s32 field_BC;
    u8 unknown_C0[0x150];
    s32 field_210;
    u8 unknown_214[0x220];
    u32 field_434;
};
static_assert(sizeof(Object_17) == 0x438);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<MissionTree> missionTree_4;
    Ref<MissionTree> missionTree_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct HudMovieScreen {
    u8 unknown_0[0x8];
    u32 callbackVtable;
    u8 unknown_C[0x10];
    Ref<BSP> entity;
    u8 unknown_20[0x1];
    u8 barsComingIn;
    u8 barsGoingOut;
    u8 unknown_23[0x1];
    float barHeight;
    u8 unknown_28[0xC];
    float fullBarHeight;
};
static_assert(sizeof(HudMovieScreen) == 0x38);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 name;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage) == 0x1C);
struct Object_21 {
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
    Ref<HudMovieCamera> hudMovieCamera_40;
    u32 field_44;
};
static_assert(sizeof(Object_21) == 0x48);
struct HudMovieCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMovieCamera) == 0x4);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct MovCam {
    u8 unknown_0[0x24];
    Ref<GuiText> guiText_24;
    u8 unknown_28[0x54];
    float field_7C;
};
static_assert(sizeof(MovCam) == 0x80);
struct Object_26 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct HudMovieCameraDebugScreen {
    u8 unknown_0[0x1C];
    Ref<GuiWidget> guiWidget_1C;
    Ref<Object_36> field_20;
    Ref<Object_36> field_24;
    Ref<Object_36> field_28;
    Ref<Object_36> field_2C;
    u8 unknown_30[0x4];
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
    u8 unknown_64[0x18];
    float field_7C;
};
static_assert(sizeof(HudMovieCameraDebugScreen) == 0x80);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct HudEngineMovieScreen {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x6];
    Ref<Object_36> field_10;
    Ref<Object_36> field_14;
    Ref<GuiWidget> guiWidget_18;
    float field_1C;
};
static_assert(sizeof(HudEngineMovieScreen) == 0x20);
struct Object_38 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_38) == 0x10);
struct MissionProgress {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionProgress) == 0x4);
#pragma pack(pop)
}
