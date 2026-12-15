// xplanes605b20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes605b20e {
#pragma pack(push, 1)
struct HudPlaneScreen;
struct EntityPose;
struct TargetObserver;
struct PlaneHudScreen;
struct Object_5;
struct PlaneChaseCamera;
struct BSP;
struct Game;
struct Observer;
struct Matrix;
struct PlaneCockpitCamera;
struct Object_12;
struct Object_13;
struct Object_14;
struct GuiManager;
struct Object_16;
struct Object_17;
struct EffectHandle;
struct Object_20;
struct Object_21;
struct Object_22;
struct GuiWidget;
struct Object_24;
struct Object_25;

struct HudPlaneScreen {
    u32 table;
    u8 unknown_4[0x4];
    u8 field_8;
    u8 unknown_9[0x3];
    s32 buffers;
    u8 unknown_10[0x88];
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    u8 unknown_A4[0x4];
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    u8 unknown_BC[0xC];
    Ref<GuiWidget> guiWidget_C8;
    u8 unknown_CC[0x14];
    Ref<Object_24> field_E0;
    u8 unknown_E4[0x8];
    Ref<Object_25> field_EC;
    u8 unknown_F0[0x24];
    float field_114;
    u8 unknown_118[0x8];
    u8 field_120;
    u8 unknown_121[0x3];
    float field_124;
    u8 field_128;
    u8 unknown_129[0x3];
    float field_12C;
    u8 field_130;
    u8 unknown_131[0x3];
    float field_134;
    float field_138;
    float field_13C;
    u8 field_140;
    u8 unknown_141[0x17];
    Ref<Object_17> field_158;
    Ref<Object_16> field_15C;
    u8 field_160;
    u8 unknown_161[0x3];
    float field_164;
    Ref<EntityPose> entityPose_168;
};
static_assert(sizeof(HudPlaneScreen) == 0x16C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct TargetObserver {
    s32 vtable;
    s32 observerLinks;
    s32 field_8;
    s32 field_C;
    u8 active;
    u8 unknown_11[0x3];
    Ref<Observer> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct PlaneHudScreen {
    u8 unknown_0[0x8];
    TargetObserver field_8;
    u8 unknown_20[0x74];
    Ref<BSP> bsp_94;
    Ref<PlaneCockpitCamera> planeCockpitCamera_98;
    u8 unknown_9C[0x1C];
    Ref<Observer> observer_B8;
    u8 unknown_BC[0x34];
    float field_F0;
    float field_F4;
    float field_F8;
    s32 field_FC;
    float field_100;
};
static_assert(sizeof(PlaneHudScreen) == 0x104);
struct Object_5 {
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
static_assert(sizeof(Object_5) == 0x40);
struct PlaneChaseCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneChaseCamera) == 0x4);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
static_assert(sizeof(Game) == 0x19D0);
struct Observer {
    u8 unknown_0[0x538];
    Ref<Object_22> field_538;
};
static_assert(sizeof(Observer) == 0x53C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct PlaneCockpitCamera {
    s32 pose;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x21C];
    float field_390;
    float field_394;
    u8 unknown_398[0xC];
    float field_3A4;
    float field_3A8;
    u8 unknown_3AC[0xC];
    float field_3B8;
    float field_3BC;
    Ref<Object_13> field_3C0;
    u8 unknown_3C4[0x24];
    Matrix field_3E8;
    u8 unknown_3EC[0x60];
    float field_44C;
    float field_450;
    float field_454;
    float field_458;
    float field_45C;
    float field_460;
    float field_464;
    float field_468;
    float field_46C;
    u8 unknown_470[0x24];
    float field_494;
    float field_498;
    float field_49C;
    float field_4A0;
    float field_4A4;
    float field_4A8;
    float field_4AC;
    float field_4B0;
    float field_4B4;
    u8 unknown_4B8[0x24];
    float field_4DC;
    float field_4E0;
    float field_4E4;
    float field_4E8;
    float field_4EC;
    float field_4F0;
    float field_4F4;
    float field_4F8;
    float field_4FC;
    TargetObserver field_500;
};
static_assert(sizeof(PlaneCockpitCamera) == 0x518);
struct Object_12 {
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
static_assert(sizeof(Object_12) == 0x40);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x84];
    float field_84;
};
static_assert(sizeof(Object_14) == 0x88);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct EffectHandle {
    Ref<Object_20> field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0xA0];
    float field_A0;
    u8 unknown_A4[0x1A0];
    Vec3 field_244;
};
static_assert(sizeof(Object_22) == 0x250);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
