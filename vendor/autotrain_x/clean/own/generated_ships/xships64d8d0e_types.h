// xships64d8d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships64d8d0e {
#pragma pack(push, 1)
struct Unknown;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct HudShipView;
struct Object_8;
struct Object_9;
struct BSP;
struct Game;
struct Object_12;
struct Direction;
struct UnitInstance;
struct Object_15;
struct Object_16;
struct HudSubmarineScreen;
struct Object_18;
struct HudBinoculars;
struct HudWeaponGroupScreen;
struct Object_21;
struct RenderService;

struct Unknown {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x2B];
    u32 field_34;
    Ref<Object_6> field_38;
    u32 field_3C;
    Ref<Object_18> field_40;
    u8 unknown_44[0x34];
    Ref<Object_3> field_78;
    Ref<Object_4> field_7C;
    Ref<Object_5> field_80;
    u8 unknown_84[0xD2];
    u8 field_156;
    u8 field_157;
};
static_assert(sizeof(Unknown) == 0x158);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct HudShipView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    s32 field_1C;
    Ref<BSP> bsp_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
};
static_assert(sizeof(HudShipView) == 0x38);
struct Object_8 {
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
static_assert(sizeof(Object_8) == 0x40);
struct Object_9 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_9) == 0x54);
struct BSP {
    u8 unknown_0[0x384];
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    u8 unknown_39C[0x10];
    s32 field_3AC;
    u8 unknown_3B0[0x38];
    s32 field_3E8;
    float field_3EC;
    float field_3F0;
};
static_assert(sizeof(BSP) == 0x3F4);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
static_assert(sizeof(Game) == 0x19D0);
struct Object_12 {
    u8 unknown_0[0x458];
    float field_458;
    float field_45C;
};
static_assert(sizeof(Object_12) == 0x460);
struct Direction {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Direction) == 0x4);
struct UnitInstance {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x23];
    Direction field_EC;
    u8 unknown_F0[0x448];
    Ref<Object_21> field_538;
    u8 unknown_53C[0x444];
    float field_980;
    float field_984;
};
static_assert(sizeof(UnitInstance) == 0x988);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x1BB4];
    float field_1BB4;
};
static_assert(sizeof(Object_16) == 0x1BB8);
struct HudSubmarineScreen {
    u32 table;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(HudSubmarineScreen) == 0x24);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
struct Object_21 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_21) == 0xA4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
