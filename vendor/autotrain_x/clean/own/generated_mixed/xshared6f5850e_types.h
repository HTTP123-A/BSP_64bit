// xshared6f5850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6f5850e {
#pragma pack(push, 1)
struct CommandBuilding;
struct Object_2;
struct SingletonLifetime;
struct Object_4;
struct UnitDebugInspector;
struct Object_6;
struct Object_7;
struct Object_8;
struct Vt00CF88F8;
struct ObserverMember9348;
struct TargetObserver;
struct Dummy2D;
struct Object_13;

struct CommandBuilding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandBuilding) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_4> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct UnitDebugInspector {
    float field_0;
    float field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u8 unknown_18[0x8];
    Ref<Object_6> field_20;
};
static_assert(sizeof(UnitDebugInspector) == 0x24);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<Object_8> field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Vt00CF88F8 {
    s32 field_0;
};
static_assert(sizeof(Vt00CF88F8) == 0x4);
struct ObserverMember9348 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember9348) == 0x4);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct Dummy2D {
    u8 unknown_0[0x15C];
    s32 field_15C;
    s32 field_160;
    u8 unknown_164[0x1B0];
    Ref<Object_13> field_314;
    u8 unknown_318[0x150];
    ObserverMember9348 field_468;
    u8 unknown_46C[0x1C];
    TargetObserver field_488;
};
static_assert(sizeof(Dummy2D) == 0x48C);
struct Object_13 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
#pragma pack(pop)
}
