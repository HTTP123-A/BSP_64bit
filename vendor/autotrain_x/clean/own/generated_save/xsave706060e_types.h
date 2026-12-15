// xsave706060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave706060e {
#pragma pack(push, 1)
struct MessageRef;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct SizedStoragePool;
struct SingletonLifetime;
struct Object_8;
struct PakArchiveRegistry;
struct LandingShip;
struct Object_11;
struct LandVehicle;
struct Object_13;
struct AirOpsBlock;
struct MotherShip;
struct Point3Vector;
struct Object_17;
struct Point3PtrArray;
struct Object_19;
struct PathSource;
struct Object_21;
struct Object_23;
struct OwnedPointsPathSource;
struct Object_26;
struct PlaneStateRecord;
struct Matrix;
struct PlaneFlightController;
struct Object_27;
struct Object_30;
struct Object_31;
struct MessageRecord;

struct MessageRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(MessageRef) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<s32> field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Object_3> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x21DC];
    Ref<MessageRecord> messageRecord_21DC;
};
static_assert(sizeof(Object_5) == 0x21E0);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_8> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_8 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct PakArchiveRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PakArchiveRegistry) == 0x4);
struct LandingShip {
    u8 unknown_0[0x1188];
    u8 field_1188;
    u8 field_1189;
    u8 field_118A;
    u8 field_118B;
    u8 field_118C;
    u8 unknown_118D[0x17];
    s32 field_11A4;
    s32 field_11A8;
    s32 field_11AC;
    u8 unknown_11B0[0x4];
    u32 field_11B4;
    u8 unknown_11B8[0x8];
    u32 field_11C0;
};
static_assert(sizeof(LandingShip) == 0x11C4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct LandVehicle {
    u8 unknown_0[0x738];
    s32 field_738;
    s32 field_73C;
};
static_assert(sizeof(LandVehicle) == 0x740);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct MotherShip {
    u8 unknown_0[0x1188];
    AirOpsBlock field_1188;
    u8 unknown_118C[0x1C];
    s32 field_11A8;
};
static_assert(sizeof(MotherShip) == 0x11AC);
struct Point3Vector {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Point3Vector) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Point3PtrArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Point3PtrArray) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct PathSource {
    Ref<Object_23> vtable00;
};
static_assert(sizeof(PathSource) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_23 {
    u32 table;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct OwnedPointsPathSource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OwnedPointsPathSource) == 0x4);
struct Object_26 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct PlaneStateRecord {
    u8 unknown_0[0x1C];
    Ref<Object_30> field_1C;
    Object_26 field_20;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    s32 field_4C;
    u8 unknown_50[0xC];
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x29];
    u8 field_9D;
    u8 unknown_9E[0x2];
    u8 field_A0;
    u8 field_A1;
    u8 field_A2;
    u8 field_A3;
    u8 field_A4;
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 field_A8;
    u8 field_A9;
    u8 field_AA;
    u8 field_AB;
    u8 field_AC;
    u8 field_AD;
    u8 field_AE;
    u8 unknown_AF[0x1];
};
static_assert(sizeof(PlaneStateRecord) == 0xB0);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct PlaneFlightController {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x13];
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
};
static_assert(sizeof(PlaneFlightController) == 0x28);
struct Object_27 {
    u8 unknown_0[0x674];
    Matrix field_674;
    u8 unknown_678[0x2C];
    float field_6A4;
    float field_6A8;
    float field_6AC;
    u8 unknown_6B0[0x334];
    s32 field_9E4;
    s32 field_9E8;
    s32 field_9EC;
    s32 field_9F0;
    s32 field_9F4;
    s32 field_9F8;
    u8 unknown_9FC[0xB4];
    PlaneFlightController field_AB0;
};
static_assert(sizeof(Object_27) == 0xAD8);
struct Object_30 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x34];
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0xC];
    float field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0xC];
    float field_78;
    float field_7C;
    float field_80;
};
static_assert(sizeof(Object_30) == 0x84);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct MessageRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MessageRecord) == 0x4);
#pragma pack(pop)
}
