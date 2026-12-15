// xai9df760_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9df760 {
#pragma pack(push, 1)
struct Vt00D056D0;
struct Math;
struct ShipAi;
struct ShipAiGunBot;
struct TickSubnodeOwner;
struct NamedObject;
struct Object_7;
struct Observer;
struct ShipAiSubAttack;
struct Object_10;
struct Object_11;
struct AutoTarget;
struct WeaponDirectorAutoTarget;
struct CommandTarget;
struct WeaponDirector;
struct Unit;

struct Vt00D056D0 {
    s32 field_0;
};
static_assert(sizeof(Vt00D056D0) == 0x4);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct ShipAi {
    s32 turnBudget08;
    u8 unknown_4[0x10];
    Ref<Observer> deadline158;
    u8 unknown_18[0x1AC];
    s32 field_1C4;
    u8 unknown_1C8[0x4];
    s32 field_1CC;
    u8 unknown_1D0[0x8];
    Math field_1D8;
    u8 unknown_1DC[0x184];
    float field_360;
    u8 unknown_364[0x4];
    float field_368;
};
static_assert(sizeof(ShipAi) == 0x36C);
struct ShipAiGunBot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipAiGunBot) == 0x4);
struct TickSubnodeOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnodeOwner) == 0x4);
struct NamedObject {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(NamedObject) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ShipAiSubAttack {
    u8 unknown_0[0x14];
    Ref<Observer> fire;
};
static_assert(sizeof(ShipAiSubAttack) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct AutoTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTarget) == 0x4);
struct WeaponDirectorAutoTarget {
    u8 unknown_0[0x8];
    Ref<Unit> unit_8;
    Ref<WeaponDirector> weaponDirector_C;
    AutoTarget field_10;
    u8 unknown_14[0x14];
    s32 field_28;
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float state;
    float field_38;
    float field_3C;
};
static_assert(sizeof(WeaponDirectorAutoTarget) == 0x40);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x30];
    s32 stance;
    u8 unknown_34[0x20];
    s32 order;
    u8 unknown_58[0x134];
    CommandTarget guard;
    u8 unknown_190[0xAC];
    u8 field_23C;
    u8 unknown_23D[0x3];
};
static_assert(sizeof(WeaponDirector) == 0x240);
struct Unit {
    u8 unknown_0[0x184];
    u8 cannotLaunch;
    u8 unknown_185[0x3];
};
static_assert(sizeof(Unit) == 0x188);
#pragma pack(pop)
}
