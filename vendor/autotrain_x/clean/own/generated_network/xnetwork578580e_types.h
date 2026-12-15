// xnetwork578580e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork578580e {
#pragma pack(push, 1)
struct SessionBrowserRow;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_9;
struct Object_8;
struct GuiScroller;
struct SessionBrowser;
struct Object_12;
struct MultiSessionBrowserScreen;
struct GuiListbox;
struct GuiWidget;
struct Object_15;
struct Object_16;
struct MultiLobbyOptionRegistry;
struct Object_19;
struct Object_18;
struct SizedStoragePool;
struct ByteListRecord;
struct Session;
struct FrontEnd;
struct Object_24;
struct Object_25;
struct Object_26;
struct BSP;
struct Object_27;
struct InputManager;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct SessionRecord;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Math;
struct XenonSystemManager;
struct MultiMenu;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct MultiErrorScreen;

struct SessionBrowserRow {
    u8 unknown_0[0x30];
    Ref<GuiListbox> guiListbox_30;
};
static_assert(sizeof(SessionBrowserRow) == 0x34);
struct Object_3 {
    Ref<Object_4> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 field_0;
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 field_0;
    Object_9 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct SessionBrowser {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
    s32 filterBytes;
};
static_assert(sizeof(SessionBrowser) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x10];
    Object_7 field_10;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 field_17;
    u8 field_18;
    u8 items_19[5];
    u8 field_1E;
    u8 field_1F;
    u8 filterPanel;
    u8 field_21;
    u8 unknown_22[0x2];
    Ref<Object_38> sessionPanel;
    Ref<GuiListbox> filterList;
    Ref<GuiListbox> guiListbox_2C;
    Ref<GuiListbox> sessionTab;
    Ref<GuiListbox> otherTab;
    u8 unknown_38[0x4];
    Ref<Object_52> field_3C;
    Ref<Object_53> field_40;
    u8 unknown_44[0x8];
    Ref<Object_54> field_4C;
    u8 field_50;
    u8 field_51;
    u8 unknown_52[0x22];
    Ref<Object_26> field_74;
    u8 unknown_78[0x4];
    s32 field_7C;
    u8 unknown_80[0x4];
    s32 field_84;
    Ref<Object_55> field_88;
    u8 unknown_8C[0x48];
    Ref<Object_30> field_D4;
    u8 unknown_D8[0x10];
    Ref<GuiWidget> guiWidget_E8;
    u8 unknown_EC[0x40];
    GuiScroller field_12C;
    u8 unknown_130[0x58];
    GuiScroller field_188;
    u8 unknown_18C[0x50];
    GuiScroller field_1DC;
    u8 unknown_1E0[0x4];
    GuiScroller field_1E4;
    u8 unknown_1E8[0x1C];
    s32 field_204;
    u8 unknown_208[0x24];
    u8 field_22C;
    u8 unknown_22D[0x13];
    float field_240;
    s32 field_244;
    s32 field_248;
    s32 field_24C;
    s32 field_250;
    s32 field_254;
    s32 field_258;
    u8 unknown_25C[0x4];
    float field_260;
    u8 unknown_264[0x1];
    u8 field_265;
    u8 unknown_266[0x2];
    float field_268;
    s32 field_26C;
    float field_270;
    s32 field_274;
    SessionBrowser field_278;
    float field_284;
    u8 field_288;
    u8 unknown_289[0x3];
    s32 field_28C;
    u8 unknown_290[0x10];
    Object_12 field_2A0;
    u8 unknown_2AC[0x4];
    s32 field_2B0;
    u8 unknown_2B4[0x18];
    s32 field_2CC;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2D0);
struct GuiListbox {
    u32 table;
    u8 unknown_4[0x81];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct Object_15 {
    s32 field_0;
    Ref<SessionBrowserRow> sessionBrowserRow_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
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
};
static_assert(sizeof(Object_16) == 0x30);
struct MultiLobbyOptionRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiLobbyOptionRegistry) == 0x4);
struct Object_19 {
    Ref<Object_19> field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_18 {
    u8 unknown_0[0xC];
    Object_19 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x8];
    s32 field_38;
    u8 unknown_3C[0x18];
    Ref<MultiLobbyOptionRegistry> multiLobbyOptionRegistry_54;
    u8 unknown_58[0x30];
    u32 field_88;
    u32 field_8C;
};
static_assert(sizeof(Object_18) == 0x90);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ByteListRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ByteListRecord) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x650];
    ByteListRecord field_650;
    u8 unknown_654[0xD4];
    u32 field_728;
    u32 field_72C;
    u8 unknown_730[0x20];
    u8 field_750;
    u8 unknown_751[0x117];
    u8 field_868;
    u8 unknown_869[0x117];
    u8 field_980;
    u8 unknown_981[0x117];
    u8 field_A98;
    u8 unknown_A99[0x117];
    u8 field_BB0;
    u8 unknown_BB1[0x117];
    u8 field_CC8;
    u8 unknown_CC9[0x117];
    u8 field_DE0;
    u8 unknown_DE1[0x117];
    u8 field_EF8;
    u8 unknown_EF9[0x9CF];
    s32 field_18C8;
    u8 unknown_18CC[0x624];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x71];
    u8 field_2059;
    u8 unknown_205A[0x22];
    Ref<Object_27> field_207C;
    u8 unknown_2080[0x16C];
    float field_21EC;
};
static_assert(sizeof(FrontEnd) == 0x21F0);
struct Object_24 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_24) == 0x78);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_26) == 0x78);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_27 {
    u8 unknown_0[0x9C];
    s32 field_9C;
    u8 unknown_A0[0x28];
    BSP field_C8;
};
static_assert(sizeof(Object_27) == 0xCC);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_35> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct SessionRecord {
    s32 kind04;
};
static_assert(sizeof(SessionRecord) == 0x4);
struct Object_35 {
    Ref<Object_35> field_0;
    Ref<Object_35> field_4;
    Ref<Object_35> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_35) == 0x14);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_37) == 0x50);
struct Object_38 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_38) == 0x88);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x50];
    Ref<MultiErrorScreen> multiErrorScreen_50;
};
static_assert(sizeof(MultiMenu) == 0x54);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_45 {
    Ref<Object_45> field_0;
    Ref<Object_45> field_4;
    Ref<Object_45> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_45) == 0x18);
struct Object_46 {
    Ref<Object_43> field_0;
    Ref<Object_45> field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x4];
    Ref<Object_49> field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    u8 unknown_0[0x4];
    Ref<Object_50> field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_50> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_48) == 0x1C);
struct Object_49 {
    Ref<Object_49> field_0;
    Ref<Object_49> field_4;
    Ref<Object_49> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_49) == 0x20);
struct Object_50 {
    Ref<Object_50> field_0;
    Ref<Object_50> field_4;
    Ref<Object_50> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_50) == 0x18);
struct Object_51 {
    Ref<Object_47> field_0;
    Ref<Object_49> field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct MultiErrorScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiErrorScreen) == 0x4);
#pragma pack(pop)
}
