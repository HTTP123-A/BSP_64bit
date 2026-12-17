#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_support_manager_screen_destruct {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct CallbackOwner;
struct Object_6;
struct Object_7;
struct Object_8;
struct HudSupportManagerScreen;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct GuiManager;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Observer;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_13> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct CallbackOwner {
    Ref<CallbackOwner> callbackOwner_0;
    Ref<CallbackOwner> callbackOwner_4;
    Ref<CallbackOwner> callbackOwner_8;
    u8 unknown_C[0x4];
    Ref<Object_11> field_10;
    Ref<Observer> observer_14;
    Ref<Object_10> field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(CallbackOwner) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<CallbackOwner> callbackOwner_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<CallbackOwner> callbackOwner_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct HudSupportManagerScreen {
    s32 record;
    u8 unknown_4[0xC];
    Ref<Object_44> field_10;
    Ref<Object_43> field_14;
    Ref<Object_42> field_18;
    Ref<Object_41> field_1C;
    Ref<Object_40> field_20;
    Ref<Object_39> field_24;
    Ref<Object_38> field_28;
    Ref<Object_37> field_2C;
    u8 unknown_30[0x8];
    Ref<Object_36> field_38;
    s32 field_3C;
    Object_2 field_40;
    u8 unknown_4C[0x4];
    Object_3 field_50;
    u8 unknown_5C[0x1C];
    s32 field_78;
    u8 unknown_7C[0x30];
    Object_4 section;
    u8 unknown_B4[0xAC];
    Ref<Object_35> field_160;
    s32 field_164;
    u8 unknown_168[0x4];
    s32 panel;
    u8 unknown_170[0x80];
    Ref<Object_34> field_1F0;
    s32 field_1F4;
    u8 unknown_1F8[0x4];
    Ref<Object_33> field_1FC;
    s32 field_200;
    u8 unknown_204[0x4];
    CallbackOwner field_208;
    u8 unknown_234[0x40];
    Ref<Object_31> field_274;
    s32 field_278;
    u8 unknown_27C[0x4];
    Ref<Object_30> field_280;
    s32 field_284;
    u8 unknown_288[0x60];
    Ref<Object_29> field_2E8;
    s32 field_2EC;
    u8 unknown_2F0[0x4];
    Ref<Object_28> field_2F4;
    s32 field_2F8;
    u8 unknown_2FC[0x3C];
    Object_6 allSites;
    u8 unknown_340[0x4];
    Object_7 sites;
    u8 unknown_34C[0x14];
    Ref<Object_27> field_360;
    s32 field_364;
    u8 unknown_368[0xC];
    Ref<Object_26> field_374;
    s32 field_378;
    u8 unknown_37C[0x4];
    Ref<Object_25> field_380;
    s32 field_384;
    u8 unknown_388[0x4];
    Ref<Object_24> field_38C;
    s32 field_390;
    u8 unknown_394[0x4];
    Ref<Object_23> field_398;
    s32 field_39C;
    u8 unknown_3A0[0x10];
    Ref<Object_22> field_3B0;
    s32 field_3B4;
    u8 unknown_3B8[0x4];
    Ref<Object_21> field_3BC;
    s32 field_3C0;
    u8 unknown_3C4[0x4];
    Ref<Object_20> field_3C8;
    s32 field_3CC;
    u8 unknown_3D0[0x14];
    Ref<Object_19> field_3E4;
    s32 field_3E8;
    u8 unknown_3EC[0x4];
    Ref<Object_18> field_3F0;
    s32 field_3F4;
    u8 unknown_3F8[0x4];
    CallbackOwner markers;
    u8 unknown_428[0x4];
    Object_8 field_42C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x438);
struct Object_9 {
    Ref<CallbackOwner> callbackOwner_0;
    Ref<CallbackOwner> callbackOwner_4;
    Ref<HudSupportManagerScreen> hudSupportManagerScreen_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    Ref<Object_26> field_0;
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    Ref<Object_31> field_0;
    Ref<Object_31> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_33 {
    Ref<Object_33> field_0;
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    Ref<Object_35> field_0;
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    Ref<Object_36> field_0;
    Ref<Object_36> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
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
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
#pragma pack(pop)
}
