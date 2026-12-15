// xmenu67cb40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu67cb40e {
#pragma pack(push, 1)
struct PressStartScreen;
struct Object_3;
struct TRIV;
struct Object_5;
struct MenuPromptScreen;
struct AutoTest;
struct ProfileManager;
struct InputSettings;
struct LuaStateOwner;
struct FrontEnd;
struct GuiText;
struct Simple3dScene;
struct UnitLibraryScreen;
struct Object_15;
struct Object_16;
struct Object_17;
struct MainMenuCommandBar;
struct Object_19;
struct Object_20;
struct Object_21;
struct ModelGroups;
struct GameResource;
struct GuiManager;
struct Object_25;
struct Object_26;
struct Light;
struct AmbientLight;
struct Object_29;
struct LuaObject;
struct Matrix;
struct CharacterString;
struct Vector3f;
struct FileBlock;
struct UnitPartInstance;
struct Scene;
struct Model;
struct Object_39;
struct Object_38;
struct HudWarningScreen;
struct GuiWidget;
struct Camera;
struct GuiListbox;
struct Object_44;
struct Object_45;
struct GuiMovie;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct MoviePlayer;
struct FrontEndManager;
struct Object_54;
struct InputBackend;
struct RenderResources;

struct PressStartScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> promptElement;
    Ref<Object_3> signInHandled;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(PressStartScreen) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct TRIV {
    u8 unknown_0[0x3E8];
    u8 field_3E8;
    u8 unknown_3E9[0x3];
};
static_assert(sizeof(TRIV) == 0x3EC);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct MenuPromptScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x182];
    s32 field_188;
    u8 unknown_18C[0x8C];
    s32 field_218;
};
static_assert(sizeof(MenuPromptScreen) == 0x21C);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct ProfileManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileManager) == 0x4);
struct InputSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputSettings) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x1A0C];
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(FrontEnd) == 0x1A10);
struct GuiText {
    u8 unknown_0[0x110];
    s32 field_110;
};
static_assert(sizeof(GuiText) == 0x114);
struct Simple3dScene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct UnitLibraryScreen {
    u8 unknown_0[0x8];
    Simple3dScene sceneVtable;
    Ref<Scene> scene;
    Ref<Camera> camera;
    u8 unknown_14[0x50];
    u32 widgetListenerVtable;
    u8 unknown_68[0x4];
    Ref<Object_15> page;
    Ref<GuiListbox> guiListbox_70;
    Ref<GuiListbox> guiListbox_74;
    Ref<Object_44> field_78;
    Ref<Object_45> togglePanel;
    u8 unknown_80[0x14];
    Ref<GuiMovie> guiMovie_94;
    u8 unknown_98[0x4C];
    s32 field_E4;
    s32 mode;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    u8 field_104;
    u8 unknown_105[0x3];
    Ref<GameResource> gameResource_108;
    Ref<ModelGroups> modelGroups_10C;
    u32 firstList;
    s32 field_114;
    s32 field_118;
    u8 unknown_11C[0x4];
    u32 secondList;
    Ref<Object_19> field_124;
    Ref<Object_19> field_128;
    u8 unknown_12C[0x4];
    Ref<LuaObject> tablesAreLoaded;
};
static_assert(sizeof(UnitLibraryScreen) == 0x134);
struct Object_15 {
    u8 unknown_0[0x68];
    Ref<Object_16> field_68;
};
static_assert(sizeof(Object_15) == 0x6C);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x4];
    Ref<Object_47> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x48];
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_17) == 0x4C);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_19 {
    s32 field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct ModelGroups {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(ModelGroups) == 0x164);
struct GameResource {
    u8 unknown_0[0x4];
    s32 context;
};
static_assert(sizeof(GameResource) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_25 {
    u8 unknown_0[0x10];
    Ref<AmbientLight> ambientLight_10;
    u8 unknown_14[0x8];
    Ref<Ref<Object_26>> field_1C;
};
static_assert(sizeof(Object_25) == 0x20);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<Light> light_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Light {
    u8 unknown_0[0x1E0];
    float field_1E0;
    float field_1E4;
    float field_1E8;
};
static_assert(sizeof(Light) == 0x1EC);
struct AmbientLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AmbientLight) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct LuaObject {
    float words;
    float kind;
    u8 unknown_8[0xC];
    Ref<UnitPartInstance> owned;
    Ref<UnitLibraryScreen> accuracy50percentRange;
    u8 unknown_1C[0x3CC];
    u8 items_3E8[1];
    u8 unknown_3E9[0x3];
};
static_assert(sizeof(LuaObject) == 0x3EC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct FileBlock {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 unknown_20[0x3C];
    Matrix field_5C;
    Matrix field_9C;
};
static_assert(sizeof(FileBlock) == 0xDC);
struct UnitPartInstance {
    u32 table;
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Model {
    u8 unknown_0[0xC];
    Ref<UnitPartInstance> unitPartInstance_C;
};
static_assert(sizeof(Model) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_38 {
    u8 unknown_0[0x44];
    Object_39 field_44;
};
static_assert(sizeof(Object_38) == 0x50);
struct HudWarningScreen {
    u8 unknown_0[0x2C];
    u8 keepWidgets;
    u8 unknown_2D[0x23];
    Ref<Object_48> field_50;
    Ref<Object_49> field_54;
    Ref<Object_50> field_58;
    u8 unknown_5C[0xC];
    Ref<Object_51> sign;
};
static_assert(sizeof(HudWarningScreen) == 0x6C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct GuiMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiMovie) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_51) == 0x4);
struct MoviePlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MoviePlayer) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
struct RenderResources {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderResources) == 0x4);
#pragma pack(pop)
}
