#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_map_screen_destruct {
#pragma pack(push, 1)
struct Simple3dScene;
struct CallbackOwner;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct PointerArray;
struct Object_14;
struct HudMapScreen;
struct Object_16;
struct Node;
struct Object_18;
struct SizedStoragePool;
struct Object_20;
struct Object_21;
struct GuiManager;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;

struct Simple3dScene {
    s32 field_0;
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_35> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_26> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_27> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_28> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_31> field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_32> field_C;
    u8 unknown_10[0x8];
    Ref<Object_33> field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_34> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct PointerArray {
    Ref<Object_20> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct HudMapScreen {
    s32 table;
    u8 unknown_4[0x4];
    Simple3dScene field_8;
    Ref<Object_16> scene;
    u8 unknown_10[0x54];
    CallbackOwner unitObserver;
    u8 unknown_68[0x10];
    Object_4 field_78;
    u8 unknown_84[0x8];
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x44];
    s32 field_D8;
    s32 field_DC;
    s32 field_E0;
    u8 unknown_E4[0x10];
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    u8 unknown_100[0x8];
    Object_5 field_108;
    u8 unknown_110[0x18];
    s32 field_128;
    u8 unknown_12C[0x188];
    Object_6 field_2B4;
    u8 unknown_2BC[0x17C];
    Object_7 field_438;
    u8 unknown_440[0x10];
    Object_8 field_450;
    u8 unknown_458[0xC];
    Ref<Object_29> field_464;
    u8 unknown_468[0xC];
    Object_9 field_474;
    u8 unknown_490[0x8];
    Object_10 field_498;
    s32 field_4A0;
    Object_11 field_4A4;
    u8 unknown_4AC[0xC];
    s32 field_4B8;
    s32 field_4BC;
    s32 field_4C0;
    u8 unknown_4C4[0x8];
    s32 field_4CC;
    s32 field_4D0;
    s32 field_4D4;
    u8 unknown_4D8[0x8];
    s32 field_4E0;
    s32 field_4E4;
    s32 field_4E8;
    u8 unknown_4EC[0x8];
    Object_12 field_4F4;
    u8 unknown_500[0x4];
    s32 field_504;
    s32 field_508;
    s32 field_50C;
    u8 unknown_510[0x4];
    s32 field_514;
    s32 field_518;
    s32 field_51C;
    u8 unknown_520[0x24];
    s32 iconArray;
    u8 unknown_548[0x24];
    s32 hiddenRoot;
    PointerArray terrain;
    s32 field_578;
    u8 unknown_57C[0x4];
    s32 field_580;
    s32 field_584;
    s32 field_588;
    u8 unknown_58C[0x14];
    Ref<Object_36> field_5A0;
    Ref<Object_37> field_5A4;
    Ref<Object_38> field_5A8;
    u8 unknown_5AC[0x54];
    Object_14 field_600;
};
static_assert(sizeof(HudMapScreen) == 0x60C);
struct Object_16 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
};
static_assert(sizeof(Node) == 0x40);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 items_0[1];
};
static_assert(sizeof(Object_20) == 0x1);
struct Object_21 {
    u8 unknown_0[0x19C4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_21) == 0x19C8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
#pragma pack(pop)
}
