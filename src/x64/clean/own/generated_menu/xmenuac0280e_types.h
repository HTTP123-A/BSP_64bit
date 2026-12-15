// xmenuac0280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuac0280e {
#pragma pack(push, 1)
struct GuiSection;
struct Object_2;
struct GuiWidget;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct GuiLine;
struct Object_10;
struct Object_11;
struct Object_13;
struct FontRegistry;
struct Object_14;
struct Object_15;
struct Object_16;
struct GuiLayer;
struct Object_18;
struct Object_19;
struct Object_20;
struct GuiManager;
struct Scene;
struct RefCounted;
struct Camera;
struct Node;
struct SceneResource;
struct Object_27;
struct Viewport;
struct Object_29;
struct SystemFogOwner;
struct Light;
struct AmbientLight;
struct Group;
struct GuiGroup;
struct GuiProgbar;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;

struct GuiSection {
    u8 unknown_0[0xF4];
    u32 field_F4;
    u32 field_F8;
    u32 field_FC;
    u32 field_100;
    u32 field_104;
    u32 field_108;
    u32 field_10C;
    u32 field_110;
};
static_assert(sizeof(GuiSection) == 0x114);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x100];
    s32 secondPair;
    s32 field_104;
    u8 unknown_108[0xC];
    float field_114;
};
static_assert(sizeof(GuiWidget) == 0x118);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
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
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct GuiLine {
    u8 unknown_0[0xEC];
    u32 newPoints;
    s32 field_F0;
    s32 firstPair;
};
static_assert(sizeof(GuiLine) == 0xF8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct FontRegistry {
    s32 vtable;
    Object_13 field_4;
};
static_assert(sizeof(FontRegistry) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<FontRegistry> fontRegistry_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct GuiLayer {
    u8 unknown_0[0x4C];
    Ref<Group> sceneNode;
    u8 unknown_50[0x24];
    u8 field_74;
    u8 unknown_75[0x77];
    Ref<Scene> sceneRoot;
    Ref<Object_20> cameraStore;
    u8 firstPair;
    u8 unknown_F5[0x7];
    s32 priority;
    u32 name;
    u8 unknown_104[0x4];
    u32 field_108;
    u8 unknown_10C[0xC];
    s32 currentPriority;
    u8 unknown_11C[0x4];
    u8 field_120;
    u8 unknown_121[0x3];
};
static_assert(sizeof(GuiLayer) == 0x124);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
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
};
static_assert(sizeof(Object_19) == 0x40);
struct Object_20 {
    u8 unknown_0[0x18];
    Ref<Camera> camera_18;
    Ref<Scene> scene_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Scene {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Scene) == 0x8);
struct RefCounted {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefCounted) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct SceneResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneResource) == 0x4);
struct Object_27 {
    u8 unknown_0[0x10];
    Ref<AmbientLight> ambientLight_10;
};
static_assert(sizeof(Object_27) == 0x14);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct SystemFogOwner {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(SystemFogOwner) == 0x8);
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
struct Group {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Group) == 0x4);
struct GuiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiGroup) == 0x4);
struct GuiProgbar {
    u8 unknown_0[0x138];
    float field_138;
};
static_assert(sizeof(GuiProgbar) == 0x13C);
struct Object_36 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x14];
    s32 field_28;
};
static_assert(sizeof(Object_36) == 0x2C);
struct Object_37 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_37) == 0x10);
struct Object_38 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_42) == 0x8);
#pragma pack(pop)
}
