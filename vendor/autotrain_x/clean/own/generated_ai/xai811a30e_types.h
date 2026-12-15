// xai811a30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai811a30e {
#pragma pack(push, 1)
struct Unit;
struct GameplayModifiers;
struct ShipClass;
struct UnitAiOrderSlot;
struct Object_5;
struct UnitAiOrder;
struct Object_7;
struct SubmarineUnit;
struct Object_9;
struct AvoidZoneGroup;
struct WeaponDirector;
struct SessionMessage;
struct Math;
struct Object_14;
struct Object_15;
struct Object_16;
struct UnitGunneryAi;
struct Entity;
struct Object_19;
struct Session;

struct Unit {
    u8 unknown_0[0x538];
    Ref<ShipClass> unitClass;
};
static_assert(sizeof(Unit) == 0x53C);
struct GameplayModifiers {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(GameplayModifiers) == 0xC8);
struct ShipClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipClass) == 0x4);
struct UnitAiOrderSlot {
    float distance40;
    float heading44;
    float distance48;
    float field_C;
    float field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    float field_18;
    float field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    s32 field_3C;
};
static_assert(sizeof(UnitAiOrderSlot) == 0x40);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    float field_18;
    float field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_5) == 0x40);
struct UnitAiOrder {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    float field_18;
    float field_1C;
    u8 unknown_20[0x8];
    float field_28;
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
};
static_assert(sizeof(UnitAiOrder) == 0x3C);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct SubmarineUnit {
    u8 unknown_0[0x538];
    Ref<ShipClass> shipClass_538;
};
static_assert(sizeof(SubmarineUnit) == 0x53C);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct AvoidZoneGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneGroup) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x34];
    Ref<Session> session_34;
};
static_assert(sizeof(WeaponDirector) == 0x38);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct UnitGunneryAi {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0x8];
    u32 items_80[1];
};
static_assert(sizeof(UnitGunneryAi) == 0x84);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_19 {
    u8 unknown_0[0x1D4];
    u8 field_1D4;
    u8 unknown_1D5[0x3];
};
static_assert(sizeof(Object_19) == 0x1D8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
