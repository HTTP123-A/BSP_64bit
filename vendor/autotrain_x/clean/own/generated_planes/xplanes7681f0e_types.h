// xplanes7681f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7681f0e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct BitCursor;
struct Object_5;
struct Object_4;
struct Object_6;
struct PilotControl;
struct PlaneStateRecord;
struct Object_9;
struct PlaneClassBase;
struct ScopedByteOverride;
struct Session;
struct Object_12;
struct PlaneFlightController;
struct Plane;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct PointEffect;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_28;
struct Object_29;
struct Model;
struct NoseArt;
struct Object_32;
struct VehicleClass;
struct Object_34;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    u8 unknown_1C[0xF4];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11C;
    u32 field_120;
    u32 field_124;
    u32 field_128;
};
static_assert(sizeof(SessionMessage) == 0x12C);
struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_4 {
    u8 unknown_0[0x2A4];
    Object_5 field_2A4;
};
static_assert(sizeof(Object_4) == 0x2AC);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct PilotControl {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(PilotControl) == 0x36C);
struct PlaneStateRecord {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x1];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(PlaneStateRecord) == 0x3C);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x1];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_9) == 0x3C);
struct PlaneClassBase {
    u8 unknown_0[0x70];
    Ref<VehicleClass> vehicleClass_70;
    u8 unknown_74[0x1A8];
    s32 field_21C;
};
static_assert(sizeof(PlaneClassBase) == 0x220);
struct ScopedByteOverride {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScopedByteOverride) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18C4];
    Ref<NoseArt> noseArt_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_12) == 0x1FE8);
struct PlaneFlightController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct Plane {
    u8 unknown_0[0x180];
    s32 party;
    u8 unknown_184[0x2C];
    s32 leadingParty;
    u8 unknown_1B4[0x1AC];
    Ref<Object_28> field_360;
    u8 unknown_364[0x1D4];
    Ref<Object_25> field_538;
    u8 unknown_53C[0x138];
    u32 field_674;
    u8 unknown_678[0xB4];
    Ref<Object_22> wheels;
    u8 unknown_730[0x1D0];
    u32 field_900;
    u8 field_904;
    u8 unknown_905[0x5F];
    float field_964;
    u8 unknown_968[0x7C];
    u32 field_9E4;
    u8 unknown_9E8[0xC8];
    PlaneFlightController field_AB0;
    u8 unknown_AB4[0x140];
    s32 base;
    u8 hasAuxiliary;
    u8 unknown_BF9[0x3];
};
static_assert(sizeof(Plane) == 0xBFC);
struct Object_16 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0xA4];
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(Object_16) == 0xCC);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_17) == 0x3C);
struct Object_18 {
    u8 unknown_0[0x2C];
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_18) == 0x34);
struct Object_19 {
    Ref<Object_12> field_0;
    Ref<Object_20> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct PointEffect {
    float field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_22 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_22) == 0x3C);
struct Object_23 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_24) == 0x3C);
struct Object_25 {
    u8 unknown_0[0x218];
    Ref<Object_12> field_218;
};
static_assert(sizeof(Object_25) == 0x21C);
struct Object_26 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_28 {
    u8 unknown_0[0x160];
    Ref<Object_29> field_160;
};
static_assert(sizeof(Object_28) == 0x164);
struct Object_29 {
    u8 unknown_0[0xC];
    Ref<Model> model_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
struct NoseArt {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(NoseArt) == 0x2C);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
#pragma pack(pop)
}
