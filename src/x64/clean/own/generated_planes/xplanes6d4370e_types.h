// xplanes6d4370e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6d4370e {
#pragma pack(push, 1)
struct AirOpsStockSnapshot;
struct Object_2;
struct Object_3;
struct BitCursor;
struct Object_5;
struct RefMemberSet;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SessionMessage;
struct ReconPlaneUnitInstance;
struct PlaneUnit;
struct Object_20;
struct PlaneFlightController;
struct Plane;

struct AirOpsStockSnapshot {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_3> field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    Ref<Object_2> field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(AirOpsStockSnapshot) == 0x28);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x488];
    s32 field_488;
};
static_assert(sizeof(Object_5) == 0x48C);
struct RefMemberSet {
    Ref<Object_16> field_0;
    Ref<Object_15> field_4;
    Ref<Object_14> field_8;
    Ref<Object_13> field_C;
    Ref<Object_12> field_10;
    Ref<Object_11> field_14;
    Ref<Object_10> field_18;
    Ref<Object_9> field_1C;
    Ref<Object_8> field_20;
    Ref<Object_7> field_24;
};
static_assert(sizeof(RefMemberSet) == 0x28);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x12C];
    u32 field_12C;
    u32 field_130;
};
static_assert(sizeof(SessionMessage) == 0x134);
struct ReconPlaneUnitInstance {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x60];
    s32 field_1D4;
    u8 unknown_1D8[0xC];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x78];
    s32 field_38C;
    u8 unknown_390[0x39C];
    s32 field_72C;
    u8 unknown_730[0x37C];
    s32 field_AAC;
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0xAB0);
struct PlaneUnit {
    u8 unknown_0[0x808];
    s32 field_808;
};
static_assert(sizeof(PlaneUnit) == 0x80C);
struct Object_20 {
    u8 unknown_0[0x968];
    u8 field_968;
    u8 unknown_969[0x3];
};
static_assert(sizeof(Object_20) == 0x96C);
struct PlaneFlightController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct Plane {
    u8 unknown_0[0xAB0];
    PlaneFlightController field_AB0;
};
static_assert(sizeof(Plane) == 0xAB4);
#pragma pack(pop)
}
