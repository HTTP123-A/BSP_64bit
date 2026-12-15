// xshared768370e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared768370e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct OptionalBuffer;
struct FreeVectorC_2;
struct SpawnPoint;
struct UnitOwnerEntity;
struct MultiScore;
struct BSP;
struct Object_9;
struct Object_10;
struct OrbitInputModifier;
struct SessionTransport;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u8 entries;
    u8 unknown_21[0xFF];
    u32 field_120;
};
static_assert(sizeof(SessionMessage) == 0x124);
struct Object_2 {
    u8 unknown_0[0x188];
    Ref<SessionTransport> sessionTransport_188;
};
static_assert(sizeof(Object_2) == 0x18C);
struct OptionalBuffer {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0xC];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(OptionalBuffer) == 0x18);
struct FreeVectorC_2 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(FreeVectorC_2) == 0x10);
struct SpawnPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnPoint) == 0x4);
struct UnitOwnerEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0xC];
    s32 field_34;
    u8 unknown_38[0x138];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x60];
    s32 field_1E4;
};
static_assert(sizeof(UnitOwnerEntity) == 0x1E8);
struct MultiScore {
    u8 unknown_0[0x1E4];
    s32 field_1E4;
};
static_assert(sizeof(MultiScore) == 0x1E8);
struct BSP {
    Ref<Object_10> model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_9 {
    u8 unknown_0[0xC];
    Ref<Object_10> field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct OrbitInputModifier {
    s32 owner4;
};
static_assert(sizeof(OrbitInputModifier) == 0x4);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
#pragma pack(pop)
}
