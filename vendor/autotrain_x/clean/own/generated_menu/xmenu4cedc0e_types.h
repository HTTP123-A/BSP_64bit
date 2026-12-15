// xmenu4cedc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4cedc0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct LocalisedEntryVector;
struct Object_3;
struct Object_5;
struct Object_6;
struct Bad_alloc_std;
struct Length_error_std;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Out_of_range_std;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct FrontEnd;
struct Object_23;
struct MultiMenu;
struct Object_25;
struct Object_26;
struct Game;
struct InputManager;
struct Object_29;
struct Object_30;
struct PooledStringList;
struct Object_31;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct AwardTracker;
struct Object_41;
struct Object_42;
struct Object_43;
struct MovieCamLookat;
struct MovieCamPos;
struct HudPauseScreen;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct LocalisedEntryVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LocalisedEntryVector) == 0x4);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    LocalisedEntryVector field_C;
    u8 unknown_10[0x12C];
    u8 field_13C;
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_3) == 0x140);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_8 {
    u8 unknown_0[0x716C];
    Length_error_std field_716C;
    Ref<Object_10> field_7170;
};
static_assert(sizeof(Object_8) == 0x7174);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    Ref<Object_12> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_17 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0x4];
    Ref<Object_20> field_8;
    String field_C;
    u8 unknown_14[0x129];
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_20) == 0x140);
struct FrontEnd {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEnd) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x3C];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(MultiMenu) == 0x40);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0xA8];
    Ref<Object_30> field_A8;
    u8 unknown_AC[0x2C];
    Ref<HudPauseScreen> hudPauseScreen_D8;
    Ref<Object_29> field_DC;
};
static_assert(sizeof(Object_26) == 0xE0);
struct Game {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 field_635;
    u8 unknown_636[0x19AE];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_30) == 0xC);
struct PooledStringList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledStringList) == 0x4);
struct Object_31 {
    Ref<Object_31> field_0;
    u8 unknown_4[0x4];
    Ref<Object_31> field_8;
    PooledStringList field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_31) == 0x24);
struct Object_34 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Object_43> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Object_43> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_43> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct AwardTracker {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 blockCount;
    s32 offset;
    s32 size;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    Object_34 field_30;
    Object_35 field_3C;
    Object_36 field_48;
    Object_37 field_54;
    s32 activeHint;
    s32 field_64;
    u8 unknown_68[0x4];
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    Object_38 field_7C;
    Object_39 field_88;
    Object_40 field_94;
};
static_assert(sizeof(AwardTracker) == 0xA0);
struct Object_41 {
    Ref<Object_41> field_0;
    Ref<Object_41> field_4;
    Ref<Object_41> field_8;
    u8 unknown_C[0x131];
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_41) == 0x140);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_42) == 0x1C);
struct Object_43 {
    Ref<Object_43> field_0;
    Ref<Object_43> field_4;
    Ref<Object_43> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_43) == 0x24);
struct MovieCamLookat {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(MovieCamLookat) == 0xC8);
struct MovieCamPos {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(MovieCamPos) == 0x34);
struct HudPauseScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseScreen) == 0x4);
#pragma pack(pop)
}
