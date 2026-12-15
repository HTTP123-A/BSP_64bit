#pragma once
#include "../auto/auto_support.h"

namespace game::h5f42d0 {
#pragma pack(push, 1)
struct Settings;
struct OptionsScreen;
struct Float;
struct Object_4;
struct Object_5;
struct CloudManager;
struct RenderService;
struct Object_8;
struct GuiListbox;
struct Object_10;
struct Object_11;
struct Atmosphere;
struct FoliageSystem;

struct Settings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Settings) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0x88];
    Ref<GuiListbox> list;
    u8 unknown_8C[0x14];
    Ref<Object_10> effectsTest;
    Ref<Object_11> speechTest;
    u8 unknown_A8[0x30];
    Settings field_D8;
    s32 field_DC;
    u8 field_E0;
    u8 field_E1;
    u8 unknown_E2[0x2];
    s32 field_E4;
    u8 field_E8;
    u8 unknown_E9[0x3];
    s32 field_EC;
    s32 field_F0;
    u8 unknown_F4[0x2];
    u8 field_F6;
    u8 unknown_F7[0x1];
    float field_F8;
    u8 unknown_FC[0x4];
    float field_100;
    float field_104;
    float field_108;
    u8 unknown_10C[0xC];
    u8 field_118;
    u8 field_119;
    u8 field_11A;
    u8 field_11B;
    u8 field_11C;
    u8 unknown_11D[0x5];
    u8 field_122;
    u8 unknown_123[0x9];
    s32 field_12C;
    s32 field_130;
    s32 field_134;
    u8 field_138;
    u8 unknown_139[0x3];
    float field_13C;
    s32 field_140;
    u8 field_144;
    u8 unknown_145[0x7];
    u8 field_14C;
    u8 unknown_14D[0x3];
    s32 field_150;
    u8 field_154;
    u8 unknown_155[0x3];
    float field_158;
    u8 field_15C;
    u8 unknown_15D[0x1];
    u8 field_15E;
    u8 unknown_15F[0x6];
    u8 field_165;
    u8 unknown_166[0x2];
    s32 field_168;
    u8 unknown_16C[0x4];
    s32 disabledContent;
    s32 field_174;
    u8 unknown_178[0x4];
    s32 lockedContent;
    u8 unknown_180[0x8];
    u8 field_188;
    u8 unknown_189[0x1];
    u8 field_18A;
    u8 unknown_18B[0xC5];
    u8 field_250;
    u8 unknown_251[0x3];
};
static_assert(sizeof(OptionsScreen) == 0x254);
struct Float {
    s32 field_0;
};
static_assert(sizeof(Float) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
    u8 unknown_19EC[0x10];
    s32 field_19FC;
};
static_assert(sizeof(Object_5) == 0x1A00);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct RenderService {
    u8 unknown_0[0x219];
    u8 field_219;
    u8 unknown_21A[0x2];
};
static_assert(sizeof(RenderService) == 0x21C);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
#pragma pack(pop)
}
