// xmenu5f7050e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5f7050e {
#pragma pack(push, 1)
struct Object_2;
struct Settings;
struct OptionsScreen;
struct MenuPromptScreen;
struct Object_6;
struct FrontEndScreen;
struct Object_8;
struct SoundStream;
struct Object_10;
struct FrontEndManager;
struct ControlLayoutScreen;
struct Object_13;
struct FrontEnd;
struct GuiListbox;
struct GuiText;
struct Object_17;
struct HudOrderScreen;
struct PlaneSquadron;
struct Object_20;
struct Object_21;
struct Unit;
struct Object_23;
struct Object_24;
struct EntityPose;
struct Object_26;
struct Object_27;
struct Object_28;
struct GuiWidget;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct XenonSystemManager;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Settings {
    s32 mode;
};
static_assert(sizeof(Settings) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0xC];
    Ref<Object_10> widgetListener;
    Object_2 field_10;
    Object_2 field_2C;
    u32 field_48;
    u32 field_4C;
    u8 unknown_50[0x20];
    s32 field_70;
    u8 unknown_74[0x4];
    s32 field_78;
    Ref<GuiListbox> children;
    u8 unknown_80[0x8];
    Ref<Object_13> list;
    Ref<GuiWidget> guiWidget_8C;
    u8 unknown_90[0x10];
    s32 effectsTest;
    s32 speechTest;
    u8 unknown_A8[0x24];
    Settings field_CC;
    Settings field_D0;
    u8 unknown_D4[0x1A];
    u8 field_EE;
    u8 unknown_EF[0x11];
    float field_100;
    u8 unknown_104[0x8];
    u8 field_10C;
    u8 field_10D;
    u8 field_10E;
    u8 field_10F;
    u8 field_110;
    u8 field_111;
    u8 field_112;
    u8 field_113;
    u8 unknown_114[0x4];
    u8 field_118;
    u8 field_119;
    u8 field_11A;
    u8 field_11B;
    u8 unknown_11C[0x2C];
    s32 field_148;
    u8 unknown_14C[0x18];
    u32 field_164;
    u8 unknown_168[0x24];
    String field_18C;
    u8 unknown_194[0xB0];
    u8 field_244;
    u8 field_245;
    u8 field_246;
    u8 unknown_247[0x1];
    u8 field_248;
    u8 unknown_249[0x1];
    u8 field_24A;
    u8 unknown_24B[0x6];
    u8 field_251;
    u8 field_252;
    u8 unknown_253[0x1];
    u8 field_254;
    u8 unknown_255[0x3];
    float field_258;
    u8 unknown_25C[0x4];
    float field_260;
    u8 field_264;
    u8 field_265;
    u8 unknown_266[0x2];
    float field_268;
    Ref<Object_6> field_26C;
};
static_assert(sizeof(OptionsScreen) == 0x270);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_6 {
    u8 unknown_0[0x2];
    Ref<s32> field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct Object_8 {
    u8 unknown_0[0x50];
    Ref<SoundStream> soundStream_50;
};
static_assert(sizeof(Object_8) == 0x54);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct FrontEndManager {
    u8 unknown_0[0x44];
    Ref<ControlLayoutScreen> controlLayoutScreen_44;
};
static_assert(sizeof(FrontEndManager) == 0x48);
struct ControlLayoutScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlLayoutScreen) == 0x4);
struct Object_13 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_13) == 0x88);
struct FrontEnd {
    u8 unknown_0[0x61F];
    u8 field_61F;
    u8 unknown_620[0x13AC];
    Ref<Object_23> field_19CC;
    u8 unknown_19D0[0x81C];
    float field_21EC;
};
static_assert(sizeof(FrontEnd) == 0x21F0);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct GuiText {
    u8 unknown_0[0x70];
    s32 parent;
    u8 unknown_74[0x3];
    u8 field_77;
    u8 unknown_78[0x78];
    Ref<u8> field_F0;
};
static_assert(sizeof(GuiText) == 0xF4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct HudOrderScreen {
    u8 unknown_0[0xC];
    Ref<Object_30> field_C;
    Ref<Object_31> field_10;
    Ref<Object_32> field_14;
    Ref<Object_33> field_18;
    Ref<Object_34> field_1C;
    Ref<Object_35> field_20;
    Ref<Object_36> field_24;
    Ref<Object_37> field_28;
    Ref<Object_38> field_2C;
    Ref<Object_39> field_30;
    Ref<Object_40> field_34;
    u8 unknown_38[0x4B];
    u8 permanent;
};
static_assert(sizeof(HudOrderScreen) == 0x84);
struct PlaneSquadron {
    u8 unknown_0[0x348];
    Ref<Object_21> field_348;
    u8 unknown_34C[0x3EC];
    Ref<Object_20> field_738;
};
static_assert(sizeof(PlaneSquadron) == 0x73C);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Unit {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x70];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
struct Object_23 {
    u8 unknown_0[0x16C];
    Ref<Object_24> field_16C;
};
static_assert(sizeof(Object_23) == 0x170);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x698];
    s32 field_7A0;
};
static_assert(sizeof(EntityPose) == 0x7A4);
struct Object_26 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    u8 unknown_0[0x68];
    Ref<Object_28> field_68;
};
static_assert(sizeof(Object_27) == 0x6C);
struct Object_28 {
    u8 unknown_0[0x190];
    u8 field_190;
    u8 unknown_191[0x3];
};
static_assert(sizeof(Object_28) == 0x194);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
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
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
