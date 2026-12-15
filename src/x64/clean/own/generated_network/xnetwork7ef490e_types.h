// xnetwork7ef490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7ef490e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct SessionMessage;
struct Object_4;
struct Object_5;
struct CommandTargetDescriptor;
struct Object_6;
struct CommandControllerStateMessage;
struct Object_9;
struct BitCursor;
struct Object_11;
struct Object_13;
struct NoseArt;
struct Object_14;
struct Session;
struct Object_16;
struct Object_17;
struct Object_19;
struct ByteListRecord;
struct Object_20;
struct VehicleClass;

struct Object_2 {
    s32 items_0[1];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u16 field_0;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 kind;
    u8 unknown_11[0x7];
    Object_2 name;
    s32 entries;
    Object_2 field_24;
    u8 unknown_2C[0xE4];
    Ref<Object_6> field_110;
    Object_3 field_114;
    Ref<CommandControllerStateMessage> commandControllerStateMessage_118;
    float field_11C;
    Object_2 field_120;
};
static_assert(sizeof(SessionMessage) == 0x128);
struct Object_4 {
    u8 unknown_0[0x350];
    Ref<Object_9> field_350;
    u8 unknown_354[0x8];
    Ref<VehicleClass> vehicleClass_35C;
    u8 unknown_360[0x4];
    s32 field_364;
    u8 unknown_368[0x1];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_4) == 0x36C);
struct Object_5 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_5) == 0x178);
struct CommandTargetDescriptor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTargetDescriptor) == 0x4);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0xC];
    CommandTargetDescriptor field_10;
    u8 unknown_14[0x14];
    CommandTargetDescriptor field_28;
    u8 unknown_2C[0x1B];
    u8 field_47;
    float field_48;
    float field_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct CommandControllerStateMessage {
    s32 field_0;
};
static_assert(sizeof(CommandControllerStateMessage) == 0x4);
struct Object_9 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_11 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_13 {
    Ref<Object_14> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct NoseArt {
    u8 unknown_0[0x104];
    Object_13 field_104;
};
static_assert(sizeof(NoseArt) == 0x10C);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Session {
    u8 unknown_0[0x18];
    Object_2 nonce268;
    u8 unknown_20[0x4];
    s32 movcamCount284;
};
static_assert(sizeof(Session) == 0x28);
struct Object_16 {
    u8 unknown_0[0x748];
    u8 items_748[5880];
    u8 unknown_1E40[0xB0];
    Session field_1EF0;
    u8 unknown_1F18[0xCC];
    s32 field_1FE4;
};
static_assert(sizeof(Object_16) == 0x1FE8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct ByteListRecord {
    u8 unknown_0[0x14];
    Object_19 field_14;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(ByteListRecord) == 0x30);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
