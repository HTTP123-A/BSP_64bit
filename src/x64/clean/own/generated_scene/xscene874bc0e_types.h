// xscene874bc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene874bc0e {
#pragma pack(push, 1)
struct PendingRegistry;
struct FixedStepCallbackRegistry;
struct TickSubList;
struct Object_4;
struct Object_5;
struct StepJobInterpolation;
struct Object_7;
struct StepJobWave2;
struct Object_9;
struct BSP;
struct FixedStepCallback;
struct Object_12;
struct Object_13;
struct Object_15;
struct UnitTickableEntity;
struct Object_16;
struct TaggedValue;
struct Object_18;
struct Object_19;
struct SessionMessage;
struct Object_21;
struct Object_22;
struct Object_23;

struct PendingRegistry {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PendingRegistry) == 0x8);
struct FixedStepCallbackRegistry {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(FixedStepCallbackRegistry) == 0x8);
struct TickSubList {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(TickSubList) == 0xC);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    Ref<Object_5> field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    Ref<Object_5> field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct StepJobInterpolation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StepJobInterpolation) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct StepJobWave2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StepJobWave2) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct BSP {
    u8 unknown_0[0x4];
    s32 order;
};
static_assert(sizeof(BSP) == 0x8);
struct FixedStepCallback {
    u8 unknown_0[0xC];
    Ref<FixedStepCallback> stepSlotTarget;
    Ref<FixedStepCallback> fixedStepCallback_10;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(FixedStepCallback) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct UnitTickableEntity {
    u8 unknown_0[0x344];
    Object_15 field_344;
    u8 unknown_350[0x8];
    s32 field_358;
};
static_assert(sizeof(UnitTickableEntity) == 0x35C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_22> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_21 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_21) == 0x1FE8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xB];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_23) == 0x24);
#pragma pack(pop)
}
