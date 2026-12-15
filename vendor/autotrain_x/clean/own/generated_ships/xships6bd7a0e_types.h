// xships6bd7a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6bd7a0e {
#pragma pack(push, 1)
struct LandingSlotMessage;
struct Object_2;
struct Object_3;
struct ElevatorPlatform;
struct Object_6;
struct MotherShipSite;
struct SaveReader;
struct Observer;
struct Object_9;
struct Object_10;
struct PointEffect;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SaveWriter;
struct FollowObserverMember;
struct MotherShip;

struct LandingSlotMessage {
    u8 unknown_0[0x34];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(LandingSlotMessage) == 0x38);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct ElevatorPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ElevatorPlatform) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct MotherShipSite {
    s32 field_0;
    Ref<MotherShip> motherShip_4;
    u8 unknown_8[0x3C];
    ElevatorPlatform field_44;
    u8 unknown_48[0x54];
    float field_9C;
    Object_6 field_A0;
    Ref<Object_9> field_B8;
    Ref<PointEffect> pointEffect_BC;
};
static_assert(sizeof(MotherShipSite) == 0xC0);
struct SaveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveReader) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x49C];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_13> field_538;
};
static_assert(sizeof(Object_9) == 0x53C);
struct Object_10 {
    u32 table;
    Ref<void> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct PointEffect {
    u32 table;
    Ref<MotherShipSite> field_4;
};
static_assert(sizeof(PointEffect) == 0x8);
struct Object_13 {
    u8 unknown_0[0x104];
    Ref<Object_9> field_104;
    u8 unknown_108[0x700];
    float field_808;
    float field_80C;
    float field_810;
};
static_assert(sizeof(Object_13) == 0x814);
struct Object_14 {
    u8 unknown_0[0x4D8];
    float field_4D8;
    float field_4DC;
};
static_assert(sizeof(Object_14) == 0x4E0);
struct Object_15 {
    s32 field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct SaveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveWriter) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(FollowObserverMember) == 0x18);
struct MotherShip {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MotherShip) == 0x4);
#pragma pack(pop)
}
