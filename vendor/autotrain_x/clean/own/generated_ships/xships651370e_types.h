// xships651370e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships651370e {
#pragma pack(push, 1)
struct HudUnitView;
struct Object_2;
struct ShipCamera;
struct Game;
struct Object_5;
struct Object_6;
struct Object_7;
struct CharacterString;
struct Logic_error_std;

struct HudUnitView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x18];
    Ref<Object_6> field_24;
    Ref<Object_6> field_28;
    Ref<ShipCamera> shipCamera_2C;
    u8 unknown_30[0x48];
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(HudUnitView) == 0x7C);
struct Object_2 {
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
static_assert(sizeof(Object_2) == 0x40);
struct ShipCamera {
    s32 base;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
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
    u8 unknown_3F4[0x11];
    u8 field_405;
    u8 unknown_406[0x2];
};
static_assert(sizeof(ShipCamera) == 0x408);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
    u8 unknown_19D0[0x504];
    Ref<ShipCamera> shipCamera_1ED4;
};
static_assert(sizeof(Game) == 0x1ED8);
struct Object_5 {
    u8 unknown_0[0x458];
    float field_458;
    float field_45C;
};
static_assert(sizeof(Object_5) == 0x460);
struct Object_6 {
    u8 unknown_0[0x538];
    Ref<Object_7> field_538;
    u8 unknown_53C[0xCD8];
    s32 field_1214;
    float field_1218;
    float field_121C;
    float field_1220;
};
static_assert(sizeof(Object_6) == 0x1224);
struct Object_7 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_7) == 0xA4);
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
#pragma pack(pop)
}
