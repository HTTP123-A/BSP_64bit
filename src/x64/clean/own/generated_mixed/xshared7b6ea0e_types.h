// xshared7b6ea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared7b6ea0e {
#pragma pack(push, 1)
struct BotTaskRocket;
struct VehicleClass;
struct Object_3;
struct ReconPlaneUnitInstance;
struct CriticalSection;
struct FiringGunRegistry;
struct PodArray64;
struct LIBCOMP;
struct Object_9;
struct Object_10;
struct Object_11;
struct Record;
struct PlaneFlightController;
struct SingletonF87440;

struct BotTaskRocket {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskRocket) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_3 {
    u8 unknown_0[0xC01];
    u8 field_C01;
    u8 unknown_C02[0x2];
};
static_assert(sizeof(Object_3) == 0xC04);
struct ReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct FiringGunRegistry {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(FiringGunRegistry) == 0x8);
struct PodArray64 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PodArray64) == 0xC);
struct LIBCOMP {
    Ref<Object_10> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(LIBCOMP) == 0x10);
struct Object_9 {
    Ref<Object_10> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_10> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Record {
    u8 unknown_0[0x3C];
    s32 field_3C;
    u8 unknown_40[0xC];
    s32 field_4C;
    u32 strcpy;
};
static_assert(sizeof(Record) == 0x54);
struct PlaneFlightController {
    s32 field_0;
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct SingletonF87440 {
    s32 field_0;
};
static_assert(sizeof(SingletonF87440) == 0x4);
#pragma pack(pop)
}
