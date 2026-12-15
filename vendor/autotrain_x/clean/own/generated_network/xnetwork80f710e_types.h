// xnetwork80f710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork80f710e {
#pragma pack(push, 1)
struct Math;
struct BSP;
struct SessionMessage;
struct Object_4;
struct Object_6;
struct UnitOrderRing;
struct SubmarineUnit;
struct UnitInstance;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct WeaponDirectorStateMessage;
struct ControllerSnapshot;
struct BitCursor;
struct Object_16;
struct UnitStateMessage;
struct Object_18;
struct Object_19;
struct Unit;
struct Object_21;

struct Math {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 unknown_18[0x4];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x26];
    u32 field_44;
};
static_assert(sizeof(Math) == 0x48);
struct BSP {
    s32 model;
    u8 unknown_4[0x60];
    u8 field_64;
    u8 unknown_65[0x3];
};
static_assert(sizeof(BSP) == 0x68);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0xC];
    Ref<Object_4> sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    Ref<SubmarineUnit> direction;
    Math entries;
    u8 unknown_68[0xA8];
    Ref<ControllerSnapshot> controllerSnapshot_110;
    u8 items_114[101];
    u8 unknown_179[0x3];
};
static_assert(sizeof(SessionMessage) == 0x17C);
struct Object_4 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_6 {
    u32 table;
};
static_assert(sizeof(Object_6) == 0x4);
struct UnitOrderRing {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitOrderRing) == 0x4);
struct SubmarineUnit {
    u8 unknown_0[0x48];
    Ref<Unit> unit_48;
    u8 unknown_4C[0x124];
    Object_6 field_170;
    u8 unknown_174[0x530];
    float field_6A4;
    float field_6A8;
    float field_6AC;
    u8 unknown_6B0[0x188];
    UnitOrderRing field_838;
    u8 unknown_83C[0x144];
    float field_980;
    float field_984;
    u8 unknown_988[0x244];
    float field_BCC;
    u8 unknown_BD0[0x448];
    Ref<BSP> bsp_1018;
    u8 unknown_101C[0xB4];
    float field_10D0;
    u8 unknown_10D4[0xB8];
    u8 field_118C;
    u8 unknown_118D[0x3];
};
static_assert(sizeof(SubmarineUnit) == 0x1190);
struct UnitInstance {
    u8 unknown_0[0x48];
    Ref<Object_11> field_48;
};
static_assert(sizeof(UnitInstance) == 0x4C);
struct Object_10 {
    u8 field_0;
    u8 unknown_1[0x2];
    s32 field_3;
    u8 field_7;
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x19];
    Ref<void> field_23;
    u8 unknown_27[0x1D];
    u32 field_44;
};
static_assert(sizeof(Object_10) == 0x48);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x10];
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 unknown_23[0x1];
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
    u8 unknown_40[0x1];
    Object_10 field_41;
    u8 unknown_89[0x3];
};
static_assert(sizeof(Object_9) == 0x8C);
struct Object_11 {
    u8 unknown_0[0x44];
    Ref<Object_11> field_44;
    u8 unknown_48[0x474];
    u32 field_4BC;
};
static_assert(sizeof(Object_11) == 0x4C0);
struct Object_12 {
    u8 unknown_0[0x6B8];
    s32 field_6B8;
    u8 unknown_6BC[0x70];
    u32 field_72C;
    u8 unknown_730[0x8];
    s32 field_738;
    u8 unknown_73C[0x9F4];
    s32 field_1130;
    u8 unknown_1134[0x28];
    s32 field_115C;
};
static_assert(sizeof(Object_12) == 0x1160);
struct WeaponDirectorStateMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirectorStateMessage) == 0x4);
struct ControllerSnapshot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControllerSnapshot) == 0x4);
struct BitCursor {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct UnitStateMessage {
    s32 sendTick;
    s32 type;
    u8 unknown_8[0x10];
    u16 positionX;
    u8 field_1A;
    u8 unknown_1B[0x5];
    float positionZ;
    float velocityX;
    float velocityY;
    float velocityZ;
    float orderedThrottle;
    float orderedRudder;
    float flooded;
    float field_3C;
    float field_40;
    float field_44;
    u8 field_48;
    u8 field_49;
    u8 field_4A;
    u8 unknown_4B[0x1];
};
static_assert(sizeof(UnitStateMessage) == 0x4C);
struct Object_18 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0xF];
    u8 field_F;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_19) == 0x1C);
struct Unit {
    u8 unknown_0[0x44];
    Ref<Unit> nextPart;
};
static_assert(sizeof(Unit) == 0x48);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_21) == 0x24);
#pragma pack(pop)
}
