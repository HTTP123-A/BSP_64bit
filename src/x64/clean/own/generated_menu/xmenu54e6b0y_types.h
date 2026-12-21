// xmenu54e6b0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu54e6b0y {
#pragma pack(push, 1)
struct SoundReference;
struct HudHintsScreen;
struct AwardTracker;
struct Object_5;
struct Object_6;
struct Game;
struct AutoTest;
struct InputManager;
struct Object_10;
struct HudOrderScreen;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct GuiText;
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
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;

struct SoundReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundReference) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x8];
    u8 pausing;
    u8 field_9;
    u8 unknown_A[0xA];
    SoundReference playing;
    SoundReference swap;
    u8 unknown_1C[0x4];
    Ref<Object_16> largeGroup;
    Ref<Object_17> smallGroup;
    Ref<Object_18> largeTitle;
    Ref<Object_19> largeText;
    u8 unknown_30[0x4];
    Ref<Object_20> smallText;
    Ref<GuiText> buttonText;
    Ref<Object_22> field_3C;
    Ref<Object_23> field_40;
    Ref<Object_24> field_44;
    Ref<Object_6> largeBack;
    Ref<Object_5> smallBack;
    u8 endless;
    u8 unknown_51[0x3];
    float timeLeft;
    float growTime;
    float grownTime;
    float largeSize;
    float field_64;
    float smallSize;
    float field_6C;
};
static_assert(sizeof(HudHintsScreen) == 0x70);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Game {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 unknown_635[0x3];
};
static_assert(sizeof(Game) == 0x638);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(InputManager) == 0x8);
struct Object_10 {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_10) == 0x2C);
struct HudOrderScreen {
    u8 unknown_0[0xC];
    Ref<Object_25> field_C;
    Ref<Object_26> field_10;
    Ref<Object_27> field_14;
    Ref<Object_28> field_18;
    Ref<Object_12> field_1C;
    u8 unknown_20[0x8];
    Ref<Object_15> field_28;
    Ref<Object_15> field_2C;
    Ref<Object_12> field_30;
    Ref<Object_29> field_34;
    u8 unknown_38[0xC];
    Ref<Object_30> pages;
    Ref<Object_31> field_48;
    Ref<Object_32> field_4C;
    Ref<Object_33> field_50;
    Ref<Object_34> field_54;
    u8 unknown_58[0x1C];
    float field_74;
    u8 field_78;
    u8 unknown_79[0x3];
    float field_7C;
    u8 field_80;
    u8 unknown_81[0x2];
    u8 permanent;
    s32 state;
};
static_assert(sizeof(HudOrderScreen) == 0x88);
struct Object_12 {
    u32 table;
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_13) == 0x38);
struct Object_14 {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0xC0];
    Ref<Object_35> field_348;
    u8 unknown_34C[0x3EC];
    Ref<Object_36> field_738;
};
static_assert(sizeof(Object_14) == 0x73C);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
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
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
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
#pragma pack(pop)
}
