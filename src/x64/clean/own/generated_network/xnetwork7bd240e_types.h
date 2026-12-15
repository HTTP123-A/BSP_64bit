// xnetwork7bd240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7bd240e {
#pragma pack(push, 1)
struct PlaneStateRecord;
struct Object_3;
struct SessionMessage;
struct Object_4;
struct Object_5;
struct Matrix;
struct Object_8;
struct PlaneFlightController;
struct Plane;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct BitCursor;
struct Object_16;
struct CommandTargetDescriptor;
struct Object_17;

struct PlaneStateRecord {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x10];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x1];
    float field_28;
    float field_2C;
};
static_assert(sizeof(PlaneStateRecord) == 0x30);
struct Object_3 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_3) == 0x2);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    Ref<Object_10> direction;
    PlaneStateRecord entries;
    PlaneStateRecord field_50;
    u8 unknown_80[0xC];
    u8 field_8C;
    u8 unknown_8D[0x3];
    s32 field_90;
    s32 field_94;
    s32 field_98;
    u8 field_9C;
    Object_3 field_9D;
    u8 unknown_9F[0x2];
    Object_3 field_A1;
    u8 unknown_A3[0x2];
    Object_3 field_A5;
    u8 unknown_A7[0x2];
    Object_3 field_A9;
    u8 unknown_AB[0x2];
    Object_3 field_AD;
    u8 unknown_AF[0x61];
    u16 field_110;
    u8 unknown_112[0x2];
    float field_114;
    s32 field_118;
    float field_11C;
    s32 field_120;
    s32 field_124;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 unknown_12B[0x1];
    s32 field_12C;
};
static_assert(sizeof(SessionMessage) == 0x130);
struct Object_4 {
    u8 unknown_0[0x170];
    Ref<s32> field_170;
    u8 unknown_174[0x78C];
    u8 field_900;
    u8 unknown_901[0x3];
};
static_assert(sizeof(Object_4) == 0x904);
struct Object_5 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_5) == 0x178);
struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct PlaneFlightController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct Plane {
    u8 unknown_0[0x174];
    u16 networkId;
    u8 unknown_176[0x4FE];
    Matrix field_674;
    u8 unknown_6B0[0x250];
    s32 field_900;
    u8 field_904;
    u8 unknown_905[0xD3];
    s32 wingman;
    u8 unknown_9DC[0x8];
    Object_8 field_9E4;
    u8 unknown_9FC[0xB4];
    PlaneFlightController field_AB0;
};
static_assert(sizeof(Plane) == 0xAB4);
struct Object_10 {
    u8 unknown_0[0x30];
    s32 field_30;
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_10) == 0x3C);
struct Object_11 {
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
    u8 field_3C;
    u8 unknown_3D[0x3];
    u8 field_40;
    u8 unknown_41[0x3];
    u8 field_44;
    u8 unknown_45[0x3];
    u8 field_48;
    u8 unknown_49[0x3];
};
static_assert(sizeof(Object_11) == 0x4C);
struct Object_12 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_12) == 0x1FE8);
struct Object_13 {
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
static_assert(sizeof(Object_13) == 0x3C);
struct Object_14 {
    u8 unknown_0[0x3];
    Object_3 field_3;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_14) == 0x8);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_16 {
    u8 unknown_0[0x51C];
    s32 field_51C;
};
static_assert(sizeof(Object_16) == 0x520);
struct CommandTargetDescriptor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTargetDescriptor) == 0x4);
struct Object_17 {
    s32 field_0;
    u8 unknown_4[0xC];
    CommandTargetDescriptor field_10;
    u8 unknown_14[0x14];
    CommandTargetDescriptor field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
#pragma pack(pop)
}
