#pragma once
#include "../auto/auto_support.h"

namespace game::h6179d0 {
#pragma pack(push, 1)
struct HudPowerupCarousel;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_7;
struct SizedStoragePool;
struct GuiWidget;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;

struct HudPowerupCarousel {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x34];
    u8 field_3C;
    u8 unknown_3D[0x2];
    u8 field_3F;
    float field_40;
};
static_assert(sizeof(HudPowerupCarousel) == 0x44);
struct Object_2 {
    s32 field_0;
    Ref<HudPowerupCarousel> hudPowerupCarousel_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0xBC];
    Ref<Object_5> field_BC;
    Ref<Object_7> field_C0;
};
static_assert(sizeof(Object_4) == 0xC4);
struct Object_5 {
    u8 unknown_0[0x100];
    Ref<Object_6> field_100;
    Ref<Object_14> field_104;
    u8 unknown_108[0x30];
    Ref<GuiWidget> guiWidget_138;
    u8 unknown_13C[0x168];
    float field_2A4;
    float field_2A8;
};
static_assert(sizeof(Object_5) == 0x2AC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_12>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_7 {
    u8 unknown_0[0x28];
    Ref<GuiWidget> guiWidget_28;
    u8 unknown_2C[0x8];
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    u8 unknown_3C[0x8];
    Ref<GuiWidget> guiWidget_44;
    Ref<GuiWidget> guiWidget_48;
    u8 unknown_4C[0x8];
    Ref<GuiWidget> guiWidget_54;
    u8 unknown_58[0x20];
    Ref<GuiWidget> guiWidget_78;
    u8 unknown_7C[0x8];
    Ref<GuiWidget> guiWidget_84;
    u8 unknown_88[0xBC];
    Object_8 field_144;
    u8 unknown_150[0x64];
    u32 field_1B4;
    u8 unknown_1B8[0x8];
    u32 field_1C0;
    u8 unknown_1C4[0x4];
    s32 field_1C8;
    u8 unknown_1CC[0x50];
    Ref<GuiWidget> guiWidget_21C;
    Ref<GuiWidget> guiWidget_220;
};
static_assert(sizeof(Object_7) == 0x224);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_11 {
    u8 unknown_0[0xD0];
    s32 field_D0;
};
static_assert(sizeof(Object_11) == 0xD4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0xD0];
    s32 field_D0;
};
static_assert(sizeof(Object_13) == 0xD4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
