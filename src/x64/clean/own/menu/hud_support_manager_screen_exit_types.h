#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_support_manager_screen_exit {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManagerScreen;
struct InGameInterface;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct HudPanel;
struct HudHintsScreen;
struct HudCounters;
struct Object_16;
struct Object_17;

struct Object_2 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudSupportManagerScreen {
    u8 unknown_0[0x74];
    float field_74;
    Ref<Object_11> field_78;
    u8 unknown_7C[0x50];
    Object_2 field_CC;
    u8 unknown_D4[0x8];
    Ref<Object_5> highlight[46];
    u32 field_194;
    u8 unknown_198[0x18];
    Ref<Object_12> field_1B0;
    u8 unknown_1B4[0x10C];
    u8 field_2C0;
    u8 field_2C1;
    u8 unknown_2C2[0x1A];
    u8 field_2DC;
    u8 unknown_2DD[0x3];
    float field_2E0;
    u8 unknown_2E4[0x4];
    Ref<Object_8> field_2E8;
    s32 field_2EC;
    u8 unknown_2F0[0x34];
    s32 field_324;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x328);
struct InGameInterface {
    u8 unknown_0[0x58];
    Ref<HudPanel> hudPanel_58;
    u8 unknown_5C[0x4C];
    Ref<HudHintsScreen> hudHintsScreen_A8;
    u8 unknown_AC[0x18];
    Ref<Object_4> field_C4;
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(InGameInterface) == 0xCC);
struct Object_4 {
    u8 unknown_0[0x64];
    Ref<Object_16> field_64;
};
static_assert(sizeof(Object_4) == 0x68);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x18CC];
    Ref<Object_17> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_9) == 0x19C8);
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
struct HudPanel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPanel) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x19];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_17) == 0x1C);
#pragma pack(pop)
}
