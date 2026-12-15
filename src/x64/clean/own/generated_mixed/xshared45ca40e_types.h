// xshared45ca40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared45ca40e {
#pragma pack(push, 1)
struct Win32FileWriter;
struct MovieAction;
struct BitCursor;
struct Compiler;
struct HitRecord;
struct Memory;
struct ClassEntity37;
struct NamedClassBase;
struct CloudEntity;
struct VehicleVisualClassRegistry;
struct Object_11;
struct Object_12;
struct Object_13;

struct Win32FileWriter {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Win32FileWriter) == 0x18);
struct MovieAction {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 num;
};
static_assert(sizeof(MovieAction) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Compiler {
    s32 field_0;
};
static_assert(sizeof(Compiler) == 0x4);
struct HitRecord {
    u8 unknown_0[0x3C];
    s32 field_3C;
};
static_assert(sizeof(HitRecord) == 0x40);
struct Memory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Memory) == 0x4);
struct ClassEntity37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ClassEntity37) == 0x4);
struct NamedClassBase {
    s32 field_0;
};
static_assert(sizeof(NamedClassBase) == 0x4);
struct CloudEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudEntity) == 0x4);
struct VehicleVisualClassRegistry {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(VehicleVisualClassRegistry) == 0x8);
struct Object_11 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    Ref<VehicleVisualClassRegistry> vehicleVisualClassRegistry_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
#pragma pack(pop)
}
