// xplanes6c2400f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6c2400f {
#pragma pack(push, 1)
struct AirOpsHolder;
struct Object_2;
struct Object_3;
struct DebugDraw;
struct GameTuning;
struct Object_6;

struct AirOpsHolder {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x14];
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x6C];
    float field_B0;
    float field_B4;
};
static_assert(sizeof(AirOpsHolder) == 0xB8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    Ref<GameTuning> gameTuning_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    Ref<GameTuning> gameTuning_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct DebugDraw {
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    s32 field_50;
    s32 field_54;
    Ref<GameTuning> gameTuning_58;
    s32 field_5C;
    float field_60;
    s32 field_64;
    s32 field_68;
    Ref<GameTuning> gameTuning_6C;
    s32 field_70;
    float field_74;
    u8 unknown_78[0xC];
    s32 field_84;
};
static_assert(sizeof(DebugDraw) == 0x88);
struct GameTuning {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameTuning) == 0x4);
struct Object_6 {
    u8 unknown_0[0x508];
    float field_508;
    float field_50C;
};
static_assert(sizeof(Object_6) == 0x510);
#pragma pack(pop)
}
