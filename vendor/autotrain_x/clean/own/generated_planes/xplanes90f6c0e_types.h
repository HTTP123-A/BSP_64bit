// xplanes90f6c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes90f6c0e {
#pragma pack(push, 1)
struct Out_of_range_std;
struct MissionScoring;
struct Object_3;
struct Object_5;
struct SizedStoragePool;
struct BSP;
struct Object_9;
struct Landscape;
struct SessionMessage;
struct VehicleClass;
struct Plane;
struct UnitPartInstance;
struct SceneNode;

struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<char> field_4;
    u8 unknown_8[0x27C];
};
static_assert(sizeof(Out_of_range_std) == 0x284);
struct MissionScoring {
    u8 unknown_0[0x1B4];
    Out_of_range_std items_1B4[1];
};
static_assert(sizeof(MissionScoring) == 0x438);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x36];
    u32 field_1AC;
};
static_assert(sizeof(Object_3) == 0x1B0);
struct Object_5 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct BSP {
    u8 unknown_0[0x188];
    s32 items_188[1];
};
static_assert(sizeof(BSP) == 0x18C);
struct Object_9 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x1C];
    s32 field_24;
};
static_assert(sizeof(Object_9) == 0x28);
struct Landscape {
    u8 unknown_0[0x188];
    Object_9 field_188;
};
static_assert(sizeof(Landscape) == 0x1B0);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
};
static_assert(sizeof(VehicleClass) == 0x70);
struct Plane {
    u8 unknown_0[0x360];
    Ref<UnitPartInstance> unitPartInstance_360;
    u8 unknown_364[0x140];
    Ref<SceneNode> sceneNode_4A4;
};
static_assert(sizeof(Plane) == 0x4A8);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
#pragma pack(pop)
}
