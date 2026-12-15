// xsave7db430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave7db430e {
#pragma pack(push, 1)
struct PlaneFlightController;
struct Object_2;
struct ActuatorChannel;
struct Object_4;
struct ArchiveReaderRef;
struct Object_6;
struct ArchiveWriterRef;
struct ActuatorBlock;
struct Object_9;
struct Object_10;
struct PlaneLerpValue;
struct PlaneLerpPair;
struct PlaneTimedFlag;
struct PlaneStateBlock;

struct PlaneFlightController {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
};
static_assert(sizeof(PlaneFlightController) == 0x28);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ActuatorChannel {
    u8 unknown_0[0x1];
    u8 opening;
    u8 unknown_2[0x2];
    s32 position;
};
static_assert(sizeof(ActuatorChannel) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct ArchiveReaderRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct ArchiveWriterRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct ActuatorBlock {
    u8 unknown_0[0x28];
    ActuatorChannel field_28;
    u8 unknown_30[0x14];
    ActuatorChannel field_44;
    u8 unknown_4C[0x14];
    ActuatorChannel field_60;
    u8 unknown_68[0x14];
    float field_7C;
};
static_assert(sizeof(ActuatorBlock) == 0x80);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct PlaneLerpValue {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PlaneLerpValue) == 0xC);
struct PlaneLerpPair {
    u8 unknown_0[0x14];
    PlaneLerpValue field_14;
    PlaneLerpValue field_20;
};
static_assert(sizeof(PlaneLerpPair) == 0x2C);
struct PlaneTimedFlag {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
};
static_assert(sizeof(PlaneTimedFlag) == 0xC);
struct PlaneStateBlock {
    u8 unknown_0[0x14];
    u32 field_14;
    u8 unknown_18[0xC];
    PlaneTimedFlag field_24;
    u32 field_30;
    u8 unknown_34[0xC];
    u32 field_40;
    u8 unknown_44[0x4];
    PlaneLerpPair field_48;
    PlaneLerpPair field_74;
    PlaneLerpPair field_A0;
    PlaneLerpPair field_CC;
};
static_assert(sizeof(PlaneStateBlock) == 0xF8);
#pragma pack(pop)
}
