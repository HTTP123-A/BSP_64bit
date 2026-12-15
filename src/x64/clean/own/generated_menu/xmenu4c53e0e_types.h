// xmenu4c53e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4c53e0e {
#pragma pack(push, 1)
struct WideString;
struct SizedStoragePool;
struct Game;
struct Screenshot;
struct MenuPromptScreen;
struct FrontEndScreen;
struct FrontEndFrame;
struct InputManager;
struct Object_10;
struct Recon;
struct HudSceneInitScreen;
struct GuiManager;
struct RenderCommandQueue;
struct EndOfMissionMovie;
struct Object_17;
struct FrontEndManager;
struct InterfaceRequest;
struct Observer;
struct HintDefinition;
struct LocalisedEntryVector;
struct EngineMovie;
struct Object_23;
struct Scene;
struct InGameHudRoot;
struct TextureAtlas;
struct Object_27;

struct WideString {
    Ref<SizedStoragePool> length;
    Ref<char> text;
};
static_assert(sizeof(WideString) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Game {
    u8 unknown_0[0x34];
    s32 field_34;
    Ref<EngineMovie> engineMovie_38;
    u8 unknown_3C[0x5C0];
    s32 mission;
    String field_600;
    u8 unknown_608[0x12C4];
    Ref<Object_10> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x4C];
    u8 controlsUnit;
    u8 unknown_193D[0xAF];
    Ref<Scene> effects;
    u8 unknown_19F0[0x4F0];
    u8 field_1EE0;
    u8 unknown_1EE1[0x103];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x4FFB];
    Ref<EndOfMissionMovie> endOfMissionMovie_7188;
};
static_assert(sizeof(Game) == 0x718C);
struct Screenshot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Screenshot) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> stringVectors;
    u8 unknown_44[0x90];
    Ref<FrontEndScreen> field_D4;
};
static_assert(sizeof(MenuPromptScreen) == 0xD8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct FrontEndFrame {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndFrame) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_10 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
    u8 unknown_2C[0x4];
    Ref<Recon> recon_30;
};
static_assert(sizeof(Object_10) == 0x34);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct HudSceneInitScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSceneInitScreen) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct EndOfMissionMovie {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    String field_14;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(EndOfMissionMovie) == 0x24);
struct Object_17 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct FrontEndManager {
    u8 unknown_0[0x20];
    s32 requestedInterface;
    Object_17 secondObserver;
};
static_assert(sizeof(FrontEndManager) == 0x3C);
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
struct HintDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HintDefinition) == 0x4);
struct LocalisedEntryVector {
    u8 unknown_0[0x8];
    HintDefinition field_8;
};
static_assert(sizeof(LocalisedEntryVector) == 0xC);
struct EngineMovie {
    u8 items_0[1];
    SizedStoragePool field_1;
    u8 unknown_5[0x5B];
    s32 field_60;
};
static_assert(sizeof(EngineMovie) == 0x64);
struct Object_23 {
    u8 unknown_0[0x8];
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
