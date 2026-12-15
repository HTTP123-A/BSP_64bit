// xscene8dfc00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8dfc00e {
#pragma pack(push, 1)
struct ObjectiveSet;
struct Object_3;
struct Object_4;
struct Shipyard;
struct SessionMessage58;
struct Object_5;
struct Session;
struct Object_7;
struct Object_9;
struct Object_10;
struct ObjectiveSync;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_18;
struct MapPingList;
struct Length_error_std;
struct MapPing;
struct Object_21;
struct Object_22;
struct CommandBuildingPowerupBinding;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;

struct ObjectiveSet {
    u8 unknown_0[0x14];
    s32 side;
};
static_assert(sizeof(ObjectiveSet) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Shipyard> shipyard_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Shipyard {
    u8 unknown_0[0x394];
    Object_3 field_394;
    u8 unknown_3A0[0x2C];
    s32 field_3CC;
    Object_4 field_3D0;
};
static_assert(sizeof(Shipyard) == 0x3D8);
struct SessionMessage58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage58) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Shipyard>> field_4;
    s32 field_8;
    s32 field_C;
    SessionMessage58 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_7 {
    u8 unknown_0[0x18CC];
    Ref<Object_9> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1E0];
    Ref<Object_21> field_21C8;
};
static_assert(sizeof(Object_7) == 0x21CC);
struct Object_9 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x24];
    s32 field_50;
};
static_assert(sizeof(Object_9) == 0x54);
struct Object_10 {
    Ref<Shipyard> shipyard_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct ObjectiveSync {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectiveSync) == 0x4);
struct Object_12 {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 unknown_1C[0x4];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_15 {
    s32 field_0;
    Ref<MapPing> mapPing_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Object_15 field_8;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_16 {
    s32 field_0;
    Ref<MapPing> mapPing_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct MapPingList {
    s32 field_0;
    Object_18 field_4;
};
static_assert(sizeof(MapPingList) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct MapPing {
    u8 unknown_0[0x18];
    s32 field_18;
    Ref<MapPing> mapPing_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(MapPing) == 0x28);
struct Object_21 {
    u8 unknown_0[0x4];
    Length_error_std field_4;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(Object_22) == 0x1C);
struct CommandBuildingPowerupBinding {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(CommandBuildingPowerupBinding) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    u8 unknown_C[0xED];
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_25) == 0xFC);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_27> field_0;
    Ref<Object_27> field_4;
    Ref<Object_27> field_8;
    u8 unknown_C[0xED];
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_27) == 0xFC);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
#pragma pack(pop)
}
