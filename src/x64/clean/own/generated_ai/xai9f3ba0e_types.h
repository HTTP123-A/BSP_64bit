// xai9f3ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9f3ba0e {
#pragma pack(push, 1)
struct Math;
struct ShipAi;
struct BotStateRegistry;
struct Object_5;
struct ShipAiGunBot;
struct Object_6;
struct Object_8;
struct Bot;
struct Unit;
struct Object_10;
struct Object_11;
struct UnitHeadingCommand;
struct UnitInstance;
struct UnitGroup;
struct ShipClass;
struct Vt00D21B40;
struct AutoTargetBase;
struct UnitGunneryAi;

struct Math {
    double field_0;
};
static_assert(sizeof(Math) == 0x8);
struct ShipAi {
    s32 turnBudget08;
    u8 unknown_4[0x320];
    s32 field_324;
    u8 unknown_328[0x4];
    float field_32C;
    float field_330;
    u8 unknown_334[0x8];
    float field_33C;
    u8 unknown_340[0xC];
    float field_34C;
    Math field_350;
    u8 unknown_358[0xC];
    s32 field_364;
    u8 unknown_368[0xC];
    u8 field_374;
    u8 unknown_375[0x2F];
    float field_3A4;
    u8 unknown_3A8[0x5];
    u8 field_3AD;
    u8 unknown_3AE[0x4E];
    Ref<Object_11> field_3FC;
    u8 unknown_400[0x6A8];
    Ref<UnitInstance> ship;
    Ref<ShipClass> type;
    u8 unknown_AB0[0xC];
    float field_ABC;
    float field_AC0;
    u8 unknown_AC4[0x2C];
    float mostThrottle;
    u8 unknown_AF4[0xC];
    Ref<Object_10> field_B00;
    u8 unknown_B04[0x34];
    u8 field_B38;
    u8 unknown_B39[0x3];
};
static_assert(sizeof(ShipAi) == 0xB3C);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct ShipAiGunBot {
    s32 field_0;
    u8 unknown_4[0xD];
    u8 field_11;
    u8 unknown_12[0xA];
    s32 field_1C;
    u8 unknown_20[0x38];
    u8 items_58[2873];
    u8 unknown_B91[0x23];
    BotStateRegistry field_BB4;
    u8 unknown_BB8[0x10];
    Object_5 field_BC8;
    u8 unknown_BCC[0x1694];
    s32 field_2260;
    Ref<Object_5> field_2264;
};
static_assert(sizeof(ShipAiGunBot) == 0x2268);
struct Object_6 {
    u8 unknown_0[0x1C4];
    s32 field_1C4;
};
static_assert(sizeof(Object_6) == 0x1C8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Bot {
    u8 unknown_0[0xB0C];
    Ref<Unit> unit_B0C;
    u8 unknown_B10[0xB8];
    Object_8 field_BC8;
    u8 unknown_BCC[0xC];
    Object_8 field_BD8;
    u8 unknown_BDC[0x8];
    Object_8 field_BE4;
    u8 unknown_BE8[0x50];
    Object_8 field_C38;
    u8 unknown_C3C[0x20];
    Object_8 field_C5C;
    u8 unknown_C60[0x4];
    Object_8 field_C64;
    u8 unknown_C68[0x8];
    Object_8 field_C70;
    u8 unknown_C74[0x1508];
    Object_8 field_217C;
    u8 unknown_2180[0xD4];
    Object_8 field_2254;
    u8 unknown_2258[0xC];
    Ref<Object_8> field_2264;
};
static_assert(sizeof(Bot) == 0x2268);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_10 {
    u8 unknown_0[0x740];
    s32 field_740;
};
static_assert(sizeof(Object_10) == 0x744);
struct Object_11 {
    u8 unknown_0[0xB40];
    s32 field_B40;
};
static_assert(sizeof(Object_11) == 0xB44);
struct UnitHeadingCommand {
    u8 unknown_0[0x40];
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(UnitHeadingCommand) == 0x50);
struct UnitInstance {
    u8 unknown_0[0x284];
    Ref<UnitGroup> unitGroup_284;
    u8 unknown_288[0x454];
    Ref<UnitGunneryAi> unitGunneryAi_6DC;
};
static_assert(sizeof(UnitInstance) == 0x6E0);
struct UnitGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGroup) == 0x4);
struct ShipClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipClass) == 0x4);
struct Vt00D21B40 {
    s32 field_0;
};
static_assert(sizeof(Vt00D21B40) == 0x4);
struct AutoTargetBase {
    s32 field_0;
};
static_assert(sizeof(AutoTargetBase) == 0x4);
struct UnitGunneryAi {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
#pragma pack(pop)
}
