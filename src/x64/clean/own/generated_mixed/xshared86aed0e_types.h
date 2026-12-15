// xshared86aed0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared86aed0e {
#pragma pack(push, 1)
struct Object_1;
struct ConstantForceEvent;
struct GamepadForce;
struct CriticalSection;
struct FixedStepCallbackRegistry;
struct PendingRegistry;
struct StepJobWave3;
struct Object_8;
struct UnitTickElement;
struct Object_10;
struct Object_11;
struct TickRegistration;
struct Object_13;
struct Object_14;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct ConstantForceEvent {
    u8 unknown_0[0x1C];
    Ref<GamepadForce> gamepadForce_1C;
};
static_assert(sizeof(ConstantForceEvent) == 0x20);
struct GamepadForce {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamepadForce) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct FixedStepCallbackRegistry {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(FixedStepCallbackRegistry) == 0x8);
struct PendingRegistry {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(PendingRegistry) == 0x8);
struct StepJobWave3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StepJobWave3) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct UnitTickElement {
    s32 field_0;
    Ref<Object_10> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(UnitTickElement) == 0xC);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct TickRegistration {
    s32 field_0;
    Ref<TickRegistration> tickRegistration_4;
    Ref<TickRegistration> tickRegistration_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Ref<PendingRegistry> pendingRegistry_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(TickRegistration) == 0x34);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
#pragma pack(pop)
}
