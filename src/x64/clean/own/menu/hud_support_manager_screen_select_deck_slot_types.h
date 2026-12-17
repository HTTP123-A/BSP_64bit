#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_support_manager_screen_select_deck_slot {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManagerScreen;
struct AirOpsSlotRecord;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct Object_2 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudSupportManagerScreen {
    u8 unknown_0[0xCC];
    Object_2 field_CC;
    u8 unknown_D4[0x8];
    Ref<Object_9> highlight[1];
    u8 unknown_E0[0x114];
    Ref<Object_4> field_1F4;
    u8 unknown_1F8[0x28];
    s32 field_220;
    u8 unknown_224[0xE0];
    Ref<Object_5> selectedNode;
    u8 unknown_308[0x4];
    s32 field_30C;
    u8 unknown_310[0x10];
    Ref<Object_4> field_320;
    Ref<Object_4> field_324;
    u8 unknown_328[0x24];
    Ref<Object_4> field_34C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x350);
struct AirOpsSlotRecord {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(AirOpsSlotRecord) == 0x30);
struct Object_4 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x7];
    Ref<Object_7> field_C;
    u8 unknown_10[0x3C];
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    u32 field_58;
    u8 unknown_5C[0x738];
    s32 field_794;
    s32 field_798;
};
static_assert(sizeof(Object_4) == 0x79C);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x28];
    s32 field_30;
};
static_assert(sizeof(Object_6) == 0x34);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
