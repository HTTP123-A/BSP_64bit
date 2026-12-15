// xai536a90f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai536a90f {
#pragma pack(push, 1)
struct SessionMessage;
struct Math;
struct HudFormationScreen;
struct Object_5;
struct Object_7;
struct InputManager;
struct Object_8;
struct Object_9;
struct UnitGroup;
struct GuiText;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct MenuPromptScreen;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;

struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    s32 field_1C;
    s32 field_20;
    u32 field_24;
    u8 unknown_28[0xC];
    SessionMessage field_34;
};
static_assert(sizeof(Math) == 0x38);
struct HudFormationScreen {
    u8 unknown_0[0xA8];
    Ref<Object_19> field_A8;
    u8 unknown_AC[0x28];
    Ref<Object_20> field_D4;
    Ref<Object_21> field_D8;
    Ref<Object_22> field_DC;
    Ref<Object_23> field_E0;
    Ref<Object_24> field_E4;
    Ref<Object_25> field_E8;
    u8 unknown_EC[0xC];
    Ref<GuiText> guiText_F8;
    Ref<Object_8> field_FC;
    Ref<Object_12> field_100;
    Ref<Object_13> field_104;
    Ref<Object_26> field_108;
    Ref<Object_14> field_10C;
    u8 unknown_110[0x28];
    Ref<UnitGroup> unitGroup_138;
    s32 field_13C;
    u8 field_140;
    u8 field_141;
    u8 field_142;
    u8 unknown_143[0x1];
    float field_144;
    float field_148;
    Math field_14C;
};
static_assert(sizeof(HudFormationScreen) == 0x184);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<InputManager> inputManager_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x7];
};
static_assert(sizeof(Object_7) == 0x30);
struct InputManager {
    Object_7 items_0[1];
    u8 unknown_30[0x30B4];
    float field_30E4;
    u8 unknown_30E8[0x2C];
    float field_3114;
    u8 unknown_3118[0x44C];
    float field_3564;
    u8 unknown_3568[0x2C];
    float field_3594;
    u8 unknown_3598[0x1AC];
    float field_3744;
    u8 unknown_3748[0x2C];
    float field_3774;
};
static_assert(sizeof(InputManager) == 0x3778);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<UnitGroup> unitGroup_14;
    u8 unknown_18[0x4E0];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
