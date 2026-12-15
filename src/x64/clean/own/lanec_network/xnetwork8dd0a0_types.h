// xnetwork8dd0a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8dd0a0 {
#pragma pack(push, 1)
struct SessionMessage62;
struct BitCursor;
struct Object_4;
struct ObjectiveSync;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct MapPingEntry;
struct Observer;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct SessionMessage55Receive;
struct Bad_alloc_std;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct PowerupModifier;
struct Object_29;
struct Length_error_std;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Math;
struct GunBot;
struct Object_38;
struct Object_40;
struct RobotConfig;
struct LuaObject;
struct Object_42;
struct Gun;
struct VehicleClass;

struct SessionMessage62 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
    u8 unknown_24[0x4];
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage62) == 0x2C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct ObjectiveSync {
    u8 unknown_0[0x18];
    u32 field_18;
    Ref<Object_7> field_1C;
    u8 unknown_20[0x4];
    Object_4 field_24;
};
static_assert(sizeof(ObjectiveSync) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    Ref<void> field_0;
    Ref<Object_7> field_4;
    u8 unknown_8[0x4];
    Ref<Object_7> field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_13> field_4;
    Ref<MapPingEntry> mapPingEntry_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct MapPingEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MapPingEntry) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_12 {
    Ref<Observer> observer_0;
    Ref<ObjectiveSync> objectiveSync_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_13>> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_16> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct SessionMessage55Receive {
    u8 unknown_0[0x1C];
    s32 field_1C;
    Ref<Object_17> field_20;
};
static_assert(sizeof(SessionMessage55Receive) == 0x24);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Object_25> field_0;
    Ref<Ref<Object_25>> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_25>> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct PowerupModifier {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupModifier) == 0x4);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    PowerupModifier field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_33>> field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_35) == 0x14);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct GunBot {
    u8 unknown_0[0x58];
    Ref<Object_42> field_58;
    u8 unknown_5C[0xC];
    Ref<Gun> gun_68;
};
static_assert(sizeof(GunBot) == 0x6C);
struct Object_38 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x4DA];
    Ref<VehicleClass> vehicleClass_538;
};
static_assert(sizeof(Object_38) == 0x53C);
struct Object_40 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_40) == 0x28);
struct RobotConfig {
    u8 items_0[28];
};
static_assert(sizeof(RobotConfig) == 0x1C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
