// xshared6f95b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6f95b0 {
#pragma pack(push, 1)
struct CommandClass;
struct Object_2;
struct Cruiser;
struct UnitVehicleBase;
struct UnitDebugInspector;
struct ElevatorPlatform;
struct DepthCharge;

struct CommandClass {
    s32 field_0;
};
static_assert(sizeof(CommandClass) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<CommandClass> commandClass_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Cruiser {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Cruiser) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitVehicleBase) == 0x4);
struct UnitDebugInspector {
    s32 field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
};
static_assert(sizeof(UnitDebugInspector) == 0x20);
struct ElevatorPlatform {
    s32 field_0;
};
static_assert(sizeof(ElevatorPlatform) == 0x4);
struct DepthCharge {
    s32 field_0;
};
static_assert(sizeof(DepthCharge) == 0x4);
#pragma pack(pop)
}
