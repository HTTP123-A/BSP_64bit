// xmenu5bec50n_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5bec50n {
#pragma pack(push, 1)
struct HudMinimapScreen;
struct GuiWidget;
struct GuiManager;
struct Game;
struct Transform;
struct Object_7;
struct MeshObject;
struct SizedStoragePool;
struct Object_10;
struct Material;
struct GeneratedModel;
struct Object_13;

struct HudMinimapScreen {
    u8 unknown_0[0x1C];
    Ref<GuiWidget> guiWidget_1C;
    Vec3 field_20;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x10];
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> guiWidget_54;
    Ref<GuiWidget> guiWidget_58;
    Ref<GuiWidget> guiWidget_5C;
    Ref<GuiWidget> guiWidget_60;
    u8 unknown_64[0x90];
    s32 nearbyCapturePoint;
    u8 unknown_F8[0x70];
    u8 field_168;
    u8 unknown_169[0x3];
    float field_16C;
    u8 unknown_170[0x8];
    float field_178;
    float field_17C;
    u8 unknown_180[0x24];
    Ref<GuiWidget> guiWidget_1A4;
    Ref<GuiWidget> guiWidget_1A8;
    Ref<GuiWidget> guiWidget_1AC;
};
static_assert(sizeof(HudMinimapScreen) == 0x1B0);
struct GuiWidget {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> sceneNode;
};
static_assert(sizeof(GuiWidget) == 0x50);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Game {
    u8 unknown_0[0x5FC];
    s32 mission;
    u8 unknown_600[0x13FC];
    Ref<Transform> camera;
    u8 unknown_1A00[0x571C];
    float box;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Game) == 0x7134);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_7 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
