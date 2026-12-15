// xai7b80a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai7b80a0e {
#pragma pack(push, 1)
struct Target;
struct Object_2;
struct Object_3;
struct Unit;
struct PlaneNeighbours;
struct Plane;
struct Object_7;
struct PlaneSquadron;
struct AvoidZoneRegistry;
struct PilotBotSettings;
struct Object_11;
struct UnitOrderRing;
struct SubmarineUnit;
struct Object_14;
struct UnitGunneryAi;
struct Object_16;
struct PilotBot;

struct Target {
    u8 unknown_0[0xE4];
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(Target) == 0xE8);
struct Object_2 {
    u8 unknown_0[0xC40];
    u8 field_C40;
    u8 unknown_C41[0x3];
};
static_assert(sizeof(Object_2) == 0xC44);
struct Object_3 {
    u8 unknown_0[0xC01];
    u8 field_C01;
    u8 unknown_C02[0x2];
};
static_assert(sizeof(Object_3) == 0xC04);
struct Unit {
    u8 unknown_0[0xC50];
    Ref<PlaneNeighbours> neighbours;
};
static_assert(sizeof(Unit) == 0xC54);
struct PlaneNeighbours {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneNeighbours) == 0x4);
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 removed;
    u8 unknown_5F[0x6CD];
    Ref<Object_7> wheels;
    u8 unknown_730[0x2A0];
    s32 rank;
    s32 squadron;
    u8 unknown_9D8[0x41C];
    Ref<PilotBot> pilot;
};
static_assert(sizeof(Plane) == 0xDF8);
struct Object_7 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_7) == 0x3C);
struct PlaneSquadron {
    u8 unknown_0[0x348];
    s32 field_348;
    s32 field_34C;
    s32 field_350;
};
static_assert(sizeof(PlaneSquadron) == 0x354);
struct AvoidZoneRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneRegistry) == 0x4);
struct PilotBotSettings {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    s32 field_28;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    u8 field_2F;
    u8 field_30;
    u8 field_31;
    u8 field_32;
    u8 unknown_33[0x1];
};
static_assert(sizeof(PilotBotSettings) == 0x34);
struct Object_11 {
    u8 unknown_0[0x53C];
    float field_53C;
    u8 unknown_540[0xB4];
    float field_5F4;
};
static_assert(sizeof(Object_11) == 0x5F8);
struct UnitOrderRing {
    u8 unknown_0[0x97C];
    s32 field_97C;
};
static_assert(sizeof(UnitOrderRing) == 0x980);
struct SubmarineUnit {
    u8 unknown_0[0x310];
    u32 field_310;
    u8 unknown_314[0x78];
    Ref<s32> field_38C;
    s32 field_390;
    u8 unknown_394[0x348];
    Ref<Object_16> field_6DC;
    u8 unknown_6E0[0x58];
    Ref<Object_14> field_738;
    u8 unknown_73C[0x4];
    s32 field_740;
    s32 field_744;
};
static_assert(sizeof(SubmarineUnit) == 0x748);
struct Object_14 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct UnitGunneryAi {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct PilotBot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotBot) == 0x4);
#pragma pack(pop)
}
