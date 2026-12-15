// xai9a5240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a5240e {
#pragma pack(push, 1)
struct BotApproachDepthCharge;
struct Object_3;
struct BotTaskDepthCharge;
struct Unit;
struct BotStateDepthChargePrepare;
struct BotStateDepthChargeTurnTo;
struct Object_7;
struct BotStateDepthChargeGoAway;
struct Object_9;
struct Object_10;
struct PilotCommand;

struct BotApproachDepthCharge {
    s32 speedRatio24;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct BotTaskDepthCharge {
    s32 state;
    u8 unknown_4[0x30C];
    Ref<Object_3> field_310;
    u8 unknown_314[0xE4];
    BotApproachDepthCharge field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4C];
    float field_44C;
    u8 unknown_450[0x3C];
    s32 field_48C;
    u8 unknown_490[0x64];
    s32 field_4F4;
    u8 unknown_4F8[0x10];
    Object_3 field_508;
    u8 unknown_50C[0x38];
    Object_3 field_544;
    u8 unknown_548[0x94];
    u32 field_5DC;
    u8 unknown_5E0[0x9C];
    u32 field_67C;
    u8 unknown_680[0x20];
    u32 field_6A0;
    u8 unknown_6A4[0x20];
    u32 field_6C4;
    u8 unknown_6C8[0x1C];
    u32 field_6E4;
    u8 unknown_6E8[0x9C];
    u32 field_784;
    u8 unknown_788[0x18];
    u32 field_7A0;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x7A4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct BotStateDepthChargePrepare {
    u8 unknown_0[0x98];
    float field_98;
    s32 field_9C;
};
static_assert(sizeof(BotStateDepthChargePrepare) == 0xA0);
struct BotStateDepthChargeTurnTo {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(BotStateDepthChargeTurnTo) == 0x8);
struct Object_7 {
    u8 unknown_0[0x18];
    Ref<PilotCommand> pilotCommand_18;
    u8 unknown_1C[0x24];
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
    u8 unknown_4C[0x4];
    float field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct BotStateDepthChargeGoAway {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    u8 unknown_8[0x14];
    float field_1C;
};
static_assert(sizeof(BotStateDepthChargeGoAway) == 0x20);
struct Object_9 {
    u8 unknown_0[0xC];
    Ref<Object_10> field_C;
    u8 unknown_10[0x38];
    float field_48;
    u8 unknown_4C[0x28];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_9) == 0x78);
struct Object_10 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_10) == 0x36C);
struct PilotCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotCommand) == 0x4);
#pragma pack(pop)
}
