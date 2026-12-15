// xplanes608280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes608280e {
#pragma pack(push, 1)
struct PlaneHudScreen;
struct Observer;
struct Object_4;
struct Object_5;
struct HudWidgetQuadFade;
struct HudPlaneScreen;
struct HudGaugeNeedle;
struct Object_8;
struct Object_9;
struct PointEffect;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Camera;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct GuiWidget;
struct HudObserverSet;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object;
struct HudPlaneSpawnScreen;
struct HudPlaneSlot;
struct Object_34;
struct Object_35;
struct Object_36;
struct HudMarkersScreen;

struct PlaneHudScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x88];
    Ref<Object_18> field_94;
    Ref<Camera> camera_98;
    u8 field_9C;
    u8 unknown_9D[0xB];
    s32 field_A8;
    u8 unknown_AC[0xC];
    Ref<Observer> observer_B8;
    u8 field_BC;
    u8 field_BD;
    u8 unknown_BE[0x3E];
    s32 field_FC;
    u8 unknown_100[0x4];
    u8 field_104;
    u8 unknown_105[0x3];
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(PlaneHudScreen) == 0x110);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct HudWidgetQuadFade {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWidgetQuadFade) == 0x4);
struct HudPlaneScreen {
    s32 vtable;
    u8 unknown_4[0x1];
    u8 shown;
    u8 unknown_6[0x2];
    u8 field_8;
    u8 unknown_9[0x3];
    Ref<Object_34> buffers;
    u8 unknown_10[0x7C];
    Ref<GuiWidget> guiWidget_8C;
    Ref<GuiWidget> guiWidget_90;
    Object_4 field_94;
    Object_5 field_A4;
    u32 field_B4;
    Ref<Object_35> field_B8;
    u8 unknown_BC[0xC];
    Ref<GuiWidget> guiWidget_C8;
    u8 unknown_CC[0x8];
    Ref<Object_29> field_D4;
    u8 unknown_D8[0x8];
    Ref<Object_36> field_E0;
    s32 field_E4;
    s32 field_E8;
    u8 unknown_EC[0x8];
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    Ref<Object_8> field_108;
    Ref<Object_9> field_10C;
    u8 unknown_110[0x4];
    s32 field_114;
    u8 unknown_118[0x20];
    float field_138;
    u8 unknown_13C[0x14];
    Ref<HudGaugeNeedle> hudGaugeNeedle_150;
    Ref<HudGaugeNeedle> hudGaugeNeedle_154;
    s32 field_158;
    Ref<PointEffect> pointEffect_15C;
    u8 unknown_160[0x8];
    Ref<Object_24> field_168;
    HudWidgetQuadFade field_16C;
    u8 unknown_170[0x20];
    u8 field_190;
    u8 unknown_191[0x3];
};
static_assert(sizeof(HudPlaneScreen) == 0x194);
struct HudGaugeNeedle {
    float field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(HudGaugeNeedle) == 0x20);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x8];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x8];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_9) == 0x1C);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_11 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x48];
    Ref<HudMarkersScreen> hudMarkersScreen_48;
};
static_assert(sizeof(Object_15) == 0x4C);
struct Object_16 {
    u8 unknown_0[0x7C];
    Ref<Observer> observer_7C;
};
static_assert(sizeof(Object_16) == 0x80);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_18 {
    u8 unknown_0[0x3E4];
    float field_3E4;
    float field_3E8;
};
static_assert(sizeof(Object_18) == 0x3EC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x1EB4];
    float field_1EB4;
};
static_assert(sizeof(Object_20) == 0x1EB8);
struct Object_21 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_21) == 0x2C);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x48];
    Ref<Object_25> field_48;
    u8 unknown_4C[0x4EC];
    Ref<Object_30> field_538;
    u8 unknown_53C[0x434];
    s32 field_970;
    u8 unknown_974[0x510];
    float field_E84;
};
static_assert(sizeof(Object_24) == 0xE88);
struct Object_25 {
    u8 unknown_0[0x44];
    Ref<Object_25> field_44;
};
static_assert(sizeof(Object_25) == 0x48);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct HudObserverSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudObserverSet) == 0x4);
struct Object_28 {
    u8 unknown_0[0x684];
    float field_684;
};
static_assert(sizeof(Object_28) == 0x688);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x600];
    float field_600;
};
static_assert(sizeof(Object_30) == 0x604);
struct Object {
    u8 unknown_0[0x198];
    float field_198;
};
static_assert(sizeof(Object) == 0x19C);
struct HudPlaneSpawnScreen {
    u8 unknown_0[0x374];
    s32 field_374;
    s32 field_378;
};
static_assert(sizeof(HudPlaneSpawnScreen) == 0x37C);
struct HudPlaneSlot {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    Ref<Observer> observer_1C;
    Ref<Observer> observer_20;
    Ref<Object_16> field_24;
};
static_assert(sizeof(HudPlaneSlot) == 0x28);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct HudMarkersScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMarkersScreen) == 0x4);
#pragma pack(pop)
}
