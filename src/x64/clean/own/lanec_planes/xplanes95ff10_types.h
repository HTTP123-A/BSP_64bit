// xplanes95ff10_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes95ff10 {
#pragma pack(push, 1)
struct LuaObject;
struct VehicleClass;
struct ShipClass;
struct Object_5;
struct VehicleClassRegistry;
struct Object_7;
struct SizedStoragePool;

struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct ShipClass {
    u32 table;
    u8 unknown_4[0x68];
    s32 rotorParticle;
    s32 damageSmokeMaxNumber;
};
static_assert(sizeof(ShipClass) == 0x74);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct VehicleClassRegistry {
    Ref<Ref<Object_7>> slots;
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
