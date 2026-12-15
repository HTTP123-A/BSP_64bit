// xnetwork42dfd0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork42dfd0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Bad_alloc_std;
struct Object_7;
struct Object_8;
struct Object_9;
struct Length_error_std;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct HudSupportManagerScreen;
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
struct SubmarineCamera;
struct Object_35;
struct BomberView;
struct Object_37;
struct ShipCamera;
struct Game;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct Object_60;
struct Object_61;
struct Shipyard;
struct Object_63;
struct Object_64;
struct HudBinoculars;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Object_4> field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    Ref<Object_4> field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_12>> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_17> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_17> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u16 field_C;
    u8 unknown_E[0x7];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct HudSupportManagerScreen {
    u8 unknown_0[0x2A0];
    s32 field_2A0;
    u8 unknown_2A4[0x44];
    Ref<Ref<Object_29>> field_2E8;
    u8 unknown_2EC[0x18];
    Ref<Object_26> selectedNode;
    u8 unknown_308[0x24];
    s32 field_32C;
    s32 field_330;
    u8 unknown_334[0xE0];
    Object_22 field_414;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x41C);
struct Object_23 {
    Ref<Object_22> field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_25> field_0;
    u8 unknown_4[0x8];
    u16 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<Object_27> field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_27) == 0x178);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    Ref<Object_29> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    Ref<Object_30> field_0;
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_30> field_0;
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    Ref<Object_33> field_0;
    Ref<Object_33> field_4;
    Ref<Object_33> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_33) == 0x18);
struct SubmarineCamera {
    u8 unknown_0[0x3AC];
    s32 field_3AC;
    u8 unknown_3B0[0x48];
    float field_3F8;
    float field_3FC;
    float field_400;
    u8 field_404;
    u8 field_405;
    u8 unknown_406[0x6];
    s32 field_40C;
};
static_assert(sizeof(SubmarineCamera) == 0x410);
struct Object_35 {
    u8 unknown_0[0x3AC];
    s32 field_3AC;
    u8 unknown_3B0[0x48];
    float field_3F8;
    float field_3FC;
    float field_400;
    u8 unknown_404[0x8];
    s32 field_40C;
};
static_assert(sizeof(Object_35) == 0x410);
struct BomberView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    Ref<ShipCamera> shipCamera_28;
};
static_assert(sizeof(BomberView) == 0x2C);
struct Object_37 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_37) == 0x40);
struct ShipCamera {
    s32 base;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x35];
    u8 field_5D;
    u8 unknown_5E[0x2];
    u8 field_60;
    u8 unknown_61[0x10F];
    s32 field_170;
    u8 unknown_174[0x210];
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    u8 unknown_39C[0x4C];
    s32 field_3E8;
    float field_3EC;
    float field_3F0;
};
static_assert(sizeof(ShipCamera) == 0x3F4);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
    u8 unknown_19D0[0x504];
    Ref<ShipCamera> shipCamera_1ED4;
};
static_assert(sizeof(Game) == 0x1ED8);
struct Object_40 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
};
static_assert(sizeof(Object_40) == 0x50);
struct Object_41 {
    u8 unknown_0[0x8];
    Ref<Object_43> field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    s32 field_0;
    Ref<Object_43> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    Ref<Object_45> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    Ref<Object_45> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    Ref<Object_48> field_0;
    Ref<Object_48> field_4;
    Ref<Object_48> field_8;
    u16 field_C;
    u8 unknown_E[0x13];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_48) == 0x24);
struct Object_49 {
    u8 unknown_0[0x4];
    Ref<Object_50> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_49) == 0xC);
struct Object_50 {
    Ref<Object_50> field_0;
    Ref<Object_50> field_4;
    u8 unknown_8[0x8];
    Ref<Object_51> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_50) == 0x18);
struct Object_51 {
    Ref<Object_51> field_0;
    Ref<Object_51> field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    u8 unknown_0[0x4];
    Ref<Object_53> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_53 {
    Ref<Object_53> field_0;
    Ref<Object_53> field_4;
    Ref<Object_53> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_53) == 0x18);
struct Object_54 {
    u8 unknown_0[0x4];
    Ref<Object_57> field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_55 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_55) == 0xC);
struct Object_56 {
    u8 unknown_0[0x4];
    Ref<Object_53> field_4;
    s32 field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Object_53> field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_56) == 0x20);
struct Object_57 {
    Ref<Object_57> field_0;
    Ref<Object_57> field_4;
    Ref<Object_57> field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_57) == 0x24);
struct Object_58 {
    Ref<Object_54> field_0;
    Ref<Object_57> field_4;
};
static_assert(sizeof(Object_58) == 0x8);
struct Object_59 {
    u8 unknown_0[0x4];
    Ref<Object_60> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_59) == 0xC);
struct Object_60 {
    Ref<Object_60> field_0;
    Ref<Ref<Object_60>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_60) == 0xC);
struct Object_61 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Shipyard {
    u8 unknown_0[0x774];
    s32 field_774;
};
static_assert(sizeof(Shipyard) == 0x778);
struct Object_63 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_63) == 0x20);
struct Object_64 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_64) == 0x20);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
#pragma pack(pop)
}
