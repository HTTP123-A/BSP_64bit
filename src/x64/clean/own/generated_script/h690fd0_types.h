#pragma once
#include "../auto/auto_support.h"

namespace game::h690fd0 {
#pragma pack(push, 1)
struct RenderAliasList;
struct AwardTracker;
struct Length_error_std;
struct HintDefinition;
struct WideString;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct HudHintsScreen;
struct LuaMachine;
struct Localization;

struct RenderAliasList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderAliasList) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
    u8 blocks;
    u8 unknown_5[0x17];
    String field_1C;
    float field_24;
    String field_28;
    u8 unknown_30[0x4];
    Ref<char> sizedStoragePool_34;
    u8 unknown_38[0x8];
    Ref<char> sizedStoragePool_40;
    u8 unknown_44[0x4];
    RenderAliasList field_48;
    Ref<Object_11> field_4C;
    u8 unknown_50[0x10];
    String activeHint;
    u32 hints;
    u8 unknown_6C[0x10];
    u32 field_7C;
    u8 unknown_80[0x14];
    u32 field_94;
    s32 field_98;
};
static_assert(sizeof(AwardTracker) == 0x9C);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Ref<char>> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct HintDefinition {
    s32 title;
};
static_assert(sizeof(HintDefinition) == 0x4);
struct WideString {
    s32 length;
    Ref<char> text;
    String field_8;
    String field_10;
    String field_18;
    String field_20;
    Ref<AwardTracker> awardTracker_28;
    String field_2C;
    String field_34;
    u8 unknown_3C[0x3];
    u8 field_3F;
    Length_error_std field_40;
    s32 field_48;
    Length_error_std field_4C;
    s32 field_54;
    Ref<String> field_58;
    HintDefinition field_5C;
    s32 field_60;
    u8 unknown_64[0x8];
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    String field_7C;
    String field_84;
    String field_8C;
    String field_94;
    String field_9C;
    String field_A4;
    u8 field_AC;
    u8 unknown_AD[0x3];
    u8 items_B0[192];
    u32 field_170;
    String field_174;
    s32 field_17C;
    s32 field_180;
    HintDefinition field_184;
    u8 unknown_188[0x4C];
    u8 field_1D4;
    u8 unknown_1D5[0xC3];
    u8 field_298;
    u8 unknown_299[0x3];
    String field_29C;
};
static_assert(sizeof(WideString) == 0x2A4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0xA8];
    Ref<HudHintsScreen> hudHintsScreen_A8;
    u8 unknown_AC[0x38];
    Ref<Object_9> field_E4;
};
static_assert(sizeof(Object_8) == 0xE8);
struct Object_9 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x650];
    AwardTracker field_650;
    u8 unknown_6EC[0x11E0];
    Ref<Object_13> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x118];
    Ref<Object_14> field_1A08;
};
static_assert(sizeof(Object_10) == 0x1A0C);
struct Object_11 {
    Ref<Object_11> field_0;
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<char>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
#pragma pack(pop)
}
